#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417e81a0
// hkBinaryTagfileWriter::save   hkbinarytagfilewriter.cpp:1158
namespace f4m_1417e81b0 {
typedef void (*Callback1V)(uint64_t);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Writer_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Writer_dtor(uint64_t);
extern void Writer_writeObjectTree(uint64_t, uint64_t, uint64_t);

uint32_t * hkBinaryTagfileWriter_save(uint64_t argument1,uint32_t *argument2,uint64_t argument3,int64_t *argument4, uint64_t argument5,uint64_t argument6)
{
  char *value1;
  uint8_t buffer10 [8];
  uint8_t bufferc8 [192];

  Writer_ctor((uint64_t)(bufferc8), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6));
  Writer_writeObjectTree((uint64_t)(bufferc8), (uint64_t)(buffer10), (uint64_t)(argument3));
  ((Callback1V)(*(uint64_t *)(*argument4 + 0x30)))((uint64_t)(argument4));
  value1 = (char *)((Callback2R)(*(uint64_t *)(*argument4 + 0x20)))((uint64_t)(argument4), (uint64_t)(buffer10));
  *argument2 = (uint32_t)(*value1 == '\0');
  Writer_dtor((uint64_t)(bufferc8));
  return argument2;
}
}   // namespace f4m_1417e81b0

// @f4 0x1417e8690
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>   hkmap.h:215
namespace f4m_1417e86a0 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve(void* self, const char* name, uint32_t length);

struct State_1417e86a0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417e86a0* hkMap_ctor(State_1417e86a0* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        hkMapBase_reserve(self, &hkContainerHeapAllocator_s_alloc, length);

    return self;
}
}   // namespace f4m_1417e86a0

// @f4 0x1417e86d0
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>   hkmap.h:220
namespace f4m_1417e86e0 {
void hkMapBase_ctor(void*);

void* hkMap_ctor_2(void* apArg1)
{
    hkMapBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_1417e86e0

// @f4 0x1417e8710
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>   hkmap.cxx:33
namespace f4m_1417e8720 {
void hkMapBase_init(void*);

void* hkMapBase_ctor(void* apArg1)
{
    hkMapBase_init(apArg1);
    return apArg1;
}
}   // namespace f4m_1417e8720

// @f4 0x1417e8a60
// hkArray<hkDataObject *,hkContainerTempAllocator>::~hkArray<hkDataObject *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417e8a70 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e8a70)

struct hkMemoryAllocator_1417e8a70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417e8a70 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e8a70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e8a70*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e8a70<Elem_1417e8a70>;
}   // namespace f4m_1417e8a70

// @f4 0x1417e8ac0
// hkArray<`anonymous namespace'::Writer::ObjectDetails,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::Writer::ObjectDetails,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417e8ad0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8ad0)

struct hkMemoryAllocator_1417e8ad0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417e8ad0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417e8ad0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417e8ad0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e8ad0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e8ad0<Elem_1417e8ad0>;
}   // namespace f4m_1417e8ad0

// @f4 0x1417e8b20
// hkArray<`anonymous namespace'::Writer::TodoItem,hkContainerTempAllocator>::~hkArray<`anonymous namespace'::Writer::TodoItem,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417e8b30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8b30)

struct hkMemoryAllocator_1417e8b30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417e8b30 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417e8b30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417e8b30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e8b30*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e8b30<Elem_1417e8b30>;
}   // namespace f4m_1417e8b30

// @f4 0x1417e8cc0
// `anonymous namespace'::Writer::MemberWriteFlags::~MemberWriteFlags
namespace f4m_1417e8cd0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerTempAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void Writer_MemberWriteFlags_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e8cd0

// @f4 0x1417e8d20
// `anonymous namespace'::Writer::~Writer   hkbinarytagfilewriter.cpp:125
namespace f4m_1417e8d30 {
struct Allocator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void*, int) {}
};

extern "C" void* hkContainerTempAllocator_s_alloc;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkOArchive_dtor(void*);
extern "C" void hkCachedHashMap_dtor(void*);
extern "C" void Writer_ListenerCache_dtor(void*);
extern "C" void hkMapBase_clearAndDeallocate(void*, void*);

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~hkArray() throw()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            ((Allocator*)&hkContainerTempAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Elem24
{
    uint8_t pad[0x18];
};

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x17];
    unsigned char m38;
    uint8_t pad39[0x1f];
    unsigned char m58;
    uint8_t pad59[0xf];
    hkArray<uint8_t> m68;
    hkArray<Elem24> m78;
    unsigned char m88;
};

void Writer_dtor(Object* apArg1)
{
    Writer_ListenerCache_dtor(&apArg1->m88);
    apArg1->m78.~hkArray();
    apArg1->m68.~hkArray();
    hkMapBase_clearAndDeallocate(&apArg1->m58, &hkContainerHeapAllocator_s_alloc);
    hkCachedHashMap_dtor(&apArg1->m38);
    hkCachedHashMap_dtor(&apArg1->m20);
    hkOArchive_dtor(apArg1);
}
}   // namespace f4m_1417e8d30

// @f4 0x1417e8df0
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::operator new   hkmap.h:208
namespace f4m_1417e8e00 {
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

void* hkMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417e8e00

// @f4 0x1417e8e30
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::operator new   hkmap.h:57
namespace f4m_1417e8e40 {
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
}   // namespace f4m_1417e8e40

// @f4 0x1417e8e70
// hkDataObject::operator new   hkdataobject.h:111
namespace f4m_1417e8e80 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataObject_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace f4m_1417e8e80

// @f4 0x1417e8eb0
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::operator delete   hkmap.h:208
namespace f4m_1417e8ec0 {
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

void hkMap_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417e8ec0

// @f4 0x1417e8f00
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::operator delete   hkmap.h:57
namespace f4m_1417e8f10 {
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
}   // namespace f4m_1417e8f10

// @f4 0x1417e8f40
// hkDataObject::operator delete   hkdataobject.h:111
namespace f4m_1417e8f50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataObject_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1417e8f50

// @f4 0x1417e8f80
// hkDataObject::operator==   hkdataobject.inl:117
namespace f4m_1417e8f90 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

};

inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o);

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e8f90
bool hkDataObject::operator==(const hkDataObject& o)
{
    hkDataObject_Handle h = getHandle();
    return o.getHandle() == h;
}
}   // namespace f4m_1417e8f90

// @f4 0x1417e9030
// hkDataObject::operator!=   hkdataobject.inl:124
namespace f4m_1417e9040 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;

};

inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o)
    {
        return getHandle() == o.getHandle();
    }

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e9040
bool hkDataObject::operator!=(const hkDataObject& o)
{
    return !(o.getHandle() == getHandle());
}
}   // namespace f4m_1417e9040

// @f4 0x1417e9110
// hkDataObject::`scalar deleting destructor'
namespace f4m_1417e9120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void removeReference() throw()
    {
        m_refFlags--;
        if (--m_refCount == 0)
            delete this;
    }

    uint16_t m_refFlags;    // 0x08
    uint16_t pad0a;
    int m_refCount;         // 0x0c
};

class hkDataObject
{
public:
    ~hkDataObject() throw()
    {
        if (m_impl)
            m_impl->removeReference();
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x1417e9120
    void* hkDataObject_scalar_deleting_destructor(uint32_t flags);

    hkDataObjectImpl* m_impl;   // 0x00
};

void* hkDataObject::hkDataObject_scalar_deleting_destructor(uint32_t flags)
{
    this->hkDataObject::~hkDataObject();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1417e9120

// @f4 0x1417e91c0
// hkArrayBase<hkDataObject *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417e91d0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417e91d0

// @f4 0x1417e9220
// hkArrayBase<`anonymous namespace'::Writer::ObjectDetails>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417e9230 {
// src: PC_PDB_2019 0x1417e9230

struct hkMemoryAllocator_1417e9230 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1417e9230 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1417e9230(hkArrayBase_1417e9230* self, hkMemoryAllocator_1417e9230* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1417e9230

// @f4 0x1417e9270
// hkArrayBase<`anonymous namespace'::Writer::TodoItem>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417e9280 {
// src: PC_PDB_2019 0x1417e9280

struct hkMemoryAllocator_1417e9280 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1417e9280 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1417e9280(hkArrayBase_1417e9280* self, hkMemoryAllocator_1417e9280* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1417e9280

// @f4 0x1417e92c0
// hkArrayBase<hkDataObject *>::_expandOne   hkarray.inl:361
namespace f4m_1417e92d0 {
// src: PC_PDB_2019 0x1417e92d0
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

struct Unnamed_1417e92d0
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

// src: PC_PDB_2019 0x1417e92d0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417e92d0>;
}   // namespace f4m_1417e92d0

// @f4 0x1417e9310
// hkArrayBase<`anonymous namespace'::Writer::ObjectDetails>::_expandOne   hkarray.inl:361
namespace f4m_1417e9320 {
// src: PC_PDB_2019 0x1417e9320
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

struct Unnamed_1417e9320
{
	char m_pad[24];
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

// src: PC_PDB_2019 0x1417e9320
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417e9320>;
}   // namespace f4m_1417e9320

// @f4 0x1417e9360
// hkArrayBase<`anonymous namespace'::Writer::TodoItem>::_expandOne   hkarray.inl:361
namespace f4m_1417e9370 {
// src: PC_PDB_2019 0x1417e9370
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

struct Unnamed_1417e9370
{
	char m_pad[24];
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

// src: PC_PDB_2019 0x1417e9370
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed_1417e9370>;
}   // namespace f4m_1417e9370

// @f4 0x1417e93b0
// hkArrayBase<`anonymous namespace'::Writer::ObjectDetails>::_reserve   hkarray.inl:76
namespace f4m_1417e93c0 {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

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
void hkArrayUtil_reserve(HashSlot_1417e1cc0*,void*,HashTable_1417e1cc0*,int,int);

HashSlot* hkArrayBase_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1417e1cc0*)slot, key, (HashTable_1417e1cc0*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e93c0

// @f4 0x1417e9400
// hkArrayBase<`anonymous namespace'::Writer::TodoItem>::_reserve   hkarray.inl:76
namespace f4m_1417e9410 {
struct HashSlot_1417e1cc0;
struct HashTable_1417e1cc0;

struct HashSlot_1417e9410
{
    uint32_t value;
};

struct HashTable_1417e9410
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417e1cc0*, void*, HashTable_1417e1cc0*, int, int);

HashSlot_1417e9410* hkArrayBase_reserve_2(HashTable_1417e9410* table, HashSlot_1417e9410* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_1417e1cc0*>(slot), key, reinterpret_cast<HashTable_1417e1cc0*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417e9410

// @f4 0x1417e9e30
// hkDataArray_Value::asObject   hkdataobject.inl:407
namespace f4m_1417e9e40 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_Value_asObject(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xa8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e9e40

// @f4 0x1417e9e60
// hkDataObject_Value::asObject   hkdataobject.inl:233
namespace f4m_1417e9e70 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataObject_Value_asObject(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x68)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417e9e70

// @f4 0x1417ea190
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::clear   hkmap.cxx:56
namespace f4m_1417ea1a0 {
void hkMapBase_clear(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417ea1a0

// @f4 0x1417ea1c0
// hkArray<hkDataObject *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417ea1d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417ea1d0)

struct hkMemoryAllocator_1417ea1d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417ea1d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417ea1d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417ea1d0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417ea1d0<Elem_1417ea1d0>;
}   // namespace f4m_1417ea1d0

// @f4 0x1417ea220
// hkArray<`anonymous namespace'::Writer::ObjectDetails,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417ea230 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea230)

struct hkMemoryAllocator_1417ea230 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417ea230 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417ea230 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417ea230() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417ea230*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417ea230<Elem_1417ea230>;
}   // namespace f4m_1417ea230

// @f4 0x1417ea280
// hkArray<`anonymous namespace'::Writer::TodoItem,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417ea290 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea290)

struct hkMemoryAllocator_1417ea290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417ea290 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417ea290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417ea290() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417ea290*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417ea290<Elem_1417ea290>;
}   // namespace f4m_1417ea290

// @f4 0x1417ea2e0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::clearAndDeallocate   hkmap.cxx:67
namespace f4m_1417ea2f0 {
struct Object;
struct Entry;

struct Object
{
    uint64_t unknown000;
    uint32_t unknown008;
    int unknown00c;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(uint64_t, int);
};

void hkMapBase_clear();

void hkMapBase_clearAndDeallocate(Object* object, Entry* entry)
{
    hkMapBase_clear();
    if ((object->unknown008 & 0x80000000) == 0)
    {
        entry->unknown010(object->unknown000, (object->unknown00c + 1) * 0x18);
    }
    object->unknown00c = 0xffffffff;
    object->unknown000 = 0;
    object->unknown008 = 0;
}
}   // namespace f4m_1417ea2f0

// @f4 0x1417ea360
// hkArray<unsigned char,hkContainerTempAllocator>::expandBy   hkarray.h:352
namespace f4m_1417ea370 {
extern unsigned char hkContainerTempAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserve(int* result, void* alloc, void* data, int newCapacity, int elemSize);

struct hkContainerTempAllocator;

template <typename T, typename ALLOC>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* expandBy(int n);
};

unsigned char* hkArray<unsigned char, hkContainerTempAllocator>::expandBy(int n) // src: PC_PDB_2019 0x1417ea370
{
    int m_size = this->m_size;
    int newCapacity = m_size + n;
    int capacity = this->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < newCapacity)
    {
        int doubled = 2 * capacity;
        if (newCapacity < doubled)
            newCapacity = doubled;
        int result;
        hkArrayUtil_reserve(&result, hkContainerTempAllocator_s_alloc, (void*)&this->m_data, newCapacity, 1);
    }
    this->m_size += n;
    return &this->m_data[m_size];
}
}   // namespace f4m_1417ea370

// @f4 0x1417ea3d0
// hkArray<hkDataObject *,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_1417ea3e0 {
struct QwordArray_1417ea3e0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerTempAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_1417ea3e0* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_1417ea3e0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1417ea3e0

// @f4 0x1417ea420
// hkArray<`anonymous namespace'::Writer::ObjectDetails,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_1417ea430 {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// A 24-byte element appended by expandOne.
struct ObjectDetails_1417ea430
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct ObjectDetailsArray_1417ea430
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    ObjectDetails_1417ea430* hkArray_expandOne_2();

    ObjectDetails_1417ea430* m_data;  // 00
    int m_size;                       // 08
    int m_capacityAndFlags;           // 0C
};

// src: PC_PDB_2019 0x1417ea430
ObjectDetails_1417ea430* ObjectDetailsArray_1417ea430::hkArray_expandOne_2()
{
    if (m_size == getCapacity()) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, sizeof(ObjectDetails_1417ea430));
    }
    ObjectDetails_1417ea430& result = m_data[m_size++];
    return &result;
}
}   // namespace f4m_1417ea430

// @f4 0x1417ea470
// hkArray<`anonymous namespace'::Writer::TodoItem,hkContainerTempAllocator>::expandOne   hkarray.h:351
namespace f4m_1417ea480 {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// A 24-byte element appended by expandOne.
struct TodoItem_1417ea480
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct TodoItemArray_1417ea480
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    TodoItem_1417ea480* hkArray_expandOne_3();

    TodoItem_1417ea480* m_data;  // 00
    int m_size;                  // 08
    int m_capacityAndFlags;      // 0C
};

// src: PC_PDB_2019 0x1417ea480
TodoItem_1417ea480* TodoItemArray_1417ea480::hkArray_expandOne_3()
{
    if (m_size == getCapacity()) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, sizeof(TodoItem_1417ea480));
    }
    TodoItem_1417ea480& result = m_data[m_size++];
    return &result;
}
}   // namespace f4m_1417ea480

// @f4 0x1417ea4c0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::findKey   hkmap.cxx:149
namespace f4m_1417ea4d0 {
// src: PC_PDB_2019 0x1417ea4d0
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

struct Pair {
    hkDataObject_Handle key;
    int value;
};

struct Dummy { };

struct hkMapBase {
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    Dummy* findKey(hkDataObject_Handle key) const;
};

Dummy* hkMapBase::findKey(hkDataObject_Handle key) const
{
    int mod = m_hashMod;
    if (mod > 0) {
        unsigned __int64 h = (unsigned __int64)key.p0 >> 4;
        unsigned int idx = (unsigned int)(h * 0x9e3779b1ULL) & (unsigned int)mod;
        while (m_elem[idx].key.p0 != (void*)-1) {
            Pair* elem = &m_elem[idx];
            if (elem->key.p0 == key.p0 && elem->key.p1 == key.p1)
                return (Dummy*)(unsigned __int64)idx;
            idx = (idx + 1) & (unsigned int)mod;
        }
    }
    return (Dummy*)(__int64)(mod + 1);
}
}   // namespace f4m_1417ea4d0

// @f4 0x1417ea520
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::findOrInsertKey   hkmap.h:248
namespace f4m_1417ea530 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void hkMapBase_findOrInsertKey(MapGlobal& global, MapKey key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void hkMap_findOrInsertKey(MapKey key, int value);
};

// src: PC_PDB_2019 0x1417ea530

// src: PC_PDB_2019 0x1417ea530
void Map::hkMap_findOrInsertKey(MapKey key, int value)
{
    hkMapBase_findOrInsertKey(hkContainerHeapAllocator_s_alloc, key, value);
}
}   // namespace f4m_1417ea530

// @f4 0x1417ea550
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::findOrInsertKey   hkmap.cxx:167
namespace f4m_1417ea560 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot1417ea560
{
    hkUint32 m_enum;
};

extern "C" void hkMapBase_resizeTable(void* self, ResultSlot1417ea560* pResult, hkMemoryAllocator& alloc, int newcap);

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// hkMapBase<KEY, VAL, OPS> (the shared header's type, spelled with a unit-local name so this unit defines only
// the target).  src: Havok hkMapBase
template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class MapBase1417ea560
{
public:
    struct Entry1417ea560
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ea560
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot1417ea560 result;
                hkMapBase_resizeTable(this, &result, alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Entry1417ea560* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase1417ea560<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase1417ea560<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace f4m_1417ea560

// @f4 0x1417ea610
// `anonymous namespace'::Writer::MemberWriteFlags::fromBytes   hkbinarytagfilewriter.cpp:390
namespace f4m_1417ea620 {
namespace
{
    struct Writer
    {
        struct MemberWriteFlags
        {
            void fromBytes(const unsigned char* inb, int numBytes);

            hkArray<hkUint8>::Temp m_flags;
        };
    };
}

// src: PC_PDB_2019 0x1417ea620
void Writer::MemberWriteFlags::fromBytes(const unsigned char* inb, int numBytes)
{
    int oldSize = m_flags.getSize();
    m_flags.setSize((oldSize + 7) & ~7, 0);
    int flagIndex = 0;
    for (int byteIndex = 0; byteIndex < numBytes; ++byteIndex)
    {
        unsigned char bits = inb[byteIndex];
        for (int bit = 0; bit < 8; ++bit)
        {
            m_flags[flagIndex++] = bits & 1;
            bits >>= 1;
        }
    }
    m_flags.setSize(oldSize);
}
}   // namespace f4m_1417ea620

// @f4 0x1417ea800
// `anonymous namespace'::Writer::ListenerCache::getCachedDataObject   hkbinarytagfilewriter.cpp:1098
namespace f4m_1417ea810 {
struct Key_1417ea810 {
    __m128 value; 
};

struct ResultObject_1417ea810 {
    virtual void unk00() = 0;
    virtual Key_1417ea810* unk08(Key_1417ea810* out) = 0;
    uint16_t weakRefCount;   
    uint32_t strongRefCount; 
};

struct Object_1417ea810 {
    ResultObject_1417ea810* object; 
};

struct Container_1417ea810 {
    void* unk00;                  
    uint8_t unk08[0x10];          
    Object_1417ea810** valueArray; 
};

int32_t hkMapBase_getWithDefault(void* table, Key_1417ea810* key, int32_t start);

ResultObject_1417ea810** Writer_ListenerCache_getCachedDataObject(Container_1417ea810* container, ResultObject_1417ea810** out, ResultObject_1417ea810** defaultHolder)
{
    ResultObject_1417ea810* result;
    if (container->unk00 == 0 || *defaultHolder == 0)
        goto fallback;
    {
        Key_1417ea810 key;
        Key_1417ea810* keyPtr = (*defaultHolder)->unk08(&key);
        key.value = _mm_loadu_ps(reinterpret_cast<const float*>(keyPtr));
        int32_t index = hkMapBase_getWithDefault(&container->unk08, &key, -1);
        if (index == -1)
            goto fallback;
        result = container->valueArray[index]->object;
    }
    goto store;
fallback:
    result = *defaultHolder;
store:
    *out = result;
    if (result != 0)
    {
        ++result->weakRefCount;
        ++result->strongRefCount;
    }
    return out;
}
}   // namespace f4m_1417ea810

// @f4 0x1417ea990
// hkDataObject::getMemberValue   hkdataobject.inl:175
namespace f4m_1417ea9a0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(void*);
};


void* hkDataObject_getMemberValue(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf9(apArg2);
    return apArg2;
}
}   // namespace f4m_1417ea9a0

// @f4 0x1417eaab0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::getWithDefault   hkmap.cxx:212
namespace f4m_1417eaac0 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct HandleMapPair
{
    hkDataObject_Handle key;
    int value;
};

class HandleMap_1417eaac0
{
public:
    int hkMapBase_getWithDefault(hkDataObject_Handle key, int def) const;

    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }
int HandleMap_1417eaac0::hkMapBase_getWithDefault(hkDataObject_Handle key, int def) const
{
    int mask = m_hashMod;
    if (mask > 0)
    {
        uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & mask;
        while (!IsEmpty(m_elem[i].key))
        {
            if (Equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & mask;
        }
    }
    return def;
}
}   // namespace f4m_1417eaac0

// @f4 0x1417eab40
// `anonymous namespace'::Writer::getWrittenClassId   hkbinarytagfilewriter.cpp:215
namespace f4m_1417eab50 {
struct LookupSource1417eab50_1417eab50
{
    virtual void unk00();
    virtual void unk08();
    virtual long long unk10();
};

struct SearchContext1417eab50_1417eab50
{
    char unk00[0x38];          
    long long unk38;           
};

long long hkCachedHashMap_getWithDefault(long long* slot, long long key, long long notFound);

long long Writer_getWrittenClassId(SearchContext1417eab50_1417eab50* context, LookupSource1417eab50_1417eab50** source)
{
    LookupSource1417eab50_1417eab50* provider = *source;
    if (provider == 0)
        return 0;

    long long key = provider->unk10();
    return hkCachedHashMap_getWithDefault(&context->unk38, key, -1);
}
}   // namespace f4m_1417eab50

// @f4 0x1417eab80
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::hasKey   hkmap.h:125
namespace f4m_1417eab90 {
class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

// hkMapBase<hkDataObject_Handle, int, Writer::HandleOps> from the packfile writer; its operations class lives in an
// anonymous namespace, so the members keep their placeholder names.
class HandleIndexMap {
public:
    struct Pair {
        hkDataObject_Handle key;
        int val;
    };

    int hkMapBase_findKey(hkDataObject_Handle key) const;
    hkBool hkMapBase_hasKey(hkDataObject_Handle key) const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eab90 (hkMapBase<...>::hasKey)
hkBool HandleIndexMap::hkMapBase_hasKey(hkDataObject_Handle key) const {
    return hkMapBase_findKey(key) <= m_hashMod;
}
}   // namespace f4m_1417eab90

// @f4 0x1417eabd0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::init   hkmap.cxx:39
namespace f4m_1417eabe0 {
// One entry of the map: an object handle and the value stored with it.
struct hkMapPair
{
    uint64_t key;
    uint64_t value;
    uint64_t reserved;
};

class hkWriterMap
{
public:
    void init(void* ptr, int sizeInBytes);

    hkMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eabe0
void hkWriterMap::init(void* ptr, int sizeInBytes)
{
    m_numElems = (int)0x80000000u;

    int numElems = (int)((unsigned)sizeInBytes / sizeof(hkMapPair));
    m_elem = (hkMapPair*)ptr;
    m_hashMod = numElems - 1;

    for (int i = 0; i < numElems; ++i)
        m_elem[i].key = 0xFFFFFFFFFFFFFFFF;
}
}   // namespace f4m_1417eabe0

// @f4 0x1417eac30
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::insert   hkmap.h:237
namespace f4m_1417eac40 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A handle of a tagfile data object.
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

// hkMapBase<hkDataObject_Handle,int,Writer::HandleOps>::insert(hkMemoryAllocator&, key, val)
unsigned int hkMapBase_insert(void* map, hkMemoryAllocator& alloc, hkDataObject_Handle key, int val);

// src: PC_PDB_2019 0x1417eac40
// hkMap<hkDataObject_Handle,int,Writer::HandleOps,hkContainerHeapAllocator>::insert:
// inserts through the map base with the container heap allocator.
unsigned int hkMap_insert(void* map, hkDataObject_Handle key, int val)
{
    return hkMapBase_insert(map, hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace f4m_1417eac40

// @f4 0x1417eac60
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::insert   hkmap.cxx:87
namespace f4m_1417eac70 {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

namespace {
struct Writer { struct HandleOps {}; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult hkMapBase_resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417eac70
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        hkMapBase_resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace f4m_1417eac70

// @f4 0x1417ead50
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::isOk   hkmap.cxx:371
namespace f4m_1417ead60 {
struct hkPair
{
    unsigned __int64 m_key;
    unsigned __int64 m_value;
    unsigned __int64 m_other;
};

struct hkMap
{
    hkPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417ead60
void* hkMapBase_isOk(const hkMap* self, unsigned char* valid)
{
    unsigned char* out = valid;
    int mod = self->m_hashMod;
    if (mod >= 0)
    {
        unsigned __int64* table = (unsigned __int64*)self->m_elem;
        hkPair* pairs = self->m_elem;
        unsigned __int64 left = (unsigned __int64)mod + 1;
        do
        {
            unsigned __int64 key = pairs->m_key;
            if (key != (unsigned __int64)-1)
            {
                unsigned int slot = (unsigned int)(key >> 4) * 0x9e3779b1u & (unsigned int)mod;
                for (;;)
                {
                    unsigned __int64 idx = (unsigned __int64)slot * 3;
                    if (table[idx] == key && table[idx + 1] == pairs->m_value)
                        break;
                    slot = (slot + 1) & (unsigned int)mod;
                }
            }
            ++pairs;
        } while (--left != 0);
        *out = 1;
        return out;
    }
    *valid = 1;
    return out;
}
}   // namespace f4m_1417ead60

// @f4 0x1417eae00
// `anonymous namespace'::Writer::mayContainPointers   hkbinarytagfilewriter.cpp:461
namespace f4m_1417eae10 {
class hkTypeManager {
public:
    enum SubType { SUB_TYPE_POINTER = 6 };
    struct Type {
        Type* findTerminal();
        SubType m_subType;
        Type* m_parent;
        uint64_t m_extra;
    };
};

// (anonymous namespace)::Writer::mayContainPointers(hkTypeManager::Type* t)
unsigned int Writer_mayContainPointers(void* apWriter, hkTypeManager::Type* t) {
    return t->findTerminal()->m_subType == hkTypeManager::SUB_TYPE_POINTER;
}
}   // namespace f4m_1417eae10

// @f4 0x1417eae40
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::remove   hkmap.cxx:304
namespace f4m_1417eae50 {
struct hkDataObject_Handle { long long p0; long long p1; };
struct hkResult { int res; };
class HandleMap
{
public:
    char unk00[0xc];
    int m_hashMod;
    unsigned long long hkMapBase_findKey(hkDataObject_Handle key) const;
    void hkMapBase_remove(unsigned long long idx);
    hkResult hkMapBase_remove_2(hkDataObject_Handle key);
};
// src: PC_PDB_2019 0x1417eae50
hkResult HandleMap::hkMapBase_remove_2(hkDataObject_Handle key)
{
    unsigned long long idx = hkMapBase_findKey(key);
    hkResult r;
    if ((int)idx <= m_hashMod)
    {
        hkMapBase_remove(idx);
        r.res = 0;
        return r;
    }
    r.res = 1;
    return r;
}
}   // namespace f4m_1417eae50

// @f4 0x1417eaea0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::remove   hkmap.cxx:236
namespace f4m_1417eaeb0 {
struct Handle
{
    void* p0;
    void* p1;
};

struct Entry
{
    Handle key;
    int val;
};

struct Map
{
    void hkMapBase_remove(void* it);

    Entry* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline uint32_t hashHandle(const Handle& key, uint32_t mod)
{
    return (uint32_t)((uint64_t)key.p0 >> 4) * 2654435761U & mod;
}

static inline void invalidateHandle(Handle& key)
{
    key.p0 = (void*)(uint64_t)-1;
}

static inline int isValidHandle(const Handle& key)
{
    return key.p0 != (void*)(uint64_t)-1;
}

void Map::hkMapBase_remove(void* it)
{
    uint32_t i = (uint32_t)(uint64_t)it;

    --m_numElems;
    invalidateHandle(m_elem[i].key);

    uint32_t lo = (i + m_hashMod) & m_hashMod;
    while (isValidHandle(m_elem[lo].key))
    {
        lo = (lo + m_hashMod) & m_hashMod;
    }
    lo = (lo + 1) & m_hashMod;

    uint32_t empty = i;

    for (i = (i + 1) & m_hashMod; isValidHandle(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        uint32_t hash = hashHandle(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
        {
            continue;
        }
        else if ((i < empty) && (hash > empty || hash <= i))
        {
            continue;
        }
        else if (hash > empty && hash < lo)
        {
            continue;
        }
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        invalidateHandle(m_elem[i].key);
        empty = i;
    }
}
}   // namespace f4m_1417eaeb0

// @f4 0x1417eafc0
// hkArray<`anonymous namespace'::Writer::ObjectDetails,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1417eafd0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417eafd0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_1417eafd0 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eafd0
template <>
hkResult hkArray<Elem_1417eafd0, Alloc_1417eafd0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417eafd0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417eafd0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417eafd0

// @f4 0x1417eb020
// hkArray<`anonymous namespace'::Writer::TodoItem,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1417eb030 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417eb030 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_1417eb030 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eb030
template <>
hkResult hkArray<Elem_1417eb030, Alloc_1417eb030>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417eb030::get(), this, newCap, static_cast<int>(sizeof(Elem_1417eb030)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417eb030

// @f4 0x1417eb090
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::reserve   hkmap.cxx:316
namespace f4m_1417eb0a0 {
void hkMapBase_resizeTable(void* owner, uint32_t* result, void* arg, int32_t capacity);

void hkMapBase_reserve(void* owner, void* arg, int32_t count)
{
    int32_t doubled = count + count;
    int32_t capacity = 8;
    while (capacity < doubled)
        capacity += capacity;

    uint32_t result;
    hkMapBase_resizeTable(owner, &result, arg, capacity);
}
}   // namespace f4m_1417eb0a0

// @f4 0x1417ebe90
// hkArray<unsigned char,hkContainerTempAllocator>::setSize   hkarray.h:349
namespace f4m_1417ebea0 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417ebea0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int n, unsigned char const& fill);
}   // namespace f4m_1417ebea0

// @f4 0x1417ebf60
// `anonymous namespace'::Writer::MemberWriteFlags::toBytes   hkbinarytagfilewriter.cpp:410
namespace f4m_1417ebf70 {
// src: PC_PDB_2019 0x1417ebf70
extern "C" hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
namespace {
class Writer { public: class MemberWriteFlags : public hkArray<unsigned char> {
public: void toBytes(unsigned char* out); }; };
static __forceinline void zfill(unsigned char* d, int n) {
    for (int k = 0; k < n; ++k) d[k] = 0;
}
void Writer::MemberWriteFlags::toBytes(unsigned char* out)
{
    const int numFlags = m_size;
    const int numPadded = (numFlags + 7) & ~7;
    if (getCapacity() < numPadded) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numPadded < cap2) ? cap2 : numPadded;
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize, 1);
    }
    int extra = numPadded - m_size;
    zfill(m_data + m_size, extra);
    m_size = numPadded;
    for (int i = 0; i < m_size; i += 8) {
        unsigned char* d = m_data + i;
        unsigned char packed = d[7];
        packed = (unsigned char)((packed << 1) | d[6]);
        packed = (unsigned char)((packed << 1) | d[5]);
        packed = (unsigned char)((packed << 1) | d[4]);
        packed = (unsigned char)((packed << 1) | d[3]);
        packed = (unsigned char)((packed << 1) | d[2]);
        packed = (unsigned char)((packed << 1) | d[1]);
        packed = (unsigned char)((packed << 1) | d[0]);
        *out++ = packed;
    }
    if (getCapacity() < numFlags) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numFlags < cap2) ? cap2 : numFlags;
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize, 1);
    }
    m_size = numFlags;
}
}
}   // namespace f4m_1417ebf70

// @f4 0x1417ec070
// hkMap<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps,hkContainerHeapAllocator>::tryInsert   hkmap.h:243
namespace f4m_1417ec080 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map operations go through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

// What a failed insert reports.
class HkResult
{
public:
    int Value;          // 0x00
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    unsigned int hkMapBase_tryInsert(MapGlobal& global, MapKey key, int value, HkResult& result);
};

// A map of one key type.
class Map : public MapBase
{
public:
    unsigned int hkMap_tryInsert(MapKey key, int value, HkResult& result);
};

// src: PC_PDB_2019 0x1417ec080
unsigned int Map::hkMap_tryInsert(MapKey key, int value, HkResult& result)
{
    return hkMapBase_tryInsert(hkContainerHeapAllocator_s_alloc, key, value, result);
}
}   // namespace f4m_1417ec080

// @f4 0x1417ec0a0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::Writer::HandleOps>::tryInsert   hkmap.cxx:124
namespace f4m_1417ec0b0 {
struct Container_1417ec0b0
{
    uint64_t unk00;        
    uint32_t countAndFlag; 
    uint32_t capacity;     
};

struct GrowContext_1417ec0b0
{
    uint64_t unk00;
};

struct GrowResult_1417ec0b0
{
    uint32_t status;       
};

struct ValuePair_1417ec0b0
{
    uint64_t unk00;
    uint64_t unk08;
};

GrowResult_1417ec0b0* hkMapBase_resizeTable(Container_1417ec0b0* container, GrowContext_1417ec0b0* context, void* key, uint32_t newCapacity);
uint32_t hkMapBase_insert(Container_1417ec0b0* container, void* key, ValuePair_1417ec0b0 value, uint32_t arg4);

uint32_t hkMapBase_tryInsert(Container_1417ec0b0* container, void* key, const ValuePair_1417ec0b0* value, uint32_t arg4, uint32_t* out)
{
    int32_t doubled = static_cast<int32_t>(container->countAndFlag & 0x7fffffff) * 2;
    int32_t capacity = static_cast<int32_t>(container->capacity);

    if (doubled > capacity)
    {
        GrowContext_1417ec0b0 context;
        uint32_t status = hkMapBase_resizeTable(container, &context, key, capacity * 2 + 2)->status;
        *out = status;
        if (status != 0)
            return 0;
    }
    else
        *out = 0;

    return hkMapBase_insert(container, key, *value, arg4);
}
}   // namespace f4m_1417ec0b0

// @f4 0x1417ec7c0
// `anonymous namespace'::Writer::writeHeader   hkbinarytagfilewriter.cpp:1017
namespace f4m_1417ec7d0 {
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint64_t);
extern void Writer_writeString(uint64_t, uint64_t);

void Writer_writeHeader(int64_t argument1)
{
  int64_t value1;
  int value2;
  int64_t value3;

  hkOArchive_write32((uint64_t)(argument1), (uint64_t)(0xcab00d1e));
  hkOArchive_write32((uint64_t)(argument1), (uint64_t)(0xd011face));
  hkOArchive_write8u((uint64_t)(argument1), (uint8_t)(2));
  hkOArchive_write8u((uint64_t)(argument1), (uint8_t)(10));
  Writer_writeString((uint64_t)(argument1), (uint64_t)("hk_2014.1.0-r1"));
  hkOArchive_write16u((uint64_t)(argument1), (uint64_t)(0x15));
  hkOArchive_write16u((uint64_t)(argument1), (uint64_t)(*(uint16_t *)(*(int64_t *)(argument1 + 0xb8) + 0x10)));
  value1 = *(int64_t *)(argument1 + 0xb8);
  value2 = 0;
  if (0 < *(int *)(value1 + 0x10)) {
    value3 = 0;
    do {
      hkOArchive_write16u((uint64_t)(argument1), (uint64_t)(*(uint16_t *)(*(int64_t *)(value1 + 8) + value3)));
      value1 = *(int64_t *)(argument1 + 0xb8);
      value2 = value2 + 1;
      value3 = value3 + 2;
    } while (value2 < *(int *)(value1 + 0x10));
  }
  return;
}
}   // namespace f4m_1417ec7d0

// @f4 0x1417ec880
// `anonymous namespace'::Writer::writeInt   hkbinarytagfilewriter.cpp:130
namespace f4m_1417ec890 {
void hkOArchive_write8u(void* writer, uint8_t byte);

void Writer_writeInt(void* writer, int64_t value)
{
    uint64_t encoded;
    if (value == INT64_MIN) {
        hkOArchive_write8u(writer, 0x81);
        encoded = 0x200000000000000ULL;
    } else if (value < 0) {
        encoded = (uint64_t)(-value);
        encoded = (encoded << 1) | 1;
    } else {
        encoded = (uint64_t)value << 1;
    }

    uint8_t byte = (uint8_t)encoded;
    encoded >>= 7;
    byte &= 0x7f;
    while (encoded != 0) {
        byte |= 0x80;
        hkOArchive_write8u(writer, byte);
        byte = (uint8_t)encoded;
        encoded >>= 7;
        byte &= 0x7f;
    }
    hkOArchive_write8u(writer, byte);
}
}   // namespace f4m_1417ec890

// @f4 0x1417ec910
// `anonymous namespace'::Writer::writeObjectReal   hkbinarytagfilewriter.cpp:958
namespace f4m_1417ec920 {
// src: PC_PDB_2019 0x1417ec920

class hkDataClassImpl;
class hkDataObjectImpl;

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkOArchive {
public:
    void* m_vftable;                    // 00
    hkUint32 m_memSizeAndExternalCount; // 08
    int m_count;                        // 0c
    hkStreamWriter* m_writer;           // 10
    unsigned char m_byteSwap;           // 18
    unsigned char m_unused[7];          // 19
};

struct hkStringMapOperations {};

class hkCachedHashMap {
public:
    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;                // 00
    int m_numElems;              // 08
    int m_hashMod;               // 0c
    hkStringMapOperations m_ops; // 10
};

template <typename V>
struct hkStringMap {
    hkCachedHashMap m_map;
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }

protected:
    union {
        hkUint32 m_memSizeAndExternalCount;
        struct {
            hkUint16 m_externalCount;
            hkUint16 m_memSize;
        };
    };
    int m_count;
};

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl() {}
    virtual const void* getWorld();
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass();
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    inline hkDataObject_Handle getHandle() const {
        hkDataObject_Handle nullHandle;
        nullHandle.p0 = 0;
        nullHandle.p1 = 0;
        return m_impl != 0 ? m_impl->getHandle() : nullHandle;
    }
};

namespace {
class Writer {
public:
    struct HandleOps {};

    struct ObjectDetails {
        hkDataObject_Handle handle; // 00
        int bitfieldStartIndex;     // 10
        int objectRememberTag;      // 14
    };

    class ListenerCache {
    public:
        void* m_listener;                                                  // 00
        hkMap<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;      // 08
        hkArray<hkDataObject*, hkContainerTempAllocator> m_cachedObjects;  // 18
    };

    hkOArchive m_oa;                                                     // 00
    hkStringMap<int> m_writtenStrings;                                   // 20
    hkStringMap<int> m_doneClasses;                                      // 38
    int m_currentRememberTag;                                            // 50
    hkMap<hkDataObject_Handle, int, HandleOps> m_detailIndexFromObject;  // 58
    hkArray<unsigned char, hkContainerTempAllocator> m_bitfieldBuf;      // 68
    hkArray<ObjectDetails, hkContainerTempAllocator> m_details;          // 78
    ListenerCache m_listenerCache;                                       // 88
    void* m_log;                                                         // b0
    const void* m_options;                                               // b8

    void writeObjectReal(const hkDataObject& obj);
};
}

void hkOArchive_write8u(hkOArchive* archive, hkUchar value);
int hkCachedHashMap_getWithDefault(hkCachedHashMap* map, const char* key, __int64 defaultValue);
void Writer_writeMembersCommon(Writer* writer, const hkDataObject* obj, const Writer::ObjectDetails* details);
int hkMapBase_getWithDefault(hkMap<hkDataObject_Handle, int, Writer::HandleOps>* map, hkDataObject_Handle key, int defaultValue);
void Writer_writeInt(Writer* writer, __int64 value);

// src: PC_PDB_2019 0x1417ec920
void Writer::writeObjectReal(const hkDataObject& obj) {
    hkDataObject resolvedObj;
    int index;
    if (m_listenerCache.m_listener != 0 && obj.m_impl != 0 &&
        (index = hkMapBase_getWithDefault(&m_listenerCache.m_indexFromHandle, obj.getHandle(), -1)) != -1) {
        resolvedObj.m_impl = m_listenerCache.m_cachedObjects[index]->m_impl;
    } else {
        resolvedObj.m_impl = obj.m_impl;
    }

    if (resolvedObj.m_impl != 0) {
        resolvedObj.m_impl->addExternalReference();
    }

    int classIndex = 0;

    const ObjectDetails* details = &m_details[hkMapBase_getWithDefault(&m_detailIndexFromObject, resolvedObj.getHandle(), -1)];

    hkOArchive_write8u(&m_oa, 8);

    const hkDataClassImpl* dataClass = resolvedObj.m_impl->getClass();
    if (dataClass != 0) {
        classIndex = hkCachedHashMap_getWithDefault(&m_doneClasses.m_map, dataClass->getName(), -1);
    }

    Writer_writeInt(this, classIndex);
    Writer_writeMembersCommon(this, &obj, details);

    resolvedObj.m_impl->removeExternalReference();
}
}   // namespace f4m_1417ec920

// @f4 0x1417ecb70
// `anonymous namespace'::Writer::writeObjectTree   hkbinarytagfilewriter.cpp:1057
namespace f4m_1417ecb80 {
struct Entry { char pad[20]; int id; };          // 24-byte entries
struct Ref {
    virtual void Release(int);
    unsigned short uses;                          // +0x08
    short pad;
    int refs;                                     // +0x0c
};
struct Table {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void Lookup(Ref** out, Entry* e);     // +0x58
};
struct Inner { virtual void v0(); virtual Table* GetTable(); };
struct Source { virtual void v0(); virtual void v1(); virtual Inner* GetInner(); };
struct Owner { char pad[120]; Entry* entries; int count; };   // +0x78, +0x80

void hkOArchive_write8u(Owner*, unsigned char);
__int64 Writer_scanObjectTree(Owner*, Table*, Source**, int);
void Writer_writeHeader(Owner*);
void Writer_writeObjectReal(Owner*, Ref**);

int* Writer_writeObjectTree(Owner* self, int* result, Source** src)
{
    Table* table = (*src)->GetInner()->GetTable();
    Writer_writeHeader(self);
    Writer_scanObjectTree(self, table, src, 0);
    for (int i = 1; i < self->count; ++i) {
        Entry* e = &self->entries[i];
        if (e->id != -1) {
            Ref* ref;
            table->Lookup(&ref, e);
            Writer_writeObjectReal(self, &ref);
            Ref* r = ref;
            if (r) {
                --r->uses;
                if (--r->refs == 0)
                    r->Release(1);
            }
        }
    }
    hkOArchive_write8u(self, 14);
    *result = 0;
    return result;
}
}   // namespace f4m_1417ecb80

// @f4 0x1417ecc70
// `anonymous namespace'::Writer::writeString   hkbinarytagfilewriter.cpp:175
namespace f4m_1417ecc80 {
// src: PC_PDB_2019 0x1417ecc80 (declaration types; members are read and written at byte offsets)

int32_t hkString_strLen(uint8_t*);
int32_t hkOArchive_writeRaw(uint8_t*, uint8_t*, int32_t);
uint64_t hkCachedHashMap_getWithDefault(uint8_t*, uint64_t, uint64_t);
void hkOArchive_write8u(uint64_t, uint8_t);
void hkCachedHashMap_insert(uint8_t*, uint64_t, uint64_t);
void Writer_writeInt(uint64_t, int64_t);

void Writer_writeString(uint64_t a0, uint64_t a1, uint64_t a2)
{
    uint64_t r0;
    int32_t r1;
    if ((a1 != (uint64_t)0)) {
        r0 = hkCachedHashMap_getWithDefault((uint8_t*)(a0 + (uint64_t)0x20), a1, (a2 | 0xffffffffffffffffull));
        if (((uint32_t)r0 == 0xffffffffu)) {
            r1 = hkString_strLen((uint8_t*)a1);
            Writer_writeInt(a0, (int64_t)r1);
            hkOArchive_writeRaw((uint8_t*)a0, (uint8_t*)a1, (int32_t)r1);
            hkCachedHashMap_insert((uint8_t*)(a0 + (uint64_t)0x20), a1, (uint64_t)(int64_t)(int32_t)(*(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) + 1));
            return;
        } else {
            Writer_writeInt(a0, (int64_t)(int32_t)((0 - (uint32_t)r0)));
            return;
        }
    } else {
        hkOArchive_write8u(a0, (uint8_t)0x3);
        return;
    }
}
}   // namespace f4m_1417ecc80

// @f4 0x1417ecd20
// `anonymous namespace'::Writer::writeStructReal   hkbinarytagfilewriter.cpp:971
namespace f4m_1417ecd30 {
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const = 0;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
};

struct RememberedObject {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
};

class Writer;

extern int hkMapBase_getWithDefault(const void* apMap, hkDataObject_Handle aKey, int aDefault);
extern void Writer_writeMembersCommon(Writer* apSelf, const hkDataObject& arObj, const RememberedObject& arRemembered);

class Writer {
public:
    uint8_t pad00[0x58];
    uint8_t m_objectMap[0x20];
    RememberedObject* m_rememberedObjects;

    void writeStructReal(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417ecd30
void Writer::writeStructReal(const hkDataObject& obj) {
    int idx = hkMapBase_getWithDefault(&m_objectMap, obj.getHandle(), -1);
    Writer_writeMembersCommon(this, obj, m_rememberedObjects[idx]);
}
}   // namespace f4m_1417ecd30
