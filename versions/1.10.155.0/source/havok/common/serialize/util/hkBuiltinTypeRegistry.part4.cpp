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

// @f4 0x1415063d0
// hkDefaultBuiltinTypeRegistry::getTypeInfoRegistry   hkbuiltintyperegistry.cpp:56
namespace f4m_1415063e0 {
extern void* hkSingleton_s_instance_2;

void* hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry()
{
    return hkSingleton_s_instance_2;
}
}   // namespace f4m_1415063e0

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
