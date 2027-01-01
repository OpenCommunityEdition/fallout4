#include "f4_common.h"
#include <emmintrin.h>
#include <stdlib.h>


// 1.10.163: 0x142698dd0
namespace f4m_142698dd0 {
extern const unsigned DAT_14306afa0[64];

void FUN_142698dd0(unsigned *state, const unsigned block[16]) {
  unsigned working[8], schedule[16];
  for (unsigned n = 0; n < 8; ++n)
    working[n] = state[n];
  for (unsigned base = 0; base < 64; base += 16) {
    // The previous 16 words form a ring. The next slot supplies the word from
    // 15 rounds ago.
    size_t next = 1;
    for (unsigned i = 0; i < 16; ++i, ++next) {
      unsigned word;
      if (base) {
        unsigned y = schedule[(i - 2) & 15], x = schedule[next & 15];
        unsigned &dst = schedule[(next - 1) & 15];
        dst += (_rotr(x, 7) ^ _rotr(x, 18) ^ (x >> 3)) +
               (_rotr(y, 17) ^ _rotr(y, 19) ^ (y >> 10)) +
               schedule[(i - 7) & 15];
        word = dst;
      } else {
        word = schedule[i] = block[i];
      }
      unsigned e = working[(4 - i) & 7], f = working[(5 - i) & 7],
               g = working[(6 - i) & 7];
      unsigned &h = working[(7 - i) & 7];
      h += (_rotr(e, 6) ^ _rotr(e, 11) ^ _rotr(e, 25)) + (g ^ (e & (f ^ g))) +
           DAT_14306afa0[base + i] + word;
      working[(3 - i) & 7] += h;
      unsigned a = working[(0u - i) & 7], b = working[(1 - i) & 7],
               c = working[(2 - i) & 7];
      h += (_rotr(a, 2) ^ _rotr(a, 13) ^ _rotr(a, 22)) +
           ((a & b) | (c & (a | b)));
    }
  }
  for (unsigned i = 0; i < 8; ++i)
    state[i] += working[i];
}
}   // namespace f4m_142698dd0
