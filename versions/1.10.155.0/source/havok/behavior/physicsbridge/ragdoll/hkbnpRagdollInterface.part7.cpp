#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x141738850
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::~hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141738860 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141738860
