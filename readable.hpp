#pragma once

#include <cstdint>
#include <cstddef>
#include <string>

namespace libbase {
    class Writable;

    class Readable {
    public:
        virtual ~Readable() = default;
        virtual size_t read(void* buffer, size_t numBytes) = 0;

        void readExactly(void* buffer, size_t numBytes);

        std::string readCString();
        std::uint8_t readByte();
        std::int32_t readInt32();
        std::uint32_t readUInt32();
        std::int64_t readInt64();
        std::uint64_t readUInt64();
        double readDouble();
        std::int64_t readIntPacked();
        std::string readNetString();

        void copyTo(Writable& writable);
    };
}
