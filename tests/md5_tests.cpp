#include "md5/md5.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>

namespace {

struct TestVector {
    std::string_view input;
    std::string_view expected;
};

bool expect_digest(const std::string_view label, const std::string_view input,
                   const std::string_view expected) {
    const std::string actual = education::Md5::digest(input);
    if (actual == expected) {
        return true;
    }

    std::cerr << "FAIL: " << label << "\n  expected: " << expected
              << "\n  actual:   " << actual << '\n';
    return false;
}

}  // namespace

int main() {
    // RFC 1321, Appendix A.5 test suite.
    constexpr std::array<TestVector, 7> rfc_vectors = {{
        {"", "d41d8cd98f00b204e9800998ecf8427e"},
        {"a", "0cc175b9c0f1b6a831c399e269772661"},
        {"abc", "900150983cd24fb0d6963f7d28e17f72"},
        {"message digest", "f96b697d7cb7938d525a2f31aaf161d0"},
        {"abcdefghijklmnopqrstuvwxyz", "c3fcd3d76192e4007dfb496cca67e13b"},
        {"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789",
         "d174ab98d277d9f5a5611c2c9f419d9f"},
        {"12345678901234567890123456789012345678901234567890123456789012345678901234567890",
         "57edf4a22be3c955ac49da2e2107b67a"},
    }};

    bool passed = true;
    for (const TestVector& vector : rfc_vectors) {
        passed = expect_digest("RFC 1321 vector", vector.input, vector.expected) && passed;
    }

    // These boundary lengths exercise both one- and two-block padding paths.
    passed = expect_digest("55-byte padding boundary", std::string(55U, 'a'),
                           "ef1772b6dff9a122358552954ad0df65") && passed;
    passed = expect_digest("56-byte padding boundary", std::string(56U, 'a'),
                           "3b0c8ac703f828b04c6c197006d17218") && passed;
    passed = expect_digest("64-byte block boundary", std::string(64U, 'a'),
                           "014842d480b571495a4a0363793f7367") && passed;

    const std::string binary_input{
        static_cast<char>(0x00), static_cast<char>(0x01),
        static_cast<char>(0x02), static_cast<char>(0xff),
    };
    passed = expect_digest("binary input", binary_input,
                           "0416dab819887333af831f8c765ac2ae") && passed;

    if (!passed) {
        return 1;
    }
    std::cout << "All MD5 test vectors passed.\n";
    return 0;
}
