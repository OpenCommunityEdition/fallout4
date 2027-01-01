#include "f4_common.h"
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x1426cdef0
// hmac_process
namespace f4m_1426cdf00 {
// src: LibTomCrypt (hmac_process.c)
struct hash_state_1426cdf00
{
    uint8_t data[0x110];
};

struct hmac_state_1426cdf00
{
    hash_state_1426cdf00 md;   // 0x000
    int                  hash; // 0x110
};

// The part of a hash descriptor from its process function on; descriptors are 0x80 bytes each.
struct hash_descriptor_tail_1426cdf00
{
    int (*process)(hash_state_1426cdf00* md, const unsigned char* in, unsigned long inlen);
    void* rest[15];
};

extern hash_descriptor_tail_1426cdf00 DAT_1466a3c90[];

void crypt_argchk_f(const char* expression, const char* file, int line); // crypt_argchk
int  hash_is_valid_f(int index);                                          // hash_is_valid

// hmac_process: feeds data to the HMAC's hash.
int hmac_process_f(hmac_state_1426cdf00* hmac, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (!(hmac != NULL))
    {
        crypt_argchk_f("hmac != NULL", "src\\mac\\hmac\\hmac_process.c", 30);
    }
    if (!(in != NULL))
    {
        crypt_argchk_f("in != NULL", "src\\mac\\hmac\\hmac_process.c", 31);
    }
    if ((err = hash_is_valid_f(hmac->hash)) != 0)
    {
        return err;
    }
    return DAT_1466a3c90[hmac->hash].process(&hmac->md, in, inlen);
}
}   // namespace f4m_1426cdf00
