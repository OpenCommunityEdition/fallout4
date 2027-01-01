#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <cstdint>

// @f4 0x1416e5370
// hkArrayUtil::destruct<hknpBody>   hkarrayutil.inl:61
namespace f4m_1416e5380 {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_3()
{
}
}   // namespace f4m_1416e5380

// @f4 0x1416e56d0
// hkArray<hknpBody,hkContainerHeapAllocator>::~hkArray<hknpBody,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1416e56e0 {
struct _1416e56e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1416e56e0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1416e56e0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1416e56e0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1416e56e0

// @f4 0x1416e58f0
// hkArrayBase<hknpBody>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1416e5900 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_3(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_3(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1416e5900

// @f4 0x1416e5c40
// hkArray<hknpBody,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1416e5c50 {
struct _1416e5c50_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1416e5c50_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1416e5c50_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1416e5c50_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1416e5c50
