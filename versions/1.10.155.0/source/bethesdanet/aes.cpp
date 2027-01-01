#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d4540
// rijndael_setup
#pragma push_macro("LOAD32H")
#pragma push_macro("RORc")
#pragma push_macro("byte")
namespace f4m_1426d4550 {
// LibTomCrypt (public domain) rijndael_setup, src/ciphers/aes/aes.c

typedef unsigned long ulong32;

extern "C" void crypt_argchk_f(const char* v, const char* s, int d);

extern const char DAT_143067b80[];
extern const char DAT_143077e80[];
extern const char DAT_143077e98[];

extern const ulong32 DAT_143075170[256];
extern const ulong32 DAT_143075570[256];
extern const ulong32 DAT_143075970[256];
extern const ulong32 DAT_143075d70[256];

extern const ulong32 DAT_143076d70[256];
extern const ulong32 DAT_143077170[256];
extern const ulong32 DAT_143077570[256];
extern const ulong32 DAT_143077970[256];


struct rijndael_key {
    ulong32 eK[60], dK[60];
    int Nr;
};

union symmetric_key {
    rijndael_key rijndael;
};

enum {
    CRYPT_OK = 0,
    CRYPT_ERROR = 1,
    CRYPT_INVALID_KEYSIZE = 3,
    CRYPT_INVALID_ROUNDS = 4
};

#define byte(x, n) ((unsigned char)((x) >> (8 * (n))))

#define LOAD32H(x, y) { x = ((ulong32)((y)[0] & 255) << 24) | ((ulong32)((y)[1] & 255) << 16) | ((ulong32)((y)[2] & 255) << 8) | ((ulong32)((y)[3] & 255)); }

#define RORc(x, n) _lrotr(x, n)

static ulong32 setup_mix(ulong32 temp)
{
    return (DAT_143075d70[byte(temp, 2)]) ^
           (DAT_143075970[byte(temp, 1)]) ^
           (DAT_143075570[byte(temp, 0)]) ^
           (DAT_143075170[byte(temp, 3)]);
}

// src: PC_PDB_2019 0x1426d4550
int rijndael_setup_f(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey)
{
    static const ulong32 rcon[] = {
        0x01000000UL, 0x02000000UL, 0x04000000UL, 0x08000000UL, 0x10000000UL,
        0x20000000UL, 0x40000000UL, 0x80000000UL, 0x1B000000UL, 0x36000000UL
    };

    int i;
    ulong32 temp, *rk;
    ulong32 *rrk;

    if (!(key != 0)) crypt_argchk_f(DAT_143067b80, DAT_143077e80, 129);
    if (!(skey != 0)) crypt_argchk_f(DAT_143077e98, DAT_143077e80, 130);

    if (keylen != 16 && keylen != 24 && keylen != 32) {
        return CRYPT_INVALID_KEYSIZE;
    }

    if (num_rounds != 0 && num_rounds != (10 + ((keylen / 8) - 2) * 2)) {
        return CRYPT_INVALID_ROUNDS;
    }

    skey->rijndael.Nr = 10 + ((keylen / 8) - 2) * 2;

    i = 0;
    rk = skey->rijndael.eK;
    LOAD32H(rk[0], key);
    LOAD32H(rk[1], key + 4);
    LOAD32H(rk[2], key + 8);
    LOAD32H(rk[3], key + 12);
    if (keylen == 16) {
        for (;;) {
            temp = rk[3];
            rk[4] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i == 10) {
                break;
            }
            rk += 4;
        }
    } else if (keylen == 24) {
        LOAD32H(rk[4], key + 16);
        LOAD32H(rk[5], key + 20);
        for (;;) {
            temp = skey->rijndael.eK[rk - skey->rijndael.eK + 5];
            rk[6] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i == 8) {
                break;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    } else if (keylen == 32) {
        LOAD32H(rk[4], key + 16);
        LOAD32H(rk[5], key + 20);
        LOAD32H(rk[6], key + 24);
        LOAD32H(rk[7], key + 28);
        for (;;) {
            temp = skey->rijndael.eK[rk - skey->rijndael.eK + 7];
            rk[8] = rk[0] ^ setup_mix(temp) ^ rcon[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i == 7) {
                break;
            }
            temp = rk[11];
            rk[12] = rk[4] ^ setup_mix(RORc(temp, 8));
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    } else {
        return CRYPT_ERROR;
    }

    rk = skey->rijndael.dK;
    rrk = skey->rijndael.eK + (28 + keylen) - 4;

    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk = *rrk;
    rk -= 3;
    rrk -= 3;

    for (i = 1; i < skey->rijndael.Nr; i++) {
        rrk -= 4;
        rk += 4;
        temp = rrk[0];
        rk[0] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
        temp = rrk[1];
        rk[1] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
        temp = rrk[2];
        rk[2] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
        temp = rrk[3];
        rk[3] =
            DAT_143076d70[byte(temp, 3)] ^
            DAT_143077170[byte(temp, 2)] ^
            DAT_143077570[byte(temp, 1)] ^
            DAT_143077970[byte(temp, 0)];
    }

    rrk -= 4;
    rk += 4;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk++ = *rrk++;
    *rk = *rrk;

    return CRYPT_OK;
}
}   // namespace f4m_1426d4550
#pragma pop_macro("LOAD32H")
#pragma pop_macro("RORc")
#pragma pop_macro("byte")

// @f4 0x1426d4cf0
// rijndael_ecb_encrypt
#pragma push_macro("LOAD32H")
#pragma push_macro("LTC_ARGCHK")
#pragma push_macro("STORE32H")
#pragma push_macro("Te0")
#pragma push_macro("Te1")
#pragma push_macro("Te2")
#pragma push_macro("Te3")
#pragma push_macro("byte")
namespace f4m_1426d4d00 {
// LibTomCrypt AES (Rijndael): encrypts one 16-byte block with an expanded key.
// src: strings in the executable ("src\ciphers\aes\aes.c", "pt != NULL", "ct != NULL", "skey != NULL");
// this is LibTomCrypt's rijndael_ecb_encrypt (table-driven build, LTC_SMALL_CODE off).

typedef unsigned int ulong32;

struct rijndael_key
{
    ulong32 eK[60];  // 000 encryption round keys
    ulong32 dK[60];  // 0F0 decryption round keys
    int Nr;          // 1E0 number of rounds
};

union symmetric_key
{
    rijndael_key rijndael;
};

enum
{
    CRYPT_OK = 0
};

void crypt_argchk_f(const char* expression, const char* file, int line);  // crypt_argchk

// The original passes __LINE__ of aes.c; the line numbers are written out here.
#define LTC_ARGCHK(x, line) if (!(x)) { crypt_argchk_f(#x, "src\\ciphers\\aes\\aes.c", line); }

extern const ulong32 DAT_143073570[256];  // TE0
extern const ulong32 DAT_143074570[256];  // TE1
extern const ulong32 DAT_143074970[256];  // TE2
extern const ulong32 DAT_143074d70[256];  // TE3
extern const ulong32 DAT_143075170[256];  // Te4_0
extern const ulong32 DAT_143075570[256];  // Te4_1
extern const ulong32 DAT_143075970[256];  // Te4_2
extern const ulong32 DAT_143075d70[256];  // Te4_3

#define Te0(x) DAT_143073570[x]
#define Te1(x) DAT_143074570[x]
#define Te2(x) DAT_143074970[x]
#define Te3(x) DAT_143074d70[x]

#define byte(x, n) ((unsigned char)((x) >> (8 * (n))))

#define LOAD32H(x, y) do { x = ((ulong32)((y)[0] & 255) << 24) | ((ulong32)((y)[1] & 255) << 16) | ((ulong32)((y)[2] & 255) << 8) | ((ulong32)((y)[3] & 255)); } while (0)
#define STORE32H(x, y) do { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); } while (0)

int rijndael_ecb_encrypt_f(const unsigned char* pt, unsigned char* ct, symmetric_key* skey)
{
    ulong32 s0, s1, s2, s3, t0, t1, t2, t3, *rk;
    int Nr, r;

    LTC_ARGCHK(pt != NULL, 294);
    LTC_ARGCHK(ct != NULL, 295);
    LTC_ARGCHK(skey != NULL, 296);

    Nr = skey->rijndael.Nr;
    rk = skey->rijndael.eK;

    // map byte array block to cipher state and add initial round key
    LOAD32H(s0, pt); s0 ^= rk[0];
    LOAD32H(s1, pt + 4); s1 ^= rk[1];
    LOAD32H(s2, pt + 8); s2 ^= rk[2];
    LOAD32H(s3, pt + 12); s3 ^= rk[3];

    // Nr - 1 full rounds
    r = Nr >> 1;
    for (;;) {
        t0 = Te0(byte(s0, 3)) ^ Te1(byte(s1, 2)) ^ Te2(byte(s2, 1)) ^ Te3(byte(s3, 0)) ^ rk[4];
        t1 = Te0(byte(s1, 3)) ^ Te1(byte(s2, 2)) ^ Te2(byte(s3, 1)) ^ Te3(byte(s0, 0)) ^ rk[5];
        t2 = Te0(byte(s2, 3)) ^ Te1(byte(s3, 2)) ^ Te2(byte(s0, 1)) ^ Te3(byte(s1, 0)) ^ rk[6];
        t3 = Te0(byte(s3, 3)) ^ Te1(byte(s0, 2)) ^ Te2(byte(s1, 1)) ^ Te3(byte(s2, 0)) ^ rk[7];

        rk += 8;
        if (--r == 0) {
            break;
        }

        s0 = Te0(byte(t0, 3)) ^ Te1(byte(t1, 2)) ^ Te2(byte(t2, 1)) ^ Te3(byte(t3, 0)) ^ rk[0];
        s1 = Te0(byte(t1, 3)) ^ Te1(byte(t2, 2)) ^ Te2(byte(t3, 1)) ^ Te3(byte(t0, 0)) ^ rk[1];
        s2 = Te0(byte(t2, 3)) ^ Te1(byte(t3, 2)) ^ Te2(byte(t0, 1)) ^ Te3(byte(t1, 0)) ^ rk[2];
        s3 = Te0(byte(t3, 3)) ^ Te1(byte(t0, 2)) ^ Te2(byte(t1, 1)) ^ Te3(byte(t2, 0)) ^ rk[3];
    }

    // apply last round and map cipher state to byte array block
    s0 = (DAT_143075d70[byte(t0, 3)]) ^ (DAT_143075970[byte(t1, 2)]) ^ (DAT_143075570[byte(t2, 1)]) ^ (DAT_143075170[byte(t3, 0)]) ^ rk[0];
    STORE32H(s0, ct);
    s1 = (DAT_143075d70[byte(t1, 3)]) ^ (DAT_143075970[byte(t2, 2)]) ^ (DAT_143075570[byte(t3, 1)]) ^ (DAT_143075170[byte(t0, 0)]) ^ rk[1];
    STORE32H(s1, ct + 4);
    s2 = (DAT_143075d70[byte(t2, 3)]) ^ (DAT_143075970[byte(t3, 2)]) ^ (DAT_143075570[byte(t0, 1)]) ^ (DAT_143075170[byte(t1, 0)]) ^ rk[2];
    STORE32H(s2, ct + 8);
    s3 = (DAT_143075d70[byte(t3, 3)]) ^ (DAT_143075970[byte(t0, 2)]) ^ (DAT_143075570[byte(t1, 1)]) ^ (DAT_143075170[byte(t2, 0)]) ^ rk[3];
    STORE32H(s3, ct + 12);

    return CRYPT_OK;
}
}   // namespace f4m_1426d4d00
#pragma pop_macro("LOAD32H")
#pragma pop_macro("LTC_ARGCHK")
#pragma pop_macro("STORE32H")
#pragma pop_macro("Te0")
#pragma pop_macro("Te1")
#pragma pop_macro("Te2")
#pragma pop_macro("Te3")
#pragma pop_macro("byte")

// @f4 0x1426d5300
// rijndael_ecb_decrypt
#pragma push_macro("LOAD32H")
#pragma push_macro("LTC_BYTE")
#pragma push_macro("STORE32H")
namespace f4m_1426d5310 {
extern "C" {

void crypt_argchk_f(const char* v, const char* s, int d);

extern const uint32_t DAT_143073d70[256];
extern const uint32_t DAT_143074170[256];
extern const uint32_t DAT_143076170[256];
extern const uint32_t DAT_143076570[256];
extern const uint32_t DAT_143076970[256];

struct rijndael_key {
    uint32_t eK[60];
    uint32_t dK[60];
    int Nr;
};

union symmetric_key {
    struct rijndael_key rijndael;
};

#define LTC_BYTE(x, n) ((unsigned char)(((x) >> (8 * (n))) & 255))
#define LOAD32H(x, y) ((x) = (((uint32_t)((y)[0] & 255) << 24) | ((uint32_t)((y)[1] & 255) << 16) | ((uint32_t)((y)[2] & 255) << 8) | ((uint32_t)((y)[3] & 255))))
#define STORE32H(x, y) do { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); } while (0)

// src: PDB 1.10.155
int rijndael_ecb_decrypt(const unsigned char* ct, unsigned char* pt, symmetric_key* skey) {
    uint32_t s0, s1, s2, s3, t0, t1, t2, t3;
    const uint32_t* rk;
    int r;

    if (!(pt != 0)) {
        crypt_argchk_f("pt != NULL", "src\\ciphers\\aes\\aes.c", 473);
    }
    if (!(ct != 0)) {
        crypt_argchk_f("ct != NULL", "src\\ciphers\\aes\\aes.c", 474);
    }
    if (!(skey != 0)) {
        crypt_argchk_f("skey != NULL", "src\\ciphers\\aes\\aes.c", 475);
    }

    rk = skey->rijndael.dK;

    LOAD32H(s0, ct);      s0 ^= rk[0];
    LOAD32H(s1, ct + 4);  s1 ^= rk[1];
    LOAD32H(s2, ct + 8);  s2 ^= rk[2];
    LOAD32H(s3, ct + 12); s3 ^= rk[3];

    r = skey->rijndael.Nr >> 1;
    for (;;) {
        t0 = DAT_143073d70[LTC_BYTE(s0, 3)] ^
             DAT_143076170[LTC_BYTE(s3, 2)] ^
             DAT_143076570[LTC_BYTE(s2, 1)] ^
             DAT_143076970[LTC_BYTE(s1, 0)] ^ rk[4];
        t1 = DAT_143073d70[LTC_BYTE(s1, 3)] ^
             DAT_143076170[LTC_BYTE(s0, 2)] ^
             DAT_143076570[LTC_BYTE(s3, 1)] ^
             DAT_143076970[LTC_BYTE(s2, 0)] ^ rk[5];
        t2 = DAT_143073d70[LTC_BYTE(s2, 3)] ^
             DAT_143076170[LTC_BYTE(s1, 2)] ^
             DAT_143076570[LTC_BYTE(s0, 1)] ^
             DAT_143076970[LTC_BYTE(s3, 0)] ^ rk[6];
        t3 = DAT_143073d70[LTC_BYTE(s3, 3)] ^
             DAT_143076170[LTC_BYTE(s2, 2)] ^
             DAT_143076570[LTC_BYTE(s1, 1)] ^
             DAT_143076970[LTC_BYTE(s0, 0)] ^ rk[7];

        rk += 8;
        if (--r == 0) {
            break;
        }

        s0 = DAT_143073d70[LTC_BYTE(t0, 3)] ^
             DAT_143076170[LTC_BYTE(t3, 2)] ^
             DAT_143076570[LTC_BYTE(t2, 1)] ^
             DAT_143076970[LTC_BYTE(t1, 0)] ^ rk[0];
        s1 = DAT_143073d70[LTC_BYTE(t1, 3)] ^
             DAT_143076170[LTC_BYTE(t0, 2)] ^
             DAT_143076570[LTC_BYTE(t3, 1)] ^
             DAT_143076970[LTC_BYTE(t2, 0)] ^ rk[1];
        s2 = DAT_143073d70[LTC_BYTE(t2, 3)] ^
             DAT_143076170[LTC_BYTE(t1, 2)] ^
             DAT_143076570[LTC_BYTE(t0, 1)] ^
             DAT_143076970[LTC_BYTE(t3, 0)] ^ rk[2];
        s3 = DAT_143073d70[LTC_BYTE(t3, 3)] ^
             DAT_143076170[LTC_BYTE(t2, 2)] ^
             DAT_143076570[LTC_BYTE(t1, 1)] ^
             DAT_143076970[LTC_BYTE(t0, 0)] ^ rk[3];
    }

    s0 = (DAT_143074170[LTC_BYTE(t0, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t3, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t2, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t1, 0)] & 0x000000ffU) ^ rk[0];
    STORE32H(s0, pt);

    s1 = (DAT_143074170[LTC_BYTE(t1, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t0, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t3, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t2, 0)] & 0x000000ffU) ^ rk[1];
    STORE32H(s1, pt + 4);

    s2 = (DAT_143074170[LTC_BYTE(t2, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t1, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t0, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t3, 0)] & 0x000000ffU) ^ rk[2];
    STORE32H(s2, pt + 8);

    s3 = (DAT_143074170[LTC_BYTE(t3, 3)] & 0xff000000U) ^
         (DAT_143074170[LTC_BYTE(t2, 2)] & 0x00ff0000U) ^
         (DAT_143074170[LTC_BYTE(t1, 1)] & 0x0000ff00U) ^
         (DAT_143074170[LTC_BYTE(t0, 0)] & 0x000000ffU) ^ rk[3];
    STORE32H(s3, pt + 12);

    return 0;
}

}
}   // namespace f4m_1426d5310
#pragma pop_macro("LOAD32H")
#pragma pop_macro("LTC_BYTE")
#pragma pop_macro("STORE32H")

// @f4 0x1426d5b20
// rijndael_done
namespace f4m_1426d5b30 {
// Does nothing (an empty override or callback).
void rijndael_done_f()
{
}
}   // namespace f4m_1426d5b30

// @f4 0x1426d5b30
// rijndael_keysize
namespace f4m_1426d5b40 {
extern "C" void crypt_argchk_f(const char* msg, const char* file, int line);

extern "C" int rijndael_keysize_f(int* keysize)
{
    if (keysize == nullptr) {
        crypt_argchk_f("keysize != NULL", "src\\ciphers\\aes\\aes.c", 0x2e3);
    }
    int eax = *keysize;
    if (eax < 0x10) {
        return 3;
    }
    if (eax < 0x18) {
        *keysize = 0x10;
        return 0;
    }
    if (eax < 0x20) {
        *keysize = 0x18;
        return 0;
    }
    *keysize = 0x20;
    return 0;
}
}   // namespace f4m_1426d5b40
