#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace education {

// A compact one-shot MD5 implementation for studying the algorithm.
// MD5 is cryptographically broken and must not be used for passwords,
// signatures, or security-sensitive integrity checks.
class Md5 final {
public:
    [[nodiscard]] static std::string digest(std::string_view message);

private:
    Md5() = default;

    void process_block(const std::uint8_t* block);
    [[nodiscard]] std::string hex_digest() const;

    std::uint32_t a_ = 0x67452301U;
    std::uint32_t b_ = 0xefcdab89U;
    std::uint32_t c_ = 0x98badcfeU;
    std::uint32_t d_ = 0x10325476U;
};

}  // namespace education
