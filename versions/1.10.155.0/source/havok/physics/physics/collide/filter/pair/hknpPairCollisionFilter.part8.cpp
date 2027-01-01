#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1418ec000
// hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations,hkContainerHeapAllocator>::hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations   hkmap.h:215
namespace f4m_1418ec010 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve(void* self, const char* name, uint32_t length);

struct State_1418ec010
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1418ec010* hkMap_ctor(State_1418ec010* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace f4m_1418ec010

// @f4 0x1418ec120
// hkMapBase<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations>::operator new   hkmap.h:57
namespace f4m_1418ec130 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkMapBase_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1418ec130

// @f4 0x1418ec170
// hkMapBase<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations>::operator delete   hkmap.h:57
namespace f4m_1418ec180 {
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

void hkMapBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1418ec180

// @f4 0x1418ec1b0
// hknpPairCollisionFilter::operator delete   hknppaircollisionfilter.h:59
namespace f4m_1418ec1c0 {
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

void hknpPairCollisionFilter_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ec1c0

// @f4 0x1418ec230
// hknpPairCollisionFilter::`scalar deleting destructor'
namespace f4m_1418ec240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPairCollisionFilter_dtor(void* self);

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

hkObj* target_1418ec240(hkObj* self, uint32_t flags) {
    hknpPairCollisionFilter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ec240

// @f4 0x1418ec7c0
// hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations,hkContainerHeapAllocator>::insert   hkmap.h:237
namespace f4m_1418ec7d0 {
// src: PC_PDB_2019 0x1418ec7d0

class hknpBodyId
{
public:
    unsigned int m_value;
};

class hkMemoryAllocator
{
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hknpPairCollisionFilter
{
public:
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
    };

    struct MapOperations
    {
    };
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int hkMapBase_insert(hkMemoryAllocator& alloc, K key, V val);
};

template <typename K, typename V, typename Ops, typename Alloc>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    unsigned int insert(K key, V val)
    {
        return hkMapBase<K, V, Ops>::hkMapBase_insert(hkContainerHeapAllocator_s_alloc, key, val);
    }
};

template class hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations,
                     hkContainerHeapAllocator>;
}   // namespace f4m_1418ec7d0
