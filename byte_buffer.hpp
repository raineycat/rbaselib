#pragma once

#include <vector>

#include "writable.hpp"

namespace libbase {
    class ByteBuffer : public Writable {
    public:
        ByteBuffer();
        ByteBuffer(const std::vector<uint8_t>& buf);

        void seek(size_t pos);
        size_t write(const void* buffer, size_t numBytes) override;

        [[nodiscard]] size_t size() const;
        [[nodiscard]] size_t tell() const;

        [[nodiscard]] const std::vector<uint8_t>& getBuffer() const;

    private:
        std::vector<uint8_t> m_data;
        size_t m_position;
    };
}
