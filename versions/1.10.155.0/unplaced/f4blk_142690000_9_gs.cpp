#include "f4_common.h"
#include <intrin.h>


// 1.10.163: 0x1426990e0
namespace f4m_1426990e0 {
extern const unsigned char DAT_14306afa0[];

struct Sha256Ctx
{
    unsigned int state[8];
    unsigned int count[2];
    unsigned char buffer[64];
};

// SHA-256 block compression, public-domain algorithm. // src: PDB 1.10.155 (sub_1426990E0)
unsigned int FUN_1426990e0(Sha256Ctx* ctx)
{
    unsigned int W[16];
    unsigned int data32[16];
    unsigned int T[8];
    unsigned int j;
    unsigned int i;
    unsigned int k;
    const unsigned int* K = (const unsigned int*)DAT_14306afa0;

    for (k = 0; k < 16; ++k)
        data32[k] = ((unsigned int)ctx->buffer[k * 4] << 24)
                  + ((unsigned int)ctx->buffer[k * 4 + 1] << 16)
                  + ((unsigned int)ctx->buffer[k * 4 + 2] << 8)
                  + ((unsigned int)ctx->buffer[k * 4 + 3]);

    for (j = 0; j < 8; ++j)
        T[j] = ctx->state[j];

    for (j = 0; j < 64; j += 16)
    {
        for (i = 0; i < 16; ++i)
        {
            unsigned int kIndex = i + j;
            T[(7 - i) & 7] += (_rotr(T[(4 - i) & 7], 6) ^ _rotr(T[(4 - i) & 7], 11) ^ _rotr(T[(4 - i) & 7], 25))
                            + (T[(6 - i) & 7] ^ (T[(4 - i) & 7] & (T[(5 - i) & 7] ^ T[(6 - i) & 7])))
                            + K[kIndex]
                            + (j ? (W[i & 15] += (_rotr(W[(i + 1) & 15], 7) ^ _rotr(W[(i + 1) & 15], 18) ^ (W[(i + 1) & 15] >> 3))
                                                 + (_rotr(W[(i - 2) & 15], 17) ^ _rotr(W[(i - 2) & 15], 19) ^ (W[(i - 2) & 15] >> 10))
                                                 + W[(i - 7) & 15])
                                 : (W[i] = data32[i]));
            T[(3 - i) & 7] += T[(7 - i) & 7];
            T[(7 - i) & 7] += (_rotr(T[(0 - i) & 7], 2) ^ _rotr(T[(0 - i) & 7], 13) ^ _rotr(T[(0 - i) & 7], 22))
                            + ((T[(0 - i) & 7] & T[(1 - i) & 7]) | (T[(2 - i) & 7] & (T[(0 - i) & 7] | T[(1 - i) & 7])));
        }
    }

    for (j = 0; j < 8; ++j)
        ctx->state[j] += T[j];
    return T[7];
}
}   // namespace f4m_1426990e0
