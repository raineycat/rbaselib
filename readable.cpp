#include "readable.hpp"

#include "writable.hpp"

#include <vector>
#include <cassert>

namespace libbase {
    void Readable::readExactly(void *buffer, size_t numBytes) {
        size_t count = read(buffer, numBytes);
        assert(count == numBytes);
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

    std::uint8_t Readable::readByte() {
        std::uint8_t value{};
        readExactly(&value, 1);
        return value;
    }

    std::int32_t Readable::readInt32() {
        std::int32_t value;
        readExactly(&value, 4);
        return value;
    }

    std::uint32_t Readable::readUInt32() {
        std::uint32_t value;
        readExactly(&value, 4);
        return value;
    }

    std::int64_t Readable::readInt64() {
        std::int64_t value;
        readExactly(&value, 8);
        return value;
    }

    std::uint64_t Readable::readUInt64() {
        std::uint64_t value;
        readExactly(&value, 8);
        return value;
    }

    double Readable::readDouble() {
        double value;
        readExactly(&value, 8);
        return value;
    }

    std::int64_t Readable::readIntPacked() {
        int64_t value = 0;
        bool reading = true;
        while (reading) {
            int64_t byte = readByte();
            value <<= 7;
            value |= (byte & 127);
            reading = (byte & (1 << 7)) > 0;
        }
        return value;
    }

    std::string Readable::readNetString() {
        int64_t length = readIntPacked();
        std::string buf(length, 0);
        readExactly(buf.data(), length);
        return buf;
    }

    void Readable::copyTo(Writable& writable) {
        uint8_t buffer[4096];
        size_t nRead;
        do {
            nRead = read(&buffer, 4096);
            if (nRead > 0) {
                writable.write(&buffer, nRead);
            }
        } while (nRead > 0);
    }
}
