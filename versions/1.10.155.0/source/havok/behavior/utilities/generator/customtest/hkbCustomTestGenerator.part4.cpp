#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f4b670
// hkArrayUtil::constructWithArray<hkbCustomTestGeneratorNestedTypesBase>   hkarrayutil.inl:52
namespace f4m_141f4b680 {
void hkbCustomTestGeneratorNestedTypesBase_ctor_2(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hkbCustomTestGeneratorNestedTypesBase_ctor_2(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x2c0;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141f4b680

// @f4 0x141f4b790
// hkArrayUtil::destruct<hkbCustomTestGeneratorNestedTypesBase>   hkarrayutil.inl:66
namespace f4m_141f4b7a0 {
struct Element_141f4b7a0 {
    virtual void unk00(int flags);
    char unk08[0x2c0 - 8];
};

void hkArrayUtil_destruct(Element_141f4b7a0* elements, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        elements[index].unk00(0);
    }
}
}   // namespace f4m_141f4b7a0

// @f4 0x141f4c080
// hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>::~hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f4c090 {
// src: PC_PDB_2019 0x141f4c090
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem_141f4c090
{
	virtual ~Elem_141f4c090();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut_141f4c090
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f4c090();
};

// src: PC_PDB_2019 0x141f4c090
template <typename T, typename A>
hkArrayOut_141f4c090<T, A>::~hkArrayOut_141f4c090()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141f4c090<Elem_141f4c090, hkContainerHeapAllocator>::~hkArrayOut_141f4c090();
}   // namespace f4m_141f4c090

// @f4 0x141f4f760
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f4f770 {
// src: PC_PDB_2019 0x141f4f770
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem_141f4f770
{
	virtual ~Elem_141f4f770();

	char m_pad[696];
};

template <typename T>
class hkArrayBase_141f4f770
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f4f770
template <typename T>
void hkArrayBase_141f4f770<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_141f4f770<Elem_141f4f770>;
}   // namespace f4m_141f4f770

// @f4 0x141f4f9b0
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::_reserve   hkarray.inl:76
namespace f4m_141f4f9c0 {
struct HashSlot_141f48980;
struct HashTable_141f48980;

struct HashSlot_141f4f9c0
{
    uint32_t value;
};

struct HashTable_141f4f9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f48980*,void*,HashTable_141f48980*,int,int);

HashSlot_141f4f9c0* hkArrayBase_reserve(HashTable_141f4f9c0* table, HashSlot_141f4f9c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f48980*)slot, key, (HashTable_141f48980*)table, capacity, 0x2C0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f4f9c0

// @f4 0x141f4fab0
// hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear   hkarray.inl:90
namespace f4m_141f4fac0 {
struct hkbCustomTestGeneratorNestedTypesBase
{
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad08[0x2b8];
};

template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f4fac0
template <>
void hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::clear()
{
    hkbCustomTestGeneratorNestedTypesBase* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkbCustomTestGeneratorNestedTypesBase();
    m_size = 0;
}
}   // namespace f4m_141f4fac0

// @f4 0x141f4fce0
// hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f4fcf0 {
// src: PC_PDB_2019 0x141f4fcf0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem_141f4fcf0
{
	virtual ~Elem_141f4fcf0();

	char m_pad[696];
};

template <typename T, typename A>
class hkArrayOut_141f4fcf0
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_141f4fcf0();
};

// src: PC_PDB_2019 0x141f4fcf0
template <typename T, typename A>
hkArrayOut_141f4fcf0<T, A>::~hkArrayOut_141f4fcf0()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut_141f4fcf0<Elem_141f4fcf0, hkContainerHeapAllocator>::~hkArrayOut_141f4fcf0();
}   // namespace f4m_141f4fcf0
