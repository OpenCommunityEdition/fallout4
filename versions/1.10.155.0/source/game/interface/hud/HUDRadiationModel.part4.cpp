#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140aabd50
// ArrayPartitionRecursive<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:49
namespace f4m_140aabd60 {
// src: PC_PDB_2019 0x140aabd60

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

template <class T>
struct ArrayQuickSortFunctor {
	int operator()(const T& arLeft, const T& arRight) const
	{
		if (arRight >= arLeft)
			return 0;
		return 1;
	}
};

namespace BSTArrayInternal {
	inline void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize)
	{
		memcpy(apTemp, apFirst, aiSize);
		memcpy(apFirst, apSecond, aiSize);
		memcpy(apSecond, apTemp, aiSize);
	}
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
		}
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104> >(BSTArray<float, BSTSmallArrayHeapAllocator<104> >&, const ArrayQuickSortFunctor<float>&, unsigned int, unsigned int);
}   // namespace f4m_140aabd60

// @f4 0x140aabef0
// ArrayQuickSortRecursive<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:75
namespace f4m_140aabf00 {
class SortCompareA;

// src: reasoned name. A sorted array whose 32-bit count is at +0x70.
struct SortedArray70 {
    char unk00[0x70];
    uint32_t count;  // 70
};

uint32_t ArrayPartitionRecursive_f(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_f(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = ArrayPartitionRecursive_f(array, compare, low, high);
        if (pivot > 0) {
            ArrayQuickSortRecursive_f(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_140aabf00

// @f4 0x140aac5f0
// FindFirstGreaterEqualSorted<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104>,float>   bstarrayalg.inl:210
namespace f4m_140aac600 {
// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x140aac600
template <>
unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSTSmallArrayHeapAllocator<104>, float>(const BSTArray<float, BSTSmallArrayHeapAllocator<104>>& arArray, const float& arKey, const ArrayQuickSortFunctor<float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_140aac600

// @f4 0x140aacb10
// QuickSort<float,ArrayQuickSortFunctor<float>,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:99
namespace f4m_140aacb20 {
// Sorts the whole array with a_compare: partitions it once, then sorts the parts on either side of the pivot.

struct SortableArray
{
	uint32_t ArrayPartitionRecursive_f(void* a_compare, uint32_t a_low, uint32_t a_high);
	void ArrayQuickSortRecursive_f(void* a_compare, uint32_t a_low, uint32_t a_high);
	void QuickSort_2(void* a_compare);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint32_t size;   // 70
};

void SortableArray::QuickSort_2(void* a_compare)
{
	if (size > 1) {
		uint32_t high = size - 1;
		if (high) {
			uint32_t pivot = ArrayPartitionRecursive_f(a_compare, 0, high);
			if (pivot)
				ArrayQuickSortRecursive_f(a_compare, 0, pivot - 1);
			if (pivot < size - 1)
				ArrayQuickSortRecursive_f(a_compare, pivot + 1, high);
		}
	}
}
}   // namespace f4m_140aacb20

// @f4 0x140aacb90
// QuickSort<float,BSTSmallArrayHeapAllocator<104> >   bstarrayalg.inl:107
namespace f4m_140aacba0 {
struct Tag {};
struct Functor
{
  uint8_t value; // +0x0
};

uint32_t ArrayPartitionRecursive_f(uint32_t *array, uint64_t functor, uint32_t start, uint32_t end);
void ArrayQuickSortRecursive_f(int64_t array, uint64_t functor, uint32_t start, uint32_t end);

void QuickSort_f(int64_t arArray, Tag)
{
  Functor functor = {};
  uint32_t pivot;
  int last;

  if ((1 < *(uint32_t *)(arArray + 0x70)) && (last = *(uint32_t *)(arArray + 0x70) - 1, last != 0)) {
    pivot = ArrayPartitionRecursive_f((uint32_t *)(arArray), (uint64_t)&functor, 0, (uint32_t)last);
    if (pivot != 0) {
      ArrayQuickSortRecursive_f(arArray, (uint64_t)&functor, 0, pivot - 1);
    }
    if (pivot < *(int *)(arArray + 0x70) - 1U) {
      ArrayQuickSortRecursive_f(arArray, (uint64_t)&functor, pivot + 1, (uint32_t)last);
    }
  }
  return;
}
}   // namespace f4m_140aacba0

// @f4 0x140aacd80
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::BSTArray<float,BSTSmallArrayHeapAllocator<104> >   bstarray.inl:43
namespace f4m_140aacd90 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* BSTArray_ctor(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140aacd90

// @f4 0x140aad1e0
// BSTSmallArray<float,26>::BSTSmallArray<float,26>   bstsmallarray.inl:129
namespace f4m_140aad1f0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray68* BSTSmallArray_ctor(SmallArray68* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140aad1f0

// @f4 0x140aad610
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::~BSTArray<float,BSTSmallArrayHeapAllocator<104> >   bstarray.inl:155
namespace f4m_140aad620 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArrayNoDtor68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_dtor(SmallArrayNoDtor68* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_140aad620

// @f4 0x140aae180
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::`scalar deleting destructor'
namespace f4m_140aae190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae190

// @f4 0x140aae1d0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::`scalar deleting destructor'
namespace f4m_140aae1e0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140aae1e0 {
    const void* const* vftable;

    EventSink140aae1e0* BSTArrayAllocatorFunctor_scalar_deleting_destructor_2(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140aae1e0* EventSink140aae1e0::BSTArrayAllocatorFunctor_scalar_deleting_destructor_2(uint32_t flags)
{
    vftable = DAT_142c496c8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140aae1e0

// @f4 0x140aae5e0
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::Add   bstarray.inl:584
namespace f4m_140aae5f0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140aae5f0 {
    BSTSmallArrayHeapAllocator<0x68> allocator;  // 00
    BSTArrayBase base;                        // 70

    uint32_t BSTArray_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140aae5f0::BSTArray_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140aae5f0

// @f4 0x140aae7b0
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::AddUninitialized   bstarray.inl:731
namespace f4m_140aae7c0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x4-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(SmallArray68* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x4);
}
}   // namespace f4m_140aae7c0

// @f4 0x140aae8b0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::Allocate   bstarray.h:838
namespace f4m_140aae8c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 104); }
}   // namespace f4m_140aae8c0

// @f4 0x140aae8c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::Allocate   bstarray.h:838
namespace f4m_140aae8d0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_2(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 128); }
}   // namespace f4m_140aae8d0

// @f4 0x140aae8d0
// BSTSmallArrayHeapAllocator<104>::Allocate   bstsmallarray.inl:36
namespace f4m_140aae8e0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x68);
}
}   // namespace f4m_140aae8e0

// @f4 0x140aae8e0
// BSTSmallArrayHeapAllocator<128>::Allocate   bstsmallarray.inl:36
namespace f4m_140aae8f0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x80);
}
}   // namespace f4m_140aae8f0

// @f4 0x140aae8f0
// FixedLengthMemoryManagementPol<char,22>::Allocate   bsstring.h:933
namespace f4m_140aae900 {
// src: reasoned name. Hands the value back and returns 0x16.
uint32_t FixedLengthMemoryManagementPol_Allocate(void* value, void* unused, void** result)
{
    *result = value;
    return 0x16;
}
}   // namespace f4m_140aae900

// @f4 0x140aaeb80
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::Clear   bstarray.inl:1188
namespace f4m_140aaeb90 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear(SmallArray68* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_140aaeb90

// @f4 0x140aaee20
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::Deallocate   bstarray.h:847
namespace f4m_140aaee30 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_140aaee30

// @f4 0x140aaee30
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::Deallocate   bstarray.h:847
namespace f4m_140aaee40 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate_2(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_140aaee40

// @f4 0x140aaee40
// BSTSmallArrayHeapAllocator<104>::Deallocate   bstsmallarray.inl:59
namespace f4m_140aaee50 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140aaee50

// @f4 0x140aaee50
// FixedLengthMemoryManagementPol<char,22>::Deallocate   bsstring.h:939
namespace f4m_140aaee60 {
// mov qword ptr [rdx], 0. // src: reasoned name

void FixedLengthMemoryManagementPol_Deallocate(void* self, void* a2, void* a3, void* a4)
{
    *(unsigned long long*)((char*)a2 + 0) = 0;
}
}   // namespace f4m_140aaee60

// @f4 0x140aaee80
// BSTArray<float,BSTSmallArrayHeapAllocator<104> >::DestructItems   bstarray.inl:1452
namespace f4m_140aaee90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140aaee90

// @f4 0x140aafe00
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104> >::Reallocate   bstarray.h:844
namespace f4m_140aafe10 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x68-byte elements.
void BSTArrayAllocatorFunctor_Reallocate(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x68);
}
}   // namespace f4m_140aafe10

// @f4 0x140aafe30
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> >::Reallocate   bstarray.h:844
namespace f4m_140aafe40 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x80-byte elements.
void BSTArrayAllocatorFunctor_Reallocate_2(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x80);
}
}   // namespace f4m_140aafe40

// @f4 0x140aafe60
// BSTSmallArrayHeapAllocator<104>::Reallocate   bstsmallarray.inl:50
namespace f4m_140aafe70 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x68-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x68);
}
}   // namespace f4m_140aafe70

// @f4 0x140aafe90
// BSTSmallArrayHeapAllocator<128>::Reallocate   bstsmallarray.inl:50
namespace f4m_140aafea0 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x80-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate_2(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x80);
}
}   // namespace f4m_140aafea0

// @f4 0x140ab07b0
// BSStringT<char,22,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140ab07c0 {
void BSStringT_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140ab1220.
void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    BSStringT_VSPrintF(target, format, arguments);
}
}   // namespace f4m_140ab07c0

// @f4 0x140ab07e0
// BSStringT<char,22,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140ab07f0 {
struct _140ab07f0_StaticString {
    char buf[0x16];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140ab07f0(const char* src, size_t maxLen);
};


bool _140ab07f0_StaticString::Set_140ab07f0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x16;
        if (maxLen > 0x16) {
            maxLen = 0x16;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140ab07f0

// @f4 0x140ab1210
// BSStringT<char,22,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140ab1220 {
struct FixedString_140ab1220 {
    uint64_t b000;
    uint64_t b008;
    uint32_t b010;
    uint8_t b014;
    uint8_t b015;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_140ab1220::BSStringT_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 22;
        if (needed > 22) {
            needed = 22;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_140ab1220
