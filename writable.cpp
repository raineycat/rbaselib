#include "writable.hpp"

#include "assert.hpp"

#include <vector>

namespace libbase {
    void Writable::writeExactly(const void *buffer, size_t numBytes) {
        size_t count = write(buffer, numBytes);
        ITFAssert(count == numBytes);
    }

    void Writable::writeCString(const std::string &val) {
        for (const auto ch : val) {
            writeByte(static_cast<std::byte>(ch));
        }
        writeByte(static_cast<std::byte>(0));
    }

    void Writable::writeByte(std::byte val) {
        writeExactly(&val, 1);
    }

    void Writable::writeInt32(std::int32_t val) {
        writeExactly(&val, sizeof(std::int32_t));
    }

    void Writable::writeUInt32(std::uint32_t val) {
        writeExactly(&val, sizeof(std::uint32_t));
    }

    void Writable::writeUInt64(std::uint64_t val) {
        writeExactly(&val, sizeof(std::uint64_t));
    }
}
