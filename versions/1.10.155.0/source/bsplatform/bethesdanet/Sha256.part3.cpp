#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <xutility>

// @f4 0x142698b60
// Sha256_Final
namespace f4m_142698b70 {
struct SHA256State {
    unsigned digest[8];
    unsigned __int64 byteCount;
    unsigned char block[64];

    void reset() {
        digest[0] = 0x6a09e667;
        digest[1] = 0xbb67ae85;
        digest[2] = 0x3c6ef372;
        digest[3] = 0xa54ff53a;
        digest[4] = 0x510e527f;
        digest[5] = 0x9b05688c;
        digest[6] = 0x1f83d9ab;
        digest[7] = 0x5be0cd19;
        byteCount = 0;
    }
};

extern void FUN_1426990d0(SHA256State *);

void Sha256_Final_f(SHA256State &state, unsigned char *output) {
    unsigned index = static_cast<unsigned>(state.byteCount) & 63;
    unsigned __int64 bitCount = state.byteCount * 8;
    state.block[index++] = 0x80;
    while (index != 56) {
        index &= 63;
        if (!index)
            FUN_1426990d0(&state);
        state.block[index++] = 0;
    }
    for (unsigned i = 0; i < 8; ++i) {
        state.block[index++] = static_cast<unsigned char>(bitCount >> 56);
        bitCount <<= 8;
    }
    FUN_1426990d0(&state);
    for (unsigned i = 0; i < 8; ++i) {
        *output++ = static_cast<unsigned char>(state.digest[i] >> 24);
        *output++ = static_cast<unsigned char>(state.digest[i] >> 16);
        *output++ = static_cast<unsigned char>(state.digest[i] >> 8);
        *output++ = static_cast<unsigned char>(state.digest[i]);
    }
    state.reset();
}
}   // namespace f4m_142698b70
