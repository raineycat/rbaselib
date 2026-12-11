#include "writable.hpp"

#include <cassert>
#include <bit>

namespace libbase {
    void Writable::writeExactly(const void *buffer, size_t numBytes) {
        size_t count = write(buffer, numBytes);
        assert(count == numBytes);
    }

    void Writable::writeCString(std::string_view val) {
        writeExactly(val.data(), val.size());
        writeByte(0);
    }

    void Writable::writeByte(std::uint8_t val) {
        writeExactly(&val, 1);
    }

    void Writable::writeInt32(std::int32_t val) {
        writeExactly(&val, sizeof(std::int32_t));
    }

    void Writable::writeUInt32(std::uint32_t val) {
        writeExactly(&val, sizeof(std::uint32_t));
    }

    void Writable::writeInt64(std::int64_t val) {
        writeExactly(&val, sizeof(std::int64_t));
    }

    void Writable::writeUInt64(std::uint64_t val) {
        writeExactly(&val, sizeof(std::uint64_t));
    }

    void Writable::writeDouble(double val) {
        writeExactly(&val, sizeof(double));
    }

    void Writable::writeIntPacked(std::int64_t val) {
        // see: https://github.com/dotnet/runtime/issues/24473#issuecomment-450755980
        const auto uval = std::bit_cast<uint64_t, int64_t>(val);
        const auto zeroes = 64 - std::countl_zero(uval);
        const auto neededBytes = zeroes / 7;
        switch (neededBytes) {
            case 0:
                writeByte(val & 127);
                break;
            case 1:
                writeByte((val & 127) | 128);
                writeByte((val >> 7) & 127);
                [[fallthrough]];
            case 2:
                writeByte((val >> 14) & 127);
                [[fallthrough]];
            case 3:
                writeByte((val >> 21) & 127);
                [[fallthrough]];
            case 4:
                writeByte((val >> 28) & 127);
                [[fallthrough]];
            default:
                break;
        }
    }

    void Writable::writeNetString(std::string_view val) {
        writeIntPacked(val.size());
        writeExactly(val.data(), val.size());
    }
}
