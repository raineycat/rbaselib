#include "byte_buffer.hpp"

#include <cstring>

namespace libbase {
    ByteBuffer::ByteBuffer() : m_position(0) {

    }

    ByteBuffer::ByteBuffer(const std::vector<uint8_t>& buf) {
        m_data = buf;
        m_position = 0;
    }

    void ByteBuffer::seek(size_t pos) {
        if (pos >= m_data.size()) {
            m_data.resize(pos);
        }
        m_position = pos;
    }

//     size_t ByteBuffer::read(void* buffer, size_t numBytes) {
//         auto actualSize = numBytes;
//         if (actualSize + m_position >= m_data.size()) {
//             actualSize = m_data.size() - m_position;
//         }
//
//         std::memcpy(buffer, m_data.data() + m_position, actualSize);
//         m_position += actualSize;
//         return actualSize;
//     }

    size_t ByteBuffer::write(const void* buffer, size_t numBytes) {
        const size_t endPos = numBytes + m_position;
        if (endPos >= m_data.size()) {
            m_data.resize(endPos);
        }

        std::memcpy(m_data.data() + m_position, buffer, numBytes);
        m_position += numBytes;
        return numBytes;
    }

    size_t ByteBuffer::size() const {
        return m_data.size();
    }

    size_t ByteBuffer::tell() const {
        return m_position;
    }

    const std::vector<uint8_t>& ByteBuffer::getBuffer() const {
        return m_data;
    }
}
