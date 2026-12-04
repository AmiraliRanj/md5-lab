#include "md5/md5.hpp"

#include <array>
#include <cstring>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace education {
namespace {

constexpr std::array<std::uint32_t, 64> kShifts = {
    7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
    5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20, 5, 9, 14, 20,
    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21,
};

constexpr std::array<std::uint32_t, 64> kConstants = {
    0xd76aa478U, 0xe8c7b756U, 0x242070dbU, 0xc1bdceeeU,
    0xf57c0fafU, 0x4787c62aU, 0xa8304613U, 0xfd469501U,
    0x698098d8U, 0x8b44f7afU, 0xffff5bb1U, 0x895cd7beU,
    0x6b901122U, 0xfd987193U, 0xa679438eU, 0x49b40821U,
    0xf61e2562U, 0xc040b340U, 0x265e5a51U, 0xe9b6c7aaU,
    0xd62f105dU, 0x02441453U, 0xd8a1e681U, 0xe7d3fbc8U,
    0x21e1cde6U, 0xc33707d6U, 0xf4d50d87U, 0x455a14edU,
    0xa9e3e905U, 0xfcefa3f8U, 0x676f02d9U, 0x8d2a4c8aU,
    0xfffa3942U, 0x8771f681U, 0x6d9d6122U, 0xfde5380cU,
    0xa4beea44U, 0x4bdecfa9U, 0xf6bb4b60U, 0xbebfbc70U,
    0x289b7ec6U, 0xeaa127faU, 0xd4ef3085U, 0x04881d05U,
    0xd9d4d039U, 0xe6db99e5U, 0x1fa27cf8U, 0xc4ac5665U,
    0xf4292244U, 0x432aff97U, 0xab9423a7U, 0xfc93a039U,
    0x655b59c3U, 0x8f0ccc92U, 0xffeff47dU, 0x85845dd1U,
    0x6fa87e4fU, 0xfe2ce6e0U, 0xa3014314U, 0x4e0811a1U,
    0xf7537e82U, 0xbd3af235U, 0x2ad7d2bbU, 0xeb86d391U,
};

constexpr std::uint32_t rotate_left(const std::uint32_t value,
                                    const std::uint32_t count) {
    return (value << count) | (value >> (32U - count));
}

constexpr std::uint32_t load_little_endian(const std::uint8_t* bytes) {
    return static_cast<std::uint32_t>(bytes[0])
        | (static_cast<std::uint32_t>(bytes[1]) << 8U)
        | (static_cast<std::uint32_t>(bytes[2]) << 16U)
        | (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

}  // namespace

void Md5::process_block(const std::uint8_t* block) {
    std::array<std::uint32_t, 16> words{};
    for (std::size_t i = 0; i < words.size(); ++i) {
        words[i] = load_little_endian(block + (i * 4U));
    }

    std::uint32_t a = a_;
    std::uint32_t b = b_;
    std::uint32_t c = c_;
    std::uint32_t d = d_;

    for (std::uint32_t i = 0; i < 64U; ++i) {
        std::uint32_t f = 0;
        std::uint32_t index = 0;
        if (i < 16U) {
            f = (b & c) | (~b & d);
            index = i;
        } else if (i < 32U) {
            f = (d & b) | (~d & c);
            index = (5U * i + 1U) % 16U;
        } else if (i < 48U) {
            f = b ^ c ^ d;
            index = (3U * i + 5U) % 16U;
        } else {
            f = c ^ (b | ~d);
            index = (7U * i) % 16U;
        }

        const std::uint32_t previous_d = d;
        d = c;
        c = b;
        b += rotate_left(a + f + kConstants[i] + words[index], kShifts[i]);
        a = previous_d;
    }

    a_ += a;
    b_ += b;
    c_ += c;
    d_ += d;
}

std::string Md5::digest(const std::string_view message) {
    if (message.size() > (std::numeric_limits<std::uint64_t>::max() / 8U)) {
        throw std::length_error("message is too large for the MD5 bit-length field");
    }

    Md5 state;
    std::size_t offset = 0;
    while (offset + 64U <= message.size()) {
        state.process_block(
            reinterpret_cast<const std::uint8_t*>(message.data() + offset));
        offset += 64U;
    }

    std::array<std::uint8_t, 64> final_block{};
    const std::size_t remaining = message.size() - offset;
    if (remaining != 0U) {
        std::memcpy(final_block.data(), message.data() + offset, remaining);
    }
    final_block[remaining] = 0x80U;

    if (remaining >= 56U) {
        state.process_block(final_block.data());
        final_block.fill(0U);
    }

    const std::uint64_t bit_length =
        static_cast<std::uint64_t>(message.size()) * 8U;
    for (std::size_t i = 0; i < 8U; ++i) {
        final_block[56U + i] =
            static_cast<std::uint8_t>((bit_length >> (8U * i)) & 0xffU);
    }
    state.process_block(final_block.data());

    return state.hex_digest();
}

std::string Md5::hex_digest() const {
    std::ostringstream output;
    output << std::hex << std::setfill('0');

    // MD5 serializes its internal 32-bit words in little-endian byte order.
    for (const std::uint32_t word : {a_, b_, c_, d_}) {
        for (std::uint32_t shift = 0; shift < 32U; shift += 8U) {
            output << std::setw(2) << ((word >> shift) & 0xffU);
        }
    }
    return output.str();
}

}  // namespace education
