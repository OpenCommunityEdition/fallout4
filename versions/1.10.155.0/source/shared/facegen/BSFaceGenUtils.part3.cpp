#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <vector>
#include <stddef.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdexcept>

// @f4 0x14068ded0
// BSFaceGenUtils::RemoveHairHighlight   bsfacegenutils.cpp:2740
namespace f4m_14068dee0 {
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char bted_f[];

void BSFaceGenUtils_RemoveHairHighlight(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
        if (!(value141 == 0)) {
            const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value141 + 0x30);
            if (!((value261 & 2) <= 0)) {
                NiObjectNET_RemoveExtraData(arg1, reinterpret_cast<uintptr_t>(bted_f));
                *reinterpret_cast<uint32_t*>(value141 + 0x2c) = 0x7fffffff;
            }
        }
    }
}
}   // namespace f4m_14068dee0
