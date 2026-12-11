#pragma once

#include <cstdint>
#include <cstddef>
#include <string_view>

namespace libbase {
    class Writable {
    public:
        virtual ~Writable() = default;
        virtual size_t write(const void* buffer, size_t numBytes) = 0;

        void writeExactly(const void* buffer, size_t numBytes);

        void writeCString(std::string_view val);
        void writeByte(std::uint8_t val);
        void writeInt32(std::int32_t val);
        void writeUInt32(std::uint32_t val);
        void writeInt64(std::int64_t val);
        void writeUInt64(std::uint64_t val);
        void writeDouble(double val);
        void writeIntPacked(std::int64_t val);
        void writeNetString(std::string_view val);
    };
}
