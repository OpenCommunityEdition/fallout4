#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d4260
// ctr_decrypt
namespace f4m_1426d4270 {
extern "C" void crypt_argchk(const char* cond, const char* file, int line);
extern "C" void ctr_encrypt(void* ct, const void* pt, uint32_t len, void* ctr);

extern "C" void ctr_decrypt_f(void* ct, const void* pt, uint32_t len, void* ctr)
{
    if (pt == nullptr) {
        crypt_argchk("pt != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x1e);
    }
    if (ct == nullptr) {
        crypt_argchk("ct != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x1f);
    }
    if (ctr == nullptr) {
        crypt_argchk("ctr != NULL", "src\\modes\\ctr\\ctr_decrypt.c", 0x20);
    }
    ctr_encrypt(ct, pt, len, ctr);
}
}   // namespace f4m_1426d4270
