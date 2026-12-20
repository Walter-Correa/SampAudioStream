#include "sampaudiostream/extractor/firefox_cookies.hpp"

#include <chrono>
#include <cstddef>
#include <cstring>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#include <sqlite3.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace sampaudiostream {

namespace {

constexpr int kCopyAttempts = 3;
constexpr auto kCopyRetryDelay = std::chrono::milliseconds(50);

// Reads a file of a running browser without getting in its way: on Windows every kind of sharing is allowed.
class SharedFileReader {
public:
    explicit SharedFileReader(const std::filesystem::path& path) {
#ifdef _WIN32
        handle_ = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
#else
        fd_ = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
#endif
    }
    ~SharedFileReader() {
#ifdef _WIN32
        if (IsOpen()) CloseHandle(handle_);
#else
        if (IsOpen()) ::close(fd_);
#endif
    }
    SharedFileReader(const SharedFileReader&) = delete;
    SharedFileReader& operator=(const SharedFileReader&) = delete;

    bool IsOpen() const {
#ifdef _WIN32
        return handle_ != INVALID_HANDLE_VALUE;
#else
        return fd_ >= 0;
#endif
    }

    // Fills the buffer unless the file ends first. Returns false on a read error.
    bool Read(char* buffer, std::size_t size, std::size_t& out_read) {
        out_read = 0;
        while (out_read < size) {
#ifdef _WIN32
            DWORD got = 0;
            if (!ReadFile(handle_, buffer + out_read, static_cast<DWORD>(size - out_read), &got, nullptr)) return false;
#else
            const ssize_t got = ::read(fd_, buffer + out_read, size - out_read);
            if (got < 0) {
                if (errno == EINTR) continue;
                return false;
            }
#endif
            if (got == 0) break;
            out_read += static_cast<std::size_t>(got);
        }
        return true;
    }

private:
#ifdef _WIN32
    HANDLE handle_{INVALID_HANDLE_VALUE};
#else
    int fd_{-1};
#endif
};

// Creates a new file (it must not exist) that only the server's user can access on Linux.
class PrivateFileWriter {
public:
    explicit PrivateFileWriter(const std::filesystem::path& path) {
#ifdef _WIN32
        handle_ = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
#else
        fd_ = ::open(path.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
#endif
    }
    ~PrivateFileWriter() { Close(); }
    PrivateFileWriter(const PrivateFileWriter&) = delete;
    PrivateFileWriter& operator=(const PrivateFileWriter&) = delete;

    bool IsOpen() const {
#ifdef _WIN32
        return handle_ != INVALID_HANDLE_VALUE;
#else
        return fd_ >= 0;
#endif
    }

    bool Write(const char* data, std::size_t size) {
        std::size_t done = 0;
        while (done < size) {
#ifdef _WIN32
            DWORD put = 0;
            if (!WriteFile(handle_, data + done, static_cast<DWORD>(size - done), &put, nullptr) || put == 0) return false;
#else
            const ssize_t put = ::write(fd_, data + done, size - done);
            if (put < 0) {
                if (errno == EINTR) continue;
                return false;
            }
#endif
            done += static_cast<std::size_t>(put);
        }
        return true;
    }

    bool Close() {
        if (!IsOpen()) return true;
#ifdef _WIN32
        const bool ok = CloseHandle(handle_) != 0;
        handle_ = INVALID_HANDLE_VALUE;
#else
        const bool ok = ::close(fd_) == 0;
        fd_ = -1;
#endif
        return ok;
    }

private:
#ifdef _WIN32
    HANDLE handle_{INVALID_HANDLE_VALUE};
#else
    int fd_{-1};
#endif
};

bool CreatePrivateDirectory(const std::filesystem::path& dir) {
#ifdef _WIN32
    return CreateDirectoryW(dir.c_str(), nullptr) != 0;
#else
    return ::mkdir(dir.c_str(), 0700) == 0;
#endif
}

bool CopyToPrivateFile(const std::filesystem::path& from, const std::filesystem::path& to) {
    SharedFileReader in(from);
    if (!in.IsOpen()) return false;
    PrivateFileWriter out(to);
    if (!out.IsOpen()) return false;
    std::vector<char> buffer(64 * 1024);
    for (;;) {
        std::size_t got = 0;
        if (!in.Read(buffer.data(), buffer.size(), got)) return false;
        if (got == 0) break;
        if (!out.Write(buffer.data(), got)) return false;
    }
    return out.Close();
}

bool SameContent(const std::filesystem::path& a, const std::filesystem::path& b) {
    SharedFileReader fa(a);
    SharedFileReader fb(b);
    if (!fa.IsOpen() || !fb.IsOpen()) return false;
    std::vector<char> ba(64 * 1024);
    std::vector<char> bb(64 * 1024);
    for (;;) {
        std::size_t na = 0;
        std::size_t nb = 0;
        if (!fa.Read(ba.data(), ba.size(), na) || !fb.Read(bb.data(), bb.size(), nb)) return false;
        if (na != nb || std::memcmp(ba.data(), bb.data(), na) != 0) return false;
        if (na == 0) return true;
    }
}

struct SqliteCloser {
    sqlite3* db{nullptr};
    ~SqliteCloser() { sqlite3_close(db); }
};

// Runs a statement and returns the columns of its first row as text. Returns false on any SQLite error.
bool QueryFirstRow(sqlite3* db, const char* sql, std::vector<std::string>& out_row) {
    out_row.clear();
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        for (int i = 0; i < sqlite3_column_count(stmt); ++i) {
            const unsigned char* text = sqlite3_column_text(stmt, i);
            out_row.emplace_back(text ? reinterpret_cast<const char*>(text) : "");
        }
        while (rc == SQLITE_ROW) rc = sqlite3_step(stmt);
    }
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}

// Merges the copied log into the copied database. False when the log holds no usable change.
bool MergeWal(const std::filesystem::path& db_path) {
    const auto u8 = db_path.u8string();
    SqliteCloser conn;
    if (sqlite3_open_v2(reinterpret_cast<const char*>(u8.c_str()), &conn.db, SQLITE_OPEN_READWRITE, nullptr) != SQLITE_OK) {
        return false;
    }
    std::vector<std::string> row;
    return QueryFirstRow(conn.db, "PRAGMA synchronous=OFF", row) &&
           QueryFirstRow(conn.db, "SELECT count(*) FROM sqlite_master", row) &&
           // busy, pages in the log, pages merged: a log that SQLite rejects has no pages.
           QueryFirstRow(conn.db, "PRAGMA wal_checkpoint(PASSIVE)", row) && row.size() == 3 &&
           row[0] == "0" && row[1] != "0" && row[1] != "-1" && row[1] == row[2] &&
           QueryFirstRow(conn.db, "PRAGMA journal_mode=DELETE", row) && row.size() == 1 && row[0] == "delete" &&
           QueryFirstRow(conn.db, "PRAGMA quick_check", row) && row.size() == 1 && row[0] == "ok" &&
           QueryFirstRow(conn.db, "SELECT host, name, value FROM moz_cookies LIMIT 1", row);
}

} // namespace

void ReadFirefoxWalSignature(const std::filesystem::path& profile_dir, BrowserCookieSignature& out) {
    out.wal_mtime = {};
    out.wal_size = 0;
    out.wal_header = {};
    const std::filesystem::path wal = profile_dir / "cookies.sqlite-wal";
    std::error_code ec;
    const std::uintmax_t size = std::filesystem::file_size(wal, ec);
    if (ec || size == 0) return;
    out.wal_size = size;
    const auto mtime = std::filesystem::last_write_time(wal, ec);
    if (!ec) out.wal_mtime = mtime;
    SharedFileReader in(wal);
    std::size_t got = 0;
    if (in.IsOpen()) in.Read(reinterpret_cast<char*>(out.wal_header.data()), out.wal_header.size(), got);
}

bool CopyCompleteFirefoxCookies(const std::filesystem::path& profile_dir, const std::filesystem::path& dest_dir) {
    const std::filesystem::path src_db = profile_dir / "cookies.sqlite";
    const std::filesystem::path src_wal = profile_dir / "cookies.sqlite-wal";
    const std::filesystem::path dst_db = dest_dir / "cookies.sqlite";
    const std::filesystem::path dst_wal = dest_dir / "cookies.sqlite-wal";

    if (!CreatePrivateDirectory(dest_dir)) return false;
    for (int attempt = 0; attempt < kCopyAttempts; ++attempt) {
        if (attempt > 0) {
            std::error_code ec;
            std::filesystem::remove(dst_wal, ec);
            std::filesystem::remove(dst_db, ec);
            std::this_thread::sleep_for(kCopyRetryDelay);
        }
        BrowserCookieSignature before;
        BrowserCookieSignature after;
        ReadFirefoxWalSignature(profile_dir, before);
        if (before.wal_size == 0) return false;
        // The log goes first: Firefox may move its pages to the database meanwhile, and merging them again is
        // harmless. A log that changed in between no longer matches the database copied after it. The content
        // is compared too, since a log being reused can change without a new size, time or header.
        if (!CopyToPrivateFile(src_wal, dst_wal) || !CopyToPrivateFile(src_db, dst_db)) continue;
        ReadFirefoxWalSignature(profile_dir, after);
        if (before == after && SameContent(src_wal, dst_wal)) return MergeWal(dst_db);
    }
    return false;
}

} // namespace sampaudiostream
