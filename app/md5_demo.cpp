#include "md5/md5.hpp"

#include <iostream>
#include <string_view>

int main() {
    constexpr std::string_view message = "synthetic-classroom-message";
    constexpr std::string_view expected = "aa866335408b445c92ec2e3527a560e0";

    const std::string actual = education::Md5::digest(message);
    std::cout << "Educational MD5 demonstration (synthetic input only)\n"
              << "message: " << message << '\n'
              << "digest:  " << actual << '\n';

    if (actual != expected) {
        std::cerr << "Digest did not match the checked example.\n";
        return 1;
    }

    std::cout << "verified against the checked example\n";
    return 0;
}
