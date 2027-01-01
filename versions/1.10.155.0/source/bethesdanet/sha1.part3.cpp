#include "f4_common.h"
#include <string.h>

// @f4 0x142641df0
// sha1_init
namespace f4m_142641e00 {
extern "C" void crypt_argchk(const char* msg, const char* file, int line);
extern "C" const char DAT_143057960[];
extern "C" const char DAT_143057768[];

struct Sha1Ctx_142641e00 {
    uint64_t count;
    uint32_t state[5];
    uint32_t unk1c;
};

extern "C" void sha1_init_f(Sha1Ctx_142641e00* md)
{
    if (md == nullptr) {
        crypt_argchk(DAT_143057768, DAT_143057960, 0xa7);
    }
    md->state[0] = 0x67452301U;
    md->state[1] = 0xefcdab89U;
    md->state[2] = 0x98badcfeU;
    md->state[3] = 0x10325476U;
    md->state[4] = 0xc3d2e1f0U;
    md->unk1c = 0;
    md->count = 0;
}
}   // namespace f4m_142641e00

// @f4 0x142641e50
// sha1_process
namespace f4m_142641e60 {
// src: reasoned  (libtomcrypt sha1_process)
struct sha1_state {
    unsigned __int64 length;
    unsigned int state[5];
    unsigned int curlen;
    unsigned char buf[64];
};
union hash_state {
    sha1_state sha1;
    unsigned char pad[0x110];
};
void crypt_argchk(const char* expr, const char* file, int line);
int FUN_142642250(hash_state* md, const unsigned char* buf);

int sha1_process_f(hash_state* md, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (md == 0)
        crypt_argchk("md != NULL", "src" "\x5c" "hashes" "\x5c" "sha1.c", 0xb9);
    if (in == 0)
        crypt_argchk("in != NULL", "src" "\x5c" "hashes" "\x5c" "sha1.c", 0xb9);
    if (md->sha1.curlen > sizeof(md->sha1.buf))
        return 16;
    if ((md->sha1.length + inlen) < md->sha1.length)
        return 25;
    while (inlen > 0) {
        if (md->sha1.curlen == 0 && inlen >= 64) {
            if ((err = FUN_142642250(md, in)) != 0)
                return err;
            md->sha1.length += 64 * 8;
            in += 64;
            inlen -= 64;
        } else {
            unsigned long n = 64 - md->sha1.curlen;
            if (inlen < n)
                n = inlen;
            memcpy(md->sha1.buf + md->sha1.curlen, in, n);
            md->sha1.curlen += n;
            in += n;
            inlen -= n;
            if (md->sha1.curlen == 64) {
                if ((err = FUN_142642250(md, md->sha1.buf)) != 0)
                    return err;
                md->sha1.length += 64 * 8;
                md->sha1.curlen = 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_142641e60

// @f4 0x142641f80
// sha1_done
namespace f4m_142641f90 {
// src: PC_PDB_2019 0x142641f90 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_143057768[];
extern uint8_t DAT_143057788[];
extern uint8_t DAT_143057960[];
void FUN_142642250(uint64_t, uint64_t);
void crypt_argchk(uint8_t*, uint8_t*, uint32_t);

uint32_t sha1_done_f(uint64_t a0, uint64_t a1)
{
    uint64_t v0;
    uint64_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t t0;
    uint32_t t1;
    if ((a0 == (uint64_t)0)) {
        crypt_argchk(DAT_143057768, DAT_143057960, 0xc5);
        v0 = (uint64_t)0;
    } else {
        v0 = a0;
    }
    if ((a1 == (uint64_t)0)) {
        crypt_argchk(DAT_143057788, DAT_143057960, 0xc6);
        v1 = (uint64_t)0;
    } else {
        v1 = a1;
    }
    t0 = *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c);
    if ((t0 >= 0x40)) {
        return 0x10;
    } else {
        *(uint64_t*)((uint8_t*)(uint8_t*)v0) = (*(uint64_t*)((uint8_t*)(uint8_t*)v0) + (uint64_t)(t0 * 8));
        *(uint8_t*)(((uint8_t*)(uint8_t*)t0 + v0) + 0x20) = (uint8_t)0x80;
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + 1);
        t1 = *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c);
        if ((t1 > 0x38)) {
            if ((t1 < 0x40)) {
                v2 = t1;
                do {
                    *(uint8_t*)(((uint8_t*)(uint8_t*)v2 + v0) + 0x20) = (uint8_t)0x0;
                    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + 1);
                    v2 = *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c);
                } while ((v2 < 0x40));
                v3 = v2;
            } else {
                v3 = t1;
            }
            FUN_142642250(v0, (v0 + (uint64_t)0x20));
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = 0;
        }
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) < 0x38)) {
            do {
                *(uint8_t*)(((uint8_t*)(uint8_t*)*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + v0) + 0x20) = (uint8_t)0x0;
                *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + 1);
            } while ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) < 0x38));
        }
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x58) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x7);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x59) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x6);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5a) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5b) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x4);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5c) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x3);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5d) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x2);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5e) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x1);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5f) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0);
        FUN_142642250(v0, (v0 + (uint64_t)0x20));
        *(uint8_t*)((uint8_t*)(uint8_t*)v1) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xb);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x1) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xa);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x2) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x9);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x3) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x8);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x4) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xf);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x5) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xe);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x6) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xd);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x7) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xc);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x8) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x13);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x9) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x12);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xa) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x11);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xb) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x10);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xc) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x17);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xd) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x16);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xe) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x15);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xf) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x14);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x1b);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x11) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x1a);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x12) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x19);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x13) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x18);
        return 0;
    }
}
}   // namespace f4m_142641f90
