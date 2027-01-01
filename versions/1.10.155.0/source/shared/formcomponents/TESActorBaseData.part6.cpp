#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include <stdlib.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14014bd80
// NiTMapBase<DFALL<NiTMapItem<TESForm *,bool> >,TESForm *,bool>::GetAt   nitmapbase.inl:148
namespace f4m_14014bd90 {
struct Cls_14014bd90 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_GetAt(Cls_14014bd90* self, void* key, uint8_t* out)
{
    uint32_t hash = reinterpret_cast<uint32_t(*)(Cls_14014bd90*)>(self->vtable[1])(self);
    void* node = self->buckets[hash];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls_14014bd90*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *out = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_14014bd90
