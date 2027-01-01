#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ce8930
// ListChildren   bgssaveloadglobalfunc.cpp:19
namespace f4m_140ce8940 {
extern "C" void BSStringT_op_add(void* self, const char* str);
extern "C" const char* BSFixedString_QString(void* self);
extern "C" const char DAT_142d37534;
extern "C" const char DAT_142c55330;

struct Cls_140ce8940 {
    void* data;
    uint32_t size;
};

struct Src_140ce8940 {
    uint8_t unk00[0x128];
    void** items;
    uint8_t unk130[4];
    uint16_t count;
};

extern "C" Cls_140ce8940* ListChildren_f(Cls_140ce8940* self, void* arg)
{
    self->data = nullptr;
    self->size = 0;
    void** vtbl = *reinterpret_cast<void***>(arg);
    Src_140ce8940* src = reinterpret_cast<Src_140ce8940*>(
        reinterpret_cast<void*(*)(void*)>(vtbl[4])(arg));
    if (src != nullptr && 0 < src->count) {
        uint32_t i = 0;
        do {
            void* item = src->items[i];
            if (item != nullptr) {
                BSStringT_op_add(self, &DAT_142d37534);
                const char* s = BSFixedString_QString(reinterpret_cast<uint8_t*>(item) + 0x10);
                BSStringT_op_add(self, s);
                BSStringT_op_add(self, &DAT_142c55330);
            }
            ++i;
        } while (i < src->count);
    }
    return self;
}
}   // namespace f4m_140ce8940
