#pragma once

#include "api.hpp"

#include <cstdint>
#include <cstddef>
#include <string>

namespace libbase {
    class _LIBBASE_EXPORT Readable {
    public:
        virtual ~Readable() = default;
        virtual size_t read(void* buffer, size_t numBytes) = 0;

        void readExactly(void* buffer, size_t numBytes);

        std::string readCString();
        std::byte readByte();
        std::int32_t readInt32();
        std::uint32_t readUInt32();
        std::uint64_t readUInt64();
    };
}
