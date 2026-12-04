# Change log

## Repository preparation - 2026-12-04

Based on the original coursework by AmirAli Ranjbar:

- Split the program into a small library, demonstration application, and test
  executable.
- Corrected hexadecimal digest serialization to emit each MD5 state word in
  little-endian byte order, as required by the algorithm.
- Added the RFC 1321 reference vectors, padding-boundary coverage, and a binary
  input check.
- Added CMake configuration and warning flags.
- Replaced the interactive password workflow with one fixed synthetic message.
- Removed password guessing, brute-force enumeration, wordlist discovery, and
  the supplied password-list material.
- Added an explicit warning that MD5 is obsolete for security use.

The original source and presentation remain the authored coursework. This
repository is a derivative, safety-scoped educational refactor, not a claim
that the original project contained these build or test assets.
