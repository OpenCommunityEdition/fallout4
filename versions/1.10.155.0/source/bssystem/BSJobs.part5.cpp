#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141b516b0
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Add<unsigned int>   bstarray.inl:629
namespace f4m_141b516c0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned __int64)((unsigned int)auiArg1);
	}
	}
	return r0;
}
}   // namespace f4m_141b516c0

// @f4 0x141b52ba0
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b52bb0 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTAtomicValueInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTAtomicValue<__int64>) */);
}
}   // namespace f4m_141b52bb0
