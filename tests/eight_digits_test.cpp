// parse_eight_digits_unrolled on every string of eight digits, compared with
// the value the digits spell.
#include "fast_float/fast_float.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

int main() {
  char digits[8];
  std::memset(digits, '0', sizeof(digits));
  for (uint32_t value = 0; value < 100000000; value++) {
    uint32_t const parsed = fast_float::parse_eight_digits_unrolled(
        fast_float::read8_to_u64(digits));
    if (parsed != value) {
      std::printf("parse_eight_digits_unrolled(%.8s) is %u\n", digits, parsed);
      return EXIT_FAILURE;
    }
    for (int i = 7; i >= 0 && ++digits[i] > '9'; i--) {
      digits[i] = '0';
    }
  }
  std::puts("all eight-digit strings parse");
  return EXIT_SUCCESS;
}
