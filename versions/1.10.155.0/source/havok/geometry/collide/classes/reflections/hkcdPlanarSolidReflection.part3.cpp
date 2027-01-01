#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9c40
// hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator>::~hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141de9c50 {
class hkcdPlanarSolid
{
public:
	struct Node
	{
		uint8_t raw[0x1C];
	};
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141de9c50
template <>
hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::~hkArray()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_141de9c50

// @f4 0x141de9e50
// hkArrayBase<hkcdPlanarSolid::Node>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141de9e60 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x141de9e60 (void hkArrayBase<struct hkcdPlanarSolid::Node>::_clearAndDeallocate(class hkMemoryAllocator &))

class hkcdPlanarSolid
{
public:
    struct Node
    {
        uint8_t unknown000[0x1c];
    };
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkcdPlanarSolid::Node>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141de9e60

// @f4 0x141de9ec0
// hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141de9ed0 {
// src: PC_PDB_2019 0x141de9ed0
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

namespace hkcdPlanarSolid
{
	struct Node
	{
		char m_pad[28];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de9ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141de9ed0
