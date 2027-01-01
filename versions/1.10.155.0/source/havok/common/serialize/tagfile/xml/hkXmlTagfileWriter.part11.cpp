#include "f4_common.h"
#include <cstdint>
#include <new>
#include "havok_base.h"
#include <string.h>

// @f4 0x1417f1060
// hkMath::max2<int,int>   hkssemathfuncs.inl:823
namespace f4m_1417f1070 {
int hkMath_max2(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1417f1070

// @f4 0x1417f1cb0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>   hkmap.cxx:33
namespace f4m_1417f1cc0 {
void hkMapBase_init(void*);

void* hkMapBase_ctor(void* apArg1)
{
    hkMapBase_init(apArg1);
    return apArg1;
}
}   // namespace f4m_1417f1cc0

// @f4 0x1417f1d80
// `anonymous namespace'::Indenter::Indenter   hkxmltagfilewriter.cpp:137
namespace f4m_1417f1d90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    unsigned char m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

Object* Indenter_ctor(Object* apArg1, int apArg2, unsigned char apArg3)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m14 = apArg3;
    if (apArg1->m8 == ((&apArg1->mc)[0] & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 1);
    }
    auto t1 = apArg1->m8;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)t1);
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417f1d90

// @f4 0x1417f1f50
// `anonymous namespace'::Context::~Context
namespace f4m_1417f1f60 {
class Object_1417f1f60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern "C" Object_1417f1f60 hkContainerHeapAllocator_s_alloc;

void SeenObjects_dtor(uint64_t* object);

struct ValueBuffer_1417f1f60 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void Context_dtor(ValueBuffer_1417f1f60* buffer)
{
    SeenObjects_dtor(&buffer->unk18);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Object_1417f1f60* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f1f60

// @f4 0x1417f1fb0
// `anonymous namespace'::Indenter::~Indenter
namespace f4m_1417f1fc0 {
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

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void Indenter_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f1fc0

// @f4 0x1417f2010
// `anonymous namespace'::SeenObjects::~SeenObjects
namespace f4m_1417f2020 {
struct Object;
struct Allocator;
struct Entry;

struct Allocator {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void deallocate(void* ptr, unsigned int bytes);
};

struct Entry {
    virtual void release(int);
    uint16_t m8;
    uint8_t pada[0x2];
    int mc;
};

struct Object {
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
    uint8_t pad20[0x8];
    void* m28;
    int m30;
    int m34;
    void* m38;
    int m40;
    int m44;
    uint8_t m48;
};

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkCachedHashMap_dtor(void*) throw();
extern "C" void hkMapBase_clearAndDeallocate(Object*, void*) throw();

void SeenObjects_dtor(Object* apArg1)
{
    hkCachedHashMap_dtor((uint8_t*)apArg1 + 0x48);
    int value2 = apArg1->m44;
    apArg1->m40 = 0;
    if (value2 >= 0)
        ((Allocator*)hkContainerHeapAllocator_s_alloc)->deallocate(apArg1->m38, (value2 & 0x3fffffff) * 8);
    apArg1->m38 = 0;
    (&apArg1->m44)[0] = 0x80000000;

    int count = apArg1->m30;
    void** entries = (void**)apArg1->m28;
    for (int64_t index = (int64_t)(count - 1); index >= 0; --index)
    {
        Entry* entry = (Entry*)entries[index];
        if (entry)
        {
            entry->m8 += 0xffff;
            if (--entry->mc == 0)
                entry->release(1);
        }
    }

    int value12 = apArg1->m34;
    apArg1->m30 = 0;
    if (value12 >= 0)
        ((Allocator*)hkContainerHeapAllocator_s_alloc)->deallocate(apArg1->m28, (value12 & 0x3fffffff) * 8);
    apArg1->m28 = 0;
    (&apArg1->m34)[0] = 0x80000000;

    int value14 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value14 >= 0)
        ((Allocator*)hkContainerHeapAllocator_s_alloc)->deallocate(apArg1->m10, (value14 & 0x3fffffff) * 16);
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;

    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
}
}   // namespace f4m_1417f2020

// @f4 0x1417f2970
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::clear   hkmap.cxx:56
namespace f4m_1417f2980 {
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
}   // namespace f4m_1417f2980

// @f4 0x1417f2a00
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::clearAndDeallocate   hkmap.cxx:67
namespace f4m_1417f2a10 {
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
}   // namespace f4m_1417f2a10

// @f4 0x1417f2b80
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::findOrInsertKey   hkmap.cxx:167
namespace f4m_1417f2b90 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot1417f2b90
{
    hkUint32 m_enum;
};

extern "C" void hkMapBase_resizeTable(void* self, ResultSlot1417f2b90* pResult, hkMemoryAllocator& alloc, int newcap);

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
class MapBase1417f2b90
{
public:
    struct Entry1417f2b90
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
    // src: PC_PDB_2019 0x1417f2b90
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot1417f2b90 result;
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

    Entry1417f2b90* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase1417f2b90<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase1417f2b90<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace f4m_1417f2b90

// @f4 0x1417f2c50
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::get   hkmap.cxx:200
namespace f4m_1417f2c60 {
// src: PC_PDB_2019 0x1417f2c60

struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    Enum m_enum;

    __forceinline hkResult() {}
    __forceinline hkResult(Enum e) : m_enum(e) {}
    __forceinline hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

namespace
{
    struct HandleOps {};
}

extern "C" int hkMapBase_findKey(const void* thiz, hkDataObject_Handle key);

template <typename Key, typename Value, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        Key key;
        Value val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkResult get(Key key, Value* out) const;
};

template <typename Key, typename Value, typename Ops>
hkResult hkMapBase<Key, Value, Ops>::get(Key key, Value* out) const
{
    int it = hkMapBase_findKey(this, key);
    if (it <= m_hashMod)
    {
        *out = m_elem[it].val;
        return hkResult(hkResult::HK_SUCCESS);
    }
    return hkResult(hkResult::HK_FAILURE);
}

template hkResult hkMapBase<hkDataObject_Handle, int, HandleOps>::get(hkDataObject_Handle key, int* out) const;
}   // namespace f4m_1417f2c60

// @f4 0x1417f2de0
// `anonymous namespace'::SeenObjects::getObjectId   hkxmltagfilewriter.cpp:226
namespace f4m_1417f2df0 {
struct hkDataObject_Handle {
    uint64_t low;
    uint64_t high;
};

struct Provider {
    virtual ~Provider() {}
    virtual hkDataObject_Handle getHandle() const;
};

extern int hkMapBase_getWithDefault(void* map, hkDataObject_Handle key, int defaultValue);

int SeenObjects_getObjectId(void* map, Provider* const* provider)
{
    hkDataObject_Handle key = {};
    const hkDataObject_Handle* selected;
    if (*provider) {
        selected = &(*provider)->getHandle();
    } else {
        hkDataObject_Handle empty(key);
        selected = &empty;
    }
    return hkMapBase_getWithDefault(map, *selected, -1);
}
}   // namespace f4m_1417f2df0

// @f4 0x1417f2ea0
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::getWithDefault   hkmap.cxx:212
namespace f4m_1417f2eb0 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

namespace
{
struct HandleOps
{
    static unsigned hash(const hkDataObject_Handle& key, unsigned mod)
    {
        return (((unsigned)((unsigned __int64)key.p0 >> 4)) * 0x9e3779b1u) & mod;
    }
    static bool isEmpty(const hkDataObject_Handle& key) { return key.p0 == (void*)-1; }
    static bool equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
    {
        return a.p0 == b.p0 && a.p1 == b.p1;
    }
};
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

    V getWithDefault(K key, V def) const;

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1417f2eb0
template <>
int hkMapBase<hkDataObject_Handle, int, HandleOps>::getWithDefault(hkDataObject_Handle key, int def) const
{
    if (m_hashMod > 0)
    {
        unsigned i = HandleOps::hash(key, m_hashMod);
        while (!HandleOps::isEmpty(m_elem[i].key))
        {
            if (HandleOps::equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & m_hashMod;
        }
    }
    return def;
}
}   // namespace f4m_1417f2eb0

// @f4 0x1417f2f80
// hkMapBase<hkDataObject_Handle,int,`anonymous namespace'::HandleOps>::init   hkmap.cxx:39
namespace f4m_1417f2f90 {
// src: PC_PDB_2019 0x1417f2f90
// Initializes an hkMapBase<hkDataObject_Handle, int, HandleOps> buffer and marks all keys invalid (-1).

struct HandleMapPair
{
    uint64_t key0;
    uint64_t key1;
    int value;
    int pad14;
};

struct HandleMap
{
    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;

    void hkMapBase_init(void* ptr, int sizeInBytes);
};

void HandleMap::hkMapBase_init(void* ptr, int sizeInBytes)
{
    int maxElems = static_cast<int>(static_cast<unsigned int>(sizeInBytes) / sizeof(HandleMapPair));
    m_numElems = static_cast<int>(0x80000000u);
    m_elem = static_cast<HandleMapPair*>(ptr);
    m_hashMod = maxElems - 1;
    for (int i = 0; i < maxElems; ++i)
    {
        m_elem[i].key0 = static_cast<uint64_t>(-1);
    }
}
}   // namespace f4m_1417f2f90
