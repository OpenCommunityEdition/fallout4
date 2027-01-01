#include "f4_common.h"
#include <stdlib.h>
#include <new>

// @f4 0x1426e1210
// hash_memory
namespace f4m_1426e1220 {
// src: reasoned from the embedded LibTomCrypt hash_memory source path.
typedef struct hash_state {
    unsigned char data[0x110];
} hash_state;

typedef struct HashDescriptor {
    unsigned char pad0[0x0c];
    unsigned int hashsize;
    unsigned char pad1[0x48];
    int (*init)(hash_state*);
    int (*process)(hash_state*, const unsigned char*, unsigned long);
    int (*done)(hash_state*, unsigned char*);
    unsigned char pad2[0x10];
} HashDescriptor;

extern "C" HashDescriptor hash_descriptor[];
extern "C" void crypt_argchk(const char*, const char*, int);
extern "C" int hash_is_valid(int);
extern "C" char DAT_143057778[];
extern "C" char DAT_143057788[];
extern "C" char DAT_143067b90[];
extern "C" char DAT_143079610[];
extern "C" void* const imp_malloc;
extern "C" void* const imp_free;

extern "C" int hash_memory_f(int hash, const unsigned char* in,
                               unsigned long inlen, unsigned char* out,
                               unsigned long* outlen)
{
    hash_state* md;
    int err;

    if (in == NULL) {
        crypt_argchk(DAT_143057778, DAT_143079610, 0x21);
    }
    if (out == NULL) {
        crypt_argchk(DAT_143057788, DAT_143079610, 0x22);
    }
    if (outlen == NULL) {
        crypt_argchk(DAT_143067b90, DAT_143079610, 0x23);
    }

    if ((err = hash_is_valid(hash)) != 0) {
        return err;
    }

    if (*outlen < hash_descriptor[hash].hashsize) {
        *outlen = hash_descriptor[hash].hashsize;
        return 6;
    }

    md = (hash_state*)((void* (__cdecl*)(size_t))imp_malloc)(sizeof(hash_state));
    if (md == NULL) {
        return 13;
    }

    if ((err = hash_descriptor[hash].init(md)) != 0) {
        goto LBL_ERR;
    }
    if ((err = hash_descriptor[hash].process(md, in, inlen)) != 0) {
        goto LBL_ERR;
    }
    err = hash_descriptor[hash].done(md, out);
    *outlen = hash_descriptor[hash].hashsize;
LBL_ERR:
    ((void (__cdecl*)(void*))imp_free)(md);
    return err;
}
}   // namespace f4m_1426e1220
