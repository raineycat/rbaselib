#pragma once

#include "api.hpp"
#include "readable.hpp"
#include "writable.hpp"

#include <string>

namespace libbase {
    enum class FileOpenMode {
        READ,
        WRITE
    };

    enum class FileSeekMode {
        START,
        CURRENT,
        END
    };

    struct OpaqueFile;

    class _LIBBASE_EXPORT File : public Readable, public Writable {
        OpaqueFile* m_opaque = nullptr;
        FileOpenMode m_mode;

    public:
        static bool exists(const std::string& path);
        static std::string readAllText(const std::string& path);

        File(const std::string& path, FileOpenMode mode);
        File(const File&) = delete;
        File(File&&) noexcept;
        ~File();

        void seek(ssize_t pos, FileSeekMode mode = FileSeekMode::START);
        size_t read(void* buffer, size_t numBytes) override;
        size_t write(const void* buffer, size_t numBytes) override;
        bool eof() const;
    };
}
