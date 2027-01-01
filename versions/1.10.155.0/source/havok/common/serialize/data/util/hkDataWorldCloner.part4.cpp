#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "havok_base.h"
#include <cstdint>

// @f4 0x14193cd30
// hkDataWorldCloner::hkDataWorldCloner   hkdataworldcloner.cpp:14
namespace f4m_14193cd40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};


Object* hkDataWorldCloner_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m1c = 0xffffffff;
    return apArg1;
}
}   // namespace f4m_14193cd40

// @f4 0x14193cd60
// hkDataWorldCloner::clone   hkdataworldcloner.cpp:349
namespace f4m_14193cd70 {
struct hkDataWorld;
struct hkDataObject;

struct hkResult
{
    int m_enum;
};

struct hkRefCounted_14193cd70
{
    void* vtable;
    uint16_t refCount16;
    uint16_t pad0a;
    int refCount32;
};

struct hkDataWorldVtable_14193cd70
{
    void* pad00[8];
    hkDataObject* (*getRoot)(void* world, hkRefCounted_14193cd70** out);
};

struct hkDataWorld_14193cd70
{
    hkDataWorldVtable_14193cd70* vtable;
};

class hkDataWorldCloner
{
public:
    hkResult clone();

private:
    void* m_dstWorld;
    const hkDataWorld_14193cd70* m_srcWorld;
    uint8_t m_copied[16];
};

extern "C" void hkDataWorldCloner_copyObject(hkDataWorldCloner* cloner, hkRefCounted_14193cd70** out, hkDataObject* source);

static inline void hkDataWorldCloner_decRef_14193cd70(hkRefCounted_14193cd70* ref, int delta)
{
    if (ref != nullptr)
    {
        ref->refCount16 = (uint16_t)(ref->refCount16 + (uint16_t)delta);
        if (--ref->refCount32 == 0)
        {
            void** vtable = (void**)ref->vtable;
            ((void (*)(hkRefCounted_14193cd70*, int))vtable[0])(ref, 1);
        }
    }
}

// src: PC_PDB_2019 0x14193cd70
hkResult hkDataWorldCloner::clone()
{
    hkRefCounted_14193cd70* sourceRef;
    hkDataObject* source = m_srcWorld->vtable->getRoot((void*)m_srcWorld, &sourceRef);

    hkRefCounted_14193cd70* copiedRef;
    hkDataWorldCloner_copyObject(this, &copiedRef, source);

    hkDataWorldCloner_decRef_14193cd70(copiedRef, -1);
    hkDataWorldCloner_decRef_14193cd70(sourceRef, -1);

    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace f4m_14193cd70

// @f4 0x14193db30
// hkDataWorldCloner::getClassMemberInfos   hkdataworldcloner.cpp:295
namespace f4m_14193db40 {
struct hkDataClass_MemberInfo
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    void* m_type;
    uint64_t m_unk18;
};

struct hkTypeManager_Type;
struct hkDataClassImpl;

struct hkArrayView
{
    hkDataClass_MemberInfo* data;
    int size;
    int capacity;
};

struct hkDataClass
{
    hkDataClassImpl* m_impl;
};

struct hkDataWorldCloner
{
    void* m_dstWorld;
    void* m_srcWorld;
    uint64_t m_copied[2];

    // src: PC_PDB_2019 0x14193db40
    void getClassMemberInfos(hkArrayView& dstInfos, hkDataClass const& dstClass, hkDataClass const& srcClass);
};

extern "C" hkTypeManager_Type* hkTypeManager_Type_findTerminal(hkTypeManager_Type* type);
extern "C" const char* hkTypeManager_Type_getTypeName(hkTypeManager_Type* type);
extern "C" hkDataClassImpl* hkDataWorldCloner_findDestClass(hkDataWorldCloner* self, const char* name);
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int count, int itemSize);
extern "C" hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

static __forceinline int getClassCount(hkDataClass const& cls)
{
    void** vtable = *(void***)cls.m_impl;
    return ((int (__fastcall *)(hkDataClassImpl*))vtable[9])(cls.m_impl);
}

static __forceinline void fillMemberInfos(hkDataClass const& cls, hkArrayView& infos)
{
    void** vtable = *(void***)cls.m_impl;
    ((void (__fastcall *)(hkDataClassImpl*, void*))vtable[12])(cls.m_impl, &infos);
}

static __forceinline void setSizeAndClear(hkArrayView& arr, int newSize)
{
    int oldSize = arr.size;
    int extra = newSize - oldSize;
    hkDataClass_MemberInfo* items = arr.data + oldSize;
    for (int i = 0; i < extra; ++i)
    {
        hkDataClass_MemberInfo* item = items + i;
        if (item)
        {
            item->m_unk00 = 0;
            item->m_unk08 = 0;
            item->m_type = 0;
            item->m_unk18 = 0;
        }
    }
    arr.size = newSize;
}

static __forceinline void reserveIfNeeded(hkArrayView& arr, int count)
{
    const int capacity = arr.capacity & 0x3fffffff;
    if (capacity < count) {
        int cap2 = 2 * capacity;
        int newSize = (count < cap2) ? cap2 : count;
        hkArrayUtil_reserve(hkContainerTempAllocator_s_alloc, &arr, newSize, 0x20);
    }
}

// src: PC_PDB_2019 0x14193db40
void hkDataWorldCloner::getClassMemberInfos(hkArrayView& dstInfos, hkDataClass const& dstClass, hkDataClass const& srcClass)
{
    int dstCount = getClassCount(dstClass);
    reserveIfNeeded(dstInfos, dstCount);
    setSizeAndClear(dstInfos, dstCount);
    fillMemberInfos(dstClass, dstInfos);

    hkArrayView srcInfos;
    srcInfos.data = 0;
    srcInfos.size = 0;
    srcInfos.capacity = (int)0x80000000;
    int srcCount = getClassCount(srcClass);
    reserveIfNeeded(srcInfos, srcCount);
    setSizeAndClear(srcInfos, srcCount);
    fillMemberInfos(srcClass, srcInfos);

    int i = 0;
    int n = getClassCount(srcClass);
    for (; i < n; ++i) {
        hkDataClass_MemberInfo* info = srcInfos.data + i;
        hkTypeManager_Type* terminal = hkTypeManager_Type_findTerminal((hkTypeManager_Type*)info->m_type);
        if (*(int*)terminal == 6)
            hkDataWorldCloner_findDestClass(this, hkTypeManager_Type_getTypeName(terminal));
        n = getClassCount(srcClass);
    }

    srcInfos.size = 0;
    if (srcInfos.capacity >= 0) {
        hkMemoryAllocator& alloc = hkContainerTempAllocator_s_alloc;
        alloc.bufFree(srcInfos.data, (srcInfos.capacity & 0x3fffffff) * 32);
    }
}
}   // namespace f4m_14193db40

// @f4 0x14193e1e0
// hkDataWorldCloner::copySimpleValue<hkDataObject_Value>   hkdataworldcloner.cpp:20
namespace f4m_14193e1f0 {
struct Node_141937230;

struct Cloner_14193e1f0 {
    void* m_dstWorld;                 
    void* m_srcWorld;                 
    uint8_t m_copied[16];             
};

struct RefObject_14193e1f0;

struct Vtable_14193e1f0 {
    void (*Release)(RefObject_14193e1f0*, int);                              
    void* unk08;                                                             
    void* unk10;                                                             
    void* unk18;                                                             
    void* unk20;                                                             
    void* unk28;                                                             
    void* unk30;                                                             
    void* unk38;                                                             
    void* unk40;                                                             
    void* unk48;                                                             
    void* unk50;                                                             
    void* (*unk58)(RefObject_14193e1f0*, void*);                        
    int (*unk60)(RefObject_14193e1f0*, void*);                              
    RefObject_14193e1f0* (*unk68)(RefObject_14193e1f0*, void*);          
    void* (*unk70)(RefObject_14193e1f0*, void*, int);                    
    float (*unk78)(RefObject_14193e1f0*, void*);                          
    void* unk80;                                                             
    void (*unk88)(RefObject_14193e1f0*, void*, int);                        
    void (*unk90)(RefObject_14193e1f0*, void*, void*, int);              
    void* unk98;                                                             
    void (*unka0)(RefObject_14193e1f0*, void*, float);                    
    void (*unka8)(RefObject_14193e1f0*, void*, void*);                  
    void* unkb0;                                                             
    void (*unkb8)(RefObject_14193e1f0*, void*, RefObject_14193e1f0*);    
};

struct RefObject_14193e1f0 {
    Vtable_14193e1f0* vtable;         
    uint16_t count;                   
    uint8_t unk0a[2];                 
    uint32_t refCount;                
};

struct DataHandle_14193e1f0 {
    RefObject_14193e1f0* unk00;       
    void* unk08;                      
};

struct TypeInfo_14193e1f0 {
    uint32_t value;                   
};

struct Type_14193e1f0 {
    int32_t code;                     
    uint8_t unk04[4];                 
    TypeInfo_14193e1f0* unk08;        
};

struct Context_1419384f0;

uint64_t hkDataObject_Value_getType(Context_1419384f0* src);
int hkTypeManager_Type_getTupleSize(Node_141937230*);
DataHandle_14193e1f0* hkDataWorldCloner_copyObject(Cloner_14193e1f0* cloner, DataHandle_14193e1f0* result,
                                    RefObject_14193e1f0** object);

static inline void AddRef_14193e1f0(RefObject_14193e1f0* object) {
    ++object->count;
    ++object->refCount;
}

static inline void ReleaseRef_14193e1f0(RefObject_14193e1f0* object) {
    if (!object)
        return;
    object->count += static_cast<uint16_t>(-1);
    if (--object->refCount == 0)
        object->vtable->Release(object, 1);
}

// src: PC_PDB_2019 0x14193e1f0
void hkDataWorldCloner_copySimpleValue(Cloner_14193e1f0* cloner, DataHandle_14193e1f0* dst, DataHandle_14193e1f0* src)
{
    Type_14193e1f0* type = (Type_14193e1f0*)hkDataObject_Value_getType((Context_1419384f0*)src);
    switch (type->code) {
    case 2:
    case 4: {
        int value = src->unk00->vtable->unk60(src->unk00, src->unk08);
        dst->unk00->vtable->unk88(dst->unk00, dst->unk08, value);
        break;
    }
    case 3: {
        float value = src->unk00->vtable->unk78(src->unk00, src->unk08);
        dst->unk00->vtable->unka0(dst->unk00, dst->unk08, value);
        break;
    }
    case 9: {
        if (type->unk08->value == 3) {
            uint32_t kind = hkTypeManager_Type_getTupleSize((Node_141937230*)type);
            void* member = src->unk00->vtable->unk70(src->unk00, src->unk08, static_cast<int>(kind));
            uint32_t kind2 = hkTypeManager_Type_getTupleSize((Node_141937230*)type);
            dst->unk00->vtable->unk90(dst->unk00, dst->unk08, member, static_cast<int>(kind2));
        }
        break;
    }
    case 6:
    case 7: {
        RefObject_14193e1f0* held = src->unk00->vtable->unk68(src->unk00, src->unk08);
        if (held)
            AddRef_14193e1f0(held);
        DataHandle_14193e1f0 result;
        DataHandle_14193e1f0* copied = hkDataWorldCloner_copyObject(cloner, &result, &held);
        dst->unk00->vtable->unkb8(dst->unk00, dst->unk08, copied->unk00);
        ReleaseRef_14193e1f0(result.unk00);
        ReleaseRef_14193e1f0(held);
        break;
    }
    case 5: {
        void* pointer = src->unk00->vtable->unk58(src->unk00, src->unk08);
        dst->unk00->vtable->unka8(dst->unk00, dst->unk08, pointer);
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_14193e1f0

// @f4 0x14193e4b0
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >   hkmap.cxx:33
namespace f4m_14193e4c0 {
void hkMapBase_init(void*);

void* hkMapBase_ctor(void* apArg1)
{
    hkMapBase_init(apArg1);
    return apArg1;
}
}   // namespace f4m_14193e4c0

// @f4 0x14193eb80
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::findOrInsertKey   hkmap.cxx:167
namespace f4m_14193eb90 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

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

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x14193eb90
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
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

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace f4m_14193eb90

// @f4 0x14193ec40
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::get   hkmap.cxx:200
namespace f4m_14193ec50 {
class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkDataObject_Handle
{
    void* p0;   // 0x00
    void* p1;   // 0x08
};

template <class K>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    // Opaque iterator: the index of a pair, past m_hashMod when not found.
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;   // 0x00
        VAL val;   // 0x10
    };

    Iterator findKey(KEY key) const;
    hkResult get(KEY key, VAL* out) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<intptr_t>(it)) <= m_hashMod; }
    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<intptr_t>(it))].val; }

    Pair* m_elem;     // 0x00
    int m_numElems;   // 0x08
    int m_hashMod;    // 0x0C
};

// Looks the key up and copies its value out when present.
// src: PC_PDB_2019 0x14193ec50
template <>
hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::get(hkDataObject_Handle key, int* out) const
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        *out = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_14193ec50

// @f4 0x14193ee20
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::init   hkmap.cxx:39
namespace f4m_14193ee30 {
// src: PDB 1.10.155 hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::init


struct hkMapPair
{
    uintptr_t key;
    int value;
    uint8_t unknown_0C[12];
};

struct hkMapBase
{
    hkMapPair* pairs;
    int sentinel;
    int maxPairs;

    void init(hkMapPair* data, unsigned int numBytes);
};

void hkMapBase::init(hkMapPair* data, unsigned int numBytes)
{
    int count = static_cast<int>(numBytes / sizeof(hkMapPair));

    sentinel = 0x80000000;
    pairs = data;
    maxPairs = count - 1;

    for (int i = 0; i < count; ++i)
        pairs[i].key = static_cast<uintptr_t>(-1);
}
}   // namespace f4m_14193ee30

// @f4 0x14193ee80
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::isOk   hkmap.cxx:371
namespace f4m_14193ee90 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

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

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x14193ee90
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
                while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                {
                    j = (j + 1) & m_hashMod;
                }
            }
        }
        return true;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::isOk() const;
}   // namespace f4m_14193ee90

// @f4 0x14193ef10
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::remove   hkmap.cxx:304
namespace f4m_14193ef20 {
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
class Dummy;
struct hkDataObject_Handle { void* p0; void* p1; };
template <class K> struct hkMapOperations {};
template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    typedef Dummy* Iterator;
    Iterator findKey(KEY key) const;
    void remove(Iterator it);
    hkResult remove(KEY key);
    bool isValid(Iterator it) const { return int(uintptr_t(it)) <= m_hashMod; }
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x14193ef20
template <>
hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::remove(hkDataObject_Handle key) {
    Iterator it = findKey(key);
    if (isValid(it)) {
        remove(it);
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace f4m_14193ef20

// @f4 0x14193f060
// hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::tryInsert   hkmap.cxx:124
namespace f4m_14193f070 {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x14193f070
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, int>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val, hkResult& res);
}   // namespace f4m_14193f070
