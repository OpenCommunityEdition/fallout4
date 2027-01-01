#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"

// @f4 0x141dd4f70
// BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::AddConstraintImmediateCmd,BSTAlignedHeapArrayAllocator<16>::   bstarray.inl:43
namespace f4m_141dd4f80 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd4f80

// @f4 0x141dd4f90
// BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Al   bstarray.inl:43
namespace f4m_141dd4fa0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd4fa0

// @f4 0x141dd4fb0
// BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd4fc0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd4fc0

// @f4 0x141dd5040
// bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds
namespace f4m_141dd5050 {
// The allocator base is not declared in the shared headers yet; declare the layout
// needed to construct the three deferred-command arrays.
// src: PC_PDB_2019 0x141dd5050
struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase();
    char data[0x10];
};

void BSTArrayBase_ctor(BSTArrayBase*);

struct bhkCharRigidBodyManager {
    struct ThreadLocalCharRBDeferredCmds {
        ThreadLocalCharRBDeferredCmds();

        struct ArrayStorage {
            BSTAlignedHeapArrayAllocatorBase allocator;
            BSTArrayBase array;
            char padding[4];
            ArrayStorage() { BSTArrayBase_ctor(&array); }
        };

        ArrayStorage setCharRBLinVelCmdA;
        ArrayStorage addConstraintImmCmdA;
        ArrayStorage handleBumpedCharacterCmdA;
    };
};

// src: PC_PDB_2019 0x141dd5050
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds() {}
}   // namespace f4m_141dd5050

// @f4 0x141dd5260
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141dd5270 {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi_141dd5270 {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_141dd5270

extern "C" void BSTArray_ConstructDefaultItems(bst_cdi_141dd5270::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_141dd5270;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_141dd5270

// @f4 0x141dd5ab0
// BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_141dd5ac0 {
struct Element_FUN_141d78870
{
    ~Element_FUN_141d78870() throw();
    char pad[0x48];
};

struct Array_141dd5ac0 : BSTArrayHeapAllocator
{
    BSTArrayBase base;                  // 0x10

    bool BSTArray_SetSize(uint32_t newSize);
};

bool BSTAlignedHeapArrayAllocatorBase_Allocate(Array_141dd5ac0* self, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(Array_141dd5ac0* self, uint8_t alignment, uint32_t count, uint32_t oldCount,
                   uint32_t a, uint32_t b, uint32_t itemSize);
void BSTArray_ConstructDefaultItems(Array_141dd5ac0* self, uint32_t first, uint32_t count);
void BSTArray_DestructItems(Array_141dd5ac0* self, uint32_t first, uint32_t count);

bool Array_141dd5ac0::BSTArray_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        Element_FUN_141d78870* e = (Element_FUN_141d78870*)data;
        if (e)
        {
            uint32_t n = base.size;
            for (uint32_t i = 0; i < n; ++i)
                e[i].~Element_FUN_141d78870();
            base.size = 0;
        }
    }
    else if (newSize == base.size)
    {
        result = true;
    }
    else
    {
        if (newSize > capacity)
        {
            if (capacity == 0)
                result = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, newSize, 0x48);
            else
                result = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, newSize, base.size, 0, 0, 0x48);
            if (result)
                BSTArray_ConstructDefaultItems(this, base.size, newSize - base.size);
        }
        else if (newSize < base.size)
            BSTArray_DestructItems(this, newSize, base.size - newSize);
        else
            BSTArray_ConstructDefaultItems(this, base.size, newSize - base.size);
    }
    if (result)
        base.size = newSize;
    return result;
}
}   // namespace f4m_141dd5ac0
