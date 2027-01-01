#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d43e0
// register_cipher
namespace f4m_1426d43f0 {
struct CipherDescriptor {
    const char* name;
    uint8_t id;
    uint8_t unk09[7];
    void* functions[22];
};

extern CipherDescriptor cipher_descriptor[32];

void crypt_argchk(const char* expression, const char* file, int line);

// Adds a cipher to the descriptor table unless one with the same id is already registered; returns its slot or -1
// when the table is full.
int register_cipher_f(const CipherDescriptor* cipher)
{
    if (cipher == NULL)
        crypt_argchk("cipher != NULL", "src\\misc\\crypt\\crypt_register_cipher.c", 27);
    for (int x = 0; x < 32; x++) {
        if (cipher_descriptor[x].name != NULL && cipher_descriptor[x].id == cipher->id)
            return x;
    }
    for (int x = 0; x < 32; x++) {
        if (cipher_descriptor[x].name == NULL) {
            memcpy(&cipher_descriptor[x], cipher, sizeof(CipherDescriptor));
            return x;
        }
    }
    return -1;
}
}   // namespace f4m_1426d43f0
