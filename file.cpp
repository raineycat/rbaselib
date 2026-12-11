#include "file.hpp"

#include <cstdio>
#include <cstring>
#include <format>
#include <stdexcept>

#if defined(_MSC_VER)
#define stat(f,buf) _stat(f,buf)
typedef struct _stat stat_struct;
#elif defined(__linux__) || defined(__MINGW32__)
#include <sys/stat.h>
typedef struct stat stat_struct;
#else
#error Missing platform macro
#endif

namespace libbase {
    struct OpaqueFile {
        FILE* stdioHandle;
    };

    bool File::exists(std::string_view path) {
        if (FILE* f = fopen(path.data(), "rb")) {
            fclose(f);
            return true;
        }
        return false;
    }

    size_t File::getSize(std::string_view path) {
        stat_struct data;
        stat(path.data(), &data);
        return data.st_size;
    }

    std::string File::readAllText(std::string_view path) {
        stat_struct data;
        stat(path.data(), &data);

        std::string str(data.st_size, 0);
        File f(path, FileOpenMode::READ);
        f.readExactly(str.data(), data.st_size);

        return str;
    }

    void File::remove(std::string_view path) {
        std::remove(path.data());
    }

    File::File(std::string_view path, FileOpenMode mode) {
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
        m_opaque->stdioHandle = fopen(path.data(), stdioMode);
        if (m_opaque->stdioHandle == nullptr) {
            throw std::runtime_error(std::format("Failed to open file! [{}] {}", errno, strerror(errno)));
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

    void File::seek(int64_t pos, FileSeekMode mode) {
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

    int64_t File::tell() const {
#ifdef _WIN64
        return _ftelli64(m_opaque->stdioHandle);
#else
        return ftello64(m_opaque->stdioHandle);
#endif
    }
}
