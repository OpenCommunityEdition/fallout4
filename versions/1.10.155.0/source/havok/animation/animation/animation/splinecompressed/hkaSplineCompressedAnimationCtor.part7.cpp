#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141eca360
// hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::~hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141eca370 {
// src: PC_PDB_2019 0x141eca370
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

struct Elem_141eca370
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca370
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

template void hkArray<Elem_141eca370, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141eca370

// @f4 0x141eca4b0
// hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141eca4c0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
    public:
        int unk00;
        int unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
        int unk18;
    };
};

// src: PC_PDB_2019 0x141eca4c0
template <>
void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSplineCompressedAnimation::TrackCompressionParams>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141eca4c0

// @f4 0x141eca510
// hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_pushBack   hkarray.inl:274
namespace f4m_141eca520 {
struct Object_141eca520
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca520
{
    Object_141eca520* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray_141eca520* array, int itemSize);

void hkArrayBase_pushBack(EntryArray_141eca520* array, void* lock, const Object_141eca520* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x1c);

    Object_141eca520* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_141eca520

// @f4 0x141eca600
// hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141eca610 {
// src: PC_PDB_2019 0x141eca610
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

struct Elem_141eca610
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca610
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

template void hkArray<Elem_141eca610, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141eca610

// @f4 0x141eca670
// hkArray<hkaSplineCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141eca680 {
struct EntryArray_141eca520;
class Object_141ecc360;

struct Object_141eca680
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca680
{
    Object_141eca680* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_141eca520*,int);

void hkArray_pushBack(EntryArray_141eca680* array, const Object_141eca680* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_141eca520*)array, 0x1c);

    Object_141eca680* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141eca680
