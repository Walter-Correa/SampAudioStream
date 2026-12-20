#pragma once

#include <array>
#include <cstdint>
#include <filesystem>

namespace sampaudiostream {

// Identifies the state of a profile's cookie files without opening the database. The write-ahead log
// fields are only used for Firefox.
struct BrowserCookieSignature {
    std::filesystem::file_time_type db_mtime{};
    std::uintmax_t db_size{0};
    std::filesystem::file_time_type wal_mtime{};
    std::uintmax_t wal_size{0};
    // Windows may update the time of a file that stays open late, and a restarted log can keep its size;
    // its header changes every time it restarts.
    std::array<unsigned char, 32> wal_header{};

    bool operator==(const BrowserCookieSignature&) const = default;
};

// Fills the wal_* fields for a Firefox profile; they stay zeroed when there is no log.
void ReadFirefoxWalSignature(const std::filesystem::path& profile_dir, BrowserCookieSignature& out);

// Firefox writes new cookies to cookies.sqlite-wal first, and yt-dlp reads only cookies.sqlite. Creates
// dest_dir (which must not exist) with a private cookies.sqlite holding both. The profile itself is only
// read as plain files. Returns false when there is nothing to merge or on any failure; dest_dir may then
// exist and is the caller's to delete.
bool CopyCompleteFirefoxCookies(const std::filesystem::path& profile_dir, const std::filesystem::path& dest_dir);

} // namespace sampaudiostream
