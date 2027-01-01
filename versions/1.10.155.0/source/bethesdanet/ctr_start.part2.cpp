#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <stdint.h>

// @f4 0x1426d3ea0
// ctr_start
#pragma push_macro("CRYPT_INVALID_ARG")
#pragma push_macro("CTR_COUNTER_BIG_ENDIAN")
#pragma push_macro("CTR_COUNTER_LITTLE_ENDIAN")
#pragma push_macro("LTC_CTR_RFC3686")
#pragma push_macro("MAXBLOCKSIZE")
namespace f4m_1426d3eb0 {
// src: LibTomCrypt (src/modes/ctr/ctr_start.c, named by the assertion strings in the executable): initialises a
// CTR-mode context: checks the cipher, sets the counter width and endianness, keys the cipher, copies the IV,
// optionally pre-increments it (RFC 3686) and encrypts the first pad.

extern "C" void crypt_argchk_f(const char* v, const char* s, int d);   // crypt_argchk
extern "C" int cipher_is_valid_f(int idx);                                 // cipher_is_valid

#define MAXBLOCKSIZE 128
#define CRYPT_INVALID_ARG 16
#define CTR_COUNTER_LITTLE_ENDIAN 0x0000
#define CTR_COUNTER_BIG_ENDIAN 0x1000
#define LTC_CTR_RFC3686 0x2000

// src: LibTomCrypt (symmetric_key, opaque here)
union symmetric_key;

// src: LibTomCrypt (ltc_cipher_descriptor, the fields used here)
struct ltc_cipher_descriptor
{
    const char* name;                   // 00
    unsigned char ID;                   // 08
    int min_key_length;                 // 0c
    int max_key_length;                 // 10
    int block_length;                   // 14
    int default_rounds;                 // 18
    int (*setup)(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey);                // 20
    int (*ecb_encrypt)(const unsigned char* pt, unsigned char* ct, symmetric_key* skey);                     // 28
    int (*ecb_decrypt)(const unsigned char* ct, unsigned char* pt, symmetric_key* skey);                     // 30
    int (*test)(void);                  // 38
    void (*done)(symmetric_key* skey);  // 40
    int (*keysize)(int* keysize);       // 48
    void* accel[14];                    // 50 (accelerated mode entry points)
};

// cipher_descriptor[]
extern "C" ltc_cipher_descriptor cipher_descriptor_f[];

// src: LibTomCrypt (symmetric_CTR)
struct symmetric_CTR
{
    int cipher;                         // 000
    int blocklen;                       // 004
    int padlen;                         // 008
    int mode;                           // 00c
    int ctrlen;                         // 010
    unsigned char ctr[MAXBLOCKSIZE];    // 014
    unsigned char pad[MAXBLOCKSIZE];    // 094
    __declspec(align(8)) unsigned char key[1];  // 118 (symmetric_key)
};

extern "C" int ctr_start(int cipher, const unsigned char* IV, const unsigned char* key, int keylen,
                         int num_rounds, int ctr_mode, symmetric_CTR* ctr)
{
    int x, err;

    if (!(IV != 0))
        crypt_argchk_f("IV != NULL", "src\\modes\\ctr\\ctr_start.c", 40);
    if (!(key != 0))
        crypt_argchk_f("key != NULL", "src\\modes\\ctr\\ctr_start.c", 41);
    if (!(ctr != 0))
        crypt_argchk_f("ctr != NULL", "src\\modes\\ctr\\ctr_start.c", 42);

    /* bad param? */
    if ((err = cipher_is_valid_f(cipher)) != 0)
        return err;

    /* ctrlen == counter width */
    ctr->ctrlen = (ctr_mode & 255) ? (ctr_mode & 255) : cipher_descriptor_f[cipher].block_length;
    if (ctr->ctrlen > cipher_descriptor_f[cipher].block_length)
        return CRYPT_INVALID_ARG;

    if ((ctr_mode & 0x1000) == CTR_COUNTER_BIG_ENDIAN)
        ctr->ctrlen = cipher_descriptor_f[cipher].block_length - ctr->ctrlen;

    /* setup cipher */
    if ((err = cipher_descriptor_f[cipher].setup(key, keylen, num_rounds, (symmetric_key*)ctr->key)) != 0)
        return err;

    /* copy ctr */
    ctr->blocklen = cipher_descriptor_f[cipher].block_length;
    ctr->cipher = cipher;
    ctr->padlen = 0;
    ctr->mode = ctr_mode & 0x1000;
    for (x = 0; x < ctr->blocklen; x++)
        ctr->ctr[x] = IV[x];

    if (ctr_mode & LTC_CTR_RFC3686)
    {
        /* increment the IV as per RFC 3686 */
        if (ctr->mode == CTR_COUNTER_LITTLE_ENDIAN)
        {
            for (x = 0; x < ctr->ctrlen; x++)
            {
                ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                if (ctr->ctr[x] != (unsigned char)0)
                    break;
            }
        }
        else
        {
            for (x = ctr->blocklen - 1; x >= ctr->ctrlen; x--)
            {
                ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                if (ctr->ctr[x] != (unsigned char)0)
                    break;
            }
        }
    }

    return cipher_descriptor_f[ctr->cipher].ecb_encrypt(ctr->ctr, ctr->pad, (symmetric_key*)ctr->key);
}
}   // namespace f4m_1426d3eb0
#pragma pop_macro("CRYPT_INVALID_ARG")
#pragma pop_macro("CTR_COUNTER_BIG_ENDIAN")
#pragma pop_macro("CTR_COUNTER_LITTLE_ENDIAN")
#pragma pop_macro("LTC_CTR_RFC3686")
#pragma pop_macro("MAXBLOCKSIZE")
