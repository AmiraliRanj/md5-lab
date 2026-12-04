# MD5 Education

A small, self-contained C++17 implementation of MD5 for studying a historical
message-digest algorithm. It is deliberately scoped to digest computation,
known-vector verification, and a synthetic classroom example.

> **Security warning:** MD5 is broken for collision resistance and is not
> suitable for passwords, signatures, certificates, or security-sensitive file
> integrity checks. Use a modern password hashing scheme (for example, Argon2id
> or bcrypt) for passwords and SHA-256/SHA-3/BLAKE2 or BLAKE3 where an
> appropriate modern digest is needed.

## What this repository includes

- A clean one-shot MD5 implementation with correct little-endian output
  serialization.
- RFC 1321 test vectors, padding-boundary tests, and a binary-input test.
- A safe, deterministic demonstration using only the literal
  synthetic-classroom-message.
- CMake build and test integration.

## What it intentionally excludes

This repository contains no password-guessing, brute-force generation,
wordlist scanning, interactive password input, or supplied password lists. The
source material included those course-demo features; they are out of scope for
a safe, public educational digest project.

## Build and test

Requirements: CMake 3.20+ and a C++17 compiler.

    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure
    ./build/md5_demo

On multi-configuration generators, add --config Debug to the build and test
commands.

## Provenance and authorship

This repository is a safety-scoped refactor of the coursework originally
submitted as **“MD5 Password Strength Tester”** by **AmirAli Ranjbar** for
Islamic Azad University, Shiraz Branch. The original submission comprised:

| Material | Role in the original coursework | SHA-256 recorded during review |
| --- | --- | --- |
| md5Project-by-AmiraliRanjbar.cpp | Original C++ source | b413c403c5f0bcbd9f5985ed1dc62db377fc473a1a4839a3451f34fe7e29424d |
| wordlist.txt.txt | Original password-list input | 42107114d005961fad6f02d58e9ef6863c7634d32996baefc6a002bf4aee4993 |
| Original presentation PDF | Original presentation | 93342c0c0550c481f8b00de818bf9bff8c2c401863c7127f9532f8b53d397f61 |

The files above are not redistributed here. In particular, the original
wordlist and password-guessing workflow are deliberately excluded. See
[CHANGELOG.md](CHANGELOG.md) for a precise summary of the changes.

## License

No public license has been selected yet. The rights holder
should choose and add a license that reflects the intended use.
