#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <cstdint>
#include <stdint.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <memory>

// @f4 0x140b10550
// Inventory3DManager::ClearInterface3DRenderer   inventory3dmanager.h:154
namespace f4m_140b10560 {
// The object whose field at +0xc0 is assigned.  src: reasoned name
struct Owner {
    char pad00[0xc0];
    char fieldC0;   // +0xc0
};

// The static fixed string storage and its guard.  src: reasoned name
extern "C" char DAT_1458d4170[];
extern "C" int DAT_1458d4178;

// The empty string literal and the destructor registration.  src: reasoned name
extern "C" char DAT_142c4bb83[];
extern "C" char QEmptyString_2_destroy_empty[];

void BSFixedString_ctor(void* string, const char* text);
void atexit_f(void* destructor);
void BSFixedString_op_assign(void* destination, void* source);

// Assigns the shared static name to the owner's field.  src: reasoned name
void Inventory3DManager_ClearInterface3DRenderer(Owner* self)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign(&self->fieldC0, DAT_1458d4170);
}
}   // namespace f4m_140b10560
