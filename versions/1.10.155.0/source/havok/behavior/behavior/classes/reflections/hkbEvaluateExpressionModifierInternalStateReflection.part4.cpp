#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2360
// hkArrayUtil::destruct<hkbEvaluateExpressionModifier::InternalExpressionData>   hkarrayutil.inl:66
namespace f4m_141de2370 {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct() {
}
}   // namespace f4m_141de2370

// @f4 0x141de2370
// hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>::hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de2380 {
struct Obj_141de2380
{
    void* hkArray_ctor();
};

void* Obj_141de2380::hkArray_ctor()
{
    return this;
}
}   // namespace f4m_141de2380

// @f4 0x141de2380
// hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>   hkarray.h:291
namespace f4m_141de2390 {
struct Obj_141de2390
{
    void* hkArrayBase_ctor();
};

void* Obj_141de2390::hkArrayBase_ctor()
{
    return this;
}
}   // namespace f4m_141de2390

// @f4 0x141de23a0
// hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>::~hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141de23b0 {
// src: PC_PDB_2019 0x141de23b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

namespace hkbEvaluateExpressionModifier
{
	class InternalExpressionData;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de23b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141de23b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141de23b0

// @f4 0x141de2410
// hkbEvaluateExpressionModifierInternalState::~hkbEvaluateExpressionModifierInternalState
namespace f4m_141de2420 {
class Object_141de0800;

class Allocator_141de2420 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;

struct HalfBuffer_141de2420 {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t field18;
    int32_t count;
};

void hkbEvaluateExpressionModifierInternalState_dtor(HalfBuffer_141de2420* buffer)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141de2420* allocator = reinterpret_cast<Allocator_141de2420*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&DAT_142c4a7c0);
}
}   // namespace f4m_141de2420

// @f4 0x141de2480
// hkbEvaluateExpressionModifierInternalState::operator delete   hkbevaluateexpressionmodifierinternalstate.h:24
namespace f4m_141de2490 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbEvaluateExpressionModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de2490

// @f4 0x141de2570
// hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141de2580 {
// src: PC_PDB_2019 0x141de2580
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn_141de2580
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de2580
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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

template class hkArrayBase<StandIn_141de2580>;
}   // namespace f4m_141de2580

// @f4 0x141de25e0
// hkArray<hkbEvaluateExpressionModifier::InternalExpressionData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141de25f0 {
// src: PC_PDB_2019 0x141de25f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

namespace hkbEvaluateExpressionModifier
{
	class InternalExpressionData;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de25f0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141de25f0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141de25f0
