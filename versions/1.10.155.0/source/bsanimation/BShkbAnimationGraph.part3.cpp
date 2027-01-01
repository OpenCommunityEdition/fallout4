#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include <windows.h>
#include <stdint.h>
#include <algorithm>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "MemoryManager.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <locale.h>

// @f4 0x141638130
// hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>::~hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141638140 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141638140
