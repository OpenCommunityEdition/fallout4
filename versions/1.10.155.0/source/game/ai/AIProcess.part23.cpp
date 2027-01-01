#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140e336f0
// BSScrapArray<ObjectstoAcquire>::~BSScrapArray<ObjectstoAcquire>
namespace f4m_140e33700 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140e33700
