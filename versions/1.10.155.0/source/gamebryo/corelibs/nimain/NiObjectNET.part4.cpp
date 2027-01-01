#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include <stddef.h>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x141b976e0
// NiObjectNET::IsEqual   niobjectnet.cpp:432
namespace f4m_141b976f0 {
extern "C" bool NiObject_IsEqual(void* self, void* other);
extern "C" int NiTimeController_ItemsInList(void* self);

struct Cls_141b976f0 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
};

extern "C" bool NiObjectNET_IsEqual(Cls_141b976f0* self, Cls_141b976f0* other)
{
    if (!NiObject_IsEqual(self, other)) {
        return false;
    }
    if (self->unk10 != other->unk10) {
        return false;
    }
    void* rbx = self->unk18;
    void* rdi = other->unk18;
    int ebp;
    if (rbx != nullptr) {
        ebp = NiTimeController_ItemsInList(rbx);
    } else {
        ebp = 0;
    }
    int esi;
    if (rdi != nullptr) {
        esi = NiTimeController_ItemsInList(rdi);
    } else {
        esi = 0;
    }
    if (ebp != esi) {
        return false;
    }
    while (rbx != nullptr && rdi != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[0x1f])(rbx, rdi);
        if (!r) {
            return false;
        }
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x40);
        rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x40);
    }
    return true;
}
}   // namespace f4m_141b976f0
