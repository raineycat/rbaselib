#include "file.hpp"

#include <cstdio>
#include <cstring>
#include <format>
#include <stdexcept>

#if defined(_MSC_VER)
#define stat(f,buf) _stat(f,buf)
typedef struct _stat stat_struct;
#elif defined(__linux__)
#include <sys/stat.h>
typedef struct stat stat_struct;
#else
#define badbadbad
#endif

namespace libbase {
    struct OpaqueFile {
        FILE* stdioHandle;
    };

    bool File::exists(const std::string &path) {
        if (FILE* f = fopen(path.c_str(), "rb")) {
            fclose(f);
            return true;
        }
        return false;
    }

    std::string File::readAllText(const std::string &path) {
        stat_struct data;
        stat(path.c_str(), &data);

        std::string str(data.st_size, 0);
        File f(path, FileOpenMode::READ);
        f.readExactly(str.data(), data.st_size);

        return str;
    }

    File::File(const std::string& path, FileOpenMode mode) {
        m_mode = mode;

        const char* stdioMode = nullptr;
        switch (mode) {
            case FileOpenMode::READ:
                stdioMode = "rb";
                break;
            case FileOpenMode::WRITE:
                stdioMode = "wb";
                break;
            default:
                throw std::runtime_error("Invalid FileOpenMode!");
        }

        m_opaque = new OpaqueFile;
        m_opaque->stdioHandle = fopen(path.c_str(), stdioMode);
        if (m_opaque->stdioHandle == nullptr) {
            throw std::runtime_error(std::format("Failed to open file! [%d] %s", errno, strerror(errno)));
        }
    }

    File::File(File&& other)  noexcept {
        m_opaque = other.m_opaque;
        other.m_opaque = nullptr;
        m_mode = other.m_mode;
    }

    File::~File() {
        if (m_opaque != nullptr) {
            fclose(m_opaque->stdioHandle);
            delete m_opaque;
        }
    }

    void File::seek(ssize_t pos, FileSeekMode mode) {
        int origin = -1;
        switch (mode) {
            case FileSeekMode::START:
                origin = SEEK_SET;
                break;
            case FileSeekMode::CURRENT:
                origin = SEEK_CUR;
                break;
            case FileSeekMode::END:
                origin = SEEK_END;
                break;
        }

        if (origin < 0) {
            throw std::runtime_error("Invalid FileSeekMode!");
        }

        bool success = false;
#ifdef _WIN64
        success = _fseeki64(m_opaque->stdioHandle, pos, origin) == 0;
#else
        success = fseeko64(m_opaque->stdioHandle, pos, origin) == 0;
#endif

        if (!success) {
            throw std::runtime_error(std::format("Failed to seek file! [%d] %s", errno, strerror(errno)));
        }
    }

    size_t File::read(void* buffer, size_t numBytes) {
        return fread(buffer, 1, numBytes, m_opaque->stdioHandle);
    }

    size_t File::write(const void *buffer, size_t numBytes) {
        return fwrite(buffer, 1, numBytes, m_opaque->stdioHandle);
    }

    bool File::eof() const {
        return feof(m_opaque->stdioHandle) != 0;
    }
}
