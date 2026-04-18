#pragma once

#include "api.hpp"

#include <cstdint>
#include <cstddef>
#include <string>

namespace libbase {
    class _LIBBASE_EXPORT Writable {
    public:
        virtual ~Writable() = default;
        virtual size_t write(const void* buffer, size_t numBytes) = 0;

        void writeExactly(const void* buffer, size_t numBytes);

        void writeCString(const std::string& val);
        void writeByte(std::byte val);
        void writeInt32(std::int32_t val);
        void writeUInt32(std::uint32_t val);
        void writeUInt64(std::uint64_t val);
    };
}
