#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141748020
// hkArray<hkbNode *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141748030 {
class hkbNode;

class hkMemoryAllocator
{
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

// hkContainerHeapAllocator::s_alloc
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkTypeIsPod
{
};

struct hkTypeIsClass
{
};

template <typename T>
struct hkIsPodType
{
    typedef hkTypeIsPod type;
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(T const& e);
};

// src: PC_PDB_2019 0x141748030
template <>
void hkArray<hkbNode*, hkContainerHeapAllocator>::pushBack(hkbNode* const& e)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbNode*));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, e, hkIsPodType<hkbNode*>::type());
    m_size++;
}
}   // namespace f4m_141748030

// @f4 0x1417480e0
// hkArray<hkRefPtr<hkbNodeInternalStateInfo>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417480f0 {
// src: PC_PDB_2019 0x1417480f0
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

class hkbNodeInternalStateInfo : public hkReferencedObject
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

// src: PC_PDB_2019 0x1417480f0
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

template class hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>;
}   // namespace f4m_1417480f0

// @f4 0x1417481c0
// hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>::remove   hkpointermap.h:209
namespace f4m_1417481d0 {
void hkMapBase_remove(void*, void*);

void* hkPointerMap_remove(void* apArg1, void* apArg2)
{
    hkMapBase_remove(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417481d0

// @f4 0x1417483c0
// hkRefPtr<hkbVariableValueSet>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1417483d0 {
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

struct Obj_1417483d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417483d0
template <>
void hkRefPtr<Obj_1417483d0>::setAndDontIncrementRefCount(Obj_1417483d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417483d0
