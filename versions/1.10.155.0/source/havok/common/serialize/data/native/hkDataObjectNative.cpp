#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1417d8c10
// hkDataWorldNative::getContents   hkdataobjectnative.cpp:959
namespace f4m_1417d8c20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc9928[];
void hkClassAccessor_ctor(void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*);

void* hkDataWorldNative_getContents(Object4* apArg1, Object5* apArg2)
{
    Object* result = (Object*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2));
    Object3* result2 = (Object3*)result->m58->vf1(0x30);
    Object3* value5;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0000;
        result2->mc = 0;
        result2->m0 = DAT_142dc9928;
        hkClassAccessor_ctor(&result2->m10, &apArg1->m40);
        result2->m20 = apArg1;
        result2->m28 = 0;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    apArg2->m0 = value5;
    if (value5 != 0)
    {
        ++(*(unsigned short*)&value5->m8);
        ++value5->mc;
    }
    return apArg2;
}
}   // namespace f4m_1417d8c20

// @f4 0x1417d8cb0
// hkDataWorldNative::newObject   hkdataobjectnative.cpp:964
namespace f4m_1417d8cc0 {
struct Target_1417d8cc0;
struct Provider_1417d8cc0;
struct Item_1417d8cc0;
struct Registry_1417d8cc0;
struct Factory_1417d8cc0;
struct GlobalObject_1417d8cc0;

struct Context_1417d8cc0 {
    void* unk00; 
    void* unk08; 
    Target_1417d8cc0* unk10; 
};

struct Source_1417d8cc0 {
    Provider_1417d8cc0* unk00; 
};

struct Provider_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Target_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Item_1417d8cc0* unk28(void* arg);
};

struct Item_1417d8cc0 {
};

struct Registry_1417d8cc0 {
    virtual void unk00();
    virtual void* unk08(uint32_t key);
};

struct TlsBlock_1417d8cc0 {
    void* unk00; 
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
    Registry_1417d8cc0* unk58; 
};

struct GlobalObject_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Factory_1417d8cc0* unk20();
};

struct Factory_1417d8cc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void* unk40(void* arg);
};

struct Local_1417d8cc0 {
    void* unk00; 
    void* unk08; 
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkSingleton_s_instance;
extern "C" {

uint32_t hkClass_getObjectSize(Item_1417d8cc0* item);
void hkString_memSet(void* target, void* arg, uint32_t flags);
void hkTypeInfo_finishLoadedObject(void* target, void* context, uint32_t flags);
void hkNativeDataObjectImplCreate_f(Local_1417d8cc0* out, Context_1417d8cc0* context, uint32_t flags);
}

void hkDataWorldNative_newObject(Context_1417d8cc0* context, Source_1417d8cc0* source)
{
    Target_1417d8cc0* target = context->unk10;
    void* value = source->unk00->unk10();
    Item_1417d8cc0* item = target->unk28(value);
    uint32_t key = hkClass_getObjectSize(item);
    TlsBlock_1417d8cc0* tls = static_cast<TlsBlock_1417d8cc0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* result = tls->unk58->unk08(key);
    Local_1417d8cc0 local;
    local.unk08 = item;
    local.unk00 = result;
    if (result != 0) {
        uint32_t code = hkClass_getObjectSize(item);
        hkString_memSet(local.unk00, nullptr, code);
        Factory_1417d8cc0* factory = (*reinterpret_cast<GlobalObject_1417d8cc0**>(&hkSingleton_s_instance))->unk20();
        void* value2 = source->unk00->unk10();
        void* derived = factory->unk40(value2);
        if (derived != 0)
            hkTypeInfo_finishLoadedObject(derived, local.unk00, 0);
    }
    hkNativeDataObjectImplCreate_f(&local, context, 0);
}
}   // namespace f4m_1417d8cc0

// @f4 0x1417d8da0
// hkDataWorldNative::newClass   hkdataobjectnative.cpp:983
namespace f4m_1417d8db0 {
// The native data world has no array storage of its own.
// src: PC_PDB_2019 0x1417d8db0
extern "C" void* hkDataWorldNative_newClass()
{
    return NULL;
}
}   // namespace f4m_1417d8db0

// @f4 0x1417d8db0
// hkDataWorldNative::newArray   hkdataobjectnative.cpp:988
namespace f4m_1417d8dc0 {
struct Obj_1417d8dc0
{
    void* hkDataWorldNative_newArray();
};

void* Obj_1417d8dc0::hkDataWorldNative_newArray()
{
    return 0;
}
}   // namespace f4m_1417d8dc0

// @f4 0x1417d8dc0
// hkDataWorldNative::getType   hkdataobjectnative.cpp:954
namespace f4m_1417d8dd0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDataWorldNative_getType(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1417d8dd0

// @f4 0x1417d8dd0
// hkDataWorldNative::findAllClasses   hkdataobjectnative.cpp:929
namespace f4m_1417d8de0 {
struct LocalArray_1417d8de0 {
    void** data;
    int32_t count;
    int32_t capacity;
    inline void*& operator[](int i) { return data[i]; }
    inline int getSize() const { return count; }
};

struct Output_1417d8de0 {
    void** data;         
    int32_t count;       
    int32_t capacity;    
};

struct Source_1417d8de0 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30(LocalArray_1417d8de0* out);  
};

struct Object_1417d8de0 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void* unk50(void* value);  
    uint64_t unk08Pad;           
    Source_1417d8de0* source;    
};

struct AllocatorVtable_1417d8de0 {
    void (*unk00)();                                    
    void (*unk08)();                                    
    void (*unk10)();                                    
    void (*unk18)();                                    
    void (*unk20)(void* self, void* data, uint32_t sizeBytes);  
};

struct AllocatorObject_1417d8de0 {
    AllocatorVtable_1417d8de0* vtable;   
};

extern "C" uint8_t hkContainerTempAllocator_s_alloc;
extern "C" AllocatorObject_1417d8de0 hkContainerHeapAllocator_s_alloc;

extern "C" uint8_t* hkClass_getFlags(void* element);
extern "C" void* hkClass_getName(void* element);
extern "C" void hkArrayUtil_reserveMore(void* manager, Output_1417d8de0* output, uint32_t itemSize);

void hkDataWorldNative_findAllClasses(Object_1417d8de0* object, Output_1417d8de0* output)
{
    Source_1417d8de0* source = object->source;
    if (source == 0)
        return;

    LocalArray_1417d8de0 local;
    local.data = 0;
    local.count = 0;
    local.capacity = (int32_t)0x80000000;
    source->unk30(&local);

    for (int i = 0; i < local.getSize(); i++) {
        if (*hkClass_getFlags(local[i]) & 1)
            continue;
        void* result = object->unk50(hkClass_getName(local[i]));
        int32_t maxCount = output->capacity & 0x3fffffff;
        if (output->count == maxCount)
            hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, output, 8);
        output->data[output->count] = result;
        output->count++;
    }

    int32_t capacity = local.capacity;
    local.count = 0;
    if (capacity >= 0) {
        AllocatorVtable_1417d8de0* vtable = hkContainerHeapAllocator_s_alloc.vtable;
        int numBytes = (capacity & 0x3fffffff) * 8;
        vtable->unk20(&hkContainerHeapAllocator_s_alloc, local.data, numBytes);
    }
}
}   // namespace f4m_1417d8de0

// @f4 0x1417d8f00
// hkDataWorldNative::findClass   hkdataobjectnative.cpp:916
namespace f4m_1417d8f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    uint8_t pad18[0x10];
    unsigned char m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58;
};

struct Object4
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object5
{
    void* m0;
    unsigned int m8;
    int mc;
    void* m10;
    void* m18;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc9748[];
void* hkCachedHashMap_getWithDefault(void*, void*, int);
void hkCachedHashMap_insert(void*, void*, Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkDataWorldNative_findClass(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg2 != 0)
    {
        void* result = hkCachedHashMap_getWithDefault(&apArg1->m28, apArg2, 0);
        if (result != 0)
        {
            return result;
        }
        void* result2 = apArg1->m10->vf5(apArg2);
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    Object3* result3 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object5* result4 = (Object5*)result3->m58->vf1(0x20);
    Object5* value7;
    if (result4 != 0)
    {
        result4->m8 = 0xffff0000;
        result4->mc = 0;
        result4->m0 = DAT_142dc9748;
        result4->m10 = value3;
        result4->m18 = apArg1;
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    hkCachedHashMap_insert(&apArg1->m28, apArg2, value7);
    return value7;
}
}   // namespace f4m_1417d8f10

// @f4 0x1417d8fc0
// hkDataWorldNative::findObject   hkdataobjectnative.cpp:949
namespace f4m_1417d8fd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
};

extern int hkMemoryRouter_s_memoryRouter;
Object4* hkDataObjectNative_ctor(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int, void*, void*);

void* hkDataWorldNative_findObject(void* apArg1, Object3* apArg2, void* apArg3)
{
    Object* result = (Object*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2, apArg3));
    void* result2 = result->m58->vf1(0x30);
    Object4* value4 = (Object4*)result2;
    if (result2 != 0)
    {
        Object4* result3 = (Object4*)(hkDataObjectNative_ctor(result2, apArg3, apArg1));
        value4 = result3;
    }
    apArg2->m0 = value4;
    if (value4 != 0)
    {
        ++value4->m8;
        ++value4->mc;
    }
    return apArg2;
}
}   // namespace f4m_1417d8fd0

// @f4 0x1417d9030
// hkDataWorldNative::wrapObject   hkdataobjectnative.cpp:881
namespace f4m_1417d9040 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkNativeDataObjectImplCreate_f(void*, void*, int);

void hkDataWorldNative_wrapObject(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    tmp.m8 = apArg3;
    hkNativeDataObjectImplCreate_f(&tmp, apArg1, 0);
}
}   // namespace f4m_1417d9040

// @f4 0x1417d9060
// hkDataWorldNative::setContents   hkdataobjectnative.cpp:888
namespace f4m_1417d9070 {
class hkClass;
class hkClassNameRegistry;
class hkDataWorldNative;
class hkVariantDataUtil;
class hkVtableClassRegistry;
class hkClass {
public:
    char const * getName() const;
};
class hkDataWorldNative {
public:
    void setContents(void * object, hkClass const & klass);
};
class hkVariantDataUtil {
public:
    static hkClass const * findMostDerivedClass(void const *, hkVtableClassRegistry const *, hkClassNameRegistry const *);
};

uint8_t * hkClass_hasVtable(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1417d9070
void hkDataWorldNative::setContents(void * object, hkClass const & klass)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)object;
    uint8_t * a2 = (uint8_t *)&klass;
    int64_t *v1;
    int64_t v2;
    char *v3;
    uint64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    uint64_t home_8;

    *(uint8_t **)(self + 0x40) = a1;
    v1 = *(int64_t **)(self + 0x10);
    v2 = *v1;
    v3 = ((char *)(((hkClass *)(a2))->getName()));
    v4 = (*(uint64_t (**)(int64_t *, char *))(v2 + 0x28))(v1,v3);
    v5 = hkClass_hasVtable(a2,(uint8_t *)(&home_8));
    if (*v5 != (uint8_t)0x0) {
        v6 = ((uint8_t *)(hkVariantDataUtil::findMostDerivedClass((void const *)(a1), (hkVtableClassRegistry const *)(*(uint8_t **)(self + 0x18)), (hkClassNameRegistry const *)(*(uint8_t **)(self + 0x10)))));
        *(uint8_t **)(self + 0x48) = v6;
    }
    else {
        *(uint64_t *)(self + 0x48) = v4;
    }
    if (*(int64_t *)(self + 0x48) == 0) {
        *(uint64_t *)(self + 0x40) = 0;
    }
    return;
}
}   // namespace f4m_1417d9070

// @f4 0x1417d90f0
// hkDataWorldNative::setClassRegistry   hkdataobjectnative.cpp:871
namespace f4m_1417d9100 {
struct Object;

struct Object
{
    char pad0[0x10];
    void* m10; // +0x10
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* __restrict p)
{
    HkReferencedObject* __restrict o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* __restrict word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | (0xffff & (oldVal - 1));
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkDataWorldNative_setClassRegistry(Object* apArg1, void* apArg2)
{
    if (0 != apArg2)
    {
        HkAddReference(apArg2);
    }
    if (0 != (&apArg1->m10)[0])
    {
        HkRemoveReference((&apArg1->m10)[0]);
    }
    (&apArg1->m10)[0] = apArg2;
}
}   // namespace f4m_1417d9100

// @f4 0x1417d9180
// hkDataWorldNative::setVtableRegistry   hkdataobjectnative.cpp:876
namespace f4m_1417d9190 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkDataWorldNative_setVtableRegistry(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m18)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = apArg2;
}
}   // namespace f4m_1417d9190

// @f4 0x1417d9210
// hkDataWorldNative::getTypeFromMemberType   hkdataobjectnative.cpp:866
namespace f4m_1417d9220 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkDataObjectUtil_getTypeFromMemberType(void*);

void hkDataWorldNative_getTypeFromMemberType(Object* apArg1)
{
    hkDataObjectUtil_getTypeFromMemberType(&apArg1->m58);
}
}   // namespace f4m_1417d9220

// @f4 0x1417d9380
// hkDataArrayNative::setObject   hkdataobjectnative.cpp:822
namespace f4m_1417d9390 {
class hkDataObjectImpl {
public:
    void* unk00;
    void* unk08;
    void* field10;
    void* field18;
};

extern "C" void hkVariantDataUtil_setPointer(void* a, void* b, void* address, bool flag);

// src: PC_PDB_2019 0x1417d9390
class hkDataArrayNative {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);

private:
    void* unk08;
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    int m_nativeType;
};

void hkDataArrayNative::setObject(int index, hkDataObjectImpl* val)
{
    if (m_nativeType == 0x19) return;
    int offset = m_elementStride * index;
    char* target = (char*)m_address + offset;
    hkVariantDataUtil_setPointer(val->field18, val->field10, target, true);
}
}   // namespace f4m_1417d9390

// @f4 0x1417d93b0
// hkRefPtr<hkClassNameRegistry const >::hkRefPtr<hkClassNameRegistry const >   hkrefptr.inl:11
namespace f4m_1417d93c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417d93c0

// @f4 0x1417d93c0
// hkRefPtr<hkTypeInfoRegistry const >::hkRefPtr<hkTypeInfoRegistry const >   hkrefptr.inl:11
namespace f4m_1417d93d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_ctor_2(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417d93d0

// @f4 0x1417d93d0
// hkRefPtr<hkVtableClassRegistry const >::hkRefPtr<hkVtableClassRegistry const >   hkrefptr.inl:11
namespace f4m_1417d93e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_ctor_3(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417d93e0

// @f4 0x1417d93e0
// hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>::hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1417d93f0 {
// src: PC_PDB_2019 0x1417d93f0
// hkStringMap<hkDataClassNative*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkDataClassNative;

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

template class hkStringMap<hkDataClassNative*, hkContainerHeapAllocator>;
}   // namespace f4m_1417d93f0

// @f4 0x1417d9400
// hkDataArrayNative::hkDataArrayNative   hkdataobjectnative.cpp:206
namespace f4m_1417d9410 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    void* m48; // +0x48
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
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void* vf25(int, int, void*, int);
};

extern unsigned char DAT_142dc97e8[];

Object* hkDataArrayNative_ctor(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5, int apArg6, int apArg7, void* apArg8, int apArg9, void* apArg10)
{
    apArg1->m10 = apArg2;
    apArg1->m18 = apArg3;
    apArg1->m20 = apArg4;
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m2c = apArg7;
    apArg1->m30 = apArg8;
    apArg1->m28 = apArg6;
    apArg1->m0 = DAT_142dc97e8;
    apArg1->m24 = apArg5;
    apArg1->m40 = apArg9;
    apArg1->m48 = apArg10;
    apArg1->m38 = apArg2->vf25(apArg6, apArg7, apArg8, apArg9);
    return apArg1;
}
}   // namespace f4m_1417d9410

// @f4 0x1417d94c0
// hkDataObjectNative::hkDataObjectNative   hkdataobjectnative.cpp:461
namespace f4m_1417d94d0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t DAT_142dc9928[];
extern void hkClassAccessor_ctor_2(uint64_t, uint64_t, uint64_t);

uint64_t * hkDataObjectNative_ctor(uint64_t *argument1,uint64_t *argument2,int64_t argument3)
{
  int64_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc9928);
  value1 = argument2[1];
  if (value1 == 0) {
    value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(argument3 + 0x18) + 0x30)))((uint64_t)(*(int64_t **)(argument3 + 0x18)), (uint64_t)(*argument2));
  }
  hkClassAccessor_ctor_2((uint64_t)(argument1 + 2), (uint64_t)(*argument2), (uint64_t)(value1));
  argument1[4] = argument3;
  *(uint8_t *)(argument1 + 5) = 0;
  return argument1;
}
}   // namespace f4m_1417d94d0

// @f4 0x1417d9530
// hkDataObjectNative::hkDataObjectNative   hkdataobjectnative.cpp:445
namespace f4m_1417d9540 {
extern const void* const DAT_142dc9928;

struct hkVariant {
    void* m_object;
    const void* m_class;
};

struct hkClassAccessor_7d9540 {
    uint64_t data[2];
};

struct hkBool_7d9540 {
    char m_bool;
};

struct hkDataWorldNative;

struct hkDataObjectImpl {
    const void* vtable;
    uint32_t field08;
    uint32_t field0c;
};

struct hkDataObjectNative_7d9540 : hkDataObjectImpl {
    hkClassAccessor_7d9540 m_object;
    hkDataWorldNative* m_world;
    hkBool_7d9540 m_hasOwnedRef;

    hkDataObjectNative_7d9540(hkVariant const& v, hkDataWorldNative* world, hkBool_7d9540 hasOwnedRef);
};

void hkClassAccessor_ctor(hkClassAccessor_7d9540* accessor, const hkVariant* v);

// src: PC_PDB_2019 0x1417d9540
hkDataObjectNative_7d9540::hkDataObjectNative_7d9540(hkVariant const& v, hkDataWorldNative* world, hkBool_7d9540 hasOwnedRef)
{
    this->field08 = 0xffff0000;
    this->field0c = 0;
    this->vtable = &DAT_142dc9928;
    hkClassAccessor_ctor(&this->m_object, &v);
    this->m_world = world;
    this->m_hasOwnedRef = hasOwnedRef;
}
}   // namespace f4m_1417d9540

// @f4 0x1417d9580
// hkRefPtr<hkTypeInfoRegistry const >::~hkRefPtr<hkTypeInfoRegistry const >   hkrefptr.inl:61
namespace f4m_1417d9590 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417d9590 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417d9590();
};

hkRefPtr_1417d9590::~hkRefPtr_1417d9590() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417d9590

// @f4 0x1417d95e0
// hkRefPtr<hkVtableClassRegistry const >::~hkRefPtr<hkVtableClassRegistry const >   hkrefptr.inl:61
namespace f4m_1417d95f0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417d95f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417d95f0();
};

hkRefPtr_1417d95f0::~hkRefPtr_1417d95f0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417d95f0

// @f4 0x1417d96f0
// hkDataWorldNative::operator delete   hkdataobjectnative.h:31
namespace f4m_1417d9700 {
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

void hkDataWorldNative_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417d9700

// @f4 0x1417d9740
// hkRefPtr<hkClassNameRegistry const >::operator=   hkrefptr.inl:109
namespace f4m_1417d9750 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1417d9750 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d9750
template <>
void hkRefPtr<Obj_1417d9750>::operator=(Obj_1417d9750* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417d9750

// @f4 0x1417d97d0
// hkRefPtr<hkTypeInfoRegistry const >::operator=   hkrefptr.inl:109
namespace f4m_1417d97e0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1417d97e0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d97e0
template <>
void hkRefPtr<Obj_1417d97e0>::operator=(Obj_1417d97e0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417d97e0

// @f4 0x1417d9860
// hkRefPtr<hkVtableClassRegistry const >::operator=   hkrefptr.inl:109
namespace f4m_1417d9870 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1417d9870 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417d9870
template <>
void hkRefPtr<Obj_1417d9870>::operator=(Obj_1417d9870* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417d9870

// @f4 0x1417d9940
// hkDataArrayNative::`scalar deleting destructor'
namespace f4m_1417d9950 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142dc79b0;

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

hkObj* target_1417d9950(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142dc79b0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417d9950

// @f4 0x1417d99a0
// hkDataClassNative::`scalar deleting destructor'
namespace f4m_1417d99b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142dc79b0;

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

hkObj* target_1417d99b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142dc79b0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417d99b0

// @f4 0x1417d9a00
// hkDataObjectNative::`scalar deleting destructor'
namespace f4m_1417d9a10 {
// src: PC_PDB_2019 0x1417d9a10

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

extern void hkDataObjectNative_dtor(void* self);

class FreeAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    FreeAllocator* m_allocator;
};

class DataObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
    char m_rest[48 - 0xc];
};

void* hkDataObjectNative_scalar_deleting_destructor(DataObject* self, unsigned int flags) {
    hkDataObjectNative_dtor(self);
    if (flags & 1) {
        unsigned long long size = sizeof(DataObject);
        unsigned short stored = self->m_memSizeAndFlags;
        if (stored != 0xffff)
            size = stored;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_allocator->Free(self, static_cast<unsigned int>(size));
    }
    return self;
}
}   // namespace f4m_1417d9a10

// @f4 0x1417d9a60
// hkDataWorldNative::`scalar deleting destructor'
namespace f4m_1417d9a70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDataWorldNative_dtor(void* self);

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

hkObj* target_1417d9a70(hkObj* self, uint32_t flags) {
    hkDataWorldNative_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x168 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417d9a70

// @f4 0x1417d9ac0
// hkDataClassNative::_fillMemberInfo   hkdataobjectnative.cpp:94
namespace f4m_1417d9ad0 {
extern void* s_hkDataObjectTupeAttributeID;

void* hkClassMember_getClass(void* arg);
void* hkClassMember_getAttribute(void* arg, void* global);
void hkClassMemberAccessor_ctor(void* key, void* found, const char* name);
void* hkClassMemberAccessor_asCstring(void* key, int index);
void* hkClass_getName(void* obj);
int hkString_strCmp(void* obj, const char* name);
uint32_t hkClassMember_getCstyleArraySize(void* arg);

struct Motion_1417d9ad0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    void* unk20;                          
};

struct Factory_1417d9ad0
{
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10();                 
    virtual void unk18();                 
    virtual void unk20();                 
    virtual void* byName(void* name);     
};

struct Arg3_1417d9ad0
{
    void* unk00;                          
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint8_t unk18;                        
    uint8_t unk19;                        
    uint16_t unk1a;                       
    uint16_t flags;                       
};

struct Arg4_1417d9ad0
{
    void* unk00;                          
    void* unk08;                          
    void* unk10;                          
};

struct LocalKey_1417d9ad0
{
    __m128 unk00;                         
};

struct Arg2_1417d9ad0
{
    virtual void unk00();                 
    virtual void unk08();                 
    virtual void unk10();                 
    virtual void unk18();                 
    virtual void unk20();                 
    virtual void unk28();                 
    virtual void unk30();                 
    virtual void unk38();                 
    virtual void unk40();                 
    virtual void unk48();                 
    virtual void unk50();                 
    virtual void unk58();                 
    virtual Motion_1417d9ad0* getMotion(); 
    virtual void unk68();                 
    virtual void unk70();                 
    virtual void unk78();                 
    virtual void unk80();                 
    virtual void unk88();                 
    virtual void unk90();                 
    virtual void unk98();                 
    virtual void unka0();                 
    virtual void unka8();                 
    virtual void unkb0();                 
    virtual void unkb8();                 
    virtual void unkc0();                 
    virtual void* apply(uint32_t mode, uint32_t kind, void* object, uint32_t extra); 

    uint64_t unk08Data;                   
    Factory_1417d9ad0* factory;           
    uint64_t unk18Data;                   
    uint64_t unk20Data;                   
    uint64_t unk28Data;                   
    uint64_t unk30Data;                   
    uint64_t unk38Data;                   
    uint64_t unk40Data;                   
    uint64_t unk48Data;                   
    uint8_t unk50Flag;                    
};

void* hkDataClassNative_fillMemberInfo(void* arg1, Arg2_1417d9ad0* arg2, Arg3_1417d9ad0* arg3, Arg4_1417d9ad0* arg4)
{
    Motion_1417d9ad0* motion = arg2->getMotion();

    void* head = arg3->unk00;
    arg4->unk08 = arg1;
    arg4->unk00 = head;

    void* result;
    if (((uint8_t)(arg3->flags >> 10) & 1) != 0 && arg2->unk50Flag == 0)
    {
        result = motion->unk20;
    }
    else
    {
        void* object = hkClassMember_getClass(arg3);
        void* target = object;

        if (object != nullptr)
        {
            void* found = hkClassMember_getAttribute(arg3, s_hkDataObjectTupeAttributeID);
            if (found != nullptr)
            {
                LocalKey_1417d9ad0 key;
                hkClassMemberAccessor_ctor(&key, found, "typeName");
                Factory_1417d9ad0* factory = arg2->factory;
                void** vtable = *(void***)factory;
                void* entry = hkClassMemberAccessor_asCstring(&key, 0);
                target = ((void* (*)(void*, void*))vtable[5])(factory, *(void**)entry);
            }
            else
            {
                void* typed = hkClass_getName(object);
                if (hkString_strCmp(typed, "hkpMaxSizeMotion") == 0)
                    target = arg2->factory->byName((void*)"hkpMotion");
            }
        }

        uint32_t kind = arg3->unk19;
        uint32_t mode = arg3->unk18;
        void** vtable = *(void***)arg2;
        uint32_t extra = hkClassMember_getCstyleArraySize(arg3);
        result = ((void* (*)(Arg2_1417d9ad0*, uint32_t, uint32_t, void*, uint32_t))vtable[25])(arg2, mode, kind, target, extra);
    }

    arg4->unk10 = result;
    return result;
}
}   // namespace f4m_1417d9ad0

// @f4 0x1417d9bf0
// hkDataClassNative::_getAllMemberHandles   hkdataobjectnative.cpp:169
namespace f4m_1417d9c00 {
struct NodeList_1417d9c00 {
    void** items;   
    int32_t count;  
};

struct Container_1417d9c00 {
    uint8_t unk00[0x10];
    void* head;     
};

int hkClass_getNumDeclaredMembers(void* node);
void* hkClass_getMember(void*,uint32_t);
void* hkClass_getParent(void* node);

void hkDataClassNative_getAllMemberHandles(Container_1417d9c00* container, NodeList_1417d9c00* list)
{
    void** end = list->items + list->count;
    void* node = container->head;
    while (node != 0)
    {
        int count = hkClass_getNumDeclaredMembers(node);
        end -= count;
        for (int i = 0; i < count; ++i)
            end[i] = hkClass_getMember(node, i);
        node = hkClass_getParent(node);
    }
}
}   // namespace f4m_1417d9c00

// @f4 0x1417d9ca0
// hkArrayBase<hkDataClassImpl *>::_pushBack   hkarray.inl:274
namespace f4m_1417d9cb0 {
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

class hkDataClassImpl;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417d9cb0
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

template void hkArrayBase<hkDataClassImpl*>::_pushBack(hkMemoryAllocator& alloc, hkDataClassImpl* const& t);
}   // namespace f4m_1417d9cb0

// @f4 0x1417d9cf0
// hkDataArrayNative::_setAll   hkdataobjectnative.cpp:377
namespace f4m_1417d9d00 {
struct Info_1417d9d00 {
    int16_t unk00;
    uint8_t unk02[0xe];
    int16_t value;      
};

struct Object_1417d9d00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void getInfo(int mode);   
    uint64_t unk08_data;
    uint64_t unk10_data;
    void* target;       
    uint32_t unk20;
    uint32_t unk24;
    uint32_t mode;      
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*, const uint16_t*, int32_t);

void hkDataArrayNative_setAll(Object_1417d9d00* object, int mode, void* data, int count)
{
    int effectiveMode = mode;
    if (mode == 4)
    {
        uint32_t current = object->mode;
        if (current == 1)
            effectiveMode = 1;
        else if (current == 2)
            effectiveMode = 2;
    }

    if (effectiveMode == object->mode)
    {
        object->getInfo(count);
        Info_1417d9d00* info = reinterpret_cast<Info_1417d9d00*>(hkClassMember_getClassMemberTypeProperties(effectiveMode));
        hkString_memCpy(object->target, reinterpret_cast<const uint16_t*>(data), info->value * count);
    }
}
}   // namespace f4m_1417d9d00

// @f4 0x1417d9d70
// hkDataObjectNative::accessByName   hkdataobjectnative.cpp:493
namespace f4m_1417d9d80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkClassMember;
struct _hkDataObject_MemberHandle;
class hkDataObjectImpl;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkClassAccessor
{
public:
    void* m_object;
    const void* m_class;
};

class hkDataObject_Value
{
public:
    hkDataObject_Value(hkDataObjectImpl* impl, const _hkDataObject_MemberHandle* handle) : m_impl(impl), m_handle(handle) {}
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataObjectNative
{
public:
    hkDataObject_Value accessByName(const char* name);
    void* vtable;
    uint8_t pad8[0x8];
    hkClassAccessor m_object;
};

void hkClassMemberAccessor_ctor(void*, hkClassAccessor*, const char*);
hkBool* hkClassMemberAccessor_isOk(void*, hkBool*);
const _hkDataObject_MemberHandle* hkClassMemberAccessor_getClassMember(void*);

// src: PC_PDB_2019 0x1417d9d80
hkDataObject_Value hkDataObjectNative::accessByName(const char* name)
{
    unsigned char mem[16]; // hkClassMemberAccessor
    hkClassMemberAccessor_ctor(mem, &m_object, name);
    hkBool ok;
    if (hkClassMemberAccessor_isOk(mem, &ok)->m_bool != 0)
    {
        return hkDataObject_Value(reinterpret_cast<hkDataObjectImpl*>(this), hkClassMemberAccessor_getClassMember(mem));
    }
    return hkDataObject_Value(0, 0);
}
}   // namespace f4m_1417d9d80

// @f4 0x1417da260
// hkDataArrayNative::asInt64   hkdataobjectnative.cpp:283
namespace f4m_1417da270 {
extern void hkVariantDataUtil_getInt(uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_asInt64(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getInt((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x2c)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da270

// @f4 0x1417da280
// hkDataArrayNative::asInt   hkdataobjectnative.cpp:279
namespace f4m_1417da290 {
extern void hkVariantDataUtil_getInt(uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_asInt(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getInt((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x2c)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da290

// @f4 0x1417da2a0
// hkDataObjectNative::asInt   hkdataobjectnative.cpp:678
namespace f4m_1417da2b0 {
extern void hkVariantDataUtil_getInt(uint64_t, uint64_t, uint64_t);
extern void hkClassMemberAccessor_ctor_2(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClassMemberAccessor_getAddress(uint64_t);

void hkDataObjectNative_asInt(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t buffer18 [16];

  hkClassMemberAccessor_ctor_2((uint64_t)(buffer18), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  value1 = *(uint8_t *)(argument2 + 0x19);
  value2 = *(uint8_t *)(argument2 + 0x18);
  value3 = hkClassMemberAccessor_getAddress((uint64_t)(buffer18));
  hkVariantDataUtil_getInt((uint64_t)(value2), (uint64_t)(value1), (uint64_t)(value3));
  return;
}
}   // namespace f4m_1417da2b0

// @f4 0x1417da2f0
// hkDataArrayNative::asObject   hkdataobjectnative.cpp:287
namespace f4m_1417da300 {
class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;
class hkDataObjectImpl;

class hkClassMember {
public:
    enum Type { TYPE_VOID };
};

struct hkVariant {
    void* m_object;
    const hkClass* m_class;
};

class hkVariantDataUtil {
public:
    static hkVariant getObject(hkClassMember::Type, const hkClass*, const hkVtableClassRegistry*, const hkClassNameRegistry*, const void*);
};

class hkDataWorldNative_7da300 {
public:
    const hkClassNameRegistry* getNameRegistry() const { return m_names; }
    const hkVtableClassRegistry* getVtableRegistry() const { return m_vtables; }

    void* m_methods;
    void* m_classRegistry;
    const hkClassNameRegistry* m_names;
    const hkVtableClassRegistry* m_vtables;
};

hkDataObjectImpl* hkNativeDataObjectImplCreate_f(const hkVariant&, hkDataWorldNative_7da300*, bool);

class hkDataArrayNative_7da300 {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
    unsigned long long referenceState;
    hkDataWorldNative_7da300* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
};

template <typename T>
static inline T* hkAddByteOffset(T* base, intptr_t offset)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);
}

// src: PC_PDB_2019 0x1417da300
hkDataObjectImpl* hkDataArrayNative_7da300::asObject(int index) const
{
    hkVariant v = hkVariantDataUtil::getObject(
        m_nativeType,
        m_class,
        m_world->getVtableRegistry(),
        m_world->getNameRegistry(),
        hkAddByteOffset(m_address, index * m_elementStride));
    if (v.m_object && v.m_class) {
        return hkNativeDataObjectImplCreate_f(v, m_world, false);
    }
    return 0;
}
}   // namespace f4m_1417da300

// @f4 0x1417da370
// hkDataObjectNative::asObject   hkdataobjectnative.cpp:684
namespace f4m_1417da380 {
// hkDataObjectNative::asObject(const _hkDataObject_MemberHandle* handle)
// src: PC_PDB_2019 0x1417da380 (Havok/Common/Serialize/Data/Native/hkDataObjectNative.cpp)
// Reads the object pointed to by a member and wraps it as a native data object (null if empty).

class hkClass;
class hkVtableClassRegistry;
class hkClassNameRegistry;
struct _hkDataObject_MemberHandle;

// src: Havok (hkClassMember)
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0
    };

    Type getType() const { return (Type)m_type; }
    const hkClass* getClass() const;

    const char* m_name;             // 00
    const hkClass* m_class;         // 08
    const void* m_enum;             // 10
    unsigned char m_type;           // 18
};

// src: Havok (hkVariant)
struct hkVariant
{
    void* m_object;
    const hkClass* m_class;
};

// src: Havok (hkVariantDataUtil)
class hkVariantDataUtil
{
public:
    static hkVariant getObject(hkClassMember::Type type, const hkClass* klass, const hkVtableClassRegistry* vtableReg,
                               const hkClassNameRegistry* classReg, const void* data);
};

// src: Havok (hkClassMemberAccessor)
class hkClassMemberAccessor;
void* hkClassMemberAccessor_asRaw(const hkClassMemberAccessor* accessor);    // hkClassMemberAccessor::getAddress (not bound yet)

class hkClassMemberAccessor
{
public:
    hkClassMemberAccessor(void* object, const hkClassMember* member);
    void* getAddress() const { return hkClassMemberAccessor_asRaw(this); }

    // Reads the object the member points to (inline accessor helper; the member's type and the registries are
    // fetched by the caller).
    hkVariant getObject(hkClassMember::Type type, const hkClassMember* member, const hkVtableClassRegistry* vtableReg, const hkClassNameRegistry* classReg) const
    {
        return hkVariantDataUtil::getObject(type, member->getClass(), vtableReg, classReg, getAddress());
    }

    void* m_address;
    const hkClassMember* m_member;
};

// src: Havok (hkClassAccessor)
class hkClassAccessor
{
public:
    void* m_object;                 // 00
    const hkClass* m_klass;         // 08
};

class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataWorldNative, fields used here)
class hkDataWorldNative
{
public:
    void* m_vtable;                                 // 00
    unsigned int m_memSizeAndRefCount;              // 08
    const hkClassNameRegistry* m_classReg;          // 10
    const hkVtableClassRegistry* m_vtables;         // 18
};

// hkNativeDataObjectImplCreate (not bound yet)
hkDataObjectImpl* hkNativeDataObjectImplCreate_f(hkVariant& v, hkDataWorldNative* world, bool isOwned);

// src: PC_PDB_2019
class hkDataObjectNative
{
public:
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle);

    unsigned int m_externalCount;   // 08
    hkClassAccessor m_object;       // 10
    hkDataWorldNative* m_world;     // 20
    bool m_hasOwnedRef;             // 28
};

hkDataObjectImpl* hkDataObjectNative::asObject(const _hkDataObject_MemberHandle* handle)
{
    const hkClassMember* member = reinterpret_cast<const hkClassMember*>(handle);
    hkClassMemberAccessor acc(m_object.m_object, member);
    hkVariant v = acc.getObject(member->getType(), member, m_world->m_vtables, m_world->m_classReg);
    if (v.m_object && v.m_class)
        return hkNativeDataObjectImplCreate_f(v, m_world, false);
    return 0;
}
}   // namespace f4m_1417da380

// @f4 0x1417da430
// hkDataArrayNative::asReal   hkdataobjectnative.cpp:275
namespace f4m_1417da440 {
extern void hkVariantDataUtil_getReal(uint64_t, uint64_t);

void hkDataArrayNative_asReal(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getReal((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da440

// @f4 0x1417da450
// hkDataObjectNative::asReal   hkdataobjectnative.cpp:697
namespace f4m_1417da460 {
struct LockGuard_1417da460 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Config_1417da460 {
    uint64_t unk00;
    uint64_t unk08;
    void* value;
    uint8_t flag;
};

void hkClassMemberAccessor_ctor_2(LockGuard_1417da460* guard, void* value, void* config);
void* hkClassMemberAccessor_getAddress(LockGuard_1417da460* guard);
void hkVariantDataUtil_getReal(uint32_t flag, void* result);

void hkDataObjectNative_asReal(Config_1417da460* owner, Config_1417da460* config)
{
    LockGuard_1417da460 guard;
    hkClassMemberAccessor_ctor_2(&guard, owner->value, config);
    uint8_t flag = config->flag;
    void* result = hkClassMemberAccessor_getAddress(&guard);
    hkVariantDataUtil_getReal(flag, result);
}
}   // namespace f4m_1417da460

// @f4 0x1417da490
// hkDataArrayNative::asStridedBasicArray   hkdataobjectnative.cpp:329
namespace f4m_1417da4a0 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }
    hkResultEnum m_enum;
};

struct hkClassMember
{
    enum Type
    {
        TYPE_VOID, TYPE_BOOL, TYPE_CHAR, TYPE_INT8, TYPE_UINT8, TYPE_INT16, TYPE_UINT16,
        TYPE_INT32, TYPE_UINT32, TYPE_INT64, TYPE_UINT64, TYPE_REAL, TYPE_VECTOR4,
        TYPE_QUATERNION, TYPE_MATRIX3, TYPE_ROTATION, TYPE_QSTRANSFORM, TYPE_MATRIX4,
        TYPE_TRANSFORM, TYPE_ZERO, TYPE_POINTER, TYPE_FUNCTIONPOINTER, TYPE_ARRAY,
        TYPE_INPLACEARRAY, TYPE_ENUM, TYPE_STRUCT, TYPE_SIMPLEARRAY, TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT, TYPE_CSTRING, TYPE_ULONG, TYPE_FLAGS, TYPE_HALF, TYPE_STRINGPTR,
        TYPE_RELARRAY, TYPE_MAX
    };
};

struct hkStridedBasicArray
{
    hkClassMember::Type m_type;
    int m_tupleSize;
    void* m_data;
    int m_size;
    int m_stride;
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut);
    int m_count;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut);
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const void* m_class;
    void* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417da4a0
hkResult hkDataArrayNative::asStridedBasicArray(hkStridedBasicArray& arrOut)
{
    arrOut.m_tupleSize = 1;
    arrOut.m_type = m_nativeType;
    switch (m_nativeType)
    {
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
            arrOut.m_type = m_nativeSubType;
            arrOut.m_tupleSize = 1;
            break;
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
            arrOut.m_tupleSize = 4;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
            arrOut.m_tupleSize = 12;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
            arrOut.m_tupleSize = 16;
            arrOut.m_type = hkClassMember::TYPE_REAL;
            break;
        default:
            break;
    }
    arrOut.m_size = getSize();
    arrOut.m_stride = m_elementStride;
    arrOut.m_data = m_address;
    return HK_SUCCESS;
}
}   // namespace f4m_1417da4a0

// @f4 0x1417da570
// hkDataArrayNative::asString   hkdataobjectnative.cpp:271
namespace f4m_1417da580 {
extern void hkVariantDataUtil_getString(uint64_t, uint64_t);

void hkDataArrayNative_asString(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getString((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417da580

// @f4 0x1417da590
// hkDataObjectNative::asString   hkdataobjectnative.cpp:672
namespace f4m_1417da5a0 {
extern void hkVariantDataUtil_getString(uint64_t, uint64_t);
extern void hkClassMemberAccessor_ctor_2(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClassMemberAccessor_getAddress(uint64_t);

void hkDataObjectNative_asString(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint64_t value2;
  uint8_t buffer18 [16];

  hkClassMemberAccessor_ctor_2((uint64_t)(buffer18), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  value1 = *(uint8_t *)(argument2 + 0x18);
  value2 = hkClassMemberAccessor_getAddress((uint64_t)(buffer18));
  hkVariantDataUtil_getString((uint64_t)(value1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_1417da5a0

// @f4 0x1417da5d0
// hkDataArrayNative::asVec   hkdataobjectnative.cpp:267
namespace f4m_1417da5e0 {
extern void hkVariantDataUtil_getReals(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_asVec(int64_t argument1,int argument2)
{
  hkVariantDataUtil_getReals((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)(*(uint32_t *)(argument1 + 0x40)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x158));
  return;
}
}   // namespace f4m_1417da5e0

// @f4 0x1417da600
// hkDataObjectNative::asVec   hkdataobjectnative.cpp:691
namespace f4m_1417da610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x158];
    unsigned char m158; // +0x158
};

int hkClassMember_getCstyleArraySize(void*);
void hkVariantDataUtil_getReals(int, int, void*, void*);
void hkClassMemberAccessor_ctor_2(void*, void*, void*);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_asVec(Object* apArg1, Object2* apArg2)
{
    unsigned char tmp[16];
    hkClassMemberAccessor_ctor_2(tmp, apArg1->m10, apArg2);
    int value2 = apArg2->m18;
    Object3* value3 = apArg1->m20;
    void* result2 = hkClassMemberAccessor_getAddress(tmp);
    int result3 = hkClassMember_getCstyleArraySize(apArg2);
    hkVariantDataUtil_getReals(value2, result3, result2, &value3->m158);
}
}   // namespace f4m_1417da610

// @f4 0x1417da670
// hkDataObjectNative::assign   hkdataobjectnative.cpp:703
namespace f4m_1417da680 {
void hkDataObjectImpl_assignValueImpl();

void hkDataObjectNative_assign(void)
{
    hkDataObjectImpl_assignValueImpl();
    return;
}
}   // namespace f4m_1417da680

// @f4 0x1417da680
// hkDataObjectNative::assign   hkdataobjectnative.cpp:769
namespace f4m_1417da690 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

void* hkVariantDataUtil_setInt(int, int, void*, __int64);
void* hkClassMemberAccessor_ctor_2(void*, void*, void*);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_assign_2(Object* apArg1, Object2* apArg2, int apArg3)
{
    unsigned char tmp[16];
    hkClassMemberAccessor_ctor_2(tmp, apArg1->m10, apArg2);
    int value2 = apArg2->m19;
    int value3 = apArg2->m18;
    hkVariantDataUtil_setInt(value3, value2, (hkClassMemberAccessor_getAddress(tmp)), (__int64)apArg3);
}
}   // namespace f4m_1417da690

// @f4 0x1417da6f0
// hkDataObjectNative::assign   hkdataobjectnative.cpp:745
namespace f4m_1417da700 {
struct Self_1417da700 {
    uint64_t unk00;   
    uint64_t unk08;   
    void* unk10;      
};

struct Arg_1417da700 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint8_t unk18;    
};

struct Local_1417da700 {
    uint64_t unk00;   
    uint64_t unk08;   
};

void hkClassMemberAccessor_ctor_2(Local_1417da700* local, void* data, Arg_1417da700* arg);
void* hkClassMemberAccessor_getAddress(Local_1417da700* local);
void hkVariantDataUtil_setReal(int flag, void* result, float value);

void hkDataObjectNative_assign_3(Self_1417da700* self, Arg_1417da700* arg, float value)
{
    Local_1417da700 local;
    hkClassMemberAccessor_ctor_2(&local, self->unk10, arg);
    uint8_t flag = arg->unk18;
    void* result = hkClassMemberAccessor_getAddress(&local);
    hkVariantDataUtil_setReal(flag, result, value);
}
}   // namespace f4m_1417da700

// @f4 0x1417da740
// hkDataObjectNative::assign   hkdataobjectnative.cpp:735
namespace f4m_1417da750 {
struct Obj_1417da750
{
    void hkDataObjectNative_assign_4();
};

void Obj_1417da750::hkDataObjectNative_assign_4()
{
}
}   // namespace f4m_1417da750

// @f4 0x1417da750
// hkDataObjectNative::assign   hkdataobjectnative.cpp:707
namespace f4m_1417da760 {
struct Context_1417da760
{
    uint8_t unk00[0x10];               
    void* source;                      
};

struct Item_1417da760
{
    uint8_t unk00[0x1c];               
    uint16_t flags;                    
};

struct Holder_1417da760
{
    uint8_t unk00[0x10];               
    void* first;                       
    void* second;                      
};

struct Local_1417da760
{
    uint64_t unk00;                    
    uint64_t unk08;                    
};

void hkClassMemberAccessor_ctor_2(Local_1417da760* local, void* source, Item_1417da760* item);
void* hkClassMemberAccessor_getAddress(Local_1417da760* local);
void* hkClassMember_getClass(Item_1417da760* item);
void* hkVariantDataUtil_setPointer(void* first, void* second, void* value, bool flag);

void* hkDataObjectNative_assign_5(Context_1417da760* context, Item_1417da760* item, Holder_1417da760* holder)
{
    bool flag = ((item->flags >> 9) & 1) == 0;
    Local_1417da760 local;
    hkClassMemberAccessor_ctor_2(&local, context->source, item);

    if (holder != 0) {
        void* first = holder->first;
        void* second = holder->second;
        void* value = hkClassMemberAccessor_getAddress(&local);
        return hkVariantDataUtil_setPointer(second, first, value, flag);
    }

    void* found = hkClassMember_getClass(item);
    if (found == 0)
        return 0;

    void* value = hkClassMemberAccessor_getAddress(&local);
    void* owner = hkClassMember_getClass(item);
    return hkVariantDataUtil_setPointer(owner, 0, value, flag);
}
}   // namespace f4m_1417da760

// @f4 0x1417da800
// hkDataObjectNative::assign   hkdataobjectnative.cpp:739
namespace f4m_1417da810 {
struct StringHolder_1417da810
{
    uint64_t unk00;
    uint64_t unk08;
    void* text;
};

struct ByteRecord_1417da810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t flag;
};

void hkClassMemberAccessor_ctor_2(void* local, void* text, void* source);
uint64_t hkClassMemberAccessor_getAddress(void* local);
void hkVariantDataUtil_setString(uint32_t flag, uint64_t value, void* output);

void hkDataObjectNative_assign_6(StringHolder_1417da810* holder, ByteRecord_1417da810* record, void* output)
{
    uint64_t local[2];
    hkClassMemberAccessor_ctor_2(local, holder->text, record);
    uint32_t flag = record->flag;
    uint64_t value = hkClassMemberAccessor_getAddress(local);
    hkVariantDataUtil_setString(flag, value, output);
}
}   // namespace f4m_1417da810

// @f4 0x1417da850
// hkDataObjectNative::assign   hkdataobjectnative.cpp:757
namespace f4m_1417da860 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

int hkClassMember_getCstyleArraySize(void*);
void hkVariantDataUtil_setReals(int, int, void*, void*, int);
void hkClassMemberAccessor_ctor_2(void*, void*, void*, int);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_assign_7(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    unsigned char tmp[16];
    hkClassMemberAccessor_ctor_2(tmp, apArg1->m10, apArg2, apArg4);
    int value2 = apArg2->m18;
    void* result2 = hkClassMemberAccessor_getAddress(tmp);
    int result3 = hkClassMember_getCstyleArraySize(apArg2);
    hkVariantDataUtil_setReals(value2, result3, apArg3, result2, apArg4);
}
}   // namespace f4m_1417da860

// @f4 0x1417da8d0
// hkDataObjectNative::assign   hkdataobjectnative.cpp:751
namespace f4m_1417da8e0 {
struct hkClassMember {
    enum Type {
        TYPE_VOID = 0
    };
};

struct hkDataWorldNative;
struct _hkDataObject_MemberHandle;

struct hkClassAccessor_7da8e0 {
    uint8_t unk00[0x10];
};

struct hkDataObjectImpl {
    uint8_t unk00[0x10];
};

struct hkHalf {
    short m_value;
};

struct hkClassMemberAccessor {
    uint8_t unk00[0x10];
};

struct hkVariantDataUtil {
    static void setReal(hkClassMember::Type type, void* data, float value);
};

class hkDataObjectNative_7da8e0 : public hkDataObjectImpl {
public:
    hkClassAccessor_7da8e0 m_object;
    hkDataWorldNative* m_world;
    uint8_t m_hasOwnedRef;

    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf r);
};

extern "C" void hkClassMemberAccessor_ctor_2(hkClassMemberAccessor* acc, void* data, const hkClassMember* member);
extern "C" void* hkClassMemberAccessor_getAddress(hkClassMemberAccessor* acc);
extern "C" void hkVariantDataUtil_setReal(hkClassMember::Type type, void* data, float value);

// src: PC_PDB_2019 0x1417da8e0
void hkDataObjectNative_7da8e0::assign(const _hkDataObject_MemberHandle* handle, hkHalf r)
{
    hkClassMemberAccessor acc;
    hkClassMemberAccessor_ctor_2(&acc, *(void**)((uint8_t*)this + 0x10), (const hkClassMember*)handle);
    int bits = (int)r.m_value << 16;
    hkClassMember::Type type = (hkClassMember::Type)(uint8_t)((const uint8_t*)handle + 0x18)[0];
    void* address = hkClassMemberAccessor_getAddress(&acc);
    hkVariantDataUtil_setReal(type, address, *(float*)&bits);
}
}   // namespace f4m_1417da8e0

// @f4 0x1417da920
// hkDataObjectNative::assign   hkdataobjectnative.cpp:763
namespace f4m_1417da930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    unsigned char m19;
};

void hkVariantDataUtil_setInt(int, int, void*, void*);
void hkClassMemberAccessor_ctor_2(void*, void*, void*);
void* hkClassMemberAccessor_getAddress(void*);

void hkDataObjectNative_assign_8(Object* apArg1, Object2* apArg2, void* apArg3)
{
    unsigned char tmp[16];
    auto t1 = apArg1->m10;
    hkClassMemberAccessor_ctor_2(tmp, t1, apArg2);
    int value3 = apArg2->m19;
    int value2 = apArg2->m18;
    void* result2 = hkClassMemberAccessor_getAddress(tmp);
    hkVariantDataUtil_setInt(value2, value3, result2, apArg3);
}
}   // namespace f4m_1417da930

// @f4 0x1417da990
// hkDataArrayNative::clear   hkdataobjectnative.cpp:222
namespace f4m_1417da9a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkVariantDataUtil_clearArray(void*, void*, int, void*);

void hkDataArrayNative_clear(Object* apArg1)
{
    hkVariantDataUtil_clearArray(apArg1->m10->m20, apArg1->m48, apArg1->m28, apArg1->m30);
}
}   // namespace f4m_1417da9a0

// @f4 0x1417da9b0
// hkDataObjectNative::createdDuringPatching   hkdataobjectnative.cpp:781
namespace f4m_1417da9c0 {
// src: PC_PDB_2019 0x1417da9c0
extern "C" void* hkDataObjectNative_createdDuringPatching()
{
    return NULL;
}
}   // namespace f4m_1417da9c0

// @f4 0x1417da9c0
// hkDataObjectNative::destroy   hkdataobjectnative.cpp:545
namespace f4m_1417da9d0 {
struct Obj_1417da9d0
{
    void hkDataObjectNative_destroy();
};

void Obj_1417da9d0::hkDataObjectNative_destroy()
{
}
}   // namespace f4m_1417da9d0

// @f4 0x1417da9d0
// hkDataObjectNative::destroyMember   hkdataobjectnative.cpp:787
namespace f4m_1417da9e0 {
struct Obj_1417da9e0
{
    void hkDataObjectNative_destroyMember();
};

void Obj_1417da9e0::hkDataObjectNative_destroyMember()
{
}
}   // namespace f4m_1417da9e0

// @f4 0x1417da9e0
// hkDataClassNative::fillMemberInfo   hkdataobjectnative.cpp:130
namespace f4m_1417da9f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hkDataClassNative_fillMemberInfo(Object*, void*, void*, void*);

void hkDataClassNative_fillMemberInfo_2(Object* apArg1, void* apArg2, void* apArg3)
{
    hkDataClassNative_fillMemberInfo(apArg1, apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_1417da9f0

// @f4 0x1417da9f0
// hkClassAccessor::getAddress   hkclassmemberaccessor.h:233
namespace f4m_1417daa00 {
// src: PC_PDB_2019 0x1417daa00  hkClassAccessor::getAddress
struct hkClassAccessor
{
    void* addr;               // 0x00
    void* getAddress() const;
};

void* hkClassAccessor::getAddress() const
{
    return addr;
}
}   // namespace f4m_1417daa00

// @f4 0x1417daa00
// hkDataObjectNative::getAllMemberHandles   hkdataobjectnative.cpp:539
namespace f4m_1417daa10 {
typedef uint64_t (*Callback0R)(void);
extern void hkDataClassNative_getAllMemberHandles(uint64_t, uint64_t);

void hkDataObjectNative_getAllMemberHandles(int64_t *argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x10)))();
  hkDataClassNative_getAllMemberHandles((uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1417daa10

// @f4 0x1417daa20
// hkDataClassNative::getAllMemberInfo   hkdataobjectnative.cpp:146
namespace f4m_1417daa30 {
struct Worker_1417daa30;

struct Element_1417daa30 {
    void* unk00;                    
    void* unk08;                    
    void* unk10;                    
    void* unk18;                    
};

struct OutputArray_1417daa30 {
    Element_1417daa30* elements;    
    int32_t count;                  
};

struct Context_1417daa30 {
    void* unk00;                    
    void* unk08;                    
    Worker_1417daa30* worker;       
    void* unk18;                    
};
int hkClass_getNumDeclaredMembers(void*);
void* hkClass_getDeclaredMember(Worker_1417daa30* worker, int index);
void hkDataClassNative_fillMemberInfo(Context_1417daa30* context, void* arg, void* value, Element_1417daa30* element);
void* hkClass_getDeclaredDefault(Worker_1417daa30* worker, int index);
void* hkClass_getParent(void*);

void hkDataClassNative_getAllMemberInfo(Context_1417daa30* context, OutputArray_1417daa30* output)
{
    Element_1417daa30* end = output->elements + output->count;
    Worker_1417daa30* worker = context->worker;
    if (!worker)
        return;

    do {
        int n = hkClass_getNumDeclaredMembers(worker);
        end -= n;
        for (int i = 0; i < n; ++i) {
            Element_1417daa30* element = end + i;
            void* value = hkClass_getDeclaredMember(worker, i);
            hkDataClassNative_fillMemberInfo(context, context->unk18, value, element);
            element->unk18 = hkClass_getDeclaredDefault(worker, i);
        }
        worker = reinterpret_cast<Worker_1417daa30*>(hkClass_getParent(worker));
    } while (worker != 0);
}
}   // namespace f4m_1417daa30

// @f4 0x1417daaf0
// hkDataArrayNative::getClass   hkdataobjectnative.cpp:263
namespace f4m_1417dab00 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkClass;
class hkDataClassImpl;
const char* hkClass_getName(const hkClass*);

class hkDataWorldNative
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual hkDataClassImpl* findClass(const char* name);
};

class hkDataArrayNative
{
public:
    const hkDataClassImpl* getClass() const;
    uint8_t pad0[0x10];
    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    int m_nativeType;
    int m_nativeSubType;
    const hkClass* m_class;
};

// src: PC_PDB_2019 0x1417dab00
const hkDataClassImpl* hkDataArrayNative::getClass() const
{
    if (m_class != 0)
    {
        return m_world->findClass(hkClass_getName(m_class));
    }
    return 0;
}
}   // namespace f4m_1417dab00

// @f4 0x1417dab40
// hkDataObjectNative::getClass   hkdataobjectnative.cpp:488
namespace f4m_1417dab50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void* hkClass_getName(void*);

int hkDataObjectNative_getClass(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Object3* value = apArg1->m20->m0;
        void* result = hkClass_getName(apArg1->m18);
        return ((int (*)(void*, void*))value->m50)(apArg1->m20, result);
    }
    return 0;
}
}   // namespace f4m_1417dab50

// @f4 0x1417dab90
// hkDataClassNative::getDeclaredMemberIndexByName   hkdataobjectnative.cpp:80
namespace f4m_1417daba0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getDeclaredMemberIndexByName(void*);

void hkDataClassNative_getDeclaredMemberIndexByName(Object* apArg1)
{
    hkClass_getDeclaredMemberIndexByName(apArg1->m10);
}
}   // namespace f4m_1417daba0

// @f4 0x1417daba0
// hkDataClassNative::getDeclaredMemberInfo   hkdataobjectnative.cpp:136
namespace f4m_1417dabb0 {
extern uint64_t hkClass_getDeclaredMember(uint64_t);
extern uint64_t hkClass_getDeclaredDefault(uint64_t, uint64_t);
extern void hkDataClassNative_fillMemberInfo(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataClassNative_getDeclaredMemberInfo(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = hkClass_getDeclaredMember((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  hkDataClassNative_fillMemberInfo((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value1), (uint64_t)(argument3));
  value1 = hkClass_getDeclaredDefault((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  *(uint64_t *)(argument3 + 0x18) = value1;
  return;
}
}   // namespace f4m_1417dabb0

// @f4 0x1417dac00
// hkDataObjectNative::getHandle   hkdataobjectnative.cpp:475
namespace f4m_1417dac10 {
struct SourceObject_1417dac10
{
    uint64_t unk00;              
    uint64_t unk08;              
    void* value;                 
    void* source;                
};

struct OutputObject_1417dac10
{
    void* first;                 
    void* second;                
};

struct LocalState_1417dac10
{
    uint8_t status;              
};

LocalState_1417dac10* hkClass_hasVtable(void* source, LocalState_1417dac10* local);

OutputObject_1417dac10* hkDataObjectNative_getHandle(SourceObject_1417dac10* source, OutputObject_1417dac10* output)
{
    void* value = source->value;
    void* sourcePtr = source->source;
    output->first = value;

    LocalState_1417dac10 local;
    LocalState_1417dac10* state = hkClass_hasVtable(sourcePtr, &local);
    output->second = (state->status != 0) ? 0 : sourcePtr;
    return output;
}
}   // namespace f4m_1417dac10

// @f4 0x1417dac50
// hkDataClassNative::getMemberIndexByName   hkdataobjectnative.cpp:90
namespace f4m_1417dac60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getMemberIndexByName(void*);

void hkDataClassNative_getMemberIndexByName(Object* apArg1)
{
    hkClass_getMemberIndexByName(apArg1->m10);
}
}   // namespace f4m_1417dac60

// @f4 0x1417dac60
// hkDataClassNative::getMemberInfo   hkdataobjectnative.cpp:141
namespace f4m_1417dac70 {
extern uint64_t hkClass_getMember(uint64_t);
extern uint64_t hkClass_getDefault(uint64_t, uint64_t);
extern void hkDataClassNative_fillMemberInfo(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataClassNative_getMemberInfo(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = hkClass_getMember((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  hkDataClassNative_fillMemberInfo((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(value1), (uint64_t)(argument3));
  value1 = hkClass_getDefault((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2));
  *(uint64_t *)(argument3 + 0x18) = value1;
  return;
}
}   // namespace f4m_1417dac70

// @f4 0x1417dacc0
// hkDataObjectNative::getMemberInfo   hkdataobjectnative.cpp:775
namespace f4m_1417dacd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkDataClassNative_fillMemberInfo(int, void*, void*, void*);

void hkDataObjectNative_getMemberInfo(Object* apArg1, void* apArg2, void* apArg3)
{
    hkDataClassNative_fillMemberInfo(0, apArg1->m20, apArg2, apArg3);
}
}   // namespace f4m_1417dacd0

// @f4 0x1417dace0
// hkDataObjectNative::getMemberIterator   hkdataobjectnative.cpp:517
namespace f4m_1417dacf0 {
// src: PC_PDB_2019 (hkDataObjectNative), 48 bytes
class hkDataObjectNative {
public:
    virtual int getMemberIterator() const;
};

// The base native object exposes no member iterator.
// src: PC_PDB_2019 0x1417dacf0
int hkDataObjectNative::getMemberIterator() const
{
    return 0;
}
}   // namespace f4m_1417dacf0

// @f4 0x1417dacf0
// hkDataObjectNative::getMemberName   hkdataobjectnative.cpp:529
namespace f4m_1417dad00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

Object2* hkClass_getMember(void*);

void* hkDataObjectNative_getMemberName(Object* apArg1)
{
    return hkClass_getMember(apArg1->m18)->m0;
}
}   // namespace f4m_1417dad00

// @f4 0x1417dad10
// hkDataObjectNative::getMemberValue   hkdataobjectnative.cpp:533
namespace f4m_1417dad20 {
struct SourceObject_1417dad20 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* field18;
};

struct ResultPair_1417dad20 {
    SourceObject_1417dad20* owner;
    void* value;
};

void* hkClass_getMember(void* arg, uint32_t flags);

ResultPair_1417dad20* hkDataObjectNative_getMemberValue(SourceObject_1417dad20* self, ResultPair_1417dad20* result, uint32_t flags)
{
    void* value = hkClass_getMember(self->field18, flags);
    result->owner = self;
    result->value = value;
    return result;
}
}   // namespace f4m_1417dad20

// @f4 0x1417dad50
// hkDataClassNative::getName   hkdataobjectnative.cpp:48
namespace f4m_1417dad60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getName(void*);

void hkDataClassNative_getName(Object* apArg1)
{
    hkClass_getName(apArg1->m10);
}
}   // namespace f4m_1417dad60

// @f4 0x1417dad60
// hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>::getNext   hkstringmap.h:155
namespace f4m_1417dad70 {
void hkCachedHashMap_getNext();

void hkStringMap_getNext(void)
{
    hkCachedHashMap_getNext();
    return;
}
}   // namespace f4m_1417dad70

// @f4 0x1417dad70
// hkDataObjectNative::getNextMember   hkdataobjectnative.cpp:525
namespace f4m_1417dad80 {
// src: PC_PDB_2019 0x1417dad80  hkDataObjectNative::getNextMember
struct hkDataObjectNative
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int hkDataObjectNative::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace f4m_1417dad80

// @f4 0x1417dad80
// hkDataClassNative::getNumDeclaredMembers   hkdataobjectnative.cpp:76
namespace f4m_1417dad90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getNumDeclaredMembers(void*);

void hkDataClassNative_getNumDeclaredMembers(Object* apArg1)
{
    hkClass_getNumDeclaredMembers(apArg1->m10);
}
}   // namespace f4m_1417dad90

// @f4 0x1417dad90
// hkDataClassNative::getNumMembers   hkdataobjectnative.cpp:86
namespace f4m_1417dada0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getNumMembers(void*);

void hkDataClassNative_getNumMembers(Object* apArg1)
{
    hkClass_getNumMembers(apArg1->m10);
}
}   // namespace f4m_1417dada0

// @f4 0x1417dada0
// hkClassMember::getOffset   hkclassmember.inl:35
namespace f4m_1417dadb0 {
// src: PC_PDB_2019 0x1417dadb0
class hkClassMember {
public:
    int getOffset() const;
};

int hkClassMember::getOffset() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x1e);
}
}   // namespace f4m_1417dadb0

// @f4 0x1417dadb0
// hkDataClassNative::getParent   hkdataobjectnative.cpp:56
namespace f4m_1417dadc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void* hkClass_getName(void*, void*);
void* hkClass_getParent(void*);

void* hkDataClassNative_getParent(Object* apArg1)
{
    void* result = hkClass_getParent(apArg1->m10);
    if (result != 0)
    {
        Object3* value2 = apArg1->m18->m0;
        void* result2 = hkClass_getName(result, apArg1->m18);
        return ((void* (*)(void*, void*))value2->m50)(apArg1->m18, result2);
    }
    return result;
}
}   // namespace f4m_1417dadc0

// @f4 0x1417dae10
// hkDataArrayNative::getSize   hkdataobjectnative.cpp:240
namespace f4m_1417dae20 {
struct Object_1417dae20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

uint32_t hkVariantDataUtil_getArraySize(void* obj);

uint32_t hkDataArrayNative_getSize(Object_1417dae20* obj)
{
    void* other = obj->unk48;
    if (other != 0)
        return hkVariantDataUtil_getArraySize(other);
    return obj->unk20;
}
}   // namespace f4m_1417dae20

// @f4 0x1417dae30
// hkDataArrayNative::getType   hkdataobjectnative.cpp:214
namespace f4m_1417dae40 {
struct Obj_1417dae40
{
    char pad[56];
    __int64 f;
};

__int64 hkDataArrayNative_getType(Obj_1417dae40* p)
{
    return p->f;
}
}   // namespace f4m_1417dae40

// @f4 0x1417dae40
// hkDataWorldNative::getTypeManager   hkdataobjectnative.h:59
namespace f4m_1417dae50 {
// src: PC_PDB_2019 0x1417dae50
class hkTypeManager;
class hkDataWorldNative {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldNative::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x58);
}
}   // namespace f4m_1417dae50

// @f4 0x1417dae50
// hkDataArrayNative::getUnderlyingIntegerSize   hkdataobjectnative.cpp:251
namespace f4m_1417dae60 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int hkDataArrayNative_getUnderlyingIntegerSize(Object* apArg1)
{
    return (((unsigned int)(apArg1->m28 - 9)) > 1 ? 4 : 8);
}
}   // namespace f4m_1417dae60

// @f4 0x1417dae70
// hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>::getValue   hkstringmap.h:143
namespace f4m_1417dae80 {
void hkCachedHashMap_getValue();

void hkStringMap_getValue(void)
{
    hkCachedHashMap_getValue();
    return;
}
}   // namespace f4m_1417dae80

// @f4 0x1417dae80
// hkDataClassNative::getVersion   hkdataobjectnative.cpp:52
namespace f4m_1417dae90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkClass_getDescribedVersion(void*);

void hkDataClassNative_getVersion(Object* apArg1)
{
    hkClass_getDescribedVersion(apArg1->m10);
}
}   // namespace f4m_1417dae90

// @f4 0x1417dae90
// hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_1417daea0 {
void hkCachedHashMap_getWithDefault();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault();
    return;
}
}   // namespace f4m_1417daea0

// @f4 0x1417daea0
// hkDataArrayNative::getWorld   hkdataobjectnative.cpp:218
namespace f4m_1417daeb0 {
// hkDataArrayNative_getWorld: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataArrayNative_getWorld(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417daeb0

// @f4 0x1417daeb0
// hkDataClassNative::getWorld   hkdataobjectnative.cpp:43
namespace f4m_1417daec0 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkDataClassNative_getWorld();
};

void* Unk142596440::hkDataClassNative_getWorld() {
    return unk18;
}
}   // namespace f4m_1417daec0

// @f4 0x1417daec0
// hkDataObjectNative::hasMember   hkdataobjectnative.cpp:505
namespace f4m_1417daed0 {
struct LookupKey_1417daf20;
struct LookupResult_1417daf20;

struct Source_1417daed0
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
};

struct Work_1417daed0
{
    uint64_t unk00;    
    uint64_t unk08;    
};

struct Scratch_1417daed0
{
    uint64_t unk00;    
};

void hkClassMemberAccessor_ctor(void* output, void* input, void* arg);
uint8_t* hkClassMemberAccessor_isOk(LookupKey_1417daf20*,LookupResult_1417daf20*);

int hkDataObjectNative_hasMember(Source_1417daed0* source, void* arg)
{
    Work_1417daed0 work;
    Scratch_1417daed0 scratch;
    hkClassMemberAccessor_ctor(&work, &source->unk10, arg);
    uint8_t* result = hkClassMemberAccessor_isOk((LookupKey_1417daf20*)&work, (LookupResult_1417daf20*)&scratch);
    return *result != 0;
}
}   // namespace f4m_1417daed0

// @f4 0x1417daf10
// hkDataObjectNative::isSet   hkdataobjectnative.cpp:511
namespace f4m_1417daf20 {
struct LookupSource_1417daf20 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
};

struct LookupKey_1417daf20 {
    uint64_t unk00;   
    uint64_t unk08;   
};

struct LookupResult_1417daf20 {
    uint8_t present;  
};

void hkClassMemberAccessor_ctor_2(LookupKey_1417daf20* key, uint64_t value, void* auxiliary);
uint8_t* hkClassMemberAccessor_isOk(LookupKey_1417daf20* key, LookupResult_1417daf20* result);

uint32_t hkDataObjectNative_isSet(LookupSource_1417daf20* source, void* auxiliary)
{
    LookupKey_1417daf20 key;
    LookupResult_1417daf20 result;
    hkClassMemberAccessor_ctor_2(&key, source->unk10, auxiliary);
    return *hkClassMemberAccessor_isOk(&key, &result) != 0;
}
}   // namespace f4m_1417daf20

// @f4 0x1417daf50
// hkDataClassNative::isSuperClass   hkdataobjectnative.cpp:61
namespace f4m_1417daf60 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

uint8_t * hkDataClassNative_isSuperClass(int64_t *argument1,uint8_t *argument2,int64_t *argument3)
{
  int value1;
  uint64_t value2;
  uint64_t value3;

  while( true ) {
    if (argument3 == (int64_t *)0x0) {
      *argument2 = 0;
      return argument2;
    }
    value2 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x10)))((uint64_t)(argument1));
    value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x10)))((uint64_t)(argument3));
    value1 = (int)hkString_strCmp((uint64_t)(value3), (uint64_t)(value2));
    if (value1 == 0) break;
    argument3 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument3 + 0x20)))((uint64_t)(argument3));
  }
  *argument2 = 1;
  return argument2;
}
}   // namespace f4m_1417daf60

// @f4 0x1417dafd0
// hkStringMap<hkDataClassNative *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_1417dafe0 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417dafe0

// @f4 0x1417daff0
// hkDataObjectNative::isValid   hkdataobjectnative.cpp:521
namespace f4m_1417db000 {
// src: PC_PDB_2019 0x1417db000
// hkDataObjectNative::isValid

class hkClass
{
public:
    int getNumMembers() const;
};

struct hkClassAccessor
{
    void* m_pObject;            // 0x00
    const hkClass* m_pClass;    // 0x08
};

class hkDataObjectNative
{
public:
    virtual unsigned int reservedSlot();
    virtual unsigned int isValid(int it) const;

private:
    unsigned char m_state[0x08];    // 0x08
    hkClassAccessor m_object;       // 0x10
    unsigned char m_tail[0x10];     // 0x20
};

unsigned int hkDataObjectNative::isValid(int it) const
{
    return static_cast<unsigned int>(it < m_object.m_pClass->getNumMembers());
}
}   // namespace f4m_1417db000

// @f4 0x1417db010
// hkClassAccessor::member   hkclassmemberaccessor.h:218
namespace f4m_1417db020 {
void hkClassMemberAccessor_ctor(void*, void*);

void* hkClassAccessor_member(void* apArg1, void* apArg2)
{
    hkClassMemberAccessor_ctor(apArg2, apArg1);
    return apArg2;
}
}   // namespace f4m_1417db020

// @f4 0x1417db030
// hkClassAccessor::member   hkclassmemberaccessor.h:223
namespace f4m_1417db040 {
extern void hkClassMemberAccessor_ctor_2(uint64_t, uint64_t);

uint64_t hkClassAccessor_member_2(uint64_t *argument1,uint64_t argument2)
{
  hkClassMemberAccessor_ctor_2((uint64_t)(argument2), (uint64_t)(*argument1));
  return argument2;
}
}   // namespace f4m_1417db040

// @f4 0x1417db050
// hkArray<hkDataClassImpl *,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1417db060 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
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
}   // namespace f4m_1417db060

// @f4 0x1417db0b0
// hkDataArrayNative::reserve   hkdataobjectnative.cpp:227
namespace f4m_1417db0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

void* hkVariantDataUtil_reserveArray(void*, int, void*, int);

void hkDataArrayNative_reserve(Object* apArg1, int apArg2)
{
    apArg1->m18 = hkVariantDataUtil_reserveArray(apArg1->m48, apArg1->m28, apArg1->m30, apArg2);
}
}   // namespace f4m_1417db0c0

// @f4 0x1417db0e0
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:399
namespace f4m_1417db0f0 {
struct FormatInfo_1417db0f0 {
    int16_t unk00;
    int16_t unk02;
    int16_t unk04;
    int16_t unk06;
    int16_t unk08;
    int16_t unk0a;
    int16_t unk0c;
    int16_t unk0e;
    int16_t elementSize;
};

struct Object_1417db0f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int count);
    char unk08pad[0x10];
    void* buffer;
    char unk20pad[0x08];
    int state;
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*, const uint16_t*, int32_t);

void hkDataArrayNative_setAll_2(Object_1417db0f0* object, void* source, int count)
{
    if (object->state == 3) {
        object->unk20(count);
        FormatInfo_1417db0f0* info = reinterpret_cast<FormatInfo_1417db0f0*>(hkClassMember_getClassMemberTypeProperties(3));
        hkString_memCpy(object->buffer, reinterpret_cast<const uint16_t*>(source), info->elementSize * count);
    }
}
}   // namespace f4m_1417db0f0

// @f4 0x1417db140
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:398
namespace f4m_1417db150 {
// src: PC_PDB_2019 0x1417db150

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL,
        TYPE_CHAR
    };

    struct TypeProperties
    {
        char m_pad0[0x10];
        short m_size;
    };

    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

// hkString::memSet at 0x1416550a0, called with the source bytes and a length.
void hkString_memCpy(void* p, const void* source, int numBytes);

class hkDataArrayImpl
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void setSize(int n);

    void* m_owner;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    void* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const void* m_class;
    void* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;

    virtual void setAll(char const* v, int n);
};

void hkDataArrayNative::setAll(char const* v, int n)
{
    if (m_nativeType == hkClassMember::TYPE_CHAR)
    {
        setSize(n);
        hkString_memCpy(m_address, v,
            hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_CHAR).m_size * n);
    }
}
}   // namespace f4m_1417db150

// @f4 0x1417db1a0
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:400
namespace f4m_1417db1b0 {
struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4
    };
    struct TypeProperties
    {
        char pad[0x10];
        short m_size;
    };
    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

void hkString_memCpy(void* dst, const unsigned char* src, int n);

struct hkDataWorldNative;
struct hkClass;
namespace hkTypeManager { struct Type; }

class hkDataArrayImpl
{
public:
    unsigned int m_memSizeAndFlags;
    int m_referenceCount;

    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void setSize(int n);
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void dummy29();
    virtual void dummy30();
    virtual void dummy31();
    virtual void dummy32();
    virtual void dummy33();
    virtual void dummy34();
    virtual void setAll(const unsigned char* v, int n);
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setAll(const unsigned char* v, int n);

    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
    hkTypeManager::Type* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417db1b0
void hkDataArrayNative::setAll(const unsigned char* v, int n)
{
    hkClassMember::Type type = hkClassMember::TYPE_UINT8;
    if (m_nativeType == hkClassMember::TYPE_BOOL)
    {
        type = hkClassMember::TYPE_BOOL;
    }
    else if (m_nativeType == hkClassMember::TYPE_CHAR)
    {
        type = hkClassMember::TYPE_CHAR;
    }
    if (type == m_nativeType)
    {
        setSize(n);
        hkString_memCpy(m_address, v, hkClassMember::getClassMemberTypeProperties(type).m_size * n);
    }
}
}   // namespace f4m_1417db1b0

// @f4 0x1417db220
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:401
namespace f4m_1417db230 {
struct ItemContext_1417db230 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint16_t* unk20(uint32_t arg);
    char unk08pad[0x20];
    uint32_t type;            
    char unk2c[4];
    void* unk30;              
    void* receiver;           
};

struct ScaleData_1417db230 {
    char unk00[0x10];
    uint16_t scale;           
};

uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t index);
void hkString_memCpy(void* receiver, const uint16_t* source, int32_t scale);

void hkDataArrayNative_setAll_3(ItemContext_1417db230* context, const uint16_t* source, uint32_t factor)
{
    if (context->type == 5)
    {
        uint16_t* base = context->unk20(factor);
        uint16_t* scaled = hkClassMember_getClassMemberTypeProperties(5);
        hkString_memCpy(*(void**)((char*)context + 0x18), source, (int32_t)*(int16_t*)((char*)scaled + 0x10) * (int32_t)factor);
    }
}
}   // namespace f4m_1417db230

// @f4 0x1417db280
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:402
namespace f4m_1417db290 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int, int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

void hkDataArrayNative_setAll_4(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 6)
    {
        apArg1->vf4(apArg3, apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(6)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db290

// @f4 0x1417db2e0
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:403
namespace f4m_1417db2f0 {
struct FormatInfo_1417db2f0 {
    char unk00[0x10];
    int16_t elementSize;   
};

struct Vtable_1417db2f0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    int (*unk20)(void* self, int count);
};

struct Object_1417db2f0 {
    Vtable_1417db2f0* vtable;
    char unk08[0x10];
    void* buffer;
    uint64_t unk20;
    int unk28;
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*,const uint16_t*,int32_t);

void hkDataArrayNative_setAll_5(Object_1417db2f0* object, void* src, int count)
{
    if (object->unk28 != 7)
        return;

    Vtable_1417db2f0* vtable = object->vtable;
    vtable->unk20(object, count);

    FormatInfo_1417db2f0* info = (FormatInfo_1417db2f0*)hkClassMember_getClassMemberTypeProperties(7);
    int size = info->elementSize * count;
    hkString_memCpy(object->buffer, (const uint16_t*)src, size);
}
}   // namespace f4m_1417db2f0

// @f4 0x1417db340
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:404
namespace f4m_1417db350 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

// src: PC_PDB_2019 names this hkDataArrayNative::setAll(const unsigned int*, int); that member name is already bound to
// another overload's address in the shared map, so the placeholder stays
void hkDataArrayNative_setAll_6(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 8)
    {
        apArg1->vf4(apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(8)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db350

// @f4 0x1417db3a0
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:407
namespace f4m_1417db3b0 {
struct Source_1417db3b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint16_t* unk20(uint32_t value);
    char unk08pad[8];
    void* target;
};

struct Mesh_1417db3b0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int kind;
};
void hkString_memCpy(void*,const uint16_t*,int32_t);
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);

void hkDataArrayNative_setAll_7(Source_1417db3b0* source, void* target, uint32_t scale)
{
    Mesh_1417db3b0* mesh = (Mesh_1417db3b0*)source;
    if (mesh->kind == 0xb) {
        uint16_t* table = source->unk20(scale);
        void* lookup = hkClassMember_getClassMemberTypeProperties(0xb);
        hkString_memCpy(*(void**)((char*)source + 0x18), (const uint16_t*)target, (int16_t)((uint16_t*)lookup)[8] * (int)scale);
    }
}
}   // namespace f4m_1417db3b0

// @f4 0x1417db400
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:397
namespace f4m_1417db410 {
struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4
    };
    struct TypeProperties
    {
        char pad[0x10];
        short m_size;
    };
    static const TypeProperties& getClassMemberTypeProperties(Type type);
};

void hkString_memCpy(void* dst, const uint16_t* src, int32_t n);
struct hkBool { char m_bool; };

struct hkDataWorldNative;
struct hkClass;
namespace hkTypeManager { struct Type; }

class hkDataArrayImpl
{
public:
    unsigned int m_memSizeAndFlags;
    int m_referenceCount;

    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void setSize(int n);
    virtual void dummy5();
    virtual void dummy6();
    virtual void dummy7();
    virtual void dummy8();
    virtual void dummy9();
    virtual void dummy10();
    virtual void dummy11();
    virtual void dummy12();
    virtual void dummy13();
    virtual void dummy14();
    virtual void dummy15();
    virtual void dummy16();
    virtual void dummy17();
    virtual void dummy18();
    virtual void dummy19();
    virtual void dummy20();
    virtual void dummy21();
    virtual void dummy22();
    virtual void dummy23();
    virtual void dummy24();
    virtual void dummy25();
    virtual void dummy26();
    virtual void dummy27();
    virtual void dummy28();
    virtual void dummy29();
    virtual void dummy30();
    virtual void dummy31();
    virtual void dummy32();
    virtual void dummy33();
    virtual void dummy34();
    virtual void setAll(const hkBool* v, int n);
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setAll(const hkBool* v, int n);

    hkDataWorldNative* m_world;
    void* m_address;
    int m_arraySize;
    int m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass* m_class;
    hkTypeManager::Type* m_dataType;
    int m_tupleCount;
    void* m_arrayObject;
};

// src: PC_PDB_2019 0x1417db410
void hkDataArrayNative::setAll(const hkBool* v, int n)
{
    if (m_nativeType == hkClassMember::TYPE_BOOL)
    {
        setSize(n);
        hkString_memCpy(m_address, (const uint16_t*)v, hkClassMember::getClassMemberTypeProperties(hkClassMember::TYPE_BOOL).m_size * n);
    }
}
}   // namespace f4m_1417db410

// @f4 0x1417db460
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:408
namespace f4m_1417db470 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

// src: PC_PDB_2019 names this hkDataArrayNative::setAll(const hkHalf*, int); that member name is already bound to
// another overload's address in the shared map, so the placeholder stays
void hkDataArrayNative_setAll_8(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 0x20)
    {
        apArg1->vf4(apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(0x20)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db470

// @f4 0x1417db4c0
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:405
namespace f4m_1417db4d0 {
struct Obj_1417db4d0 {
    virtual void unk00();                       
    virtual void unk08();                       
    virtual void unk10();                       
    virtual void unk18();                       
    virtual void unk20(uint32_t value);         
    char pad08[0x10];                           
    void* target;                               
    char pad20[0x08];                           
    uint32_t kind;                              
};

struct TypeInfo_1417db4d0 {
    char unk00[0x10];                           
    int16_t scale;                              
};
uint16_t* hkClassMember_getClassMemberTypeProperties(uint32_t);
void hkString_memCpy(void*, const uint16_t*, int32_t);

void hkDataArrayNative_setAll_9(Obj_1417db4d0* obj, void* context, uint32_t multiplier)
{
    if (obj->kind == 9) {
        obj->unk20(multiplier);
        TypeInfo_1417db4d0* info = reinterpret_cast<TypeInfo_1417db4d0*>(hkClassMember_getClassMemberTypeProperties(9));
        hkString_memCpy(obj->target, reinterpret_cast<const uint16_t*>(context), (int32_t)info->scale * (int32_t)multiplier);
    }
}
}   // namespace f4m_1417db4d0

// @f4 0x1417db520
// hkDataArrayNative::setAll   hkdataobjectnative.cpp:406
namespace f4m_1417db530 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int, int);
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    short m10; // +0x10
};

void hkString_memCpy(void*, void*, int);
Object2* hkClassMember_getClassMemberTypeProperties(int);

void hkDataArrayNative_setAll_10(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m28 == 0xa)
    {
        apArg1->vf4(apArg3, apArg3);
        hkString_memCpy(apArg1->m18, apArg2, hkClassMember_getClassMemberTypeProperties(0xa)->m10 * apArg3);
    }
}
}   // namespace f4m_1417db530

// @f4 0x1417db580
// hkDataArrayNative::setArray   hkdataobjectnative.cpp:416
namespace f4m_1417db590 {
class hkDataArrayImpl;

// src: PC_PDB_2019 (hkDataArrayNative), 80 bytes
class hkDataArrayNative {
public:
    virtual void setArray(int index, hkDataArrayImpl* val);
};

// The base native array stores nothing.
// src: PC_PDB_2019 0x1417db590
void hkDataArrayNative::setArray(int index, hkDataArrayImpl* val)
{
}
}   // namespace f4m_1417db590

// @f4 0x1417db590
// hkDataArrayNative::setHalf   hkdataobjectnative.cpp:413
namespace f4m_1417db5a0 {
// src: PC_PDB_2019 0x1417db5a0

class hkClass;
class hkDataWorldNative;

namespace hkTypeManager
{
struct Type;
}

// The member kinds of the reflection classes.
class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID
    };
};

// A 16-bit floating point value.
class hkHalf
{
public:
    short m_value; // 0x00
};

// The reflection helpers that write one element of a native array.
class hkVariantDataUtil
{
public:
    static void setHalf(hkClassMember::Type type, void* p, hkHalf val);
};

class hkDataArrayNative
{
public:
    virtual void setHalf(int index, hkHalf val);

private:
    unsigned char unknown_08[8];      // 0x00: native array implementation state
    hkDataWorldNative* m_world;       // 0x10
    void* m_address;                  // 0x18
    int m_arraySize;                  // 0x20
    int m_elementStride;              // 0x24
    hkClassMember::Type m_nativeType; // 0x28
    hkClassMember::Type m_nativeSubType; // 0x2c
    const hkClass* m_class;           // 0x30
    hkTypeManager::Type* m_dataType;  // 0x38
    int m_tupleCount;                 // 0x40
    void* m_arrayObject;              // 0x48
};

// Writes the half at an index of the array with the array's own element kind.
void hkDataArrayNative::setHalf(int index, hkHalf val)
{
    hkVariantDataUtil::setHalf(m_nativeType, static_cast<char*>(m_address) + index * m_elementStride, val);
}
}   // namespace f4m_1417db5a0

// @f4 0x1417db5b0
// hkDataArrayNative::setInt64   hkdataobjectnative.cpp:415
namespace f4m_1417db5c0 {
extern void hkVariantDataUtil_setInt_2(uint64_t, uint64_t);

void hkDataArrayNative_setInt64(int64_t argument1,int argument2)
{
  hkVariantDataUtil_setInt_2((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417db5c0

// @f4 0x1417db5d0
// hkDataArrayNative::setInt   hkdataobjectnative.cpp:414
namespace f4m_1417db5e0 {
extern void hkVariantDataUtil_setInt_2(uint64_t, uint64_t, uint64_t);

void hkDataArrayNative_setInt(int64_t argument1,int argument2,int argument3)
{
  hkVariantDataUtil_setInt_2((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)), (uint64_t)((int64_t)argument3));
  return;
}
}   // namespace f4m_1417db5e0

// @f4 0x1417db5f0
// hkDataArrayNative::setReal   hkdataobjectnative.cpp:412
namespace f4m_1417db600 {
extern void hkVariantDataUtil_setReal(uint64_t, uint64_t);

void hkDataArrayNative_setReal(int64_t argument1,int argument2)
{
  hkVariantDataUtil_setReal((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417db600

// @f4 0x1417db610
// hkDataArrayNative::setSize   hkdataobjectnative.cpp:232
namespace f4m_1417db620 {
// addr: 0x1417db620
// src: reasoned from the variant array resize call and member layout

struct Registry_1417db620;
struct Class_1417db620;

enum MemberType_1417db620
{
    MEMBERTYPE_VOID_1417db620 = 0
};

void* hkVariantDataUtil_setArraySize(const Registry_1417db620* reg, void* arr, MemberType_1417db620 type, const Class_1417db620* cls, int size);

struct ArrayOwner_1417db620
{
    char pad00[0x20];
    const Registry_1417db620* registry;
};

class ArrayImpl_1417db620
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int getSize();

    void* unk08_;
    ArrayOwner_1417db620* owner;
    void* data;
    void* unk20_;
    MemberType_1417db620 type;
    const Class_1417db620* cls;
    void* unk38_;
    void* unk40_;
    void* arrayPtr;
};

void hkDataArrayNative_setSize(ArrayImpl_1417db620* self, int size)
{
    if (size != self->getSize())
    {
        const Registry_1417db620* reg = self->owner->registry;
        self->data = hkVariantDataUtil_setArraySize(reg, self->arrayPtr, self->type, self->cls, size);
    }
}
}   // namespace f4m_1417db620

// @f4 0x1417db660
// hkDataArrayNative::setString   hkdataobjectnative.cpp:411
namespace f4m_1417db670 {
extern void hkVariantDataUtil_setString(uint64_t, uint64_t);

void hkDataArrayNative_setString(int64_t argument1,int argument2)
{
  hkVariantDataUtil_setString((uint64_t)(*(uint32_t *)(argument1 + 0x28)), (uint64_t)((int64_t)(*(int *)(argument1 + 0x24) * argument2) + *(int64_t *)(argument1 + 0x18)));
  return;
}
}   // namespace f4m_1417db670

// @f4 0x1417db680
// hkDataArrayNative::setVec   hkdataobjectnative.cpp:410
namespace f4m_1417db690 {
class hkClass;
class hkDataWorldNative;

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0
    };
};

namespace hkTypeManager
{
    struct Type;
}

class hkVariantDataUtil
{
public:
    static void setReals(hkClassMember::Type type, int tupleSize, const float* src, void* dst, int numReals = -1);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkDataArrayImpl : public hkReferencedObject
{
public:
    virtual void setVec(int index, const float* val) = 0;
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual void setVec(int index, const float* val);

    hkDataWorldNative*  m_world;
    void*               m_address;
    int                 m_arraySize;
    int                 m_elementStride;
    hkClassMember::Type m_nativeType;
    hkClassMember::Type m_nativeSubType;
    const hkClass*      m_class;
    hkTypeManager::Type* m_dataType;
    int                 m_tupleCount;
    void*               m_arrayObject;
};

// src: PC_PDB_2019 0x1417db690
void hkDataArrayNative::setVec(int index, const float* val)
{
    void* addr = static_cast<char*>(m_address) + index * m_elementStride;
    hkVariantDataUtil::setReals(m_nativeType, m_tupleCount, val, addr);
}
}   // namespace f4m_1417db690
