#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d4080
// ctr_encrypt
namespace f4m_1426d4090 {
// src: reasoned (LibTomCrypt 1.17, src/modes/ctr/ctr_encrypt.c; the strings in the function name the file)

// src: reasoned (LibTomCrypt symmetric_key: a union of the cipher key schedules, used here only by address)
union symmetric_key {
    unsigned char data[0x10];
    unsigned long long align;
};

// src: reasoned (LibTomCrypt 1.17 symmetric_CTR, MAXBLOCKSIZE 128)
struct symmetric_CTR {
    int cipher;
    int blocklen;
    int padlen;
    int mode;
    int ctrlen;
    unsigned char ctr[128];
    unsigned char pad[128];
    symmetric_key key;
};

// src: reasoned (LibTomCrypt 1.17 ltc_cipher_descriptor; 0xc0 bytes per entry)
struct ltc_cipher_descriptor {
    char* name;
    unsigned char ID;
    int min_key_length;
    int max_key_length;
    int block_length;
    int default_rounds;
    int (*setup)(const unsigned char* key, int keylen, int num_rounds, symmetric_key* skey);
    int (*ecb_encrypt)(const unsigned char* pt, unsigned char* ct, symmetric_key* skey);
    int (*ecb_decrypt)(const unsigned char* ct, unsigned char* pt, symmetric_key* skey);
    int (*test)(void);
    void (*done)(symmetric_key* skey);
    int (*keysize)(int* keysize);
    void* accel_ecb_encrypt;
    void* accel_ecb_decrypt;
    void* accel_cbc_encrypt;
    void* accel_cbc_decrypt;
    int (*accel_ctr_encrypt)(const unsigned char* pt, unsigned char* ct, unsigned long blocks, unsigned char* IV, int mode, symmetric_key* skey);
    void* accel_lrw_encrypt;
    void* accel_lrw_decrypt;
    void* accel_ccm_memory;
    void* accel_gcm_memory;
    void* omac_memory;
    void* xcbc_memory;
    void* f9_memory;
    void* reserved_b0;
    void* reserved_b8;
};

extern ltc_cipher_descriptor cipher_descriptor_f[];                 // src: reasoned (cipher_descriptor)
void crypt_argchk_f(const char* v, const char* s, int d);       // src: reasoned (crypt_argchk)
int cipher_is_valid_f(int idx);                                    // src: reasoned (cipher_is_valid)

// src: reasoned (ctr_encrypt)
int ctr_encrypt_f(const unsigned char* pt, unsigned char* ct, unsigned long len, symmetric_CTR* ctr)
{
    int x, err;

    if (!(pt != 0)) { crypt_argchk_f("pt != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 33); }
    if (!(ct != 0)) { crypt_argchk_f("ct != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 34); }
    if (!(ctr != 0)) { crypt_argchk_f("ctr != NULL", "src\\modes\\ctr\\ctr_encrypt.c", 35); }

    if ((err = cipher_is_valid_f(ctr->cipher)) != 0) {
        return err;
    }

    /* is blocklen/padlen valid? */
    if (ctr->blocklen < 1 || ctr->blocklen > (int)sizeof(ctr->ctr) ||
        ctr->padlen < 0 || ctr->padlen > (int)sizeof(ctr->pad)) {
        return 16;
    }

    /* handle acceleration only if pad is empty, accelerator is present and length is >= a block size */
    if ((ctr->padlen == ctr->blocklen) && cipher_descriptor_f[ctr->cipher].accel_ctr_encrypt != 0 && (len >= (unsigned long)ctr->blocklen)) {
        if ((err = cipher_descriptor_f[ctr->cipher].accel_ctr_encrypt(pt, ct, len / ctr->blocklen, ctr->ctr, ctr->mode, &ctr->key)) != 0) {
            return err;
        }
        len %= ctr->blocklen;
    }

    while (len) {
        /* is the pad empty? */
        if (ctr->padlen == ctr->blocklen) {
            /* increment counter */
            if (ctr->mode == 0) {
                /* little-endian */
                for (x = 0; x < ctr->ctrlen; x++) {
                    ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                    if (ctr->ctr[x] != (unsigned char)0) {
                        break;
                    }
                }
            } else {
                /* big-endian */
                for (x = ctr->blocklen - 1; x >= ctr->ctrlen; x--) {
                    ctr->ctr[x] = (ctr->ctr[x] + (unsigned char)1) & (unsigned char)255;
                    if (ctr->ctr[x] != (unsigned char)0) {
                        break;
                    }
                }
            }

            /* encrypt it */
            if ((err = cipher_descriptor_f[ctr->cipher].ecb_encrypt(ctr->ctr, ctr->pad, &ctr->key)) != 0) {
                return err;
            }
            ctr->padlen = 0;
        }
        *ct++ = *pt++ ^ ctr->pad[ctr->padlen++];
        --len;
    }
    return 0;
}
}   // namespace f4m_1426d4090
