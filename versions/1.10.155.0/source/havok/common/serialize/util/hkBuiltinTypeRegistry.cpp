#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141505490
// hkBuiltinTypeRegistry::addType   hkbuiltintyperegistry.cpp:30
namespace f4m_1415054a0 {
class hkTypeInfo { public: const char* m_typeName; const char* m_scopedName; void* m_finish; void* m_cleanup; const void* m_vtable; unsigned long long m_size; };
class hkClass {
public:
    const char* getName() const;
    int getNumInterfaces() const;
};

class hkClassNameRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void registerClass(const hkClass* klass, const char* name);
};
class hkTypeInfoRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void addType(const hkTypeInfo* info);
};
class hkVtableClassRegistry_x {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void registerVtable(const void* vtable, const hkClass* klass);
};
extern hkClassNameRegistry_x* hkSingleton_s_instance;
extern hkTypeInfoRegistry_x* hkSingleton_s_instance_2;
extern hkVtableClassRegistry_x* hkSingleton_s_instance_3;

class hkBuiltinTypeRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void addType(const hkTypeInfo* info, const hkClass* klass);
};

// src: PC_PDB_2019 0x1415054a0
void hkBuiltinTypeRegistry::addType(const hkTypeInfo* info, const hkClass* klass)
{
    hkClassNameRegistry_x* names = hkSingleton_s_instance;
    names->registerClass(klass, klass->getName());
    hkSingleton_s_instance_2->addType(info);
    if (klass->getNumInterfaces() > 0)
        hkSingleton_s_instance_3->registerVtable(info->m_vtable, klass);
}
}   // namespace f4m_1415054a0

// @f4 0x1415056c0
// hkStringMap<hkClass const *,hkContainerHeapAllocator>::hkStringMap<hkClass const *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1415056d0 {
// src: PC_PDB_2019 0x1415056d0
// hkStringMap<hkClass const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkClass const*, hkContainerHeapAllocator>;
}   // namespace f4m_1415056d0

// @f4 0x141505720
// hkDefaultBuiltinTypeRegistry::hkDefaultBuiltinTypeRegistry   hkbuiltintyperegistry.cpp:43
namespace f4m_141505730 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142dbd218[];
void hkDefaultBuiltinTypeRegistry_init(Object*);

void* hkDefaultBuiltinTypeRegistry_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dbd218;
    hkDefaultBuiltinTypeRegistry_init(apArg1);
    return apArg1;
}
}   // namespace f4m_141505730

// @f4 0x141505750
// hkDefaultClassNameRegistry::hkDefaultClassNameRegistry   hkdefaultclassnameregistry.h:21
namespace f4m_141505760 {
// addr: 0x141505760
// src: reasoned name -- hkDefaultClassNameRegistry constructor

struct hkStringMapOperations_141505760 {};

struct hkCachedHashMap_141505760 {
    void* impl;
};

void hkCachedHashMap_ctor(hkCachedHashMap_141505760* self, hkStringMapOperations_141505760 ops);

extern void* DAT_142dbd0e8[];
extern const char DAT_142dbcc80[];
extern void* DAT_142dbd158[];

struct hkDefaultClassNameRegistry_141505760 {
    void* vtable;
    uint32_t memSizeAndRefCount;
    const char* name;
    hkCachedHashMap_141505760 map;
};

hkDefaultClassNameRegistry_141505760* hkDefaultClassNameRegistry_ctor(hkDefaultClassNameRegistry_141505760* self)
{
    self->memSizeAndRefCount = 0xffff0001u;
    self->vtable = DAT_142dbd0e8;
    self->name = DAT_142dbcc80;
    hkCachedHashMap_ctor(&self->map, hkStringMapOperations_141505760());
    self->vtable = DAT_142dbd158;
    return self;
}
}   // namespace f4m_141505760

// @f4 0x1415057a0
// hkDynamicClassNameRegistry::hkDynamicClassNameRegistry   hkdynamicclassnameregistry.h:23
namespace f4m_1415057b0 {
extern const void* const DAT_142dbd0e8[];

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
};

void hkCachedHashMap_ctor(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, hkStringMapOperations operations);

struct hkClassNameRegistry
{
    const void* vtable;
    uint32_t field08;
    uint8_t pad0C[4];
};

struct hkDynamicClassNameRegistry : hkClassNameRegistry
{
    const char* m_name;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    // src: PC_PDB_2019 0x1415057b0
    hkDynamicClassNameRegistry(char const* name);
};

hkDynamicClassNameRegistry::hkDynamicClassNameRegistry(char const* name)
{
    m_name = name;
    vtable = DAT_142dbd0e8;
    field08 = 0xffff0001u;
    hkCachedHashMap_ctor(&m_map, hkStringMapOperations());
}
}   // namespace f4m_1415057b0

// @f4 0x141505810
// hkArray<hkClass const *,hkContainerHeapAllocator>::~hkArray<hkClass const *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141505820 {
class hkClass;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141505820
template <>
hkArray<const hkClass*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(const hkClass*)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141505820

// @f4 0x141505880
// hkPointerMap<void const *,hkClass const *,hkContainerHeapAllocator>::~hkPointerMap<void const *,hkClass const *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141505890 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141505890

// @f4 0x1415058f0
// hkDefaultClassNameRegistry::~hkDefaultClassNameRegistry
namespace f4m_141505900 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void hkCachedHashMap_dtor(void*);

void* hkDefaultClassNameRegistry_dtor(Object* apArg1)
{
    hkCachedHashMap_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141505900

// @f4 0x141505920
// hkDynamicClassNameRegistry::~hkDynamicClassNameRegistry
namespace f4m_141505930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void hkCachedHashMap_dtor(void*);

void* hkDynamicClassNameRegistry_dtor(Object* apArg1)
{
    hkCachedHashMap_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141505930

// @f4 0x141505960
// hkVtableClassRegistry::~hkVtableClassRegistry
namespace f4m_141505970 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void* hkVtableClassRegistry_dtor(Object* apArg1)
{
    hkMapBase_clearAndDeallocate(&apArg1->m10, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141505970

// @f4 0x1415059a0
// hkBuiltinTypeRegistry::operator new   hkbuiltintyperegistry.h:24
namespace f4m_1415059b0 {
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

void hkBuiltinTypeRegistry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1415059b0

// @f4 0x1415059d0
// hkDefaultClassNameRegistry::operator new   hkdefaultclassnameregistry.h:20
namespace f4m_1415059e0 {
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

void hkDefaultClassNameRegistry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1415059e0

// @f4 0x141505a00
// hkTypeInfoRegistry::operator new   hktypeinforegistry.h:22
namespace f4m_141505a10 {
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

void hkTypeInfoRegistry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141505a10

// @f4 0x141505a30
// hkVtableClassRegistry::operator new   hkvtableclassregistry.h:23
namespace f4m_141505a40 {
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

void hkVtableClassRegistry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141505a40

// @f4 0x141505a60
// hkBuiltinTypeRegistry::operator delete   hkbuiltintyperegistry.h:24
namespace f4m_141505a70 {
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

void hkBuiltinTypeRegistry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505a70

// @f4 0x141505ab0
// hkClassNameRegistry::operator delete   hkclassnameregistry.h:17
namespace f4m_141505ac0 {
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

void hkClassNameRegistry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505ac0

// @f4 0x141505b00
// hkDefaultClassNameRegistry::operator delete   hkdefaultclassnameregistry.h:20
namespace f4m_141505b10 {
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

void hkDefaultClassNameRegistry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505b10

// @f4 0x141505b50
// hkDynamicClassNameRegistry::operator delete   hkdynamicclassnameregistry.h:20
namespace f4m_141505b60 {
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

void hkDynamicClassNameRegistry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505b60

// @f4 0x141505ba0
// hkVtableClassRegistry::operator delete   hkvtableclassregistry.h:23
namespace f4m_141505bb0 {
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

void hkVtableClassRegistry_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141505bb0

// @f4 0x141505c00
// hkBuiltinTypeRegistry::`scalar deleting destructor'
namespace f4m_141505c10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141505c10(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141505c10

// @f4 0x141505c60
// hkClassNameRegistry::`scalar deleting destructor'
namespace f4m_141505c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141505c70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141505c70

// @f4 0x141505cc0
// hkDefaultBuiltinTypeRegistry::`scalar deleting destructor'
namespace f4m_141505cd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141505cd0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141505cd0

// @f4 0x141505d20
// hkDefaultClassNameRegistry::`scalar deleting destructor'
namespace f4m_141505d30 {
void hkCachedHashMap_dtor(void* self);

extern char DAT_142c4a7c0;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Allocator_141505d30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_141505d30 {
    char pad00[0x58];
    Allocator_141505d30* allocator;
};

struct Object_141505d30 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
    char pad0c[0x0c];
};

Object_141505d30* hkDefaultClassNameRegistry_scalar_deleting_destructor(Object_141505d30* self, int flags)
{
    hkCachedHashMap_dtor((char*)self + 0x18);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x38;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock_141505d30* tls = (TlsBlock_141505d30*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator_141505d30* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_141505d30

// @f4 0x141505d90
// hkDynamicClassNameRegistry::`scalar deleting destructor'
namespace f4m_141505da0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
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
extern unsigned char DAT_142c4a7c0[];
void hkCachedHashMap_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDynamicClassNameRegistry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkCachedHashMap_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141505da0

// @f4 0x141505e00
// hkVtableClassRegistry::`scalar deleting destructor'
namespace f4m_141505e10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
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
extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkVtableClassRegistry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    hkMapBase_clearAndDeallocate(&apArg1->m10, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141505e10

// @f4 0x141505ec0
// hkArrayBase<hkClass const *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141505ed0 {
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
}   // namespace f4m_141505ed0

// @f4 0x141505f20
// hkArrayBase<hkClass const *>::_expandOne   hkarray.inl:361
namespace f4m_141505f30 {
// src: PC_PDB_2019 0x141505f30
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

struct hkClass
{
	struct hkClass;;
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

// src: PC_PDB_2019 0x141505f30
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<const hkClass*>;
}   // namespace f4m_141505f30

// @f4 0x141505f70
// hkArrayBase<hkClass const *>::_pushBack   hkarray.inl:274
namespace f4m_141505f80 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkClass;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141505f80
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkClass*>::_pushBack(hkMemoryAllocator& alloc, const hkClass* const& t);
}   // namespace f4m_141505f80

// @f4 0x141505fd0
// hkArray<hkClass const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141505fe0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141505fe0)

struct hkMemoryAllocator_141505fe0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141505fe0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141505fe0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141505fe0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141505fe0<Elem_141505fe0>;
}   // namespace f4m_141505fe0

// @f4 0x141506030
// hkArray<hkClass const *,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141506040 {
struct QwordArray_141506040 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_141506040* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_141506040* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141506040

// @f4 0x141506090
// hkDynamicClassNameRegistry::getClassByName   hkdynamicclassnameregistry.h:39
namespace f4m_1415060a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkCachedHashMap_getWithDefault(void*, void*, int);

void hkDynamicClassNameRegistry_getClassByName(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault(&apArg1->m18, apArg2, 0);
}
}   // namespace f4m_1415060a0

// @f4 0x1415060a0
// hkVtableClassRegistry::getClassFromVirtualInstance   hkvtableclassregistry.h:41
namespace f4m_1415060b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault(void*, void*, int);

void hkVtableClassRegistry_getClassFromVirtualInstance(Object2* apArg1, Object* apArg2)
{
    hkMapBase_getWithDefault(&apArg1->m10, apArg2->m0, 0);
}
}   // namespace f4m_1415060b0

// @f4 0x1415060b0
// hkVtableClassRegistry::getClassFromVtable   hkvtableclassregistry.h:31
namespace f4m_1415060c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault(void*, void*, int);

void hkVtableClassRegistry_getClassFromVtable(Object* apArg1, void* apArg2)
{
    hkMapBase_getWithDefault(&apArg1->m10, apArg2, 0);
}
}   // namespace f4m_1415060c0

// @f4 0x1415060c0
// hkDefaultBuiltinTypeRegistry::getClassNameRegistry   hkbuiltintyperegistry.cpp:61
namespace f4m_1415060d0 {
extern void* hkSingleton_s_instance;

void* hkDefaultBuiltinTypeRegistry_getClassNameRegistry()
{
    return hkSingleton_s_instance;
}
}   // namespace f4m_1415060d0

// @f4 0x1415060d0
// hkDynamicClassNameRegistry::getClasses   hkdynamicclassnameregistry.h:45
namespace f4m_1415060e0 {
// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415060e0
void hkDynamicClassNameRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkStringMap<const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.expandOne() = m_map.getValue(iter);
        iter = m_map.getNext(iter);
    }
}
}   // namespace f4m_1415060e0

// @f4 0x141506190
// hkVtableClassRegistry::getClasses   hkvtableclassregistry.h:59
namespace f4m_1415061a0 {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Appends every registered class to classes.
// src: PC_PDB_2019 0x1415061a0
void hkVtableClassRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.pushBack(m_map.getValue(iter));
        iter = m_map.getNext(iter);
    }
}
}   // namespace f4m_1415061a0

// @f4 0x141506320
// hkDynamicClassNameRegistry::getName   hkdynamicclassnameregistry.h:27
namespace f4m_141506330 {
// hkDynamicClassNameRegistry_getName: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDynamicClassNameRegistry_getName(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141506330

// @f4 0x141506330
// hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getNext   hkmap.h:298
namespace f4m_141506340 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkMapBase_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_141506340

// @f4 0x141506370
// hkPointerMap<void const *,hkClass const *,hkContainerHeapAllocator>::getNext   hkpointermap.h:269
namespace f4m_141506380 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_141506380

// @f4 0x1415063b0
// hkStringMap<hkClass const *,hkContainerHeapAllocator>::getNext   hkstringmap.h:155
namespace f4m_1415063c0 {
void hkCachedHashMap_getNext();

void hkStringMap_getNext(void)
{
    hkCachedHashMap_getNext();
    return;
}
}   // namespace f4m_1415063c0

// @f4 0x1415063c0
// hkArrayBase<hkClass const *>::getSize   hkarray.inl:41
namespace f4m_1415063d0 {
// src: PC_PDB_2019 0x1415063d0  int hkArrayBase<hkClass const*>::hkArrayBase_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_1415063d0

// @f4 0x1415063d0
// hkDefaultBuiltinTypeRegistry::getTypeInfoRegistry   hkbuiltintyperegistry.cpp:56
namespace f4m_1415063e0 {
extern void* hkSingleton_s_instance_2;

void* hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry()
{
    return hkSingleton_s_instance_2;
}
}   // namespace f4m_1415063e0

// @f4 0x1415063e0
// hkMapBase<unsigned __int64,unsigned __int64,hkMapOperations<unsigned __int64> >::getValue   hkmap.h:282
namespace f4m_1415063f0 {
struct Table_1415063f0
{
    void** entries;   
};

void* hkMapBase_getValue(Table_1415063f0* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_1415063f0

// @f4 0x1415063f0
// hkPointerMap<void const *,hkClass const *,hkContainerHeapAllocator>::getValue   hkpointermap.h:257
namespace f4m_141506400 {
struct Table_141506400
{
    void** entries;   
};

void* hkPointerMap_getValue(Table_141506400* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_141506400

// @f4 0x141506400
// hkStringMap<hkClass const *,hkContainerHeapAllocator>::getValue   hkstringmap.h:143
namespace f4m_141506410 {
void hkCachedHashMap_getValue();

void hkStringMap_getValue(void)
{
    hkCachedHashMap_getValue();
    return;
}
}   // namespace f4m_141506410

// @f4 0x141506410
// hkTypeInfo::getVtable   hktypeinfo.h:45
namespace f4m_141506420 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hkTypeInfo_getVtable();
};

// hkTypeInfo_getVtable: returns the pointer stored at offset 0x20 of the object.
void * Object20::hkTypeInfo_getVtable()
{
    return this->unk20;
}
}   // namespace f4m_141506420

// @f4 0x141506420
// hkDefaultBuiltinTypeRegistry::getVtableClassRegistry   hkbuiltintyperegistry.cpp:66
namespace f4m_141506430 {
extern void* hkSingleton_s_instance_3;

void* hkDefaultBuiltinTypeRegistry_getVtableClassRegistry()
{
    return hkSingleton_s_instance_3;
}
}   // namespace f4m_141506430

// @f4 0x141506430
// hkPointerMap<void const *,hkClass const *,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_141506440 {
void hkMapBase_getWithDefault();

void hkPointerMap_getWithDefault(void)
{
    hkMapBase_getWithDefault();
    return;
}
}   // namespace f4m_141506440

// @f4 0x141506440
// hkStringMap<hkClass const *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_141506450 {
void hkCachedHashMap_getWithDefault();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault();
    return;
}
}   // namespace f4m_141506450

// @f4 0x141506450
// hkDefaultBuiltinTypeRegistry::init   hkbuiltintyperegistry.cpp:49
namespace f4m_141506460 {
// src: reasoned (stand-in types)
class hkTypeInfo;
class hkClass;
class hkVtableClassRegistry {
public:
    void registerList(const hkTypeInfo* const* typeInfos, const hkClass* const* classes);
};
class hkTypeInfoRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void registerClassList(const hkClass* const* classes);  // slot 10, 0x50
};
class hkDumbRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void addType(const hkTypeInfo* info);  // slot 4, 0x20
};

extern hkTypeInfoRegistry* hkSingleton_s_instance;      // src: reasoned
extern hkDumbRegistry* hkSingleton_s_instance_2;          // src: reasoned
extern hkVtableClassRegistry* hkSingleton_s_instance_3;   // src: reasoned
extern const hkClass* hkHavokCurrentClasses_hkHavokDefaultClassRegistry[];         // src: reasoned
extern const hkTypeInfo* hkBuiltinTypeRegistry_StaticLinkedTypeInfos[];      // src: reasoned
extern const hkClass* hkBuiltinTypeRegistry_StaticLinkedClasses[];         // src: reasoned

class hkBuiltinTypeRegistry {
public:
    virtual void init();
};

// src: PC_PDB_2019 0x141506460
class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    virtual void init();
};

void hkDefaultBuiltinTypeRegistry::init() {
    hkSingleton_s_instance->registerClassList((const hkClass* const*)hkHavokCurrentClasses_hkHavokDefaultClassRegistry);
    hkDumbRegistry* reg = hkSingleton_s_instance_2;
    for (const hkTypeInfo* const* p = hkBuiltinTypeRegistry_StaticLinkedTypeInfos; *p; ++p) {
        reg->addType(*p);
    }
    hkSingleton_s_instance_3->registerList(hkBuiltinTypeRegistry_StaticLinkedTypeInfos, hkBuiltinTypeRegistry_StaticLinkedClasses);
}
}   // namespace f4m_141506460

// @f4 0x141506570
// hkStringMap<hkClass const *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141506580 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141506580

// @f4 0x141506590
// hkDynamicClassNameRegistry::merge   hkdynamicclassnameregistry.h:76
namespace f4m_1415065a0 {
// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual void setName(const char* name);
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;
    virtual void registerClass(const hkClass* klass, const char* name = 0);
    virtual void registerList(const hkClass* const* classes);
    virtual void merge(const hkStringMap<const hkClass*>& mergeFromMap);
    virtual void merge(const hkClassNameRegistry& mergeFrom);

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415065a0
void hkDynamicClassNameRegistry::merge(const hkStringMap<const hkClass*>& mergeFromMap)
{
    hkStringMap<const hkClass*>::Iterator iter = mergeFromMap.getIterator();
    while (mergeFromMap.isValid(iter))
    {
        registerClass(mergeFromMap.getValue(iter));
        iter = mergeFromMap.getNext(iter);
    }
}
}   // namespace f4m_1415065a0

// @f4 0x141506620
// hkDynamicClassNameRegistry::merge   hkdynamicclassnameregistry.h:87
namespace f4m_141506630 {
class Allocator_1415036a0;

class Source_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* out);   
};

class Target_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* item, void* unused);   
};

class Allocator_141506630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct PtrArray_141506630 {
    void** data;      
    uint32_t size;    
    uint32_t capacity;
};

extern Allocator_1415036a0 hkContainerHeapAllocator_s_alloc;

void hkDynamicClassNameRegistry_merge(Target_141506630* target, Source_141506630* source)
{
    PtrArray_141506630 collected;
    collected.data = 0;
    collected.size = 0;
    collected.capacity = 0x80000000;

    source->unk30(&collected);

    for (int index = 0; index < (int)collected.size; ++index) {
        void* item = collected.data[index];
        target->unk40(item, 0);
    }

    uint32_t capacity = collected.capacity;
    collected.size = 0;
    if ((int)capacity >= 0) {
        Allocator_141506630* allocator = reinterpret_cast<Allocator_141506630*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(collected.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace f4m_141506630

// @f4 0x1415066e0
// hkArray<hkClass const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1415066f0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1415066f0

// @f4 0x141506740
// hkDynamicClassNameRegistry::registerClass   hkdynamicclassnameregistry.h:59
namespace f4m_141506750 {
struct Object_141506750
{
    void* unk00;
    void* unk08;
    void* unk10;
};

void* hkClass_getName(void* self);
void hkCachedHashMap_insert(void* self, void* arg1, void* arg2);

void hkDynamicClassNameRegistry_registerClass(Object_141506750* self, void* arg1, void* arg2)
{
    if (arg2 == 0)
        arg2 = hkClass_getName(arg1);

    hkCachedHashMap_insert((char*)self + 0x18, arg2, arg1);
}
}   // namespace f4m_141506750

// @f4 0x141506780
// hkDynamicClassNameRegistry::registerList   hkdynamicclassnameregistry.h:65
namespace f4m_141506790 {
struct Object_141506790;

struct Processor_141506790
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(Object_141506790* entry, int flags);
};

void hkDynamicClassNameRegistry_registerList(Processor_141506790* processor, Object_141506790** entries)
{
    Object_141506790** current = entries;
    Object_141506790* entry = *current;
    while (entry != 0) {
        processor->unk40(entry, 0);
        entry = *(++current);
    }
}
}   // namespace f4m_141506790

// @f4 0x1415067d0
// hkTypeInfoRegistry::registerList   hktypeinforegistry.h:67
namespace f4m_1415067e0 {
struct ItemLink_1415067e0
{
    void* value;
    ItemLink_1415067e0* next;
};

struct Receiver_1415067e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
};

void hkTypeInfoRegistry_registerList(Receiver_1415067e0* receiver, ItemLink_1415067e0* item)
{
    void* value = item->value;
    while (value != 0) {
        receiver->unk20(value);
        item = (ItemLink_1415067e0*)((char*)item + 8);
        value = *(void**)((char*)item + 0);
    }
}
}   // namespace f4m_1415067e0

// @f4 0x141506a90
// hkSingleton<hkTypeInfoRegistry>::replaceInstance   hksingleton.h:34
namespace f4m_141506aa0 {
// src: PC_PDB_2019 0x141506aa0
class hkReferencedObject
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable volatile long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

class hkTypeInfoRegistry : public hkReferencedObject
{
};

extern hkTypeInfoRegistry* hkSingleton_s_instance_2; // hkSingleton<hkTypeInfoRegistry>::s_instance

template <class T> class hkSingleton
{
public:
    static void replaceInstance(T* t)
    {
        if (hkSingleton_s_instance_2)
            hkSingleton_s_instance_2->removeReference();
        hkSingleton_s_instance_2 = t;
    }
};

template void hkSingleton<hkTypeInfoRegistry>::replaceInstance(hkTypeInfoRegistry*);
}   // namespace f4m_141506aa0

// @f4 0x141506af0
// hkSingleton<hkVtableClassRegistry>::replaceInstance   hksingleton.h:34
namespace f4m_141506b00 {
// src: PC_PDB_2019 0x141506b00
// Havok/Common/Serialize/Util/hkBuiltinTypeRegistry.cpp: swaps the vtable class registry singleton, dropping
// the reference the old instance held.

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: PC_PDB_2019 (hkSingleton<T>)
template <class T>
class hkSingleton
{
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
};

extern hkVtableClassRegistry* hkSingleton_s_instance_3;   // hkSingleton<hkVtableClassRegistry>::s_instance

template <>
void hkSingleton<hkVtableClassRegistry>::replaceInstance(hkVtableClassRegistry* t)
{
    if (hkSingleton_s_instance_3)
    {
        hkSingleton_s_instance_3->removeReference();
    }
    hkSingleton_s_instance_3 = t;
}
}   // namespace f4m_141506b00

// @f4 0x141506b50
// hkDynamicClassNameRegistry::setName   hkdynamicclassnameregistry.h:33
namespace f4m_141506b60 {
// src: PC_PDB_2019 0x141506b60
class hkDynamicClassNameRegistry {
public:
    virtual void setName(char const *);
};

void hkDynamicClassNameRegistry::setName(char const * value)
{
    *reinterpret_cast<char const **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = value;
}
}   // namespace f4m_141506b60

// @f4 0x142adfe80
// hkHavokCurrentClasses::`dynamic initializer for 'hkHavokDefaultClassRegistry''   hkbuiltintyperegistry.cpp:26
namespace f4m_142adfe90 {
extern unsigned char hkBuiltinTypeRegistry_StaticLinkedClasses[];
extern unsigned char hkHavokCurrentClasses_hkHavokDefaultClassRegistry[];

void hkStaticClassNameRegistry_ctor(void*, void*, uint32_t, const char*);
void atexit_f(void (*)());
void hkHavokCurrentClasses_destroy_hkHavokDefaultClassRegistry();

void hkHavokCurrentClasses_init_hkHavokDefaultClassRegistry(void*, void*, uint32_t value3)
{
    hkStaticClassNameRegistry_ctor(hkHavokCurrentClasses_hkHavokDefaultClassRegistry, hkBuiltinTypeRegistry_StaticLinkedClasses, value3 | 0xffffffff, "hk_2014.1.0-r1");
    atexit_f(hkHavokCurrentClasses_destroy_hkHavokDefaultClassRegistry);
}
}   // namespace f4m_142adfe90

// @f4 0x142adfec0
// `dynamic initializer for 'hkSingletonRegisterhkBuiltinTypeRegistry''   hkbuiltintyperegistry.cpp:99
namespace f4m_142adfed0 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_14382a5d8;
    extern float hkSingletonRegisterhkBuiltinTypeRegistry_f;
}

void init_hkSingletonRegisterhkBuiltinTypeRegistry() {
    void* temp = hkSingletonInitList_f;
    DAT_14382a5d8 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkBuiltinTypeRegistry_f;
}
}   // namespace f4m_142adfed0

// @f4 0x142bfc070
// hkHavokCurrentClasses::`dynamic atexit destructor for 'hkHavokDefaultClassRegistry''
namespace f4m_142bfc080 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* hkHavokCurrentClasses_hkHavokDefaultClassRegistry;

void hkHavokCurrentClasses_destroy_hkHavokDefaultClassRegistry()
{
    hkHavokCurrentClasses_hkHavokDefaultClassRegistry = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfc080
