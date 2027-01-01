#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a8f890
// hkStatisticsProcess::create   hkstatisticsprocess.cpp:25
namespace f4m_141a8f8a0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkStatisticsProcess_ctor(uint64_t, uint64_t);

int64_t hkStatisticsProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 != 0) {
    value1 = hkStatisticsProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace f4m_141a8f8a0

// @f4 0x141a8f8f0
// hkStatisticsProcess::registerProcess   hkstatisticsprocess.cpp:30
namespace f4m_141a8f900 {
extern int hkStatisticsProcess_m_tag;
extern void* hkSingleton_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkStatisticsProcess_create();

void hkStatisticsProcess_registerProcess()
{
    hkStatisticsProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_s_instance, "Statistics", hkStatisticsProcess_create);
}
}   // namespace f4m_141a8f900

// @f4 0x141a903a0
// hkMemoryAllocator::_bufAlloc<char const *>   hkmemoryallocator.h:187
namespace f4m_141a903b0 {
struct Allocator_141a903b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc(Allocator_141a903b0* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141a903b0

// @f4 0x141a903f0
// hkArrayUtil::construct<hkMonitorStreamStringMap::StringMap>   hkarrayutil.inl:15
namespace f4m_141a90400 {
struct Item16_141a90400
{
    uint8_t unk00[0x10];
};

void hkMonitorStreamStringMap_StringMap_ctor(Item16_141a90400* item);

void hkArrayUtil_construct(Item16_141a90400* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141a90400* current = items;
    do
    {
        if (current != 0)
            hkMonitorStreamStringMap_StringMap_ctor(current);
        current = (Item16_141a90400*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141a90400

// @f4 0x141a90440
// hkArrayUtil::destruct<hkMonitorStreamStringMap::StringMap>   hkarrayutil.inl:66
namespace f4m_141a90450 {
void hkStringPtr_dtor(void* entry);

struct Entry_141a90450 {
    char unk00[0x10];
};

struct Table_141a90450 {
    uint64_t unk00;
    Entry_141a90450 entries[1];
};

void hkArrayUtil_destruct(Table_141a90450* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace f4m_141a90450

// @f4 0x141a904c0
// hkArray<hkObjectSerialize::GlobalFixup,hkContainerHeapAllocator>::~hkArray<hkObjectSerialize::GlobalFixup,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a904d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a904d0)

struct hkMemoryAllocator_141a904d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a904d0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141a904d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a904d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a904d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a904d0<Elem_141a904d0>;
}   // namespace f4m_141a904d0

// @f4 0x141a90520
// hkArray<hkMonitorStreamStringMap::StringMap,hkContainerHeapAllocator>::~hkArray<hkMonitorStreamStringMap::StringMap,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a90530 {
// src: PC_PDB_2019 0x141a90530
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

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkMonitorStreamStringMap
{
	struct StringMap
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~StringMap() {}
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

// src: PC_PDB_2019 0x141a90530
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

template hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90530

// @f4 0x141a905f0
// hkMonitorStreamStringMap::~hkMonitorStreamStringMap
namespace f4m_141a90600 {
// src: PC_PDB_2019 0x141a90600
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

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct Elem_141a90600
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem_141a90600() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a90600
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

template hkArray<Elem_141a90600, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90600

// @f4 0x141a90680
// hkStatisticsProcess::operator new   hkstatisticsprocess.h:22
namespace f4m_141a90690 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkStatisticsProcess_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a90690

// @f4 0x141a906b0
// hkMonitorStreamStringMap::StringMap::operator delete   hkmonitorstreamanalyzer.h:33
namespace f4m_141a906c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamStringMap_StringMap_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141a906c0

// @f4 0x141a906f0
// hkStatisticsProcess::operator delete   hkstatisticsprocess.h:22
namespace f4m_141a90700 {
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

void hkStatisticsProcess_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a90700

// @f4 0x141a90740
// hkArray<char const *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141a90750 {
struct hkMemoryAllocator_141a90750 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141a90750 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141a90750& operator=(const hkArray_141a90750& a);
};

// src: PC_PDB_2019 0x141a90750
hkArray_141a90750& hkArray_141a90750::operator=(const hkArray_141a90750& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141a90750*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141a90750*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141a90750

// @f4 0x141a90800
// hkMonitorStreamStringMap::StringMap::`scalar deleting destructor'
namespace f4m_141a90810 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMonitorStreamStringMap_StringMap_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace f4m_141a90810

// @f4 0x141a90850
// hkStatisticsProcess::`scalar deleting destructor'
namespace f4m_141a90860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStatisticsProcess_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a90860(hkObj* self, uint32_t flags) {
    hkStatisticsProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a90860

// @f4 0x141a908b0
// hkArrayBase<hkObjectSerialize::GlobalFixup>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a908c0 {
// src: PC_PDB_2019 0x141a908c0

struct hkMemoryAllocator_141a908c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a908c0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141a908c0(hkArrayBase_141a908c0* self, hkMemoryAllocator_141a908c0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141a908c0

// @f4 0x141a90900
// hkArrayBase<hkMonitorStreamStringMap::StringMap>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a90910 {
// src: PC_PDB_2019 0x141a90910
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

class hkSignal
{
public:
	void destroy();
};

namespace hkMonitorStreamStringMap
{
	struct StringMap
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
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

// src: PC_PDB_2019 0x141a90910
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

template class hkArrayBase<hkMonitorStreamStringMap::StringMap>;
}   // namespace f4m_141a90910

// @f4 0x141a90990
// hkArrayBase<hkMonitorStreamStringMap::StringMap>::_expandOne   hkarray.inl:361
namespace f4m_141a909a0 {
struct Item16_141a90400;

struct Object_141a909a0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray_141a909a0
{
    Object_141a909a0* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray_141a909a0* array, uint32_t count);
void hkMonitorStreamStringMap_StringMap_ctor(Item16_141a90400*);

Object_141a909a0* hkArrayBase_expandOne(EntryArray_141a909a0* array, void* lock)
{
    uint32_t limit = array->flags & 0x3fffffff;
    if (array->size == (int32_t)limit)
        hkArrayUtil_reserveMore(lock, array, 0x10);

    Object_141a909a0* entry = array->data + array->size;
    if (entry != 0)
        hkMonitorStreamStringMap_StringMap_ctor((Item16_141a90400*)entry);

    return array->data + array->size++;
}
}   // namespace f4m_141a909a0

// @f4 0x141a90a00
// hkArrayBase<hkMonitorStreamStringMap::StringMap>::clear   hkarray.inl:90
namespace f4m_141a90a10 {
// Reference-counted string used by the Havok visualization code.
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_string;
};

// One entry of the monitor stream string map: a key and its display string.
struct hkMonitorStreamStringMap
{
    struct StringMap
    {
        const char* m_name;
        hkStringPtr m_value;
    };
};

// Fixed-capacity array: element pointer, live count and capacity/flags word.
template <typename T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the live elements from the last one down to the first, then marks the array empty.
// src: PC_PDB_2019 0x141a90a10
template <typename T>
void hkArrayBase<T>::clear()
{
    T* elements = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        elements[i].~T();
    }
    m_size = 0;
}

template void hkArrayBase<hkMonitorStreamStringMap::StringMap>::clear();
}   // namespace f4m_141a90a10

// @f4 0x141a90a60
// hkArray<hkObjectSerialize::GlobalFixup,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a90a70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a90a70)

struct hkMemoryAllocator_141a90a70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a90a70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141a90a70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141a90a70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a90a70*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a90a70<Elem_141a90a70>;
}   // namespace f4m_141a90a70

// @f4 0x141a90ac0
// hkArray<hkMonitorStreamStringMap::StringMap,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a90ad0 {
// src: PC_PDB_2019 0x141a90ad0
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

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

class Elem_141a90ad0
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem_141a90ad0() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a90ad0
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

template hkArray<Elem_141a90ad0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141a90ad0

// @f4 0x141a90b80
// hkArrayBase<char const *>::copyFromArray   hkarray.inl:119
namespace f4m_141a90b90 {
// src: PC_PDB_2019 0x141a90b90

struct hkMemoryAllocator_141a90b90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141a90b90 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141a90b90* target_141a90b90(hkArrayBase_141a90b90* self, hkMemoryAllocator_141a90b90& alloc, const hkArrayBase_141a90b90& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141a90b90

// @f4 0x141a90c40
// hkArray<hkMonitorStreamStringMap::StringMap,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a90c50 {
struct EntryArray_141a909a0;
struct Item16_141a90400;

struct Object_141a90c50
{
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray_141a90c50
{
    Object_141a90c50* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_141a909a0*,uint32_t);
void hkMonitorStreamStringMap_StringMap_ctor(Item16_141a90400*);

Object_141a90c50* hkArray_expandOne(EntryArray_141a90c50* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_141a909a0*)array, 0x10);

    Object_141a90c50* entry = array->data + array->size;
    if (entry != 0)
        hkMonitorStreamStringMap_StringMap_ctor((Item16_141a90400*)entry);

    return array->data + array->size++;
}
}   // namespace f4m_141a90c50

// @f4 0x141a90cd0
// hkStatisticsProcess::getProcessTag   hkstatisticsprocess.h:31
namespace f4m_141a90ce0 {
extern unsigned int hkStatisticsProcess_m_tag;
unsigned int hkStatisticsProcess_getProcessTag()
{
    return hkStatisticsProcess_m_tag;
}
}   // namespace f4m_141a90ce0
