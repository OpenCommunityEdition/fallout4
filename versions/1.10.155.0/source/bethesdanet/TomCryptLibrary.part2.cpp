#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbaf0
// ?Initialize@TomCryptLibrary@bnet@@SAXXZ
namespace f4m_1425fbb00 {
extern int bnet_TomCryptLibrary_s_indexSha1;
extern unsigned char sha1_desc[];
int register_hash(void*);

void bnet_TomCryptLibrary_Initialize()
{
    bnet_TomCryptLibrary_s_indexSha1 = register_hash(sha1_desc);
}
}   // namespace f4m_1425fbb00

// @f4 0x1425fbb10
// ?Terminate@TomCryptLibrary@bnet@@SAXXZ
namespace f4m_1425fbb20 {
// Does nothing (an empty override or callback).
void bnet_TomCryptLibrary_Terminate()
{
}
}   // namespace f4m_1425fbb20
