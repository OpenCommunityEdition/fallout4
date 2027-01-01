#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426d4360
// find_cipher
namespace f4m_1426d4370 {
struct CipherEntry_1426d4370
{
    const char* name;     
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
    uint64_t unk80;       
    uint64_t unk88;       
    uint64_t unk90;       
    uint64_t unk98;       
    uint64_t unka0;       
    uint64_t unka8;       
    uint64_t unkb0;       
    uint64_t unkb8;       
};

extern CipherEntry_1426d4370 cipher_descriptor[];
extern char DAT_143073380[];
extern char DAT_1430733a8[];

void crypt_argchk(const char*, const char*, int);

int find_cipher_f(const char* name)
{
    if (name == 0)
        crypt_argchk(DAT_1430733a8, DAT_143073380, 26);

    int i = 0;
    CipherEntry_1426d4370* entry = cipher_descriptor;
    for (; i < 32; ++i)
    {
        const char* candidate = entry->name;
        if (candidate != 0 && strcmp(candidate, name) == 0)
            return i;
        ++entry;
    }

    return -1;
}
}   // namespace f4m_1426d4370
