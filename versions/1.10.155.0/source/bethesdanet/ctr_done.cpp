#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d4300
// ctr_done
namespace f4m_1426d4310 {
struct Cipher_1426d4310 {
    void (*done)(void* key);  // 00
    char pad08[0xb8];
};
extern Cipher_1426d4310 DAT_14671cd90[];
struct Counter_1426d4310 {
    int32_t cipher;   // 000
    char pad004[0x114];
    char key[8];      // 118
};
void crypt_argchk(const char* file, const char* text, int line);
int cipher_is_valid(int cipher);

// Finishes the CTR state (libtomcrypt ctr_done): checks the cipher, then runs its done hook on the key.
int ctr_done_f(Counter_1426d4310* ctr)
{
    if (!ctr) {
        crypt_argchk("ctr != NULL", "src\x5cmodes\x5c" "ctr\x5c" "ctr_done.c", 27);
    }
    int error = cipher_is_valid(ctr->cipher);
    if (error) {
        return error;
    }
    DAT_14671cd90[ctr->cipher].done(ctr->key);
    return 0;
}
}   // namespace f4m_1426d4310
