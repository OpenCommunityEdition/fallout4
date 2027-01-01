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
