#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418b8960
// hkArrayBase<hkRefPtr<hkaSkeletonMapper const > >::_pushBack   hkarray.inl:274
namespace f4m_1418b8970 {
// Polymorphic root of the Havok object hierarchy. // src: PDB 1.10.155
struct hkBaseObject {
	virtual ~hkBaseObject() {}
	virtual void __first_virtual_table_function__() {}
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the
// allocation size in its high word and the reference count in its low word;
// a zero size disables reference counting. // src: PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
	virtual const void* GetClassType() const { return nullptr; }
	virtual void DeleteThisReferencedObject() const {}
	union {
		volatile long m_memSizeAndRefCount;
		struct {
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

// Skeleton mapper (Havok Animation). // src: PDB 1.10.155
struct hkaSkeletonMapper : hkReferencedObject {
};

// Owned pointer that takes part in the reference count. // src: PDB 1.10.155
struct hkRefPtr_hkaSkeletonMapper_const {
	hkaSkeletonMapper* m_pntr;
};

// Havok growable array of hkRefPtr<hkaSkeletonMapper const>. // src: PDB 1.10.155
struct hkArrayBase_hkRefPtr_hkaSkeletonMapper_const {
	hkRefPtr_hkaSkeletonMapper_const* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Allocator interface. // src: PDB 1.10.155
struct hkMemoryAllocator {
	virtual ~hkMemoryAllocator() {}
};

// Reserve more capacity in the array. // src: PDB 1.10.155
void __fastcall hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, const void** ppData, uint32_t elementSize);

// Append a reference-counted pointer to the array, growing if necessary and
// atomically incrementing the reference count. // src: PC_PDB_2019 0x1418b8970
void __fastcall hkArrayBase_pushBack(
	hkArrayBase_hkRefPtr_hkaSkeletonMapper_const* arArray,
	hkMemoryAllocator* alloc,
	hkRefPtr_hkaSkeletonMapper_const const* t)
{
	if (arArray->m_size == (arArray->m_capacityAndFlags & 0x3fffffff))
	{
		hkArrayUtil_reserveMore(alloc, (const void**)&arArray->m_data, 8);
	}

	hkRefPtr_hkaSkeletonMapper_const* dest = &arArray->m_data[arArray->m_size];
	if (dest != nullptr)
	{
		hkaSkeletonMapper* p = t->m_pntr;
		if (p != nullptr && p->m_memSize != 0)
		{
			long previous;
			long updated;
			do
			{
				previous = p->m_memSizeAndRefCount;
				updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
			} while (_InterlockedCompareExchange(&p->m_memSizeAndRefCount, updated, previous) != previous);
		}
		dest->m_pntr = t->m_pntr;
	}
	++arArray->m_size;
}
}   // namespace f4m_1418b8970

// @f4 0x1418b8a50
// hkStringMap<hkbBehaviorGraph *,hkContainerHeapAllocator>::hasKey   hkstringmap.h:75
namespace f4m_1418b8a60 {
extern uint64_t hkCachedHashMap_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_hasKey_2(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkCachedHashMap_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1418b8a60

// @f4 0x1418b8ac0
// hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418b8ad0 {
// src: PC_PDB_2019 0x1418b8ad0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void addReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old + 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
				break;
		}
	}
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed_1418b8ad0 : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1418b8ad0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArray<hkRefPtr<Unnamed_1418b8ad0>, hkContainerHeapAllocator>;
}   // namespace f4m_1418b8ad0

// @f4 0x1418b8b80
// hkRefPtr<hkbAssetBundle>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1418b8b90 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1418b8b90 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1418b8b90
template <>
void hkRefPtr<Obj_1418b8b90>::setAndDontIncrementRefCount(Obj_1418b8b90* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418b8b90
