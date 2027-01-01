#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14176ad30
// hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations,hkContainerHeapAllocator>::~hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperation   hkmap.h:232
namespace f4m_14176ad40 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_14176ad40

// @f4 0x14176add0
// hknpPairCollisionFilter::~hknpPairCollisionFilter
namespace f4m_14176ade0 {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The Havok base object.  src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject : public hkBaseObject {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

struct HavokMemberArray {
    uint64_t unk00;
    uint64_t unk08;
};

void hkMapBase_clearAndDeallocate(HavokMemberArray* array, hkMemoryAllocator* allocator);
void hkMapBase_dtor(HavokMemberArray* array);

// A Havok object holding a referenced child and an array.
class HavokHolder : public hkBaseObject {
public:
    void hknpPairCollisionFilter_dtor();

    uint64_t unk08;
    uint64_t unk10;
    HavokMemberArray array;
    hkReferencedObject* child;
};

// Releases the child and the array, then runs the base destructor.
void HavokHolder::hknpPairCollisionFilter_dtor() {
    if (child) {
        child->removeReference();
    }
    child = 0;
    hkMapBase_clearAndDeallocate(&array, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&array);
    this->hkBaseObject::~hkBaseObject();
}
}   // namespace f4m_14176ade0
