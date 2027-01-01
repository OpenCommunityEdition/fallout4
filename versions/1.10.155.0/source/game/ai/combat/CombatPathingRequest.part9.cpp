#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSPathingLocation.h"
#include <float.h>

// @f4 0x1411f1d80
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocati   bstarray.inl:43
namespace f4m_1411f1d90 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1d90

// @f4 0x1411f1da0
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1db0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1db0

// @f4 0x1411f1dc0
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1dd0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1dd0

// @f4 0x1411f1de0
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1df0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1df0

// @f4 0x1411f2530
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocat   bstarray.inl:155
namespace f4m_1411f2540 {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f2540

// @f4 0x1411f2570
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f2580 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f2580

// @f4 0x1411f25b0
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f25c0 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeHandleArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f25c0

// @f4 0x1411f25f0
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f2600 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct HeapArray
{
    ArrayStorage storage;
    uint32_t count;

    void BSTArray_dtor_5();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void HeapArray::BSTArray_dtor_5()
{
    if (storage.data)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(&storage);
}
}   // namespace f4m_1411f2600

// @f4 0x1411f45a0
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f45b0 {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f45b0

// @f4 0x1411f45d0
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f45e0 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f45e0

// @f4 0x1411f4600
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f4610 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeHandleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4610

// @f4 0x1411f4630
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f4640 {
struct BSNavmeshTriLocation;  // BSNavmeshTriLocation

// BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4640

// @f4 0x1411f5430
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5440 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1411f5440

// @f4 0x1411f5440
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5450 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1411f5450

// @f4 0x1411f5450
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5460 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_1411f5460

// @f4 0x1411f5460
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5470 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_1411f5470
