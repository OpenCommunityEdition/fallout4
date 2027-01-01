#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfbb00
// NiBox::LoadBinary   nibox.cpp:193
namespace f4m_141bfbb10 {
extern "C" void NiPoint3_LoadBinary(void* self, void* src);

struct Target_141bfbb10 {
    uint8_t unk00[0x30];
    uint64_t unk30;
};

struct Sub_141bfbb10 {
    void** vtable;
    uint64_t unk08;
};

extern "C" void NiBox_LoadBinary(Target_141bfbb10* self, void* src)
{
    NiPoint3_LoadBinary(self, src);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xc;
    for (int i = 0; i < 3; ++i) {
        NiPoint3_LoadBinary(p, src);
        p += 0xc;
    }
    Sub_141bfbb10* sub = *reinterpret_cast<Sub_141bfbb10**>(reinterpret_cast<uint8_t*>(src) + 0x398);
    uint64_t result = reinterpret_cast<uint64_t (*)(Sub_141bfbb10*, void*, uint32_t)>(sub->vtable[5])(sub, reinterpret_cast<uint8_t*>(self) + 0x30, 0xc);
    sub->unk08 += result;
}
}   // namespace f4m_141bfbb10
