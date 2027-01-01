#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>
#include "Setting.h"

// @f4 0x140666550
// PipboyStatusDataUtils::GetMinigameHolotapeFormIDs   menugamesettings.cpp:1178
namespace f4m_140666560 {
struct TESForm {
    char baseFields[0x14];
    uint32_t formID;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);
extern uint32_t DAT_14372e298;
extern TESForm *DAT_1459de318, *DAT_1459de350, *DAT_1459de388;
extern TESForm *DAT_1459de3c0, *DAT_1459de3f8, *DAT_1459de430;

struct FormIDArray : BSScrapArrayAllocator, BSTArrayBase {
    void Reserve(uint32_t wanted) {
        if (wanted > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
            BSTArrayBase_SetAllocSize(this, allocator, capacity, wanted, sizeof(uint32_t));
        }
    }

    void Append(const TESForm* form) {
        uint32_t id = form ? form->formID : 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(id));
        new (static_cast<uint32_t*>(data) + index) uint32_t(id);
    }
};

// src: reasoned from reserving space and collecting the IDs of six global forms.
void AppendGlobalFormIDs(FormIDArray& ids) {
    ids.Reserve(ids.size + DAT_14372e298);
    ids.Append(DAT_1459de318);
    ids.Append(DAT_1459de350);
    ids.Append(DAT_1459de388);
    ids.Append(DAT_1459de3c0);
    ids.Append(DAT_1459de3f8);
    ids.Append(DAT_1459de430);
}
}   // namespace f4m_140666560
