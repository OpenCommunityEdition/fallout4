#include "f4_common.h"
#include <string.h>

// @f4 0x1426d5960
// rijndael_test
namespace f4m_1426d5970 {
struct RijndaelTestVector  // src: reasoned
{
    int keylen;
    unsigned char key[32];
    unsigned char pt[16];
    unsigned char ct[16];
};

struct SymmetricKey  // src: reasoned
{
    unsigned char bytes[4256];
};

extern const RijndaelTestVector DAT_143077da0[];

extern "C" void zeromem(void* buffer, size_t size);
extern "C" int rijndael_setup(const unsigned char* key, int keylen, int numRounds, SymmetricKey* skey);
extern "C" void rijndael_ecb_encrypt(const unsigned char* pt, unsigned char* ct, SymmetricKey* skey);
extern "C" void rijndael_ecb_decrypt(const unsigned char* ct, unsigned char* pt, SymmetricKey* skey);

int rijndael_test()  // src: PDB 1.10.155
{
    unsigned char tmp[2][16];
    SymmetricKey key;
    int err;
    __int64 y;
    for (int i = 0; i < 3; ++i)
    {
        zeromem(&key, sizeof(key));
        if ((err = rijndael_setup(DAT_143077da0[i].key, DAT_143077da0[i].keylen, 0, &key)) != 0)
            return err;

        rijndael_ecb_encrypt(DAT_143077da0[i].pt, tmp[0], &key);
        rijndael_ecb_decrypt(tmp[0], tmp[1], &key);
        if (memcmp(tmp[0], DAT_143077da0[i].ct, 16) || memcmp(tmp[1], DAT_143077da0[i].pt, 16))
            return 5;

        for (y = 0; y < 16; ++y)
            tmp[0][y] = 0;
        for (y = 0; y < 1000; ++y)
            rijndael_ecb_encrypt(tmp[0], tmp[0], &key);
        for (y = 0; y < 1000; ++y)
            rijndael_ecb_decrypt(tmp[0], tmp[0], &key);
        for (y = 0; y < 16; ++y)
            if (tmp[0][y] != 0)
                return 5;
    }
    return 0;
}
}   // namespace f4m_1426d5970
