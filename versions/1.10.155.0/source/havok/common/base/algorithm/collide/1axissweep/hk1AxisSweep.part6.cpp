#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141985e90
// hkArrayBase<hkKeyPair>::_expandOne   hkarray.inl:361
namespace f4m_141985ea0 {
// src: PC_PDB_2019 0x141985ea0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkKeyPair
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141985ea0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkKeyPair>;
}   // namespace f4m_141985ea0

// @f4 0x141985fa0
// hkArray<hkKeyPair,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141985fb0 {
struct QwordArray_141985fb0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_141985fb0* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_141985fb0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141985fb0
