#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>

namespace sampaudiostream {

// Separates the ICY (Shoutcast/Icecast) metadata blocks that a radio interleaves every `metaint` audio bytes
// when the request carries "Icy-MetaData: 1". Audio bytes are passed on unchanged and every non-empty metadata
// block is reported (text such as "StreamTitle='Artist - Song';"). Blocks may be split across any chunk boundary.
class IcyMetadataStripper {
public:
    static constexpr std::size_t kMaxMetaInt = 1024 * 1024;

    // Parses an "icy-metaint" header value; 0 when missing, invalid or out of range.
    static std::size_t ParseMetaInt(const std::string& value) {
        std::size_t start = value.find_first_not_of(" \t");
        if (start == std::string::npos) return 0;
        std::size_t end = value.find_last_not_of(" \t");
        std::size_t result = 0;
        for (std::size_t i = start; i <= end; ++i) {
            const char c = value[i];
            if (c < '0' || c > '9') return 0;
            result = result * 10 + static_cast<std::size_t>(c - '0');
            if (result > kMaxMetaInt) return 0;
        }
        return result;
    }

    // Starts a new response; metaint 0 passes every byte through as audio.
    void Reset(std::size_t metaint) {
        metaint_ = (metaint <= kMaxMetaInt) ? metaint : 0;
        audio_left_ = metaint_;
        meta_left_ = 0;
        state_ = State::Audio;
        block_.clear();
    }

    bool Active() const { return metaint_ > 0; }

    // on_audio(const std::uint8_t*, std::size_t) -> bool (false stops and is returned);
    // on_block(const std::string&) receives each non-empty block without its padding.
    template <typename AudioFn, typename BlockFn>
    bool Feed(const std::uint8_t* data, std::size_t size, AudioFn&& on_audio, BlockFn&& on_block) {
        if (!data || size == 0) return true;
        if (metaint_ == 0) return on_audio(data, size);
        std::size_t pos = 0;
        while (pos < size) {
            if (state_ == State::Audio) {
                const std::size_t n = std::min(audio_left_, size - pos);
                if (n > 0 && !on_audio(data + pos, n)) return false;
                pos += n;
                audio_left_ -= n;
                if (audio_left_ == 0) state_ = State::Length;
            } else if (state_ == State::Length) {
                meta_left_ = static_cast<std::size_t>(data[pos++]) * 16;
                block_.clear();
                if (meta_left_ == 0) {
                    audio_left_ = metaint_;
                    state_ = State::Audio;
                } else {
                    state_ = State::Meta;
                }
            } else {
                const std::size_t n = std::min(meta_left_, size - pos);
                block_.append(reinterpret_cast<const char*>(data + pos), n);
                pos += n;
                meta_left_ -= n;
                if (meta_left_ == 0) {
                    const std::size_t nul = block_.find('\0');
                    if (nul != std::string::npos) block_.resize(nul);
                    if (!block_.empty()) on_block(block_);
                    block_.clear();
                    audio_left_ = metaint_;
                    state_ = State::Audio;
                }
            }
        }
        return true;
    }

private:
    enum class State { Audio, Length, Meta };

    std::size_t metaint_{0};
    std::size_t audio_left_{0};
    std::size_t meta_left_{0};
    State state_{State::Audio};
    std::string block_;
};

} // namespace sampaudiostream
