#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdlib.h>
#include <windows.h>
#include <emmintrin.h>
#include <memory>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <stddef.h>

// @f4 0x142765140
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSScript::Variable,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTable   bstscattertable.h:1406
namespace f4m_142765150 {
extern "C" void BSFixedString_op_assign(void* self, void* ptr);
extern "C" void BSScript_Variable_Assign(void* self, void* ptr);

extern "C" void BSTScatterTableBase_GetAtImpl_6(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        BSFixedString_op_assign(r8, ptr);
        BSScript_Variable_Assign(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_142765150
