#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644170
// ??0Server@ConnectionInfo@bnet@@QEAA@XZ
namespace f4m_142644180 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned short m20; // +0x20
    uint8_t pad22[0xfe];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    void* m138; // +0x138
    unsigned short m140; // +0x140
    uint8_t pad142[0xfe];
    unsigned short m240; // +0x240
    unsigned char m242; // +0x242
    uint8_t pad243[0x5];
    void* m248; // +0x248
    void* m250; // +0x250
    void* m258; // +0x258
    void* m260; // +0x260
    unsigned char m268; // +0x268
};


Object* ConnectionInfo_Server_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m8 = apArg1->m0;
    (&apArg1->m120)[0] = 0;
    apArg1->m128 = 0;
    apArg1->m130 = 0;
    apArg1->m138 = 0;
    apArg1->m140 = 0;
    apArg1->m128 = (&apArg1->m120)[0];
    (&apArg1->m240)[0] = 0;
    apArg1->m242 = 0;
    (&apArg1->m248)[0] = 0;
    apArg1->m250 = 0;
    apArg1->m258 = 0;
    apArg1->m260 = 0;
    apArg1->m268 = 0;
    apArg1->m250 = (&apArg1->m248)[0];
    return apArg1;
}
}   // namespace f4m_142644180
