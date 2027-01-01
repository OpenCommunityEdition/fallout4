#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1417597e0
// hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>::~hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417597f0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417597f0
