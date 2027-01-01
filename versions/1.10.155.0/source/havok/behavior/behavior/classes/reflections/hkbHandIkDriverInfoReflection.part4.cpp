#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5890
// hkArrayUtil::destruct<hkbHandIkDriverInfo::Hand>   hkarrayutil.inl:66
namespace f4m_1419b58a0 {
void hkStringPtr_dtor(void* entry);

struct Object_1419b58a0 {
    char unk00[0x60];
};

struct Table_1419b58a0 {
    char unk00[0x58];
    Object_1419b58a0 entries[1];
};

void hkArrayUtil_destruct(Table_1419b58a0* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_1419b58a0

// @f4 0x1419b5930
// hkArray<hkbHandIkDriverInfo::Hand,hkContainerHeapAllocator>::~hkArray<hkbHandIkDriverInfo::Hand,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419b5940 {
// src: PC_PDB_2019 0x1419b5940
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
	struct Hand
	{
	public:
		char m_head[88];
		hkStringPtr m_member;

		~Hand() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419b5940
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1419b5940

// @f4 0x1419b5aa0
// hkbHandIkDriverInfo::Hand::operator delete   hkbhandikdriverinfo.h:35
namespace f4m_1419b5ab0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkDriverInfo_Hand_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_1419b5ab0

// @f4 0x1419b5ae0
// hkbHandIkDriverInfo::operator delete   hkbhandikdriverinfo.h:24
namespace f4m_1419b5af0 {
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

void hkbHandIkDriverInfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419b5af0

// @f4 0x1419b5b30
// hkbHandIkDriverInfo::Hand::`scalar deleting destructor'
namespace f4m_1419b5b40 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void* arg);

struct TaskData_1419b5b40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* threadState;
};

struct Dispatcher_1419b5b40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct ThreadContext_1419b5b40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Dispatcher_1419b5b40* dispatcher;
};

TaskData_1419b5b40* hkbHandIkDriverInfo_Hand_scalar_deleting_destructor(TaskData_1419b5b40* task, uint32_t flags)
{
    hkStringPtr_dtor(&task->threadState);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext_1419b5b40* context = (ThreadContext_1419b5b40*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Dispatcher_1419b5b40* dispatcher = context->dispatcher;
        dispatcher->unk10(task, 0x60);
    }

    return task;
}
}   // namespace f4m_1419b5b40

// @f4 0x1419b5be0
// hkArrayBase<hkbHandIkDriverInfo::Hand>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419b5bf0 {
// src: PC_PDB_2019 0x1419b5bf0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
	struct Hand
	{
		char m_pad[0x58];
		hkStringPtr m_str;

		~Hand() {}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419b5bf0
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
template class hkArrayBase<hkbHandIkDriverInfo::Hand>;
}   // namespace f4m_1419b5bf0

// @f4 0x1419b5c70
// hkArrayBase<hkbHandIkDriverInfo::Hand>::clear   hkarray.inl:90
namespace f4m_1419b5c80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkStringPtr
{
    uint8_t unknown000[8];
    ~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        uint8_t unknown000[0x58];
        hkStringPtr unknown058;
    };
}

template <class T>
class hkArrayBase
{
public:
    T* data;
    int count;
};

void hkArrayBase_clear(hkArrayBase<hkbHandIkDriverInfo::Hand>* object)
{
    hkbHandIkDriverInfo::Hand* items = object->data;
    for (int index = object->count - 1; index >= 0; --index)
        items[index].unknown058.~hkStringPtr();
    object->count = 0;
}
}   // namespace f4m_1419b5c80

// @f4 0x1419b5cd0
// hkArray<hkbHandIkDriverInfo::Hand,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419b5ce0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        __m128 m_v0;
        __m128 m_v1;
        __m128 m_v2;
        __m128 m_v3;
        __m128 m_v4;
        unsigned __int64 m_handIndex;
        hkStringPtr m_boneName;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b5ce0
template <>
void hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkbHandIkDriverInfo::Hand* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        data[i].m_boneName.~hkStringPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbHandIkDriverInfo::Hand));
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace f4m_1419b5ce0
