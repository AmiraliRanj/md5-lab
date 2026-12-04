# Review and publication notes

## Reviewed materials

- Original C++ coursework source: md5Project-by-AmiraliRanjbar.cpp
- Original wordlist: wordlist.txt.txt
- Original presentation PDF.

The presentation identifies the work as an educational project by AmirAli
Ranjbar for Islamic Azad University, Shiraz Branch.

## Technical finding

The original MD5 compression rounds and padding approach were a useful starting
point, but the final digest was formatted by printing each internal 32-bit word
as an integer. MD5 requires the bytes of each state word to be emitted
little-endian. Consequently, standard-vector output is byte-reversed within
each 32-bit word. For example, the original program returns
98500190b04fd23c7d3f96d6727fe128 for the input abc, while RFC 1321 specifies
900150983cd24fb0d6963f7d28e17f72. The refactor serializes the four state words
byte by byte and verifies the result with the RFC 1321 vectors.

## Safety decision

The original program and presentation include wordlist-based guessing and
bounded brute-force features. Those capabilities, along with the supplied
common-password list, are not included in this repository. The published
scope is digest implementation and verification only, using a fixed synthetic
message in the demo.

## Local verification

The test executable passed:

- all seven RFC 1321 Appendix A.5 vectors;
- 55-, 56-, and 64-byte padding boundaries;
- an input containing zero and non-ASCII bytes.

The available environment had Apple Clang but no CMake executable, so the
library, tests, and demo were compiled and run directly with the same C++17
warning flags. The GitHub Actions workflow exercises the CMake path on hosted
Linux runners.

## Before publishing

1. Select a repository owner and name.
2. Choose visibility: private is the conservative default while course
   ownership, grading policy, and licensing are confirmed.
3. Decide on a license and add its text; none is included yet.
4. Review the first commit locally, then add a remote and push only after the
   destination and visibility are confirmed.
