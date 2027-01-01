#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "havok_base.h"
#include <new>
#include "BSTArray.h"

// @f4 0x14180a110
// hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator> >   hkarrayutil.inl:66
namespace f4m_14180a120 {
class Object_14180a120 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14180a120 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Object_14180a120* GlobalAllocator_14180a120()
{
    return reinterpret_cast<Object_14180a120*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayUtil_destruct(ItemList_14180a120* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_14180a120& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14180a120()->unk20(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_14180a120

// @f4 0x14180bfe0
// hkLocalArray<unsigned __int64>::hkLocalArray<unsigned __int64>   hklocalarray.h:35
namespace f4m_14180bff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        const int alignedSize = (numBytes + 127) & ~127;
        void* result = m_cur;
        void* next = static_cast<char*>(m_cur) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            result = allocateFromNewSlab(alignedSize);
        }
        return result;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// The router's lifo stack allocator is its first member.
inline hkLifoAllocator& GetThreadStack()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180bff0
template <>
hkLocalArray<unsigned __int64>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    unsigned __int64* memory = 0;
    if (capacity)
    {
        memory = static_cast<unsigned __int64*>(GetThreadStack().fastBlockAlloc(capacity * static_cast<int>(sizeof(unsigned __int64))));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_14180bff0

// @f4 0x14180c810
// hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::~hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180c820 {
// src: PC_PDB_2019 0x140060630 (twin 0x14180c820)

struct hkMemoryAllocator_14180c820 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180c820 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14180c820 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c820*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180c820<Elem_14180c820>;
}   // namespace f4m_14180c820

// @f4 0x14180c930
// hkArray<hkgpIndexedMesh::SetInfos,hkContainerHeapAllocator>::~hkArray<hkgpIndexedMesh::SetInfos,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180c940 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180c940)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180c940 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180c940 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_14180c940() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180c940*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180c940 {
    InnerArr_14180c940* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180c940();
};

hkArray_14180c940::~hkArray_14180c940() {
    InnerArr_14180c940* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180c940();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180c940*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180c940)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180c940

// @f4 0x14180c9f0
// hkArray<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>,hkContainerHeapAllocator>::~hkArray<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14180ca00 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180ca00 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180ca00 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180ca00 {
    ItemList_14180ca00* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14180ca00* Allocator_14180ca00()
{
    return reinterpret_cast<MemoryAllocator_14180ca00*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor(ListArray_14180ca00* array)
{
    ItemList_14180ca00* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180ca00& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180ca00()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180ca00()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180ca00

// @f4 0x14180cc90
// hkPointerMap<unsigned __int64,hkgpIndexedMeshDefinitions::Vertex *,hkContainerHeapAllocator>::~hkPointerMap<unsigned __int64,hkgpIndexedMeshDefinitions::Vertex *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_14180cca0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_14180cca0

// @f4 0x14180cfe0
// hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator delete   hkarray.h:74
namespace f4m_14180cff0 {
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

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_14180cff0

// @f4 0x14180d060
// hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Vertex,hkgpIndexedMeshDefinitions::Triangle,hkContainerHeapAllocator>::operator delete   hkgpabstractmesh.h:147
namespace f4m_14180d070 {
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

void hkgpAbstractMesh_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14180d070

// @f4 0x14180d290
// hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_14180d2a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_14180d2a0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_14180d2a0

// @f4 0x14180d4b0
// hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d4c0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14180d4c0)

struct hkMemoryAllocator_14180d4c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14180d4c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14180d4c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14180d4c0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14180d4c0<Elem_14180d4c0>;
}   // namespace f4m_14180d4c0

// @f4 0x14180d5b0
// hkArrayBase<hkgpIndexedMesh::SetInfos>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d5c0 {
// src: PC_PDB_2019 0x141571400 (twin 0x14180d5c0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180d5c0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14180d5c0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_14180d5c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180d5c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_14180d5c0 {
    Elem_14180d5c0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator_14180d5c0& alloc) {
        Elem_14180d5c0* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_14180d5c0();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_14180d5c0)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_14180d5c0(hkArrayBase_14180d5c0* a, hkMemoryAllocator_14180d5c0& alloc) {
    a->hkArrayBase_clearAndDeallocate(alloc);
}
}   // namespace f4m_14180d5c0

// @f4 0x14180d680
// hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14180d690 {
class Allocator_14180d690 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_14180d690 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_14180d690 {
    Item_14180d690* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180d690 {
    ItemList_14180d690* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator_14180d690* GlobalAllocator_14180d690()
{
    return reinterpret_cast<Allocator_14180d690*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_2(ListArray_14180d690* array, Allocator_14180d690* allocator)
{
    ItemList_14180d690* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180d690& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14180d690()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180d690

// @f4 0x14180d8b0
// hkArrayBase<hkGeometry::Triangle>::_expandBy   hkarray.inl:351
namespace f4m_14180d8c0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14180d8c0
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometry { 
struct Triangle
{
    uint64_t unk00;
    uint64_t unk08;
};
} 

template hkGeometry::Triangle* hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14180d8c0

// @f4 0x14180d920
// hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne   hkarray.inl:361
namespace f4m_14180d930 {
class hkMemoryAllocator;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int reqElemSizeInBytes);
};

namespace hkGeometryProcessing {
struct SurfaceSampler {
    struct Element {
        uint64_t m_data;
    };
};
} // namespace hkGeometryProcessing

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d930
template <>
hkGeometryProcessing::SurfaceSampler::Element&
hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, static_cast<int>(sizeof(hkGeometryProcessing::SurfaceSampler::Element)));
    }
    return m_data[m_size++];
}
}   // namespace f4m_14180d930

// @f4 0x14180da40
// hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_reserve   hkarray.inl:76
namespace f4m_14180da50 {
struct HashSlot_14180da50
{
    uint32_t value;
};

struct HashTable_14180da50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14180da50* slot, void* key, HashTable_14180da50* table, int capacity, int mode);

HashSlot_14180da50* hkArrayBase_reserve(HashTable_14180da50* table, HashSlot_14180da50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14180da50

// @f4 0x14180e240
// hkArrayBase<hkgpIndexedMesh::SetInfos>::clear   hkarray.inl:90
namespace f4m_14180e250 {
// src: PC_PDB_2019 0x14180e250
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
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
};

struct CellLike_14180e250
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e250
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike_14180e250>;
}   // namespace f4m_14180e250

// @f4 0x14180e2e0
// hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator> >::clear   hkarray.inl:90
namespace f4m_14180e2f0 {
// src: PC_PDB_2019 0x14180e2f0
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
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
};

struct Edge_14180e2f0
{
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e2f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge_14180e2f0, hkContainerHeapAllocator> >;
}   // namespace f4m_14180e2f0

// @f4 0x14180e4e0
// hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e4f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14180e4f0)

struct hkMemoryAllocator_14180e4f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14180e4f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14180e4f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e4f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14180e4f0<Elem_14180e4f0>;
}   // namespace f4m_14180e4f0

// @f4 0x14180e600
// hkArray<hkgpIndexedMesh::SetInfos,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e610 {
// src: PC_PDB_2019 0x141572400 (twin 0x14180e610)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14180e610 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14180e610 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_14180e610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14180e610*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14180e610 {
    InnerArr_14180e610* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14180e610();
};

hkArray_14180e610::~hkArray_14180e610() {
    InnerArr_14180e610* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14180e610();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14180e610*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14180e610)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14180e610

// @f4 0x14180e6c0
// hkArray<hkArray<hkgpIndexedMesh::EdgeMatch,hkContainerHeapAllocator>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14180e6d0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14180e6d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14180e6d0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_14180e6d0 {
    ItemList_14180e6d0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_14180e6d0* Allocator_14180e6d0()
{
    return reinterpret_cast<MemoryAllocator_14180e6d0*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate(ListArray_14180e6d0* array)
{
    ItemList_14180e6d0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_14180e6d0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_14180e6d0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14180e6d0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14180e6d0

// @f4 0x14180ebb0
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14180ebc0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    T* expandBy(int n);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkGeometry { public: struct Triangle { int m_a, m_b, m_c, m_material; }; };

// src: PC_PDB_2019 0x14180ebc0
template <>
hkGeometry::Triangle* hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int n) {
    int oldsize = this->m_size;
    reserve(oldsize + n);
    this->m_size += n;
    return this->m_data + oldsize;
}
}   // namespace f4m_14180ebc0

// @f4 0x14180ec20
// hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_14180ec30 {
struct QwordArray_14180ec30 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_14180ec30* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_14180ec30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(reinterpret_cast<uint32_t*>(hkContainerHeapAllocator_s_alloc), array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_14180ec30

// @f4 0x141810ce0
// hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141810cf0 {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141810cf0
