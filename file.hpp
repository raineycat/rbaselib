#pragma once

#include "readable.hpp"
#include "writable.hpp"

#include <string_view>
#include <string>
#include <cstdint>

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

    class File : public Readable, public Writable {
        OpaqueFile* m_opaque = nullptr;
        FileOpenMode m_mode;

    public:
        static bool exists(std::string_view path);
        static size_t getSize(std::string_view path);
        static std::string readAllText(std::string_view path);
        static void remove(std::string_view path);

        File(std::string_view path, FileOpenMode mode);
        File(const File&) = delete;
        File(File&&) noexcept;
        ~File() override;

        void seek(int64_t pos, FileSeekMode mode = FileSeekMode::START);
        size_t read(void* buffer, size_t numBytes) override;
        size_t write(const void* buffer, size_t numBytes) override;
        bool eof() const;
        int64_t tell() const;
    };
}
