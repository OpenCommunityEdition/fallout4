#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424e9500
// BSPathingStream::Trait<BSTArray<BSFixedString,BSScrapArrayAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_1424e9510 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);

struct Cls_1424e9510 {
    void** vtable;
};

struct Cls_1424e9510_arg {
    uint8_t unk00[8];
    void** data;
};

extern "C" bool BSPathingStream_Trait_Read(Cls_1424e9510* self, Cls_1424e9510_arg* arg)
{
    uint32_t count;
    reinterpret_cast<void(*)(Cls_1424e9510*, uint32_t*)>(self->vtable[4])(self, &count);
    BSTArray_SetSize(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            void** vtbl = self->vtable;
            reinterpret_cast<void(*)(Cls_1424e9510*, void**)>(vtbl[0])(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424e9510
