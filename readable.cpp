#include "readable.hpp"

#include "assert.hpp"

#include <vector>

namespace libbase {
    void Readable::readExactly(void *buffer, size_t numBytes) {
        size_t count = read(buffer, numBytes);
        ITFAssert(count == numBytes);
    }

    std::string Readable::readCString() {
        char c;
        std::vector<char> chars;

        do {
            c = static_cast<char>(readByte());
            chars.push_back(c);
        } while (c != 0);

        return { chars.data() };
    }

    std::byte Readable::readByte() {
        std::byte value{};
        ITFAssert(read(&value, 1) == 1);
        return value;
    }

    std::int32_t Readable::readInt32() {
        std::int32_t value;
        ITFAssert(read(&value, 4) == 4);
        return value;
    }

    std::uint32_t Readable::readUInt32() {
        std::uint32_t value;
        ITFAssert(read(&value, 4) == 4);
        return value;
    }

    std::uint64_t Readable::readUInt64() {
        std::uint64_t value;
        ITFAssert(read(&value, 8) == 8);
        return value;
    }
}
