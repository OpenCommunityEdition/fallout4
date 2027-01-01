#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14263fde0
// sha256_init
namespace f4m_14263fdf0 {
struct sha256_state {
    unsigned long long length;
    unsigned int state[8];
    unsigned int curlen;
};

extern void crypt_argchk_f(const char*, const char*, int);

void __fastcall fn_14263fdf0(sha256_state* md) {
    if (!md) {
        crypt_argchk_f("md != NULL", "src\\hashes\\sha2\\sha256.c", 0xd0);
    }
    md->curlen = 0;
    md->length = 0;
    md->state[0] = 0x6a09e667u;
    md->state[1] = 0xbb67ae85u;
    md->state[2] = 0x3c6ef372u;
    md->state[3] = 0xa54ff53au;
    md->state[4] = 0x510e527fu;
    md->state[5] = 0x9b05688cu;
    md->state[6] = 0x1f83d9abu;
    md->state[7] = 0x5be0cd19u;
}
}   // namespace f4m_14263fdf0

// @f4 0x14263fe50
// sha256_process
namespace f4m_14263fe60 {
// src: reasoned  (libtomcrypt sha256_process)
struct sha256_state {
    unsigned __int64 length;
    unsigned int state[8];
    unsigned int curlen;
    unsigned char buf[64];
};
union hash_state {
    sha256_state sha256;
    unsigned char pad[0x110];
};
void crypt_argchk_f(const char* expr, const char* file, int line);
int FUN_1426402b0(hash_state* md, const unsigned char* buf);

int sha256_process_f(hash_state* md, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (md == 0)
        crypt_argchk_f("md != NULL", "src" "\x5c" "hashes" "\x5c" "sha2" "\x5c" "sha256.c", 0xe6);
    if (in == 0)
        crypt_argchk_f("in != NULL", "src" "\x5c" "hashes" "\x5c" "sha2" "\x5c" "sha256.c", 0xe6);
    if (md->sha256.curlen > sizeof(md->sha256.buf))
        return 16;
    if ((md->sha256.length + inlen) < md->sha256.length)
        return 25;
    while (inlen > 0) {
        if (md->sha256.curlen == 0 && inlen >= 64) {
            if ((err = FUN_1426402b0(md, in)) != 0)
                return err;
            md->sha256.length += 64 * 8;
            in += 64;
            inlen -= 64;
        } else {
            unsigned long n = 64 - md->sha256.curlen;
            if (inlen < n)
                n = inlen;
            memcpy(md->sha256.buf + md->sha256.curlen, in, n);
            md->sha256.curlen += n;
            in += n;
            inlen -= n;
            if (md->sha256.curlen == 64) {
                if ((err = FUN_1426402b0(md, md->sha256.buf)) != 0)
                    return err;
                md->sha256.length += 64 * 8;
                md->sha256.curlen = 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_14263fe60

// @f4 0x14263ff80
// sha256_done
#pragma push_macro("LTC_ARGCHK")
#pragma push_macro("STORE32H")
#pragma push_macro("STORE64H")
namespace f4m_14263ff90 {
// LibTomCrypt SHA-256 finalisation.
// src: strings in the executable ("src\hashes\sha2\sha256.c", "md != NULL", "out != NULL").

struct sha256_state
{
    unsigned __int64 length;     // 00 total message length in bits
    unsigned int state[8];       // 08
    unsigned int curlen;         // 28 bytes currently in buf
    unsigned char buf[64];       // 2C
};

union hash_state
{
    sha256_state sha256;
};

void crypt_argchk_f(const char* expression, const char* file, int line);  // crypt_argchk
int FUN_1426402b0(hash_state* md, unsigned char* block);                // sha256_compress

enum
{
    CRYPT_OK = 0,
    CRYPT_INVALID_ARG = 16
};

// The original passes __LINE__ of sha256.c; the line numbers are written out here.
#define LTC_ARGCHK(x, line) if (!(x)) { crypt_argchk_f(#x, "src\\hashes\\sha2\\sha256.c", line); }

#define STORE32H(x, y) { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); }

#define STORE64H(x, y) { (y)[0] = (unsigned char)(((x) >> 56) & 255); (y)[1] = (unsigned char)(((x) >> 48) & 255); (y)[2] = (unsigned char)(((x) >> 40) & 255); (y)[3] = (unsigned char)(((x) >> 32) & 255); (y)[4] = (unsigned char)(((x) >> 24) & 255); (y)[5] = (unsigned char)(((x) >> 16) & 255); (y)[6] = (unsigned char)(((x) >> 8) & 255); (y)[7] = (unsigned char)((x) & 255); }

// Pads the message, compresses the last block and writes the 32-byte digest to out.
int sha256_done(hash_state* md, unsigned char* out)
{
    int i;

    LTC_ARGCHK(md != NULL, 242);
    LTC_ARGCHK(out != NULL, 243);

    if (md->sha256.curlen >= sizeof(md->sha256.buf)) {
        return CRYPT_INVALID_ARG;
    }

    // increase the length of the message
    md->sha256.length += md->sha256.curlen * 8;

    // append the '1' bit
    md->sha256.buf[md->sha256.curlen++] = (unsigned char)0x80;

    // if the length is above 56 bytes, pad with zeros and compress first
    if (md->sha256.curlen > 56) {
        while (md->sha256.curlen < 64) {
            md->sha256.buf[md->sha256.curlen++] = (unsigned char)0;
        }
        FUN_1426402b0(md, md->sha256.buf);
        md->sha256.curlen = 0;
    }

    // pad up to 56 bytes of zeros
    while (md->sha256.curlen < 56) {
        md->sha256.buf[md->sha256.curlen++] = (unsigned char)0;
    }

    // store length
    STORE64H(md->sha256.length, md->sha256.buf + 56);
    FUN_1426402b0(md, md->sha256.buf);

    // copy output
    for (i = 0; i < 8; i++) {
        STORE32H(md->sha256.state[i], out + (4 * i));
    }
    return CRYPT_OK;
}
}   // namespace f4m_14263ff90
#pragma pop_macro("LTC_ARGCHK")
#pragma pop_macro("STORE32H")
#pragma pop_macro("STORE64H")
