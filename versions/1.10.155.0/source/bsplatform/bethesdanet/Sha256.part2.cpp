#include "f4_common.h"
#include <intrin.h>

// @f4 0x142698ff0
// Sha256_Update
namespace f4m_142699000 {
// src: reasoned name (SHA-256 style update (eight 32-bit state words, 64-bit byte count,
// 64-byte block buffer packed big-endian into sixteen words before the transform).
struct Sha256Context
{
    unsigned int     state[8];   // 00
    unsigned __int64 count;      // 20
    unsigned char    buffer[64]; // 28
};

void FUN_142698dc0(Sha256Context* ctx, const unsigned int* block);

void Sha256Update(Sha256Context* ctx, const unsigned char* data, unsigned __int64 len)
{
    unsigned int words[16];
    unsigned int index = (unsigned int)ctx->count & 0x3f;
    while (len--) {
        ctx->buffer[index] = *data++;
        ++ctx->count;
        if (++index == 64) {
            index = 0;
            unsigned int* w = words;
            for (unsigned int i = 0; i < 16; ++i) {
                unsigned int x = ctx->buffer[i * 4];
                x = (x << 8) + ctx->buffer[i * 4 + 1];
                x = (x << 8) + ctx->buffer[i * 4 + 2];
                x = (x << 8) + ctx->buffer[i * 4 + 3];
                *w++ = x;
            }
            FUN_142698dc0(ctx, words);
        }
    }
}
}   // namespace f4m_142699000
