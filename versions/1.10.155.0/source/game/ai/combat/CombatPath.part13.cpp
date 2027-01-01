#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <float.h>

// @f4 0x1411e0640
// BSPathingStreamRead::Read<BSPathingGoal>   bspathingstream.h:122
namespace f4m_1411e0650 {
// src: reasoned name

void BSPathingGoal_Read(void*, void*);

bool BSPathingStreamRead_Read(char* rcx, char* rdx)
{
    BSPathingGoal_Read(rdx, rcx);
    return 1;
}
}   // namespace f4m_1411e0650

// @f4 0x1411e0890
// BSPathingStreamWrite::Write<BSPathingGoal>   bspathingstream.h:215
namespace f4m_1411e08a0 {
// src: reasoned name

void BSPathingGoal_Write(void*, void*);

bool BSPathingStreamWrite_Write(char* rcx, char* rdx)
{
    BSPathingGoal_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_1411e08a0

// @f4 0x1411e1740
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411e1750 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSWorldLocationFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411e1750

// @f4 0x1411e1970
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411e1980 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1411e1980

// @f4 0x1411e2550
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411e2560 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_2(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSTTupleBGSWorldLocationFloatArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_2(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_2(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411e2560

// @f4 0x1411e27a0
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1411e27b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1411e27b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin_2(Source_1411e27b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1411e27b0

// @f4 0x1411e27c0
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::begin   bstarray.inl:276
namespace f4m_1411e27d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* BSTArray_begin_3(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace f4m_1411e27d0

// @f4 0x1411e2810
// BSTArray<BSTTuple<BGSWorldLocation,float>,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1411e2820 {
uint64_t BSTArray_end_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) << 5) + value2);
    return arg2;
}
}   // namespace f4m_1411e2820

// @f4 0x1411e2830
// BSTArray<BSPathingGoal,BSScrapArrayAllocator>::end   bstarray.inl:297
namespace f4m_1411e2840 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned int u18;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* BSTArray_end_3(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u18)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = (((unsigned __int64)apThis->u18 * 5) << 4) + apThis->u8;
	return apArg1;
}
}   // namespace f4m_1411e2840
