#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1414b1440
// hknpMaterialLibrary::addEntry   hknpmateriallibrary.cpp:64
namespace f4m_1414b1450 {
// src: PC_PDB_2019 0x1414b1450

extern "C" int hkString_memCmp(const void* a, const void* b, int n);

struct hknpMaterialIdBaseDiscriminant {};

typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

struct hknpMaterialId : public hknpMaterialIdBase
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
    hknpMaterialId(const hknpMaterialIdBase& o) : hknpMaterialIdBase(o.m_value) {}
};

class hknpMaterial
{
public:
    struct FreeListArrayOperations {};

    hkStringPtr m_name;
    unsigned int m_isExclusive;
    unsigned int m_flags;
    unsigned char m_triggerType;
    unsigned char m_triggerManifoldTolerance;
    unsigned short m_dynamicFriction;
    unsigned short m_staticFriction;
    unsigned short m_restitution;
    unsigned char m_frictionCombinePolicy;
    unsigned char m_restitutionCombinePolicy;
    unsigned short m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    unsigned char m_massChangerCategory;
    unsigned char m_pad37;
    unsigned short m_massChangerHeavyObjectFactor;
    unsigned short m_softContactForceFactor;
    unsigned short m_softContactDampFactor;
    unsigned char m_softContactSeperationVelocity;
    unsigned char m_pad45[3];
    void* m_surfaceVelocity;
    unsigned short m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    unsigned char m_pad58[6];
    unsigned __int64 m_userData;
    unsigned char m_isShared;
    unsigned char m_pad73[7];

    hknpMaterial(hknpMaterial const& other);
    void synchronizeFlags();
};

template <typename T, typename ID, unsigned int N, typename OPS>
class hkFreeListArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_firstFree;

    void grow(int numEntries);
};

template <typename T>
class hkSignal1
{
public:
    void* m_impl;

    void fire(T id);
};

class hknpMaterialLibrary : public hkReferencedObject
{
public:
    hkSignal1<hknpMaterialId> m_materialAddedSignal;
    hkSignal1<hknpMaterialId> m_materialModifiedSignal;
    hkSignal1<hknpMaterialId> m_materialRemovedSignal;
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;

    hknpMaterialId addEntry(hknpMaterial const& inMaterial) throw();
    hknpMaterialId findEntryByName(char const* name) const;
};

// src: PC_PDB_2019 0x1414b1450
hknpMaterialId hknpMaterialLibrary::addEntry(hknpMaterial const& inMaterial) throw()
{
    hknpMaterial material(inMaterial);
    material.synchronizeFlags();

    if (material.m_isExclusive == 0)
    {
        int numEntries = m_entries.m_size;
        for (int i = 0; i < numEntries; ++i)
        {
            hknpMaterial& entry = m_entries.m_data[i];
            if (entry.m_name.compareTo(material.m_name.cString()) == 0)
            {
                if (hkString_memCmp(&entry.m_isExclusive, &material.m_isExclusive, 64) == 0)
                {
                    if (i == -1)
                        break;
                    m_entries.m_data[(unsigned short)i].m_isShared = 1;
                    return hknpMaterialId(i);
                }
            }
        }
    }

    if (inMaterial.m_name.getLength() > 0)
    {
        if (findEntryByName(inMaterial.m_name.cString()).m_value != 0xffff)
            return hknpMaterialId::invalid();
    }

    if (m_entries.m_firstFree < 0)
        m_entries.grow(8);

    int index = m_entries.m_firstFree;
    hknpMaterial* slot = &m_entries.m_data[(unsigned short)index];
    m_entries.m_firstFree = (int)slot->m_isExclusive;
    new (slot) hknpMaterial(material);
    m_materialAddedSignal.fire(hknpMaterialId(index));
    return hknpMaterialId(index);
}
}   // namespace f4m_1414b1450

// @f4 0x1414b15b0
// hknpMaterialLibrary::addEntry   hknpmateriallibrary.cpp:98
namespace f4m_1414b15c0 {
struct hknpMaterialId { unsigned short m_value; enum { INVALID = 0xffff }; };

struct hkStringPtr {
    int getLength() const;
    operator const char*() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~1ull); }
    const char* m_stringAndFlag;
};

class hknpMaterial { public:
    char pad0[0x1c];
    float m_flag;
    char pad1[80 - 0x20];
};

struct hknpRefMaterial {
    void* vtbl; unsigned int refs; unsigned int pad;
    hknpMaterial m_material;
};

struct hknpMaterialDescriptor {
    hkStringPtr m_name;
    hknpRefMaterial* m_material;
    hknpMaterialId m_materialId;
};

class hknpMaterialLibrary {
public:
    hknpMaterialId addEntry(const hknpMaterialDescriptor& descriptor);
    hknpMaterialId addEntry(const hknpMaterial& material);
    hknpMaterialId findEntryByName(const char* name) const;

    char pad[0x28];
    hknpMaterial* m_entries;
};

// src: PC_PDB_2019 0x1414b15c0
hknpMaterialId hknpMaterialLibrary::addEntry(const hknpMaterialDescriptor& descriptor)
{
    hknpMaterialId id = descriptor.m_materialId;
    if (id.m_value == hknpMaterialId::INVALID || m_entries[id.m_value].m_flag < 0.0f)
    {
        id.m_value = hknpMaterialId::INVALID;
        if (descriptor.m_name.getLength() > 0)
            id = findEntryByName(descriptor.m_name);
        if (id.m_value == hknpMaterialId::INVALID && descriptor.m_material)
            id = addEntry(descriptor.m_material->m_material);
    }
    return id;
}
}   // namespace f4m_1414b15c0

// @f4 0x1414b1740
// hknpMaterialLibrary::removeEntry   hknpmateriallibrary.cpp:141
namespace f4m_1414b1750 {
// Minimal stand-ins for the Havok types this function touches.
struct hknpMaterialId
{
    unsigned short m_value;
};

struct hkStringPtr
{
    char* m_chars;
    ~hkStringPtr();
};

struct hknpMaterial
{
    hkStringPtr m_name;       // +0x00
    int         m_nextFree;   // +0x08
    char        m_pad[0x10];  // +0x0c
    float       m_density;    // +0x1c
    char        m_pad2[0x30]; // +0x20 .. 0x4f

    hknpMaterial();
};

template <typename T>
struct hkSignal1
{
    void* m_listener;
    void fire(T value);
};

struct hkFreeListArray_hknpMaterial
{
    hknpMaterial* m_storage;    // +0x00
    int           m_size;       // +0x08
    int           m_capacity;   // +0x0c
    int           m_freeHead;   // +0x10
    int           m_reserved;   // +0x14
};

struct hkReferencedObject
{
    void* m_vtable;
    int   m_refCount;
    int   m_pad;
};

struct hknpMaterialLibrary : hkReferencedObject
{
    hkSignal1<hknpMaterialId>    m_materialAddedSignal;    // +0x10
    hkSignal1<hknpMaterialId>    m_materialModifiedSignal; // +0x18
    hkSignal1<hknpMaterialId>    m_materialRemovedSignal;  // +0x20
    hkFreeListArray_hknpMaterial m_entries;                // +0x28

    void removeEntry(hknpMaterialId id);
};

// src: PC_PDB_2019 0x1414b1750
void hknpMaterialLibrary::removeEntry(hknpMaterialId id)
{
    hknpMaterialLibrary* const self = this;
    self->m_materialRemovedSignal.fire(id);

    hknpMaterialId const savedId = id;
    hknpMaterial* const entry = self->m_entries.m_storage + savedId.m_value;
    entry->m_name.~hkStringPtr();

    int const previousFree = self->m_entries.m_freeHead;

    if (entry)
    {
        entry->hknpMaterial::hknpMaterial();
    }

    entry->m_nextFree = previousFree;
    entry->m_density = -1.0f;
    self->m_entries.m_freeHead = savedId.m_value;
}
}   // namespace f4m_1414b1750

// @f4 0x1414b1960
// hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator>::~hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414b1970 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1414b1970)

struct hkMemoryAllocator_1414b1970 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1414b1970 {
    uint64_t f[10];
};

template <typename T>
struct hkArray_1414b1970 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1414b1970() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414b1970*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414b1970<Elem_1414b1970>;
}   // namespace f4m_1414b1970

// @f4 0x1414b19d0
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::~hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>   hkfreelistarray.inl:24
namespace f4m_1414b19e0 {
struct Element_1414b19e0 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint32_t unk18;   
    float unk1c;      
    uint64_t unk20;   
    uint64_t unk28;   
    uint64_t unk30;   
    uint64_t unk38;   
    uint64_t unk40;   
    uint64_t unk48;   
};
void hkStringPtr_dtor(void*);

class Allocator_1414b19e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

struct Object_1414b19e0 {
    Element_1414b19e0* data;   
    int32_t count;             
    int32_t capacity;          
};

void hkFreeListArray_dtor(Object_1414b19e0* array)
{
    int index;
    for (index = 0; index < array->count; ++index) {
        Element_1414b19e0* element = &array->data[index];
        if (!(element->unk1c < 0.0f))
            hkStringPtr_dtor((void*)element);
    }

    (&array->count)[0] = 0;
    if (array->capacity >= 0) {
        uint32_t elementCount = static_cast<uint32_t>(array->capacity) & 0x3fffffffu;
        uint32_t bytes = elementCount * 80;
        Allocator_1414b19e0* allocator = reinterpret_cast<Allocator_1414b19e0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }

    array->data = 0;
    array->capacity = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414b19e0

// @f4 0x1414b1ac0
// hknpMaterialLibrary::~hknpMaterialLibrary
namespace f4m_1414b1ad0 {
class Allocator_1414b1ad0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Item_1414b1ad0 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint32_t unk18;      
    float threshold;     
    uint32_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    uint64_t unk48;      
};

struct Nested_1414b1ad0 {
    uint64_t unk00;      
};

struct Object_1414b1ad0 {
    void* vtable;                    
    uint64_t unk08;                  
    Nested_1414b1ad0 nested10;       
    Nested_1414b1ad0 nested18;       
    Nested_1414b1ad0 nested20;       
    Item_1414b1ad0* data;            
    int32_t size;                    
    uint32_t capacity;               
};

extern char hkContainerHeapAllocator_s_alloc;
extern char DAT_142c4a7c0;
void hkStringPtr_dtor(void*);
void hkSignal_destroy(void* object);

static inline Allocator_1414b1ad0* GlobalAllocator_1414b1ad0()
{
    return reinterpret_cast<Allocator_1414b1ad0*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hknpMaterialLibrary_dtor(Object_1414b1ad0* object)
{
    for (int index = 0; index < object->size; ++index) {
        Item_1414b1ad0* item = &object->data[index];
        if (!(item->threshold < 0.0f))
            hkStringPtr_dtor((void*)item);
    }
    (&object->size)[0] = 0;
    uint32_t capacity = object->capacity;
    if ((int32_t)capacity >= 0)
        GlobalAllocator_1414b1ad0()->unk20(object->data, (capacity & 0x3fffffff) * 80);
    object->data = 0;
    object->capacity = 0x80000000;
    hkSignal_destroy(&object->nested20);
    hkSignal_destroy(&object->nested18);
    hkSignal_destroy(&object->nested10);
    object->vtable = reinterpret_cast<uint8_t*>(&DAT_142c4a7c0);
}
}   // namespace f4m_1414b1ad0

// @f4 0x1414b1b90
// hknpMaterialLibrary::operator delete   hknpmateriallibrary.h:35
namespace f4m_1414b1ba0 {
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

void hknpMaterialLibrary_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414b1ba0

// @f4 0x1414b1c20
// hknpMaterialLibrary::`scalar deleting destructor'
namespace f4m_1414b1c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMaterialLibrary_dtor(void* self);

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

hkObj* target_1414b1c30(hkObj* self, uint32_t flags) {
    hknpMaterialLibrary_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414b1c30

// @f4 0x1414b1c80
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::_clear   hkfreelistarray.inl:71
namespace f4m_1414b1c90 {
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hknpMaterialId { unsigned char m_value; };

class hknpMaterial
{
public:
    struct FreeListArrayOperations {};

    hkStringPtr m_name;             // 0x00
    char pad08[0x14];
    float m_marker;                 // 0x1c
    char pad20[0x30];
};

namespace hkTrait { template <int B> struct TraitBool {}; }

struct hkContainerHeapAllocator {};

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
struct hkFreeListArrayElement
{
    T m_value;
};

template <typename T, typename Id, int N, typename Ops>
struct hkFreeListArray
{
    void _clear(hkTrait::TraitBool<1> notUsed);

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

// src: PC_PDB_2019 0x1414b1c90
template <>
void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::_clear(hkTrait::TraitBool<1> notUsed)
{
    for (int i = 0; i < m_elements.m_size; ++i)
    {
        hknpMaterial& m = m_elements.m_data[i].m_value;
        if (!(m.m_marker < 0.0f))
            m.~hknpMaterial();
    }
    m_elements.m_size = 0;
}
}   // namespace f4m_1414b1c90

// @f4 0x1414b1cf0
// hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414b1d00 {
// src: PC_PDB_2019 0x1414b1d00

struct hkMemoryAllocator_1414b1d00 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1414b1d00 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1414b1d00(hkArrayBase_1414b1d00* self, hkMemoryAllocator_1414b1d00* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 80u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1414b1d00

// @f4 0x1414b1d40
// hkSignal1<hknpMaterialId>::_fire   hksignalslots.hxx:124
namespace f4m_1414b1d50 {
struct Arg_1414b1d50 { uint16_t v; };

struct SignalSlot_1414b1d50 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b1d50() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_1414b1d50 arg) = 0;
};

struct Signal_1414b1d50 {
    uintptr_t slots;

    void Fire(Arg_1414b1d50 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b1d50
void Signal_1414b1d50::Fire(Arg_1414b1d50 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b1d50* cur = reinterpret_cast<SignalSlot_1414b1d50*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b1d50* next = reinterpret_cast<SignalSlot_1414b1d50*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b1d50

// @f4 0x1414b1e30
// hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::_reserveExactly   hkarray.inl:65
namespace f4m_1414b1e40 {
struct HashSlot_1414b1e40
{
    uint32_t value;
};

struct HashTable_1414b1e40
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1414b1e40* slot, void* key, HashTable_1414b1e40* table, int capacity, int mode);

HashSlot_1414b1e40* hkArrayBase_reserveExactly(HashTable_1414b1e40* table, HashSlot_1414b1e40* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x50);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414b1e40

// @f4 0x1414b1e80
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::allocate   hkfreelistarray.inl:121
namespace f4m_1414b1e90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    unsigned short m0;
};

extern "C" void hkFreeListArray_grow(Object*, int);
extern "C" void hknpMaterial_ctor(Object2*, void*);

void* hkFreeListArray_allocate(Object* apArg1, Object3* apArg2, void* apArg3)
{
    if (apArg1->m10 < 0)
    {
        hkFreeListArray_grow(apArg1, 8);
    }
    int value2 = apArg1->m10;
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((((unsigned __int64)(unsigned short)value2) * 5) << 4));
    apArg1->m10 = sub->m8;
    hknpMaterial_ctor(sub, apArg3);
    apArg2->m0 = value2;
    return apArg2;
}
}   // namespace f4m_1414b1e90

// @f4 0x1414b1f10
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::clear   hkfreelistarray.inl:41
namespace f4m_1414b1f20 {
// src: PC_PDB_2019 0x1414b1f20
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

template <class T> class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpMaterialId { unsigned short m_value; };

class hknpMaterial
{
public:
    struct FreeListArrayOperations
    {
        static bool isEmpty(const hknpMaterial& m) { return m.m_freeListMarker < 0.0f; }
    };
    hkStringPtr m_name;
    char pad08[0x14];
    float m_freeListMarker; // 0x1c (negative = free slot)
    char pad20[0x30];
};

template <class T, class ID, int GROWTH, class OPS> struct hkFreeListArray
{
    void clear();
    hkArray<T> m_elements;
    int m_firstFree;
};

template <class T, class ID, int GROWTH, class OPS>
void hkFreeListArray<T, ID, GROWTH, OPS>::clear()
{
    for (int i = 0; i < m_elements.getSize(); i++)
    {
        T& element = m_elements[i];
        if (!OPS::isEmpty(element))
            element.~T();
    }
    m_elements.clear();
}

template void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations>::clear();
}   // namespace f4m_1414b1f20

// @f4 0x1414b1f80
// hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414b1f90 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1414b1f90)

struct hkMemoryAllocator_1414b1f90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1414b1f90 {
    uint64_t f[10];
};

template <typename T>
struct hkArray_1414b1f90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1414b1f90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414b1f90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414b1f90<Elem_1414b1f90>;
}   // namespace f4m_1414b1f90

// @f4 0x1414b2010
// hkSignal1<hknpMaterialId>::fire   hksignalslots.hxx:120
namespace f4m_1414b2020 {
struct Arg_1414b2020 { uint16_t v; };

struct SignalSlot_1414b2020 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b2020() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_1414b2020 arg) = 0;
};

struct Signal_1414b2020 {
    uintptr_t slots;

    void Fire(Arg_1414b2020 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b2020
void Signal_1414b2020::Fire(Arg_1414b2020 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b2020* cur = reinterpret_cast<SignalSlot_1414b2020*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b2020* next = reinterpret_cast<SignalSlot_1414b2020*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b2020

// @f4 0x1414b2240
// hkArrayBase<hknpMaterial>::indexOf   hkarray.inl:236
namespace f4m_1414b2250 {
// Havok/Physics/Physics/Dynamics/Material/hknpMaterialLibrary.cpp

class hknpSurfaceVelocity;

int hkString_memCmp(const void* buf1, const void* buf2, int n); // hkString::memCmp

class hknpMaterial
{
public:
	hkStringPtr m_name;                                                     // 0x00
	unsigned int m_isExclusive;                                             // 0x08
	unsigned int m_flags;                                                   // 0x0c
	unsigned char m_triggerType;                                            // 0x10
	unsigned char m_triggerManifoldTolerance;                                // 0x11
	unsigned short m_dynamicFriction;                                        // 0x12
	unsigned short m_staticFriction;                                         // 0x14
	unsigned short m_restitution;                                            // 0x16
	unsigned char m_frictionCombinePolicy;                                   // 0x18
	unsigned char m_restitutionCombinePolicy;                                // 0x19
	unsigned short m_weldingTolerance;                                       // 0x1a
	float m_maxContactImpulse;                                               // 0x1c
	float m_fractionOfClippedImpulseToApply;                                 // 0x20
	unsigned char m_massChangerCategory;                                     // 0x24
	unsigned short m_massChangerHeavyObjectFactor;                           // 0x26
	unsigned short m_softContactForceFactor;                                 // 0x28
	unsigned short m_softContactDampFactor;                                  // 0x2a
	unsigned char m_softContactSeperationVelocity;                           // 0x2c
	hknpSurfaceVelocity* m_surfaceVelocity;                                  // 0x30
	unsigned short m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance; // 0x38
	unsigned __int64 m_userData;                                             // 0x40
	bool m_isShared;                                                        // 0x48

	hkBool operator==(const hknpMaterial& other) const
	{
		return m_name == other.m_name
			&& hkString_memCmp(&m_isExclusive, &other.m_isExclusive, sizeof(hknpMaterial) - 16) == 0;
	}
};

// hkArrayBase<hknpMaterial>::indexOf  // src: PC_PDB_2019 0x1414b2250
// The counter is reached through a reference, so the loop is not rebuilt
// around a strength-reduced element pointer.
int hkArrayBase_indexOf(const hkArrayBase<hknpMaterial>& arr, const hknpMaterial& t, int startIdx, int endIdx)
{
	if (endIdx < 0)
	{
		endIdx = arr.getSize();
	}
	int& i = startIdx;
	for (; i < endIdx; ++i)
	{
		if (arr[i] == t)
		{
			return i;
		}
	}
	return -1;
}
}   // namespace f4m_1414b2250

// @f4 0x1414b2330
// hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::release   hkfreelistarray.inl:138
namespace f4m_1414b2340 {
struct hknpMaterialId
{
    uint16_t m_value;
};

struct hkStringPtr
{
    void* m_ptr;
};

struct hknpMaterial
{
    hkStringPtr m0;
    uint32_t m_nextFree;
    uint8_t pad0c[0x10];
    float m1c;
    uint8_t pad20[0x2c];
};

struct hkFreeListArrayElement_hknpMaterial
{
    hknpMaterial m_value;
};

struct hknpMaterial_FreeListArrayOperations;

template <typename T, typename Id, int N, typename Ops>
struct hkFreeListArray;

template <>
struct hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial_FreeListArrayOperations>
{
    hkFreeListArrayElement_hknpMaterial* m_elements;
    uint64_t pad08;
    int m_firstFree;

    void release(hknpMaterialId index);
};

extern "C" void hkStringPtr_dtor(hkStringPtr* ptr);
extern "C" void hknpMaterial_ctor_2(hknpMaterial* material);

// src: PC_PDB_2019 0x1414b2340
void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial_FreeListArrayOperations>::release(hknpMaterialId index)
{
    hknpMaterial* element = &this->m_elements[index.m_value].m_value;
    hkStringPtr_dtor(&element->m0);
    int previous = this->m_firstFree;
    if (element != 0)
        hknpMaterial_ctor_2(element);
    element->m_nextFree = previous;
    element->m1c = -1.0f;
    this->m_firstFree = index.m_value;
}
}   // namespace f4m_1414b2340

// @f4 0x1414b2390
// hkArray<hkFreeListArrayElement<hknpMaterial>,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1414b23a0 {
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct FormatContext_1414b23a0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;             
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1414b1e40*,void*,HashTable_1414b1e40*,int,int);

void* hkArray_reserveExactly(FormatContext_1414b23a0* context, int* result, uint32_t limit)
{
    int value = (int)(context->flags & 0x3fffffff);
    if (value < (int)limit)
    {
        hkArrayUtil_reserve((HashSlot_1414b1e40*)result, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_1414b1e40*)context, limit, 0x50);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace f4m_1414b23a0

// @f4 0x1414b23e0
// hknpMaterial::FreeListArrayOperations::setEmpty   hknpmaterial.inl:83
namespace f4m_1414b23f0 {
struct FloatFieldObject_1414b23f0
{
    uint64_t unk00;              
    uint32_t value;              
    uint32_t unk0c;              
    uint64_t unk10;              
    uint32_t unk18;              
    uint32_t floatBits;          
};

void hknpMaterial_ctor_2(FloatFieldObject_1414b23f0* object);

void hknpMaterial_FreeListArrayOperations_setEmpty(FloatFieldObject_1414b23f0* object, uint32_t value)
{
    if (object != NULL)
        hknpMaterial_ctor_2(object);
    object->floatBits = 0xbf800000;
    object->value = value;
}
}   // namespace f4m_1414b23f0
