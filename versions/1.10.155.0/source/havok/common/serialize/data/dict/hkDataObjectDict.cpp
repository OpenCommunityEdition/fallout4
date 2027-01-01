#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <limits.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417ca650
// hkDataWorldDict::hkDataWorldDict   hkdataobjectdict.cpp:3228
namespace f4m_1417ca660 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc7d48[];
void* hkDataWorldDict_ObjectTracker_ctor(void*, void*);
void hkTypeManager_ctor(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDataWorldDict_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc7d48;
    hkTypeManager_ctor(&apArg1->m20, apArg2);
    apArg1->m18 = apArg2;
    Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->vf1(0xb8);
    if (result3 != 0)
    {
        void* result4 = hkDataWorldDict_ObjectTracker_ctor(result3, apArg1->m18);
        apArg1->m10 = result4;
        return apArg1;
    }
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1417ca660

// @f4 0x1417ca6e0
// hkDataWorldDict::~hkDataWorldDict   hkdataobjectdict.cpp:3234
namespace f4m_1417ca6f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142dc7d48[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkDataWorldDict_ObjectTracker_dtor(uint64_t);
extern void hkTypeManager_dtor(uint64_t);

void hkDataWorldDict_dtor(uint64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142dc7d48);
  if (value1 != 0) {
    hkDataWorldDict_ObjectTracker_dtor((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0xb8));
  }
  hkTypeManager_dtor((uint64_t)(argument1 + 4));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_1417ca6f0

// @f4 0x1417ca750
// hkDataWorldDict::getContents   hkdataobjectdict.cpp:3239
namespace f4m_1417ca760 {
int64_t * hkDataWorldDict_getContents(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x48);
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417ca760

// @f4 0x1417ca9f0
// hkDataWorldDict::newObject   hkdataobjectdict.cpp:3244
namespace f4m_1417caa00 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xffff0000), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() const { ++m_count; }

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p);

    uint32_t m_memSizeAndRefCount;
    mutable int m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
};

// A counted reference: adds one when set.
template <class T>
class hkDataRefPtr
{
public:
    hkDataRefPtr(T* p)
    {
        if (p)
            p->addExternalReference();
        m_pntr = p;
    }

    T* m_pntr;
};

class hkDataClass
{
public:
    hkDataClassImpl* getImpl() const { return m_impl; }

    hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void v08();
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    hkDataObjectDict(hkDataClassDict* klass, bool createdDuringPatching)
        : m_class(klass), m_memberData(0), m_size(0), m_capacityAndFlags(0x80000000), m_createdDuringPatching(createdDuringPatching)
    {
    }

    virtual hkDataClassImpl* getClass() const;

    hkDataRefPtr<hkDataClassDict> m_class;
    MemberData* m_memberData;
    int m_size;
    int m_capacityAndFlags;
    int m_createdDuringPatching;
};

template <class K, class V, class Map>
class hkSerializeMultiMap
{
public:
    unsigned int insert(K k, const V& v);
};

template <class K, class V, class Allocator>
class hkPointerMap;
struct hkContainerHeapAllocator;

class hkTypeManager
{
public:
    uint64_t m_data[32];
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;

    uint64_t unk08;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    // Keeps every object made in the world, by class, and the first one made.
    class ObjectTracker
    {
    public:
        void trackObject(hkDataObjectImpl* obj)
        {
            m_objectsFromClass.insert(static_cast<hkDataClassDict*>(obj->getClass()), static_cast<hkDataObjectDict*>(obj));
            if (!m_topLevelObject)
                m_topLevelObject = obj;
        }

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        hkDataObjectImpl* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };

    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417caa00
hkDataObjectImpl* hkDataWorldDict::newObject(const hkDataClass& klass, bool createdDuringPatching) const
{
    hkDataObjectDict* obj = new hkDataObjectDict(static_cast<hkDataClassDict*>(klass.getImpl()), createdDuringPatching);
    obj->addExternalReference();
    m_tracker->trackObject(obj);
    return obj;
}
}   // namespace f4m_1417caa00

// @f4 0x1417caac0
// hkDataWorldDict::getType   hkdataobjectdict.cpp:3303
namespace f4m_1417caad0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDataWorldDict_getType(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1417caad0

// @f4 0x1417caad0
// hkDataWorldDict::findAllClasses   hkdataobjectdict.cpp:3309
namespace f4m_1417caae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_findTrackedClasses(void*);

void hkDataWorldDict_findAllClasses(Object* apArg1)
{
    hkDataWorldDict_ObjectTracker_findTrackedClasses(apArg1->m10);
}
}   // namespace f4m_1417caae0

// @f4 0x1417caae0
// hkDataWorldDict::findClass   hkdataobjectdict.cpp:3419
namespace f4m_1417caaf0 {
// src: PC_PDB_2019 0x1417caaf0

class hkDataClassImpl;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

class ObjectTracker
{
public:
    void* m_unknown;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap;
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();

private:
    unsigned __int64 m_reserved;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    virtual hkDataClassImpl* findClass(const char* name) const;

private:
    ObjectTracker* m_tracker;
};

hkDataClassImpl* hkDataWorldDict::findClass(const char* name) const
{
    ObjectTracker* tracker = m_tracker;
    return name ? (hkDataClassImpl*)tracker->m_classMap.getWithDefault((unsigned __int64)name, 0) : 0;
}
}   // namespace f4m_1417caaf0

// @f4 0x1417cab00
// hkDataWorldDict::wrapClass   hkdataobjectdict.cpp:3314
namespace f4m_1417cab10 {
extern "C" const char DAT_142dc7eb0[];
extern "C" const char* s_hkDataObjectTypeAttributeID;

class hkClass {};

struct hkTypeManager
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
    void* m_homogenousClass;
    struct Type {};
    Type* m_builtInTypes[10];
};

struct hkDataRefCounted
{
    void** m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};

struct hkDataClassImpl : hkDataRefCounted {};
struct hkDataWorld
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};
struct hkDataWorldDict;

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_operations;
};
struct hkStringMap
{
    hkCachedHashMap m_map;
};
struct hkInternedString
{
    const char* m_cachedString;
};
struct hkDataClassDict : hkDataClassImpl
{
    struct MemberInfo
    {
        hkInternedString m_name;
        union { void* m_default; __int64 m_defaultInt; };
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
    hkDataWorldDict* m_world;
    hkInternedString m_name;
    int m_version;
    struct Ref { hkDataClassImpl* m_pntr; } m_parent;
    struct PointerArray { void** m_data; int m_size; int m_capacityAndFlags; } m_enums;
    Array m_memberInfo;
    Array m_hiddenMemberInfo;
};

struct hkDataWorldDict : hkDataWorld
{
    struct ObjectTracker
    {
        void* m_allocator;
        hkStringMap m_classes;
        struct MultiMap
        {
            struct Array { void* m_data; int m_size; int m_capacityAndFlags; } m_values;
            struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_index;
            int m_freeChainStart;
        } m_derivedFromParent;
        void* m_topLevelObject;
        MultiMap m_objectsFromClass;
        hkStringMap m_interns;
        hkStringMap m_internedClassNames;
        struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_arraysFromClass;
    };
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;

    hkDataClassImpl* wrapClass(const hkClass& klass);
};

struct hkClassMemberAccessor
{
    void* m_address;
    const hkClassMember* m_member;
};

extern "C"
{
int hkClass_getDescribedVersion(const hkClass*);
const char* hkClass_getName(const hkClass*);
const hkClass* hkClass_getParent(const hkClass*);
const hkClassMember* hkClass_getDeclaredMember(const hkClass*, int);
int hkClass_getNumDeclaredMembers(const hkClass*);
const void* hkClass_getAttribute(const hkClass*, const char*);
const hkClass* hkClassMember_getClass(const hkClassMember*);
int hkClassMember_getCstyleArraySize(const hkClassMember*);
const void* hkClassMember_getAttribute(const hkClassMember*, const char*);
void* hkCachedHashMap_getWithDefault(void*, const char*, int);
void hkCachedHashMap_insert(void*, const char*, unsigned __int64);
hkDataClassDict* hkDataClassDict_ctor(hkDataClassDict*, hkDataWorldDict*, const char*, int);
void hkDataWorldDict_ObjectTracker_trackClass(void*, hkDataClassDict*);
hkTypeManager::Type* hkDataObjectUtil_getTypeFromMemberTypeClassName(hkTypeManager*, int, int, const char*, int);
void hkClassMemberAccessor_ctor(hkClassMemberAccessor*, const void*, const char*);
const char** hkClassMemberAccessor_asCstring(hkClassMemberAccessor*, int);
void hkArrayUtil_reserveMore(hkMemoryAllocator*, void*, int);
__int64 hkString_strDup(const char*);
}

// src: PC_PDB_2019 0x1417cab10
hkDataClassImpl* hkDataWorldDict::wrapClass(const hkClass& klass)
{
    hkClass* classInfo = const_cast<hkClass*>(&klass);
    hkDataClassDict* allocation = static_cast<hkDataClassDict*>(hkMemoryRouter::getInstance().heap().blockAlloc(96));
    hkDataClassDict* result;
    if (allocation != 0)
        result = hkDataClassDict_ctor(allocation, this, hkClass_getName(classInfo), hkClass_getDescribedVersion(classInfo));
    else
        result = 0;
    if (hkClass_getParent(classInfo) != 0)
    {
        const hkClass* parentClass = hkClass_getParent(classInfo);
        const char* parentName = hkClass_getName(parentClass);
        hkDataWorldDict::ObjectTracker* tracker = m_tracker;
        hkDataClassDict* found = parentName != 0 ? static_cast<hkDataClassDict*>(hkCachedHashMap_getWithDefault(&tracker->m_classes.m_map, parentName, 0)) : 0;
        hkDataClassDict* parent = found ? found : static_cast<hkDataClassDict*>(wrapClass(*hkClass_getParent(classInfo)));
        if (parent != 0)
            ++parent->m_count;
        hkDataClassImpl* oldParent = result->m_parent.m_pntr;
        if (oldParent != 0 && --oldParent->m_count == 0)
            reinterpret_cast<void (__fastcall *)(hkDataClassImpl*, int)>(oldParent->m_vtable[0])(oldParent, 1);
        result->m_parent.m_pntr = parent;
    }
    ++result->m_count;
    hkDataWorldDict_ObjectTracker_trackClass(m_tracker, result);
    int memberIndex = 0;
    if (hkClass_getNumDeclaredMembers(classInfo) > 0)
    {
        hkDataClassDict::Array* members = &result->m_memberInfo;
        hkClassMemberAccessor attrTypeName;
        hkClassMemberAccessor classAttrTypeName;
        for (;;)
        {
            const hkClassMember* member = hkClass_getDeclaredMember(classInfo, memberIndex);
            unsigned short memberFlags = member->getFlags().get();
            hkTypeManager::Type* type = m_typeManager.m_builtInTypes[1];
            if (((unsigned char)((unsigned int)memberFlags >> 10) & 1) == 0)
            {
                const hkClass* memberClass = hkClassMember_getClass(member);
                const char* typeName = 0;
                if (memberClass != 0)
                {
                    typeName = hkClass_getName(memberClass);
                    const void* attribute = hkClassMember_getAttribute(member, s_hkDataObjectTypeAttributeID);
                    if (attribute != 0)
                    {
                        hkClassMemberAccessor_ctor(&attrTypeName, attribute, DAT_142dc7eb0);
                        typeName = *hkClassMemberAccessor_asCstring(&attrTypeName, 0);
                    }
                    else
                    {
                        attribute = hkClass_getAttribute(memberClass, s_hkDataObjectTypeAttributeID);
                        if (attribute != 0)
                        {
                            hkClassMemberAccessor_ctor(&classAttrTypeName, attribute, DAT_142dc7eb0);
                            typeName = *hkClassMemberAccessor_asCstring(&classAttrTypeName, 0);
                        }
                    }
                }
                type = hkDataObjectUtil_getTypeFromMemberTypeClassName(&m_typeManager, member->getType(), member->getSubType(), typeName, hkClassMember_getCstyleArraySize(member));
            }
            const char* name = member->getName();
            hkCachedHashMap* tracker = reinterpret_cast<hkCachedHashMap*>(m_tracker);
            const char* cachedName;
            if (name != 0)
            {
                cachedName = static_cast<const char*>(hkCachedHashMap_getWithDefault(&tracker[5], name, 0));
                if (cachedName == 0)
                {
                    cachedName = reinterpret_cast<const char*>(hkString_strDup(name));
                    hkCachedHashMap_insert(&tracker[5], cachedName, reinterpret_cast<unsigned __int64>(cachedName));
                }
            }
            else
                cachedName = 0;
            if (members->m_size == (members->m_capacityAndFlags & 0x3FFFFFFF))
                hkArrayUtil_reserveMore(result->m_world->m_allocator, &members->m_data, 32);
            const char** cachedString = &members->m_data[members->m_size].m_name.m_cachedString;
            if (cachedString != 0)
            {
                cachedString[0] = cachedName;
                cachedString[1] = 0;
                cachedString[2] = reinterpret_cast<const char*>(type);
                cachedString[3] = 0;
            }
            ++members->m_size;
            ++memberIndex;
            if (memberIndex >= hkClass_getNumDeclaredMembers(&klass))
                return result;
        }
    }
    return result;
}
}   // namespace f4m_1417cab10

// @f4 0x1417cb130
// hkDataWorldDict::renameClass   hkdataobjectdict.cpp:3429
namespace f4m_1417cb140 {
// src: PC_PDB_2019 0x1417cb140
// hkDataWorldDict::renameClass, Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

typedef unsigned long long hkUint64;

class hkDataClassImpl {
public:
    virtual void unk00();
    virtual void unk08();
    virtual const char* getName() const;
};

class hkDataClass {
public:
    const char* getName() const { return m_impl->getName(); }

    hkDataClassImpl* m_impl;
};

class ObjectTracker;

class hkTypeManager {
public:
    void* unk00;
};

class hkDataWorldDict {
public:
    virtual void renameClass(hkDataClass& klass, char const* newName);

    void* m_unk08;
    ObjectTracker* m_tracker;
    void* m_allocator;
    hkTypeManager m_typeManager;
};

class ObjectTracker {
public:
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    hkUint64 m_nameMap;
};

hkUint64 hkCachedHashMap_getWithDefault(void const* map, hkUint64 key, hkUint64 def);
void hkCachedHashMap_insert(void* map, hkUint64 key, hkUint64 value);
char* hkString_strDup(char const* string);
void* hkTypeManager_getClass(void const* typeManager, char const* name);
void hkTypeManager_renameClass(void* typeManager, char const* oldName, char const* newName);
void hkDataWorldDict_ObjectTracker_retrackRenamedClass(ObjectTracker* tracker, char const* oldName, char const* newName);

void hkDataWorldDict::renameClass(hkDataClass& klass, char const* newName)
{
    char const* const oldName = klass.getName();
    ObjectTracker* tracker = m_tracker;
    char const* current;

    if (oldName)
    {
        current = (char const*)hkCachedHashMap_getWithDefault(&tracker->m_nameMap, (hkUint64)oldName, 0);
        if (!current)
        {
            current = hkString_strDup(oldName);
            hkCachedHashMap_insert(&tracker->m_nameMap, (hkUint64)current, (hkUint64)current);
        }
    }
    else
    {
        current = 0;
    }

    if (hkTypeManager_getClass(&m_typeManager, current))
    {
        hkTypeManager_renameClass(&m_typeManager, current, newName);
    }

    hkDataWorldDict_ObjectTracker_retrackRenamedClass(m_tracker, current, newName);
}
}   // namespace f4m_1417cb140

// @f4 0x1417cb1f0
// hkDataWorldDict::removeClass   hkdataobjectdict.cpp:3445
namespace f4m_1417cb200 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void* vf2(Object*);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

void hkDataWorldDict_ObjectTracker_untrackClass(void*, void*);
void hkTypeManager_removeClass(void*, void*);
void* hkTypeManager_getClass(void*, void*);

void hkDataWorldDict_removeClass(Object3* apArg1, Object* apArg2)
{
    void* result = apArg2->m0->vf2(apArg2);
    void* result2 = hkTypeManager_getClass(&apArg1->m20, result);
    if (result2 != 0)
    {
        hkTypeManager_removeClass(&apArg1->m20, result2);
    }
    Object2* value4 = apArg2->m0;
    apArg2->m0 = 0;
    hkDataWorldDict_ObjectTracker_untrackClass(apArg1->m10, value4);
    if (--value4->mc == 0)
    {
        value4->vf0(1);
    }
}
}   // namespace f4m_1417cb200

// @f4 0x1417cb270
// hkDataWorldDict::setClassVersion   hkdataobjectdict.cpp:3461
namespace f4m_1417cb280 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* hkDataWorldDict_setClassVersion(void* apArg1, Object* apArg2, int apArg3)
{
    void* value = apArg2->m0;
    apArg2->m0->m20 = apArg3;
    return value;
}
}   // namespace f4m_1417cb280

// @f4 0x1417cb280
// hkDataWorldDict::setClassParent   hkdataobjectdict.cpp:3467
namespace f4m_1417cb290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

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
    virtual void* vf4(Object*, void*);
    uint8_t pad8[0x20];
    Object5* m28; // +0x28
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object5
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_retrackDerivedClass(void*, void*, void*);

void hkDataWorldDict_setClassParent(Object6* apArg1, Object* apArg2, Object3* apArg3)
{
    void* result = apArg2->m0->vf4(apArg2, apArg3);
    void* value4 = apArg3->m0;
    Object2* value5 = apArg2->m0;
    if (apArg3->m0 != 0)
    {
        void* value2 = apArg3->m0;
        void* value3 = apArg2->m0;
        ++apArg3->m0->mc;
        value4 = value2;
        value5 = (Object2*)value3;
    }
    if (value5->m28 != 0)
    {
        Object5* value6 = value5->m28;
        if (--value5->m28->mc == 0)
        {
            value6->vf0(1);
        }
    }
    value5->m28 = (Object5*)value4;
    hkDataWorldDict_ObjectTracker_retrackDerivedClass(apArg1->m10, result, apArg2->m0);
}
}   // namespace f4m_1417cb290

// @f4 0x1417cb310
// hkDataWorldDict::addClassMember   hkdataobjectdict.cpp:3477
namespace f4m_1417cb320 {
struct Result_1417cb320
{
    uint64_t unk00;                       
};

struct LookupContainer_1417cb320
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint64_t unk70;                       
    uint64_t unk78;                       
};

struct Outer_1417cb320
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    LookupContainer_1417cb320* unk10;     
};

struct TargetObject_1417cb320
{
    virtual void unk00() = 0;                  
    virtual void unk08() = 0;                  
    virtual void unk10() = 0;                  
    virtual void unk18() = 0;                  
    virtual void unk20() = 0;                  
    virtual void unk28() = 0;                  
    virtual void unk30() = 0;                  
    virtual void unk38() = 0;                  
    virtual int unk40(void* arg) = 0;          
};

struct LocalValue_1417cb320
{
    uint64_t value;                       
};

Result_1417cb320* hkCachedHashMap_getWithDefault(uint64_t* entry, void* arg, int flags);
Result_1417cb320* hkString_strDup(void* arg);
void hkCachedHashMap_insert(uint64_t* entry, Result_1417cb320* first, Result_1417cb320* second);
void hkDataClassDict_removeMember(TargetObject_1417cb320* object, LocalValue_1417cb320* local, Result_1417cb320* result);
void hkDataClassDict_addMember(TargetObject_1417cb320* object, Result_1417cb320* result, void* arg4, void* arg5);

void hkDataWorldDict_addClassMember(Outer_1417cb320* outer, TargetObject_1417cb320** objectHolder, void* arg3, void* arg4, void* arg5)
{
    TargetObject_1417cb320* object = *objectHolder;
    LookupContainer_1417cb320* container = outer->unk10;
    Result_1417cb320* result;

    if (arg3 != 0) {
        result = hkCachedHashMap_getWithDefault(&container->unk78, arg3, 0);
        if (result == nullptr) {
            result = hkString_strDup(arg3);
            hkCachedHashMap_insert(&container->unk78, result, result);
        }
    } else {
        result = nullptr;
    }

    if (object->unk40(arg3) != -1) {
        LocalValue_1417cb320 local;
        hkDataClassDict_removeMember(object, &local, result);
    }

    hkDataClassDict_addMember(object, result, arg4, arg5);
}
}   // namespace f4m_1417cb320

// @f4 0x1417cb9e0
// hkDataWorldDict::setClassMemberDefault   hkdataobjectdict.cpp:3492
namespace f4m_1417cb9f0 {
struct Object_1417cb9f0;
struct Object2_1417cb9f0;
struct Object3_1417cb9f0;
struct Object4_1417cb9f0;
struct Object5_1417cb9f0;

struct Object_1417cb9f0
{
    void* m0; // +0x0
};

struct Object2_1417cb9f0
{
    uint8_t pad0[0x10];
    Object3_1417cb9f0* m10; // +0x10
};

struct Object3_1417cb9f0
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object4_1417cb9f0
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
};

struct Object5_1417cb9f0
{
    void* m0; // +0x0
};

void* hkString_strDup(void*);
void* hkCachedHashMap_getWithDefault(void*, void*, int, void*);
void* hkCachedHashMap_insert(void*, void*, void*);

void* hkDataWorldDict_setClassMemberDefault(Object2_1417cb9f0* apArg1, Object_1417cb9f0* apArg2, void* apArg3, void* apArg4)
{
    Object3_1417cb9f0* tracker = apArg1->m10;
    void* arg2Value = (&apArg2->m0)[0];
    void* result2;
    void* value7;
    void* result;
    Object4_1417cb9f0* value11;
    void* value19;
    void* value10;
    if (apArg3)
    {
        result = hkCachedHashMap_getWithDefault(&tracker->m78, apArg3, 0, apArg4);
        if (result != 0)
        {
            value10 = result;
            value11 = (Object4_1417cb9f0*)arg2Value;
            goto L_61;
        }
        result2 = hkString_strDup(apArg3);
        hkCachedHashMap_insert(&tracker->m78, result2, result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    value10 = value7;
    value11 = (Object4_1417cb9f0*)arg2Value;
    L_61: ;
    int value18;
    for (value18 = value11->m48 - 1; value18 >= 0; --value18)
    {
        if (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5)) == value10)
            goto L_93;
    }
    value18 = -1;
    L_93: ;
    value19 = (&value11->m40)[0];
    (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5) + 0x18)) = apArg4;
    return value19;
}
}   // namespace f4m_1417cb9f0

// @f4 0x1417cbaa0
// hkDataWorldDict::findObject   hkdataobjectdict.cpp:3424
namespace f4m_1417cbab0 {
int64_t * hkDataWorldDict_findObject(uint64_t argument1,int64_t *argument2,int64_t *argument3)
{
  int64_t value1;

  value1 = *argument3;
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace f4m_1417cbab0

// @f4 0x1417cbac0
// hkDataWorldDict::castObject   hkdataobjectdict.cpp:3548
namespace f4m_1417cbad0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkDataWorldDict_ObjectTracker_retractCastedObject(void*, void*, void*);

void hkDataWorldDict_castObject(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkDataWorldDict_ObjectTracker_retractCastedObject(apArg1->m10, apArg2->m0, apArg3->m0);
}
}   // namespace f4m_1417cbad0

// @f4 0x1417cbae0
// hkDataWorldDict::findObjectsByBaseClass   hkdataobjectdict.cpp:3562
namespace f4m_1417cbaf0 {
struct OutArray_1417cbaf0 {
    void* data;
    int size;
    int capacity;
};

// src: PC_PDB_2019 0x1417cbaf0 (hkDataWorldDict::findObjectsByExactClass; name unverified)
extern "C" void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(void* tracker, const char* className, int a, int b, OutArray_1417cbaf0* out);

void hkDataWorldDict_findObjectsByBaseClass(void* self, const char* className, OutArray_1417cbaf0* out)
{
    void* tracker = *(void**)((char*)self + 0x10);
    out->size = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 1, 1, out);
}
}   // namespace f4m_1417cbaf0

// @f4 0x1417cbb10
// hkDataWorldDict::findObjectsByExactClass   hkdataobjectdict.cpp:3557
namespace f4m_1417cbb20 {
struct ObjectTracker {
    unsigned long long opaque;
};

struct DataArray {
    void* data;   // +0x00
    int count;    // +0x08
};

struct DataWorldDict {
    unsigned long long pad00;  // +0x00
    unsigned long long pad08;  // +0x08
    ObjectTracker* m_tracker;  // +0x10
};

extern void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(ObjectTracker* tracker, const char* className,
                          int zero, int one, DataArray* objectsOut);

// src: PC_PDB_2019 0x1417cbb20
void hkDataWorldDict_findObjectsByExactClass(const DataWorldDict* self, const char* className,
                   DataArray* objectsOut)
{
    ObjectTracker* tracker = self->m_tracker;
    DataArray* out = objectsOut;
    out->count = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 0, 1, out);
}
}   // namespace f4m_1417cbb20

// @f4 0x1417cbb40
// hkDataArrayDict_create   hkdataobjectdict.cpp:2690
namespace f4m_1417cbb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Creates the dictionary-world array implementation that stores elements of a given type.

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
};

// Per-thread allocator set: the stack allocator object, then the temp and heap allocators.
struct hkMemoryRouter
{
    char stackAllocator[0x50];
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

inline void* AllocateBlock(int32_t numBytes)
{
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockAlloc(numBytes);
}

enum SubType
{
    kSubType_Void = 0,
    kSubType_Invalid = 1,
    kSubType_Byte = 2,
    kSubType_Real = 3,
    kSubType_Int = 4,
    kSubType_Cstring = 5,
    kSubType_Class = 6,
    kSubType_Pointer = 7,
    kSubType_Array = 8,
    kSubType_Tuple = 9
};

struct DataType
{
    int32_t subType;
    DataType* parent;
};

int32_t hkTypeManager_Type_getTupleSize(const DataType* type);
const char* hkTypeManager_Type_getTypeName(const DataType* type);

class hkDataClassImpl;
class hkDataObjectImpl;

class hkDataWorldDict
{
public:
    virtual ~hkDataWorldDict();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual hkDataClassImpl* FindClass(const char* name);
};

template <typename T>
struct hkArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : memSizeAndRefCount(0xffff0000), externalCount(0) {}
    virtual ~hkDataRefCounted();

    uint32_t memSizeAndRefCount;
    int32_t externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetSize(int32_t size);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void SetArray(int32_t index, hkDataArrayImpl* value);
};

template <typename T>
struct BasicArrayImplementation : public hkDataArrayImpl
{
    BasicArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<T> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    ArrayArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char>
{
    ByteArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    RealArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct CstringArrayImplementation : public BasicArrayImplementation<char*>
{
    CstringArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl*>
{
    PointerArrayImplementation(hkDataWorldDict* world, const DataType* type) : BasicArrayImplementation(world, type) {}
};

struct VecArrayImplementation : public hkDataArrayImpl
{
    VecArrayImplementation(hkDataWorldDict* world, const DataType* type) : world(world), type(type) {}

    hkArray<float> values;
    hkDataWorldDict* world;
    const DataType* type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    VariableIntArrayImplementation(hkDataWorldDict* world) : world(world), lastIndex(0), wide(false) {}

    hkDataWorldDict* world;
    int32_t lastIndex;
    hkArray<int32_t> narrowValues;
    hkArray<int64_t> wideValues;
    bool wide;
};

hkDataArrayImpl* ArrayOfTuplesImplementation_ctor(void* memory, hkDataWorldDict* world, hkDataArrayImpl* elements, int32_t tupleSize);
hkDataArrayImpl* StructArrayImplementation_ctor(void* memory, hkDataWorldDict* world, const DataType* type, hkDataClassImpl* klass,
                               int32_t size);

hkDataArrayImpl* hkDataArrayDict_create_f(hkDataWorldDict* world, const DataType* type, int32_t size)
{
    switch (type->subType)
    {
    case kSubType_Array:
    {
        void* memory = AllocateBlock(sizeof(ArrayArrayImplementation));
        ArrayArrayImplementation* arrays = memory ? new (memory) ArrayArrayImplementation(world, type) : 0;
        arrays->SetSize(size);
        for (int32_t i = 0; i < size; ++i)
        {
            hkDataArrayImpl* element = hkDataArrayDict_create_f(world, type->parent, 0);
            arrays->SetArray(i, element);
        }
        return arrays;
    }
    case kSubType_Tuple:
    {
        const DataType* elementType = type->parent;
        if (elementType->subType == kSubType_Real)
        {
            void* memory = AllocateBlock(sizeof(VecArrayImplementation));
            return memory ? new (memory) VecArrayImplementation(world, type) : 0;
        }
        hkDataArrayImpl* elements = hkDataArrayDict_create_f(world, elementType, 0);
        void* memory = AllocateBlock(0x30);
        return memory ? ArrayOfTuplesImplementation_ctor(memory, world, elements, hkTypeManager_Type_getTupleSize(type)) : 0;
    }
    case kSubType_Int:
    {
        void* memory = AllocateBlock(sizeof(VariableIntArrayImplementation));
        return memory ? new (memory) VariableIntArrayImplementation(world) : 0;
    }
    case kSubType_Cstring:
    {
        void* memory = AllocateBlock(sizeof(CstringArrayImplementation));
        return memory ? new (memory) CstringArrayImplementation(world, type) : 0;
    }
    case kSubType_Real:
    {
        void* memory = AllocateBlock(sizeof(RealArrayImplementation));
        return memory ? new (memory) RealArrayImplementation(world, type) : 0;
    }
    case kSubType_Byte:
    {
        void* memory = AllocateBlock(sizeof(ByteArrayImplementation));
        return memory ? new (memory) ByteArrayImplementation(world, type) : 0;
    }
    case kSubType_Pointer:
    {
        const DataType* targetType = type->parent;
        if (hkTypeManager_Type_getTypeName(targetType) && !world->FindClass(hkTypeManager_Type_getTypeName(targetType)))
            return 0;
        void* memory = AllocateBlock(sizeof(PointerArrayImplementation));
        return memory ? new (memory) PointerArrayImplementation(world, type) : 0;
    }
    case kSubType_Class:
    {
        hkDataClassImpl* klass = world->FindClass(hkTypeManager_Type_getTypeName(type));
        if (!klass)
            return 0;
        void* memory = AllocateBlock(0x40);
        return memory ? StructArrayImplementation_ctor(memory, world, type, klass, size) : 0;
    }
    }
    return 0;
}
}   // namespace f4m_1417cbb50

// @f4 0x1417cbf60
// hkRealArrayImplementation_getReals   hkdataobjectdict.cpp:2060
namespace f4m_1417cbf70 {
uint64_t hkRealArrayImplementation_getReals_f(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(static_cast<int32_t>(value1) < static_cast<int32_t>(static_cast<uint32_t>(arg2)))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_1417cbf70

// @f4 0x1417cc7e0
// hkMemoryAllocator::_bufAlloc<hkDataClass_MemberInfo>   hkmemoryallocator.h:187
namespace f4m_1417cc7f0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_1417cc7f0

// @f4 0x1417ccbe0
// hkAllocateStack<hkDataClassDict *>   hkmemoryrouter.h:372
namespace f4m_1417ccbf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataClassDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataClassDict** hkAllocateStack<hkDataClassDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataClassDict*>(numElements);
}
}   // namespace f4m_1417ccbf0

// @f4 0x1417ccc30
// hkAllocateStack<hkDataObjectDict *>   hkmemoryrouter.h:372
namespace f4m_1417ccc40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataObjectDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataObjectDict** hkAllocateStack<hkDataObjectDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataObjectDict*>(numElements);
}
}   // namespace f4m_1417ccc40

// @f4 0x1417ccc80
// hkDeallocateStack<hkDataClassDict *>   hkmemoryrouter.h:385
namespace f4m_1417ccc90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataClassDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataClassDict*>(hkDataClassDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataClassDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1417ccc90

// @f4 0x1417cccf0
// hkDeallocateStack<hkDataObjectDict *>   hkmemoryrouter.h:385
namespace f4m_1417ccd00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataObjectDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataObjectDict*>(hkDataObjectDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataObjectDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1417ccd00

// @f4 0x1417cd1f0
// hkLocalArray<hkDataClassDict *>::hkLocalArray<hkDataClassDict *>   hklocalarray.h:35
namespace f4m_1417cd200 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * sizeof(void*) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* hkLocalArray_ctor(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace f4m_1417cd200

// @f4 0x1417cd280
// hkLocalArray<hkDataObjectDict *>::hkLocalArray<hkDataObjectDict *>   hklocalarray.h:35
namespace f4m_1417cd290 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap_1417cd290 {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap_1417cd290* heap, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ScratchArray_1417cd290 {
    void* data;
    int size;
    int capacityAndFlags;
    void* data2;
    int count;
};

ScratchArray_1417cd290* hkLocalArray_ctor_2(ScratchArray_1417cd290* t, int n) {
    t->capacityAndFlags = DONT_DEALLOCATE_FLAG;
    t->count = n;
    t->data = 0;
    t->size = 0;
    void* mem = 0;
    if (n != 0) {
        ScratchHeap_1417cd290* heap = (ScratchHeap_1417cd290*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (n * 8 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = hkLifoAllocator_allocateFromNewSlab(heap, bytes);
        }
    }
    t->data = mem;
    t->data2 = mem;
    t->capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return t;
}
}   // namespace f4m_1417cd290

// @f4 0x1417cd440
// hkStringMap<char *,hkContainerHeapAllocator>::hkStringMap<char *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1417cd450 {
// An empty tag passed by value.
struct Tag1417cd450 {
};
struct Object1417cd450 {
    Object1417cd450* hkStringMap_ctor();
};
void hkCachedHashMap_ctor(Object1417cd450* object, Tag1417cd450 tag);

Object1417cd450* Object1417cd450::hkStringMap_ctor()
{
    hkCachedHashMap_ctor(this, Tag1417cd450());
    return this;
}
}   // namespace f4m_1417cd450

// @f4 0x1417cd460
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1417cd470 {
// An empty tag passed by value.
struct Tag1417cd470 {
};
struct Object1417cd470 {
    Object1417cd470* hkStringMap_ctor_2();
};
void hkCachedHashMap_ctor(Object1417cd470* object, Tag1417cd470 tag);

Object1417cd470* Object1417cd470::hkStringMap_ctor_2()
{
    hkCachedHashMap_ctor(this, Tag1417cd470());
    return this;
}
}   // namespace f4m_1417cd470

// @f4 0x1417cd480
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_1417cd490 {
// An empty tag passed by value.
struct Tag1417cd490 {
};
struct Object1417cd490 {
    Object1417cd490* hkStringMap_ctor_3();
};
void hkCachedHashMap_ctor(Object1417cd490* object, Tag1417cd490 tag);

Object1417cd490* Object1417cd490::hkStringMap_ctor_3()
{
    hkCachedHashMap_ctor(this, Tag1417cd490());
    return this;
}
}   // namespace f4m_1417cd490

// @f4 0x1417cd4d0
// ArrayOfTuplesImplementation::ArrayOfTuplesImplementation   hkdataobjectdict.cpp:1751
namespace f4m_1417cd4e0 {
// ArrayOfTuplesImplementation_ctor: 54 bytes.
// Real name (PC_PDB_2019): ArrayOfTuplesImplementation::ArrayOfTuplesImplementation
// Declaration: ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc)
// Decorated: ??0ArrayOfTuplesImplementation@@QEAA@PEAVhkDataWorldDict@@PEAVhkDataArrayImpl@@H@Z
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417cd4e0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417cd4e0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1417cd4e0

class hkDataWorldDict;

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_externalCount(0), m_memSize(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }

    unsigned short m_externalCount;
    unsigned short m_memSize;
    mutable int m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc);
    virtual ~ArrayOfTuplesImplementation();

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc) :
    m_world(world), m_impl(arr), m_tupleCount(tc), m_swizzle(0)
{
    if (m_impl)
        m_impl->addReference();
}
}   // namespace f4m_1417cd4e0

// @f4 0x1417cd510
// ByteArrayImplementation::ByteArrayImplementation   hkdataobjectdict.cpp:1621
namespace f4m_1417cd520 {
struct Cinfo;

struct Cinfo
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    void* m28; // +0x28
};

extern unsigned char DAT_142dc82d8[];

Cinfo* ByteArrayImplementation_ctor(Cinfo* apThis, void* apArg1, void* apArg2)
{
    apThis->m8 = 0xffff0000;
    apThis->mc = 0;
    apThis->m10 = 0;
    apThis->m18 = 0;
    (&apThis->m1c)[0] = 0x80000000;
    apThis->m20 = apArg1;
    apThis->m0 = DAT_142dc82d8;
    apThis->m28 = apArg2;
    return apThis;
}
}   // namespace f4m_1417cd520

// @f4 0x1417cd540
// hkDataClass::Cinfo::Cinfo
namespace f4m_1417cd550 {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};


Object* hkDataClass_Cinfo_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1417cd550

// @f4 0x1417cd560
// CstringArrayImplementation::CstringArrayImplementation   hkdataobjectdict.cpp:2103
namespace f4m_1417cd570 {
extern uint8_t DAT_142dc8f58[];

uint64_t * CstringArrayImplementation_ctor(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0000;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[4] = argument2;
  ((void **)argument1)[0] = (void *)&DAT_142dc8f58;
  argument1[5] = argument3;
  return argument1;
}
}   // namespace f4m_1417cd570

// @f4 0x1417cd590
// `anonymous namespace'::InternedString::InternedString   hkdataobjectdict.cpp:54
namespace f4m_1417cd5a0 {
void* InternedString_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1417cd5a0

// @f4 0x1417cd5a0
// `anonymous namespace'::InternedString::InternedString   hkdataobjectdict.cpp:44
namespace f4m_1417cd5b0 {
struct Pointer {
    void* ptr;
};

Pointer* InternedString_ctor_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1417cd5b0

// @f4 0x1417cd5b0
// `anonymous namespace'::InternedStringHandle::InternedStringHandle
namespace f4m_1417cd5c0 {
class Shared_1417cd5c0
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref_1417cd5c0
{
    Shared_1417cd5c0* object;
};

Ref_1417cd5c0* InternedStringHandle_ctor(Ref_1417cd5c0* self, Ref_1417cd5c0* other)
{
    Shared_1417cd5c0* p = other->object;
    if (p)
        p->AddRef();
    self->object = other->object;
    return self;
}
}   // namespace f4m_1417cd5c0

// @f4 0x1417cd5f0
// `anonymous namespace'::InternedStringHandle::InternedStringHandle   hkdataobjectdict.cpp:91
namespace f4m_1417cd600 {
// src: PC_PDB_2019 0x1417cd600
// `anonymous namespace'::InternedStringHandle::InternedStringHandle()

extern "C" {
    extern short DAT_143830482;
    extern long DAT_143830480;
    extern char InternedNullRefCounted_f[];
}

struct InternedStringRefCounted
{
    void* vftable;      // +0x0
    union {
        long refCount;  // +0x8
        struct { short countLo; short flagsHi; };  // +0x8 / +0xa
    };
};

namespace {
struct InternedStringHandle
{
    InternedStringRefCounted* m_ptr;
    InternedStringHandle();
};

InternedStringHandle::InternedStringHandle()
{
    m_ptr = 0;
    if (DAT_143830482)
    {
        long old, n;
        do {
            old = DAT_143830480;
            long t = (old + 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&DAT_143830480, n, old) != old);
    }
    InternedStringRefCounted* p = m_ptr;
    if (p && p->flagsHi)
    {
        long old, n;
        do {
            old = p->refCount;
            long t = (old - 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, n, old) != old);
        if ((short)n == 0)
        {
            typedef void (*Fn)(void*);
            Fn* vt = *(Fn**)p;
            vt[3](p);
        }
    }
    m_ptr = (InternedStringRefCounted*)InternedNullRefCounted_f;
}
}
}   // namespace f4m_1417cd600

// @f4 0x1417cda00
// hkDataClassDict::hkDataClassDict   hkdataobjectdict.cpp:375
namespace f4m_1417cda10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    uint32_t m48; // +0x48
    uint32_t m4c; // +0x4c
    void* __restrict m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
};

struct Object2
{
    uint8_t pad0[0x10];
    void* __restrict m10; // +0x10
};

extern unsigned char DAT_142dc7e48[];
void hkDataWorldDict_ObjectTracker_internClassNameHandle(void*, void*, void*, int) throw();
void* hkDataClassDict_ctor(Object* apArg1, Object2* apArg2, void* apArg3, uint32_t apArg4)
{
    apArg1->m8 = 0xffff0000;
    apArg1->mc = 0;
    apArg1->m0 = DAT_142dc7e48;
    apArg1->m10 = apArg2;
    auto t1 = apArg2->m10;
    hkDataWorldDict_ObjectTracker_internClassNameHandle(((t1)), &apArg1->m18, apArg3, apArg4);
    apArg1->m20 = apArg4;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    (&apArg1->m48)[0] = 0;
    (&apArg1->m4c)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    return apArg1;
}
}   // namespace f4m_1417cda10

// @f4 0x1417cdb80
// BasicArrayImplementation<unsigned char>::~BasicArrayImplementation<unsigned char>   hkdataobjectdict.cpp:1287
namespace f4m_1417cdb90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool DAT_142dc79b0[];
extern unsigned char DAT_142dc8198[];

void* BasicArrayImplementation_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc8198;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cdb90

// @f4 0x1417cdca0
// BasicArrayImplementation<hkDataArrayImpl *>::~BasicArrayImplementation<hkDataArrayImpl *>   hkdataobjectdict.cpp:1287
namespace f4m_1417cdcb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc9098[];

void* BasicArrayImplementation_dtor_2(Object* apArg1)
{
    apArg1->m0 = DAT_142dc9098;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cdcb0

// @f4 0x1417cdd00
// BasicArrayImplementation<hkDataObjectImpl *>::~BasicArrayImplementation<hkDataObjectImpl *>   hkdataobjectdict.cpp:1287
namespace f4m_1417cdd10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void* vf4(void*, int);
};

extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc8b98[];

void* BasicArrayImplementation_dtor_3(Object* apArg1)
{
    apArg1->m0 = DAT_142dc8b98;
    Object3* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->vf4(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cdd10

// @f4 0x1417cdd60
// hkArray<hkDataArrayImpl *,hkContainerTempAllocator>::~hkArray<hkDataArrayImpl *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417cdd70 {
extern unsigned __int64 hkContainerTempAllocator_s_alloc;

// Havok array: data buffer, element count, capacity/flags word.
struct HkArrayDataArrayImpl
{
    void* m_data;             // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

// hkArray<hkDataArrayImpl *, hkContainerTempAllocator>::~hkArray  // src: PDB 1.10.155
void hkArray_dtor(HkArrayDataArrayImpl* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)hkContainerTempAllocator_s_alloc)->bufFree(
            &hkContainerTempAllocator_s_alloc, array->m_data, (capacityAndFlags & 0x3fffffff) * 8);
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_1417cdd70

// @f4 0x1417cddc0
// hkArray<hkDataClassDict *,hkContainerHeapAllocator>::~hkArray<hkDataClassDict *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417cddd0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_2();
};

void BufferStub::hkArray_dtor_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417cddd0

// @f4 0x1417cde20
// hkArray<hkDataObjectDict *,hkContainerHeapAllocator>::~hkArray<hkDataObjectDict *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417cde30 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_3();
};

void BufferStub::hkArray_dtor_3()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417cde30

// @f4 0x1417cde80
// hkArray<hkDataObjectImpl *,hkContainerTempAllocator>::~hkArray<hkDataObjectImpl *,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417cde90 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_4();
};

void BufferStub::hkArray_dtor_4()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417cde90

// @f4 0x1417cdee0
// hkArray<hkDataClass::Cinfo::Member,hkContainerHeapAllocator>::~hkArray<hkDataClass::Cinfo::Member,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417cdef0 {
struct _1417cdef0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1417cdef0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1417cdef0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1417cdef0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x18);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1417cdef0

// @f4 0x1417cdf40
// hkArray<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::~hkArray<hkSerializeMultiMap<hkDataClas   hkarray.inl:533
namespace f4m_1417cdf50 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_5();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_5()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 16u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417cdf50

// @f4 0x1417cdfa0
// hkArray<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::~hkArray<hkSerializeMultiMap<hkDataCla   hkarray.inl:533
namespace f4m_1417cdfb0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1417cdfb0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1417cdfb0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1417cdfb0 {
    Item1417cdfb0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_6();
};

// hkArray::clearAndDeallocate.
void HavokArray1417cdfb0::hkArray_dtor_6()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1417cdfb0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417cdfb0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1417cdfb0

// @f4 0x1417ce000
// hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator>::~hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417ce010 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_7(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417ce010

// @f4 0x1417ce2c0
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::~hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417ce2d0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417ce2d0

// @f4 0x1417ce2f0
// hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator>::~hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417ce300 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417ce300

// @f4 0x1417ce320
// hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::~hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerH   hkpointermap.h:123
namespace f4m_1417ce330 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_3(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417ce330

// @f4 0x1417ce350
// hkRefPtr<hkDataClassDict const >::~hkRefPtr<hkDataClassDict const >   hkrefptr.inl:61
namespace f4m_1417ce360 {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void hkRefPtr_dtor(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace f4m_1417ce360

// @f4 0x1417ce380
// hkRefPtr<`anonymous namespace'::InternedStringRefCounted>::~hkRefPtr<`anonymous namespace'::InternedStringRefCounted>   hkrefptr.inl:61
namespace f4m_1417ce390 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_2(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1417ce390

// @f4 0x1417ce3e0
// hkRefPtr<hkDataClassDict>::~hkRefPtr<hkDataClassDict>   hkrefptr.inl:61
namespace f4m_1417ce3f0 {
struct VirtualObject
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t refCount;
};

struct ObjectHolder
{
    VirtualObject* object;
};

void hkRefPtr_dtor_3(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        if (--object->refCount == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace f4m_1417ce3f0

// @f4 0x1417ce410
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::~hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClas
namespace f4m_1417ce420 {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

extern void hkMapBase_clearAndDeallocate(void* map, void* allocator);   // src: PDB 1.10.155 hkMapBase::clearAndDeallocate
extern void hkMapBase_dtor(void* map);                    // src: PDB 1.10.155 hkMapBase::~hkMapBase

typedef long long (*BufFreeFn)(void* self, void* data, unsigned int byteCount);

struct HkSerializeMultiMap {
    void* m_valueChainData;         // 0x00
    int m_valueChainSize;           // 0x08
    int m_valueChainCapacity;       // 0x0c
    char m_indexMap[0x10];          // 0x10
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int> >::~hkSerializeMultiMap  // src: PDB 1.10.155
void hkSerializeMultiMap_dtor(HkSerializeMultiMap* self)
{
    hkMapBase_clearAndDeallocate(&self->m_indexMap, (void*)&hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&self->m_indexMap);

    int capacity = self->m_valueChainCapacity;
    self->m_valueChainSize = 0;
    if (capacity >= 0) {
        long long vtable = *(long long*)&hkContainerHeapAllocator_s_alloc;
        ((BufFreeFn*)vtable)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->m_valueChainData,
                                (unsigned int)((capacity & 0x3FFFFFFF) * 16));
    }
    self->m_valueChainData = nullptr;
    self->m_valueChainCapacity = (int)0x80000000;
}
}   // namespace f4m_1417ce420

// @f4 0x1417ce520
// ArrayArrayImplementation::~ArrayArrayImplementation   hkdataobjectdict.cpp:2129
namespace f4m_1417ce530 {
struct ArrayDispatch;
extern const ArrayDispatch DAT_142dc91d8;
extern const ArrayDispatch DAT_142dc9098;
extern const ArrayDispatch DAT_142dc79b0;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &DAT_142dc9098;
        storage.Release(context->heap);
        dispatch = &DAT_142dc79b0;
    }
};

void ArrayArrayImplementation_dtor(NestedArray* array)
{
    array->dispatch = &DAT_142dc91d8;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace f4m_1417ce530

// @f4 0x1417ce5e0
// ArrayOfTuplesImplementation::~ArrayOfTuplesImplementation   hkdataobjectdict.cpp:1759
namespace f4m_1417ce5f0 {
struct DataImplementation
{
    virtual void Delete(uint32_t flags) = 0;
    uint32_t dataFlags;
    uint32_t referenceCount;

    void Release()
    {
        if (--referenceCount == 0)
        {
            Delete(1);
        }
    }
};

struct HeldData
{
    DataImplementation* implementation;
    size_t elementOffset;

    void Release()
    {
        if (implementation)
        {
            implementation->Release();
        }
    }
};

struct ArrayOfTuplesImplementation
{
    const void* vtable;
    uint32_t dataFlags;
    uint32_t referenceCount;
    size_t tupleWidth;
    HeldData values;
    HeldData indices;
};

extern const void* DAT_142dc8558;
extern const void* DAT_142dc79b0;

void ArrayOfTuplesImplementation_dtor(ArrayOfTuplesImplementation* array)
{
    array->vtable = &DAT_142dc8558;
    array->values.Release();
    array->indices.Release();
    array->vtable = &DAT_142dc79b0;
}
}   // namespace f4m_1417ce5f0

// @f4 0x1417ce640
// ByteArrayImplementation::~ByteArrayImplementation
namespace f4m_1417ce650 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[24];
    Object3* __restrict m18; // +0x18
};

struct Object3
{
    virtual void vf1() throw();
    virtual void vf0() throw();
    virtual void vf2();
    virtual void vf3() throw();
    virtual void vf4(void*, unsigned int);
};

extern bool DAT_142dc79b0[];
extern unsigned char DAT_142dc8198[];

void* ByteArrayImplementation_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc8198;
    int value2;
    Object3* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->vf4((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417ce650

// @f4 0x1417ce6a0
// hkDataClass::Cinfo::~Cinfo
namespace f4m_1417ce6b0 {
struct ScratchAllocator
{
    virtual ~ScratchAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern ScratchAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    const void* dispatch;
    uint64_t referenceState;
    void* allocationContext;
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkDataClass_Cinfo_dtor();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    ScratchAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkDataClass_Cinfo_dtor()
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 24u);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417ce6b0

// @f4 0x1417ce710
// CstringArrayImplementation::~CstringArrayImplementation   hkdataobjectdict.cpp:2105
namespace f4m_1417ce720 {
struct ArrayDispatch;
extern const ArrayDispatch DAT_142dc8f58;
extern const ArrayDispatch DAT_142dc8e18;
extern const ArrayDispatch DAT_142dc79b0;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct StringStorage
{
    char** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct CStringArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    StringStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &DAT_142dc8e18;
        storage.Release(context->heap);
        dispatch = &DAT_142dc79b0;
    }
};
void hkString_strFree(char* text);

void CstringArrayImplementation_dtor(CStringArray* array)
{
    array->dispatch = &DAT_142dc8f58;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            char* const* entry = reinterpret_cast<char* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            hkString_strFree(*entry);
            ++index;
            offset += sizeof(*entry);
        }
        while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace f4m_1417ce720

// @f4 0x1417ce7d0
// `anonymous namespace'::InternedStringHandle::~InternedStringHandle
namespace f4m_1417ce7e0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void InternedStringHandle_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1417ce7e0

// @f4 0x1417ce850
// PointerArrayImplementation::~PointerArrayImplementation   hkdataobjectdict.cpp:2079
namespace f4m_1417ce860 {
struct ArrayDispatch;
extern const ArrayDispatch DAT_142dc8cd8;
extern const ArrayDispatch DAT_142dc8b98;
extern const ArrayDispatch DAT_142dc79b0;

struct Heap
{
    virtual ~Heap();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct AllocationContext
{
    void* temporaryHeap;
    void* debugHeap;
    void* stackHeap;
    Heap* heap;
};

struct DataArray
{
    virtual ~DataArray();
    uint32_t referenceFlags;
    int32_t references;
};

struct ArrayStorage
{
    DataArray** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(Heap* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct NestedArray
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage storage;
    AllocationContext* context;

    void ClearStorage()
    {
        dispatch = &DAT_142dc8b98;
        storage.Release(context->heap);
        dispatch = &DAT_142dc79b0;
    }
};

void PointerArrayImplementation_dtor(NestedArray* array)
{
    array->dispatch = &DAT_142dc8cd8;
    int32_t index = 0;
    if (index < array->storage.count)
    {
        size_t offset = 0;
        do
        {
            DataArray* const* slot = reinterpret_cast<DataArray* const*>(
                reinterpret_cast<const uint8_t*>(array->storage.entries) + offset);
            DataArray* entry = *slot;
            if (entry && --entry->references == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->storage.count);
    }
    array->ClearStorage();
}
}   // namespace f4m_1417ce860

// @f4 0x1417ce910
// RealArrayImplementation::~RealArrayImplementation
namespace f4m_1417ce920 {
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

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};



class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase_1417ce920
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    
    hkArrayBase_1417ce920<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    virtual ~RealArrayImplementation() throw();
};

// src: PC_PDB_2019 0x1417ce920
RealArrayImplementation::~RealArrayImplementation() throw()
{
}
}   // namespace f4m_1417ce920

// @f4 0x1417ce980
// StructArrayImplementation::~StructArrayImplementation   hkdataobjectdict.cpp:2603
namespace f4m_1417ce990 {
// src: PC_PDB_2019 0x1417ce990
// StructArrayImplementation::~StructArrayImplementation() (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp):
// releases each member's value array, takes this array out of the world tracker's per-class array set, frees the
// member table through the world's allocator and releases the class.

// src: Havok (hkResult)
struct hkResult
{
    int m_enum;
};

// src: Havok (hkMemoryAllocator: slot 4 bufFree)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkMapOperations / hkMapBase<hkUlong,hkUlong>)
template <class KEY>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    hkResult remove(KEY key);

    void* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

typedef hkMapBase<unsigned __int64, unsigned __int64> hkUlongMap;

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    int m_externalCount;           // 08
    mutable int m_count;           // 0c
};

class hkDataClassImpl;

// src: Havok (hkDataArrayImpl, slot 6 getClass)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
};

// src: Havok (hkDataClassDict, reduced)
class hkDataClassDict : public hkDataRefCounted
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (the world's object tracker, reduced: per-class sets of the arrays made for that class)
struct hkDataObjectTracker
{
    void removeArray(hkDataArrayImpl* arr)
    {
        hkUlongMap* arrays = (hkUlongMap*)m_arraysFromClass.getWithDefault((unsigned __int64)arr->getClass(), 0);
        arrays->remove((unsigned __int64)arr);
    }

    char m_unk00[0xa8];
    hkUlongMap m_arraysFromClass;   // a8
};

// src: Havok (hkDataWorldDict, reduced)
class hkDataWorldDict
{
public:
    char m_unk00[0x10];
    hkDataObjectTracker* m_tracker;    // 10
    hkMemoryAllocator* m_allocator;    // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (StructArrayImplementation, 64 bytes)
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        const char* m_name;           // 00
        hkDataArrayImpl* m_values;    // 08
    };

    virtual ~StructArrayImplementation() throw();
    virtual const hkDataClassImpl* getClass() const;

    hkArrayBase<MemberData> m_memberData;   // 10
    hkRefPtr<const hkDataClassDict> m_class;  // 20
    void* m_type;                           // 28 hkTypeManager::Type*
    int m_size;                             // 30
    hkDataWorldDict* m_world;               // 38
};

StructArrayImplementation::~StructArrayImplementation() throw()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->removeReference();
    m_world->m_tracker->removeArray(this);
    m_memberData._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace f4m_1417ce990

// @f4 0x1417cea80
// VariableIntArrayImplementation::~VariableIntArrayImplementation   hkdataobjectdict.cpp:1336
namespace f4m_1417cea90 {
// Havok memory allocator; slot 4 frees a block of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void Function02();
    virtual void Function03();
    virtual void blockFree(void* p, int numBytes) throw();
};

// Owner of the data objects; holds their allocator.
struct hkDataWorld
{
    uint8_t pad00[0x18];
    hkMemoryAllocator* allocator;  // 0x18
};

// Havok array: data, size and capacity with the "don't deallocate" flag in bit 31.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator* allocator)
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// Reference-counted Havok data object.  src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint32_t m_memSizeAndFlags;  // 0x08
};

// Variable-size integer array of a Havok data world.  src: RTTI
class VariableIntArrayImplementation : public hkDataRefCounted
{
public:
    __forceinline ~VariableIntArrayImplementation() throw()
    {
        m_small.clearAndDeallocate(m_world->allocator);
        m_large.clearAndDeallocate(m_world->allocator);
    }

    void VariableIntArrayImplementation_dtor();

    hkDataWorld* m_world;              // 0x10
    uint8_t pad18[8];
    hkArray<int32_t> m_small;          // 0x20
    hkArray<int64_t> m_large;          // 0x30
};

// Destructor: frees both arrays, then tears down to the reference-counted base.
void VariableIntArrayImplementation::VariableIntArrayImplementation_dtor()
{
    this->VariableIntArrayImplementation::~VariableIntArrayImplementation();
}
}   // namespace f4m_1417cea90

// @f4 0x1417ceb20
// VecArrayImplementation::~VecArrayImplementation   hkdataobjectdict.cpp:1982
namespace f4m_1417ceb30 {
class HavokAllocator
{
public:
    virtual ~HavokAllocator();
    virtual void* BlockAllocate(int size);
    virtual void BlockFree(void* memory, int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* memory, int size);
};

struct AllocatorRouter
{
    void* stackAllocator;
    HavokAllocator* debug;
    HavokAllocator* temporary;
    HavokAllocator* heap;
};

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate(HavokAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->BufferFree(entries, (capacity & 0x3fffffff) * 4);
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct VecArrayImplementation
{
    const void* const* dispatch;
    uint32_t referenceCount;
    uint32_t memoryFlags;
    HavokIndexArray indices;
    AllocatorRouter* router;
};

extern const void* const DAT_142dc8a58[];
extern const void* const DAT_142dc79b0[];

void VecArrayImplementation_dtor(VecArrayImplementation* array)
{
    array->dispatch = DAT_142dc8a58;
    array->indices.ClearAndDeallocate(array->router->heap);
    array->dispatch = DAT_142dc79b0;
}
}   // namespace f4m_1417ceb30

// @f4 0x1417cebd0
// hkDataClassDict::~hkDataClassDict   hkdataobjectdict.cpp:437
namespace f4m_1417cebe0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};


extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc7e48[];
void hkDataClassDict_selfDestruct(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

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

void* hkDataClassDict_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc7e48;
    hkDataClassDict_selfDestruct(apArg1);
    if (apArg1->m28 != 0)
    {
        Object2* value2 = apArg1->m28;
        if (--apArg1->m28->mc == 0)
        {
            value2->vf0(1);
        }
    }
    (&apArg1->m28)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142dc79b0;
    return DAT_142dc79b0;
}
}   // namespace f4m_1417cebe0

// @f4 0x1417cec70
// hkDataObjectDict::~hkDataObjectDict   hkdataobjectdict.cpp:774
namespace f4m_1417cec80 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t DAT_142dc79b0[];
extern uint8_t DAT_142dc7ec8[];
void hkDataObjectDict_selfDestruct();

void hkDataObjectDict_dtor(uint64_t *argument1)

{
  int *destination1;
  uint64_t *value2;
  
  *argument1 = (uint64_t)DAT_142dc7ec8;
  hkDataObjectDict_selfDestruct();
  value2 = (uint64_t *)argument1[2];
  if (value2 != (uint64_t *)0x0) {
    destination1 = (int *)((int64_t)value2 + 0xc);
    *destination1 = *destination1 + -1;
    if (*destination1 == 0) {
      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));
    }
  }
  argument1[2] = 0;
  *argument1 = (uint64_t)DAT_142dc79b0;
  return;
}
}   // namespace f4m_1417cec80

// @f4 0x1417cecf0
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::operator new   hkpointermap.h:85
namespace f4m_1417ced00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417ced00

// @f4 0x1417ced20
// `anonymous namespace'::InternedStringRefCounted::operator new   hkdataobjectdict.cpp:64
namespace f4m_1417ced30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* InternedStringRefCounted_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1417ced30

// @f4 0x1417ced50
// hkDataWorldDict::ObjectTracker::operator new   hkdataobjectdict.cpp:240
namespace f4m_1417ced60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkDataWorldDict_ObjectTracker_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xb8);
}
}   // namespace f4m_1417ced60

// @f4 0x1417ced80
// hkDataRefCounted::operator new   hkdataobjectimpl.h:55
namespace f4m_1417ced90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkDataRefCounted_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1417ced90

// @f4 0x1417cedb0
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::operator delete   hkpointermap.h:85
namespace f4m_1417cedc0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkPointerMap_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1417cedc0

// @f4 0x1417cedf0
// hkDataClassDict::Enum::operator delete   hkdataobjectdict.cpp:335
namespace f4m_1417cee00 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataClassDict_Enum_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1417cee00

// @f4 0x1417cee30
// `anonymous namespace'::InternedStringRefCounted::operator delete   hkdataobjectdict.cpp:64
namespace f4m_1417cee40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void InternedStringRefCounted_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417cee40

// @f4 0x1417cee80
// hkDataWorldDict::ObjectTracker::operator delete   hkdataobjectdict.cpp:240
namespace f4m_1417cee90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataWorldDict_ObjectTracker_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb8);
    }
}
}   // namespace f4m_1417cee90

// @f4 0x1417ceec0
// hkDataRefCounted::operator delete   hkdataobjectimpl.h:55
namespace f4m_1417ceed0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataRefCounted_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417ceed0

// @f4 0x1417cef10
// hkDataWorld::operator delete   hkdataobject.h:436
namespace f4m_1417cef20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorld_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417cef20

// @f4 0x1417cef60
// hkDataWorldDict::operator delete   hkdataobjectdict.h:29
namespace f4m_1417cef70 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorldDict_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1417cef70

// @f4 0x1417cefb0
// hkRefPtr<`anonymous namespace'::InternedStringRefCounted>::operator=   hkrefptr.inl:109
namespace f4m_1417cefc0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1417cefc0

// @f4 0x1417cf040
// hkRefPtr<hkDataClassDict>::operator=   hkrefptr.inl:109
namespace f4m_1417cf050 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);

void hkRefPtr_op_assign_2(int64_t *argument1,int64_t argument2)



{

  int *destination1;

  uint64_t *value2;

  

  if (argument2 != 0) {

    *(int *)(argument2 + 0xc) = *(int *)(argument2 + 0xc) + 1;

  }

  value2 = (uint64_t *)*argument1;

  if (value2 != (uint64_t *)0x0) {

    destination1 = (int *)((int64_t)value2 + 0xc);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));

      *argument1 = argument2;

      return;

    }

  }

  *argument1 = argument2;

  return;

}
}   // namespace f4m_1417cf050

// @f4 0x1417cf270
// BasicArrayImplementation<unsigned char>::`scalar deleting destructor'
namespace f4m_1417cf280 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8198[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_scalar_deleting_destructor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8198);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff));             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cf280

// @f4 0x1417cf320
// BasicArrayImplementation<float>::`scalar deleting destructor'
namespace f4m_1417cf330 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8698[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_scalar_deleting_destructor_2(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8698);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cf330

// @f4 0x1417cf480
// BasicArrayImplementation<hkDataArrayImpl *>::`scalar deleting destructor'
namespace f4m_1417cf490 {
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

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataArrayImpl;

class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase_1417cf490
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* BasicArrayImplementation_scalar_deleting_destructor_3(uint32_t flags);
    hkArrayBase_1417cf490<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::BasicArrayImplementation_scalar_deleting_destructor_3(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<hkDataArrayImpl*>;
}   // namespace f4m_1417cf490

// @f4 0x1417cf530
// BasicArrayImplementation<hkDataObjectImpl *>::`scalar deleting destructor'
namespace f4m_1417cf540 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 8 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8b98[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_scalar_deleting_destructor_4(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8b98);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 8);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cf540

// @f4 0x1417cf5e0
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_1417cf5f0 {
struct Result2;
class Type1_58;

struct Result2
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_clearAndDeallocate(unsigned __int64, void*);
void hkMapBase_dtor(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkPointerMap_scalar_deleting_destructor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkMapBase_clearAndDeallocate(auiArg0, hkContainerHeapAllocator_s_alloc);
	hkMapBase_dtor(auiArg0);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r2->p58->V2(auiArg0, 0x10);
	}
	}
	return auiArg0;
}
}   // namespace f4m_1417cf5f0

// @f4 0x1417cf640
// ArrayArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cf650 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void ArrayArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* ArrayArrayImplementation_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    ArrayArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1417cf650

// @f4 0x1417cf6a0
// ArrayOfTuplesImplementation::`scalar deleting destructor'
namespace f4m_1417cf6b0 {
extern const void* const DAT_142dc8558[];
extern const void* const DAT_142dc79b0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t index);

struct RefCounted_1417cf6b0 {
    virtual void unk00(int flags);
    uint32_t unk08;
    uint32_t refCount;   
};

struct ArrayOfTuples_1417cf6b0 {
    const void* const* vtable;   
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t field10;
    uint32_t unk14;
    RefCounted_1417cf6b0* unk18;           
    uint64_t unk20;
    RefCounted_1417cf6b0* unk28;           
};

struct Object_1417cf6b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* memory, uint32_t size);
};

struct TlsBlock_1417cf6b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object_1417cf6b0* allocator;   
};

void* ArrayOfTuplesImplementation_scalar_deleting_destructor(ArrayOfTuples_1417cf6b0* object, uint32_t flags)
{
    object->vtable = DAT_142dc8558;

    RefCounted_1417cf6b0* first = object->unk18;
    if (first != 0 && --first->refCount == 0)
        first->unk00(1);

    RefCounted_1417cf6b0* second = object->unk28;
    if (second != 0 && --second->refCount == 0)
        second->unk00(1);

    object->vtable = DAT_142dc79b0;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        uint16_t stored = *(uint16_t*)((uint8_t*)object + 0xa);
        if (stored != 0xffff)
            size = stored;

        TlsBlock_1417cf6b0* tls = (TlsBlock_1417cf6b0*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object_1417cf6b0* allocator = tls->allocator;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1417cf6b0

// @f4 0x1417cf740
// ByteArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cf750 {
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

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};



class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkDataAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase_1417cf750
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* ByteArrayImplementation_scalar_deleting_destructor(uint32_t flags);
    hkArrayBase_1417cf750<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::ByteArrayImplementation_scalar_deleting_destructor(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<unsigned char>;
}   // namespace f4m_1417cf750

// @f4 0x1417cf7f0
// CstringArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cf800 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void CstringArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* CstringArrayImplementation_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    CstringArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1417cf800

// @f4 0x1417cf850
// hkDataClassDict::Enum::`scalar deleting destructor'
namespace f4m_1417cf860 {
class DispatchInterface1417cf860_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hkDataClassDict_Enum_scalar_deleting_destructor(uint64_t arg1, uint64_t arg2)
{
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        if (!(arg1 == 0)) {
            const uint32_t value191 = hkMemoryRouter_s_memoryRouter;
            const uint64_t callResult251 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value191)));
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(callResult251 + 0x58);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface1417cf860_2f*>(value401)->Invoke(arg1, 0x18);
        }
    }
    return arg1;
}
}   // namespace f4m_1417cf860

// @f4 0x1417cf890
// `anonymous namespace'::InternedStringRefCounted::`scalar deleting destructor'
namespace f4m_1417cf8a0 {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* InternedStringRefCounted_scalar_deleting_destructor(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = DAT_142c4a7c0;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x18;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_1417cf8a0

// @f4 0x1417cf8f0
// StructArrayImplementation::Object::`scalar deleting destructor'
namespace f4m_1417cf900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: RTTI (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_externalCount;  // 08
    uint16_t m_memSize;        // 0a 0xffff: allocated with the class size
    int m_count;               // 0c
};


// src: RTTI (StructArrayImplementation::Object, the hkDataObject view of one element of a struct array)
class StructArrayImplementation
{
public:
    class Object : public hkDataRefCounted
    {
    public:
        Object* ScalarDeletingDestructor(unsigned int flags);

        static void operator delete(void* p)
        {
            Object* object = static_cast<Object*>(p);
            int size = object->m_memSize == 0xffff ? sizeof(Object) : object->m_memSize;
            hkMemoryRouter::getInstance().heap().blockFree(p, size);
        }

        StructArrayImplementation* m_impl;  // 10
        int m_index;                        // 18
    };
};

// src: RTTI, virtual slot 0 (scalar deleting destructor)
StructArrayImplementation::Object* StructArrayImplementation::Object::ScalarDeletingDestructor(unsigned int flags)
{
    this->Object::~Object();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cf900

// @f4 0x1417cf950
// hkDataWorldDict::ObjectTracker::`scalar deleting destructor'
namespace f4m_1417cf960 {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkDataWorldDict_ObjectTracker_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkDataWorldDict_ObjectTracker_scalar_deleting_destructor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkDataWorldDict_ObjectTracker_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0xb8);
	}
	}
	return auiArg0;
}
}   // namespace f4m_1417cf960

// @f4 0x1417cf9a0
// PointerArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cf9b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void PointerArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* PointerArrayImplementation_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    PointerArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace f4m_1417cf9b0

// @f4 0x1417cfa00
// RealArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cfa10 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8698[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* RealArrayImplementation_scalar_deleting_destructor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8698);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cfa10

// @f4 0x1417cfab0
// RealArrayView::`scalar deleting destructor'
namespace f4m_1417cfac0 {
struct Object;
struct Result0;
class Type2_58;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* DAT_142dc79b0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* RealArrayView_scalar_deleting_destructor(Object* apThis, unsigned char auiArg1)
{
	apThis->pVtable = DAT_142dc79b0;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x28;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_1417cfac0

// @f4 0x1417cfb10
// StructArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cfb20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void StructArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* StructArrayImplementation_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    StructArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x40);
    }
    return self;
}
}   // namespace f4m_1417cfb20

// @f4 0x1417cfb70
// VariableIntArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cfb80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void VariableIntArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* VariableIntArrayImplementation_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    VariableIntArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x48);
    }
    return self;
}
}   // namespace f4m_1417cfb80

// @f4 0x1417cfbd0
// VecArrayImplementation::`scalar deleting destructor'
namespace f4m_1417cfbe0 {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142dc8a58[]; // BasicArrayImplementation<char> vftable
extern unsigned char DAT_142dc79b0[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                   // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes);  // vft slot +0x10
};

class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* VecArrayImplementation_scalar_deleting_destructor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(DAT_142dc8a58);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(DAT_142dc79b0);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace f4m_1417cfbe0

// @f4 0x1417cfc80
// ArrayOfTuplesImplementation::View::`scalar deleting destructor'
namespace f4m_1417cfc90 {
// ArrayOfTuplesImplementation::View::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char DAT_142dc79b0[];  // hkDataRefCounted::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual void* blockAlloc(int numBytes);
    virtual void* fastBlockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// src: PDB 1.10.155 hkDataRefCounted (the base whose fields this destructor uses)
struct View
{
    const unsigned char* vftable;              // 0x00
    unsigned char padding[2];                  // 0x08
    unsigned short m_memSizeAndExternalCount;  // 0x0a (high half of the dword)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
View* ArrayOfTuplesImplementation_View_scalar_deleting_destructor(View* self, char flags)
{
    self->vftable = DAT_142dc79b0;
    if ((flags & 1) != 0)
    {
        unsigned int size = 32;
        if (self->m_memSizeAndExternalCount != (unsigned short)0xffff)
            size = self->m_memSizeAndExternalCount;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(self, (int)size);
    }
    return self;
}
}   // namespace f4m_1417cfc90

// @f4 0x1417cfce0
// hkDataArrayImpl::`scalar deleting destructor'
namespace f4m_1417cfcf0 {
// src: PC_PDB_2019 0x1417cfcf0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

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
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataArrayImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataArrayImpl_scalar_deleting_destructor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataArrayImpl::hkDataArrayImpl_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkDataArrayImpl::~hkDataArrayImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cfcf0

// @f4 0x1417cfd40
// hkDataClassDict::`scalar deleting destructor'
namespace f4m_1417cfd50 {
// src: PC_PDB_2019 0x1417cfd50
// hkDataClassDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassDict : public hkReferencedObject
{
public:
    virtual ~hkDataClassDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataClassDict_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataClassDict::hkDataClassDict_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkDataClassDict::~hkDataClassDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cfd50

// @f4 0x1417cfda0
// hkDataClassImpl::`scalar deleting destructor'
namespace f4m_1417cfdb0 {
// src: PC_PDB_2019 0x1417cfdb0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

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
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataClassImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataClassImpl_scalar_deleting_destructor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataClassImpl::hkDataClassImpl_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkDataClassImpl::~hkDataClassImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cfdb0

// @f4 0x1417cfe00
// hkDataObjectDict::`scalar deleting destructor'
namespace f4m_1417cfe10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142dc79b0[];
extern unsigned char DAT_142dc7ec8[];
void hkDataObjectDict_selfDestruct(Object*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkDataObjectDict_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dc7ec8;
    hkDataObjectDict_selfDestruct(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        Object2* value2 = apArg1->m10;
        if (--apArg1->m10->mc == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142dc79b0;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->vf2(apArg1, value4);
    }
    return apArg1;
}
}   // namespace f4m_1417cfe10

// @f4 0x1417cfe90
// hkDataObjectImpl::`scalar deleting destructor'
namespace f4m_1417cfea0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}
    uint16_t m_pad08;                   // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

// src: PC_PDB_2019 0x1417cfea0
class __declspec(novtable) hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataObjectImpl* object = static_cast<hkDataObjectImpl*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkDataObjectImpl_scalar_deleting_destructor(uint32_t flags);
};

void* hkDataObjectImpl::hkDataObjectImpl_scalar_deleting_destructor(uint32_t flags)
{
    this->hkDataObjectImpl::~hkDataObjectImpl();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1417cfea0

// @f4 0x1417cfef0
// hkDataRefCounted::`scalar deleting destructor'
namespace f4m_1417cff00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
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

// src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_count == 0xFFFF ? (int)nbytes : object->m_count);
    }

    void* hkDataRefCounted_scalar_deleting_destructor(uint32_t flags);

    uint16_t m_memSize;     // 0x08
    uint16_t m_count;       // 0x0a
    uint32_t pad0c;
};

void* hkDataRefCounted::hkDataRefCounted_scalar_deleting_destructor(uint32_t flags)
{
    this->hkDataRefCounted::~hkDataRefCounted();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_1417cff00

// @f4 0x1417cff50
// hkDataWorld::`scalar deleting destructor'
namespace f4m_1417cff60 {
// src: PC_PDB_2019 0x1417cff60
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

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
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorld : public hkReferencedObject
{
public:
    virtual ~hkDataWorld() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorld) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataWorld_scalar_deleting_destructor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataWorld::hkDataWorld_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkDataWorld::~hkDataWorld();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cff60

// @f4 0x1417cffb0
// hkDataWorldDict::`scalar deleting destructor'
namespace f4m_1417cffc0 {
// src: PC_PDB_2019 0x1417cffc0
// hkDataWorldDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorldDict : public hkReferencedObject
{
public:
    virtual ~hkDataWorldDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorldDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataWorldDict_scalar_deleting_destructor(unsigned int auiFlags);

    uint8_t unk10[0x120 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataWorldDict::hkDataWorldDict_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->hkDataWorldDict::~hkDataWorldDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1417cffc0

// @f4 0x1417d02b0
// hkArrayBase<hkDataClassDict::Enum *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d02c0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d02c0

// @f4 0x1417d0310
// hkArrayBase<hkDataArrayImpl *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0320 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A Havok array of pointer-sized elements.
struct hkPointerArray1417d0320 {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: reasoned name (Havok hkArrayBase::_clearAndDeallocate)
void hkPointerArray1417d0320::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417d0320

// @f4 0x1417d0370
// hkArrayBase<hkDataClassDict *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0380 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0380

// @f4 0x1417d03d0
// hkArrayBase<hkDataObjectDict *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d03e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d03e0

// @f4 0x1417d0430
// hkArrayBase<hkDataObjectImpl *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0440 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_4(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_4(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0440

// @f4 0x1417d0490
// hkArrayBase<hkDataClassDict::Enum::Item>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d04a0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_5(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_5(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d04a0

// @f4 0x1417d04f0
// hkArrayBase<hkDataClass::Cinfo::Member>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0500 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement1417d0500 {
    void* first;
    void* second;
    void* third;
};

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate_1417d0500(hkArray<hkArrayElement1417d0500>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace f4m_1417d0500

// @f4 0x1417d0540
// hkArrayBase<StructArrayImplementation::MemberData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0550 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_6(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_6(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0550

// @f4 0x1417d05a0
// hkArrayBase<hkDataObjectDict::MemberData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d05b0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_7(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_7(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d05b0

// @f4 0x1417d0600
// hkArrayBase<hkDataClassDict::MemberInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0610 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_8(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_8(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0610

// @f4 0x1417d0660
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0670 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_9(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_9(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0670

// @f4 0x1417d06c0
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d06d0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_10(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_10(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d06d0

// @f4 0x1417d0720
// hkArrayBase<hkDataClass_MemberInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0730 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_11(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_11(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0730

// @f4 0x1417d0780
// hkArrayBase<__int64>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417d0790 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_12(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_12(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0790

// @f4 0x1417d07e0
// hkArrayBase<hkDataArrayImpl *>::_expandBy   hkarray.inl:351
namespace f4m_1417d07f0 {
struct PodArray;

// The stateless allocator of a POD array.
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, PodArray* array, int32_t capacity, int32_t elementSize);
};

struct PodArray {
    void** hkArrayBase_expandBy(void* heap, int32_t count);

    void** data;
    int32_t size;
    uint32_t capacityAndFlags;
};

// Makes room for count more elements (at least doubling) and returns the first new one.
void** PodArray::hkArrayBase_expandBy(void* heap, int32_t count) {
    int32_t oldSize = size;
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    int32_t needed = oldSize + count;
    if (capacity < needed) {
        int32_t doubled = capacity * 2;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed < doubled ? doubled : needed, 8);
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_1417d07f0

// @f4 0x1417d0850
// hkArrayBase<StructArrayImplementation::MemberData>::_expandOne   hkarray.inl:361
namespace f4m_1417d0860 {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_1417d0860

// @f4 0x1417d08b0
// hkArrayBase<hkDataObjectDict::MemberData>::_expandOne   hkarray.inl:361
namespace f4m_1417d08c0 {
struct ArrayAllocator;
struct ArrayEntry
{
    void* object;
    uint64_t metadata;

    ArrayEntry() : object(0) {}
};

struct EntryArray
{
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    ArrayEntry* hkArrayBase_expandOne_2(ArrayAllocator* allocator);
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, EntryArray* array, int32_t entrySize);

ArrayEntry* EntryArray::hkArrayBase_expandOne_2(ArrayAllocator* allocator)
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(ArrayEntry));

    new (&entries[count]) ArrayEntry;
    return &entries[count++];
}
}   // namespace f4m_1417d08c0

// @f4 0x1417d0910
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::_expandOne   hkarray.inl:361
namespace f4m_1417d0920 {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_3(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1417d0920

// @f4 0x1417d0960
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::_expandOne   hkarray.inl:361
namespace f4m_1417d0970 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_4(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_4(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_1417d0970

// @f4 0x1417d09b0
// StructArrayImplementation::_find   hkdataobjectdict.cpp:2240
namespace f4m_1417d09c0 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;
    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

struct StructArrayImplementation : public hkDataArrayImpl
{
    typedef hkDataObject::MemberHandle MemberHandle;
    struct MemberData
    {
        InternedString m_memberName;
        hkDataArrayImpl* m_values;
    };

    hkArrayBase<MemberData> m_memberData;
    hkRefPtr<const hkDataClassDict> m_class;
    hkDataObject::Type m_type;
    hkInt32 m_size;
    hkDataWorldDict* m_world;

    inline int _find(InternedString s) const
    {
        for (int i = 0; i < m_memberData.getSize(); ++i)
        {
            if (m_memberData[i].m_memberName == s)
            {
                return i;
            }
        }
        return -1;
    }

    int _find(const char* nameIn) const;
    inline InternedString intern(const char* s) const { return m_class->intern(s); }
};

int StructArrayImplementation::_find(const char* nameIn) const
{
    return _find(intern(nameIn));
}
}   // namespace f4m_1417d09c0

// @f4 0x1417d0b10
// StructArrayImplementation::_findOrAdd   hkdataobjectdict.cpp:2350
namespace f4m_1417d0b20 {
struct Elem_1417d0b20
{
    void* key;
    void* value;
};

class Container_1417d0b20
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual int GetNext();          // 0x28

    int Find(void* const* item) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].key == *item)
                return i;
        }
        return -1;
    }

    int StructArrayImplementation_addMember(void* const* item, int index) throw();
    int StructArrayImplementation_findOrAdd(void* const* item);

    char pad08[8];
    Elem_1417d0b20* entries;        // 0x10
    int count;                      // 0x18
};

int Container_1417d0b20::StructArrayImplementation_findOrAdd(void* const* item)
{
    int index = Find(item);
    if (index != -1)
        return index;
    return StructArrayImplementation_addMember(item, GetNext());
}
}   // namespace f4m_1417d0b20

// @f4 0x1417d0c00
// hkDataObjectDict::_hasMember   hkdataobjectdict.cpp:998
namespace f4m_1417d0c10 {
namespace
{
struct InternedString
{
    const char* m_str;
};
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    int32_t m_memSizeAndFlags;
    int32_t m_refCount;
};

class hkDataClassDict
{
public:
    struct Member
    {
        InternedString m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        const void* m_defaultValue;
    };

    const Member* findMember(InternedString name) const
    {
        for (const hkDataClassDict* cls = this; cls; cls = cls->m_parent)
        {
            for (int i = 0; i < cls->m_membersCount; ++i)
            {
                if (cls->m_members[i].m_name.m_str == name.m_str)
                {
                    return &cls->m_members[i];
                }
            }
        }
        return 0;
    }

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    const hkDataClassDict* m_parent;
    uint64_t m_unk30;
    uint64_t m_unk38;
    const Member* m_members;
    int32_t m_membersCount;
};

// src: PC_PDB_2019 0x1417d0c10
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_name;
        uint64_t m_unk08;
    };

    unsigned int _hasMember(InternedString name) const;

    const hkDataClassDict* m_class;
    const MemberData* m_memberData;
    int32_t m_memberDataCount;
    int32_t m_memberDataCapacity;
    uint32_t m_createdDuringPatching;
};

unsigned int hkDataObjectDict::_hasMember(InternedString name) const
{
    for (int i = 0; i < m_memberDataCount; ++i)
    {
        if (m_memberData[i].m_name.m_str == name.m_str)
        {
            return 1;
        }
    }
    if (m_class)
    {
        const hkDataClassDict::Member* m = m_class->findMember(name);
        if (m)
        {
            return m->m_defaultValue != 0;
        }
    }
    return 0;
}
}   // namespace f4m_1417d0c10

// @f4 0x1417d0c80
// hkArrayBase<hkDataClassDict *>::_pushBack   hkarray.inl:274
namespace f4m_1417d0c90 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1417d0c90

// @f4 0x1417d0cd0
// hkArrayBase<hkDataObjectDict *>::_pushBack   hkarray.inl:274
namespace f4m_1417d0ce0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_2(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_2(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1417d0ce0

// @f4 0x1417d0d20
// hkArrayBase<hkDataObjectImpl *>::_pushBack   hkarray.inl:274
namespace f4m_1417d0d30 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack_3(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack_3(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1417d0d30

// @f4 0x1417d0d70
// hkArrayBase<hkDataClassDict::MemberInfo>::_pushBack   hkarray.inl:274
namespace f4m_1417d0d80 {
struct Item32 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct ItemArray {
    Item32* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void hkArrayBase_pushBack_4(void* context, const Item32* item);
};

void hkArrayUtil_reserveMore(void* context, ItemArray* array, uint32_t elementSize);

void ItemArray::hkArrayBase_pushBack_4(void* context, const Item32* item)
{
    if (size == (int32_t)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(context, this, 0x20);
    Item32* slot = data + size;
    if (slot) {
        slot->a = item->a;
        slot->b = item->b;
        slot->c = item->c;
        slot->d = item->d;
    }
    ++size;
}
}   // namespace f4m_1417d0d80

// @f4 0x1417d0de0
// hkDataObjectDict::_readAccess   hkdataobjectdict.cpp:881
namespace f4m_1417d0df0 {
class hkTypeManager {
public:
  enum SubType {
    TYPE_BYTE = 2,
    TYPE_REAL = 3,
    TYPE_INT = 4,
    TYPE_CSTRING = 5,
    TYPE_CLASS = 6,
    TYPE_POINTER = 7,
    TYPE_ARRAY = 8,
    TYPE_TUPLE = 9
  };
  struct Type {
    SubType m_subType;
    const Type *m_parent;
  };
};
struct _hkDataObject_MemberHandle {
  const char *name;
  void *owner;
  const hkTypeManager::Type *type;
  const void *defaultValue;
};
class hkDataRefCounted {
public:
  virtual ~hkDataRefCounted();
  unsigned short m_externalCount, m_memSize;
  int m_count;
};
class hkDataObject {
public:
  hkDataRefCounted *m_impl;
  hkDataObject(hkDataRefCounted *impl) : m_impl(impl) {
    if (m_impl) {
      ++m_impl->m_externalCount;
      ++m_impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      --m_impl->m_externalCount;
      if (!--m_impl->m_count)
        delete m_impl;
    }
  }
};
class hkDataClassImpl;
class hkDataWorld;
struct hkDataClass_MemberInfo;
struct hkStridedBasicArray;
class hkDataClass {
public:
  struct Cinfo;
  hkDataClassImpl *m_impl;
};
class hkDataArrayImpl : public hkDataRefCounted {
public:
  virtual hkTypeManager::Type *getType() const = 0;
  virtual void clear() = 0;
  virtual void reserve(int) = 0;
  virtual void setSize(int) = 0;
  virtual int getSize() const = 0;
  virtual hkDataClassImpl *getClass() const = 0;
  virtual hkDataWorld *getWorld() const = 0;
  virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
  virtual int getUnderlyingIntegerSize() const;
  virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
  virtual const float *asVec(int) const;
  virtual void setVec(int, const float *);
  virtual const char *asString(int) const;
  virtual void setString(int, const char *);
  virtual float asReal(int) const;
  virtual void setReal(int, float);
};
class hkDataWorld : public hkReferencedObject {
public:
  enum DataWorldType { WORLD_DICT };
  virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &) = 0;
  virtual hkDataRefCounted *newObject(const hkDataClass &, bool) const = 0;
  virtual hkDataArrayImpl *newArray(hkDataObject &,
                                    const _hkDataObject_MemberHandle *,
                                    const hkDataClass_MemberInfo &) const = 0;
  virtual hkEnum<DataWorldType, int> getType() const = 0;
  virtual hkDataObject getContents() const = 0;
  virtual void findAllClasses(
      hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const = 0;
  virtual hkDataClassImpl *findClass(const char *) const = 0;
};
class hkDataWorldDict : public hkDataWorld {
public:
  void *m_tracker;
  hkMemoryAllocator *m_allocator;
};
class hkDataClassDict {
public:
  hkDataRefCounted m_base;
  hkDataWorldDict *m_world;
  hkDataWorldDict *getWorld() const { return m_world; }
};
extern hkDataArrayImpl *hkDataArrayDict_create_f(hkDataWorldDict *,
                                      const hkTypeManager::Type *, int);
extern int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type *);
extern const char *hkTypeManager_Type_getTypeName(const hkTypeManager::Type *);
extern char *hkString_strDup(const char *);

class hkDataObjectDict {
public:
  struct MemberData {
    const char *m_name;
    union {
      hkDataArrayImpl *array;
      hkDataRefCounted *object;
      hkInt64 integer;
      float real;
      char *string;
    } m_value;
    MemberData() : m_name(0) {}
  };
  struct MemberAccess {
    const _hkDataObject_MemberHandle *handle;
    int index;
  };
  hkDataRefCounted m_base;
  hkDataClassDict *m_class;
  hkArrayBase<MemberData> m_memberData;
  unsigned m_createdDuringPatching;
  MemberAccess _readAccess(const _hkDataObject_MemberHandle *,
                           hkTypeManager::SubType);
};
// src: PC_PDB_2019 0x1417d0df0
hkDataObjectDict::MemberAccess
hkDataObjectDict::_readAccess(const _hkDataObject_MemberHandle *handle,
                              hkTypeManager::SubType subType) {
  int index = -1;
  for (int i = 0; i < m_memberData.getSize(); ++i)
    if (m_memberData[i].m_name == handle->name)
      index = i;
  if (index == -1) {
    index = m_memberData.getSize();
    MemberData &member =
        m_memberData._expandOne(*m_class->getWorld()->m_allocator);
    member.m_name = handle->name;
    const hkTypeManager::Type *type = handle->type;
    if (type->m_subType == hkTypeManager::TYPE_ARRAY) {
      member.m_value.array =
          hkDataArrayDict_create_f(m_class->getWorld(), type->m_parent, 0u);
      ++member.m_value.array->m_count;
    } else if (type->m_subType == hkTypeManager::TYPE_TUPLE) {
      const hkTypeManager::Type *element = type->m_parent;
      member.m_value.array = hkDataArrayDict_create_f(m_class->getWorld(), element, 0);
      member.m_value.array->setSize(hkTypeManager_Type_getTupleSize(type));
      ++member.m_value.array->m_count;
      if (handle->defaultValue &&
          element->m_subType == hkTypeManager::TYPE_REAL) {
        int size = hkTypeManager_Type_getTupleSize(type);
        const float *values = static_cast<const float *>(handle->defaultValue);
        for (int i = 0; i < size; ++i)
          member.m_value.array->setReal(i, values[i]);
      }
    } else if (type->m_subType == hkTypeManager::TYPE_POINTER)
      member.m_value.object = 0;
    else if (type->m_subType == hkTypeManager::TYPE_CLASS) {
      hkDataClass dataClass = {
          m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type))};
      hkDataObject object(m_class->getWorld()->newObject(dataClass, true));
      member.m_value.object = object.m_impl;
      ++member.m_value.object->m_count;
    } else if (handle->defaultValue) {
      if (type->m_subType == hkTypeManager::TYPE_BYTE ||
          type->m_subType == hkTypeManager::TYPE_INT)
        member.m_value.integer =
            *static_cast<const hkInt64 *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_REAL)
        member.m_value.real = *static_cast<const float *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_CSTRING)
        member.m_value.string =
            hkString_strDup(static_cast<const char *>(handle->defaultValue));
    } else
      member.m_value.object = 0;
  }
  MemberAccess result = {handle, index};
  return result;
}
}   // namespace f4m_1417d0df0

// @f4 0x1417d1190
// hkArrayBase<float>::_reserve   hkarray.inl:76
namespace f4m_1417d11a0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<float>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(float));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417d11a0

// @f4 0x1417d11e0
// hkArrayBase<char *>::_reserve   hkarray.inl:76
namespace f4m_1417d11f0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d11f0

// @f4 0x1417d1230
// hkArrayBase<hkDataArrayImpl *>::_reserve   hkarray.inl:76
namespace f4m_1417d1240 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d1240

// @f4 0x1417d1280
// hkArrayBase<hkDataClassImpl *>::_reserve   hkarray.inl:76
namespace f4m_1417d1290 {
struct ArrayAllocator;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;

    ArrayResult* hkArrayBase_reserve_3(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* PointerArray::hkArrayBase_reserve_3(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, allocator, this,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity, sizeof(void*));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace f4m_1417d1290

// @f4 0x1417d12d0
// hkArrayBase<hkDataObjectImpl *>::_reserve   hkarray.inl:76
namespace f4m_1417d12e0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d12e0

// @f4 0x1417d1320
// hkArrayBase<hkDataClass::Cinfo::Member>::_reserve   hkarray.inl:76
namespace f4m_1417d1330 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_5(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d1330

// @f4 0x1417d1370
// hkArrayBase<__int64>::_reserve   hkarray.inl:76
namespace f4m_1417d1380 {
struct MemoryAllocator;

// Success (0) or failure result of an operation.
struct OperationResult
{
    int value;

    OperationResult() {}
    explicit OperationResult(int v) : value(v) {}
};

struct DynamicArray;

OperationResult hkArrayUtil_reserve(MemoryAllocator* allocator, DynamicArray* array, int capacity, int elementSize);

// Dynamic array of 8-byte elements; the top two bits of the capacity word are flags.
struct DynamicArray
{
    void* data;
    int size;                // 0x08
    int capacityAndFlags;    // 0x0c

    OperationResult hkArrayBase_reserve_6(MemoryAllocator* allocator, int capacity);
};

// Makes room for at least capacity elements, at least doubling when it has to grow.
OperationResult DynamicArray::hkArrayBase_reserve_6(MemoryAllocator* allocator, int capacity)
{
    int current = capacityAndFlags & 0x3fffffff;
    if (current < capacity)
    {
        int doubled = current * 2;
        int newCapacity = capacity < doubled ? doubled : capacity;
        return hkArrayUtil_reserve(allocator, this, newCapacity, 8);
    }
    return OperationResult(0);
}
}   // namespace f4m_1417d1380

// @f4 0x1417d13d0
// hkArrayBase<int>::_setSize   hkarray.inl:319
namespace f4m_1417d13e0 {
// Grows an int list to the given length (reserving at least double its capacity when it must grow) and fills the
// new slots with the given value.

struct GrowResult
{
    void* data;
    uint32_t capacity;
};

struct IntList
{
    int32_t* data;                  // 0x00
    int32_t  size;                  // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    void hkArrayBase_setSize(void* context, int32_t newSize, const int32_t* value);
};

void hkArrayUtil_reserve(uint32_t* result, void* context, IntList* list, int32_t capacity, int32_t itemSize);

void IntList::hkArrayBase_setSize(void* context, int32_t newSize, const int32_t* value)
{
    int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        uint32_t result;
        int32_t doubled = capacity + capacity;
        hkArrayUtil_reserve(&result, context, this, newSize < doubled ? doubled : newSize, 4);
    }
    int32_t count = newSize - size;
    int32_t* slot = data + size;
    for (int32_t i = 0; i < count; ++i)
        slot[i] = *value;
    size = newSize;
}
}   // namespace f4m_1417d13e0

// @f4 0x1417d1460
// hkArrayBase<float>::_setSize   hkarray.inl:310
namespace f4m_1417d1470 {
// The container the count belongs to: the count is packed with flags at +0xC,
// the live count at +0x8.  src: reasoned name
struct CountedStore {
    char pad00[8];
    uint32_t count;      // +0x08
    uint32_t packed;     // +0x0C (low 30 bits are the capacity)
};

// Reallocates the store's backing block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(uint32_t* context, void* owner, CountedStore* store,
                              uint32_t capacity, uint32_t itemSize);

// Sets the store's count, growing the backing block when needed.
// src: reasoned name
void hkArrayBase_setSize_2(CountedStore* self, void* owner, int count)
{
    int capacity = static_cast<int>(self->packed & 0x3FFFFFFF);
    if (capacity < count)
    {
        int doubled = capacity + capacity;
        uint32_t context;
        int target = count < doubled ? doubled : count;
        hkArrayUtil_reserve(&context, owner, self, static_cast<uint32_t>(target), 4);
    }

    self->count = static_cast<uint32_t>(count);
}
}   // namespace f4m_1417d1470

// @f4 0x1417d14c0
// hkArrayBase<float>::_setSize   hkarray.inl:319
namespace f4m_1417d14d0 {
class hkMemoryAllocator;

// Havok's success-or-failure value, returned through memory.  src: Havok SDK naming
struct hkResult {
    hkResult();

    int m_enum;
};

// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// Havok's array storage for float elements: the elements, their count, and the capacity with its flags.
struct hkRealArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void hkArrayBase_setSize_3(hkMemoryAllocator& allocator, int newSize, const float& fill);

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and giving every
// new element the fill value.
void hkRealArray::hkArrayBase_setSize_3(hkMemoryAllocator& allocator, int newSize, const float& fill)
{
    int capacity = getCapacity();
    if (capacity < newSize) {
        int doubled = 2 * capacity;
        int newCapacity = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(float));
    }

    float* added = m_data + m_size;
    int count = newSize - m_size;
    for (int i = 0; i < count; ++i) {
        added[i] = fill;
    }
    m_size = newSize;
}
}   // namespace f4m_1417d14d0

// @f4 0x1417d1590
// hkArrayBase<char *>::_setSize   hkarray.inl:319
namespace f4m_1417d15a0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize_4(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d15a0

// @f4 0x1417d1620
// hkArrayBase<hkDataArrayImpl *>::_setSize   hkarray.inl:319
namespace f4m_1417d1630 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize_5(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d1630

// @f4 0x1417d16b0
// hkArrayBase<hkDataObjectImpl *>::_setSize   hkarray.inl:319
namespace f4m_1417d16c0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize_6(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d16c0

// @f4 0x1417d1740
// hkArrayBase<__int64>::_setSize   hkarray.inl:310
namespace f4m_1417d1750 {
class hkMemoryAllocator;

struct hkResult1417d1750 {
    int value;
};

struct HavokPointerArray1417d1750 {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult1417d1750* hkArrayUtil_reserve(hkResult1417d1750* result, hkMemoryAllocator* allocator, HavokPointerArray1417d1750* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray_1417d1750(HavokPointerArray1417d1750* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult1417d1750 result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace f4m_1417d1750

// @f4 0x1417d17a0
// hkArrayBase<__int64>::_setSize   hkarray.inl:319
namespace f4m_1417d17b0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize_7(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d17b0

// @f4 0x1417d1830
// hkDataObjectDict::_writeAccess   hkdataobjectdict.cpp:976
namespace f4m_1417d1840 {
namespace hkTypeManager
{
    class Type;
    enum SubType
    {
        SUB_TYPE_VOID = 0
    };
}

struct _hkDataObject_MemberHandle;

class hkDataWorldDict : public hkReferencedObject
{
public:
    void* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
};

class hkDataClassDict : public hkReferencedObject
{
public:
    struct MemberInfo
    {
        const char* m_name;
        const void* m_valuePtr;
        hkTypeManager::Type* m_type;
    };

    hkDataWorldDict* m_world;
};

class hkDataObjectImpl : public hkReferencedObject
{
};

union hkDataObjectValueUnion
{
    hkInt64 i;
    double r;
    void* p;
};

void Union_clearArray(hkTypeManager::Type* type, hkDataObjectValueUnion* value, int count, int start);

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        MemberData() : m_memberName(0) {}
        const char* m_memberName;
        hkDataObjectValueUnion m_value;
    };

    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d1840
hkDataObjectDict::MemberAccess hkDataObjectDict::_writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType)
{
    const hkDataClassDict::MemberInfo* minfo = reinterpret_cast<const hkDataClassDict::MemberInfo*>(handle);
    MemberAccess access;
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        if (m_memberData[i].m_memberName == minfo->m_name)
        {
            Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
            access.info = minfo;
            access.index = i;
            return access;
        }
    }
    int index = m_memberData.getSize();
    MemberData& d = m_memberData._expandOne(m_class->m_world->getAllocator());
    d.m_memberName = minfo->m_name;
    d.m_value.p = 0;
    access.info = minfo;
    access.index = index;
    return access;
}
}   // namespace f4m_1417d1840

// @f4 0x1417d1920
// StructArrayImplementation::Object::accessByName   hkdataobjectdict.cpp:2400
namespace f4m_1417d1930 {
// src: PC_PDB_2019 0x1417d1930 StructArrayImplementation::Object::accessByName (layouts from disasm)
struct hkDataObject_Value { void* m_impl; void* m_handle; };
struct Member { const char* name; char pad[0x18]; };
struct ClassDecl { char pad0[0x28]; ClassDecl* next; char pad1[0x10]; Member* members; int numMembers; };
struct World { char pad[0x78]; char map[1]; };
struct L3 { char pad[0x10]; World* world; };
struct L2 { char pad[0x10]; L3* l3; };
const char* hkString_strDup(const char* s);
const char* hkCachedHashMap_getWithDefault(void* map, const char* key, const char* def);
void hkCachedHashMap_insert(void* map, const char* key, const char* val);
struct Obj { char pad[0x10]; struct Impl* m_impl; };
struct Impl { char pad[0x20]; ClassDecl* cls; };
struct ImplA { char pad[0x20]; struct ImplB* b; };
struct ImplB { char pad[0x10]; L3* l3; };
struct ObjA { char pad[0x10]; ImplA* m_impl; };
hkDataObject_Value* StructArrayImplementation_Object_accessByName(ObjA* self, hkDataObject_Value* ret, const char* nameIn)
{
  World* world = self->m_impl->b->l3->world;
  const char* key;
  if (nameIn) {
    key = hkCachedHashMap_getWithDefault(&world->map, nameIn, 0);
    if (!key) {
      key = hkString_strDup(nameIn);
      hkCachedHashMap_insert(&world->map, key, key);
    }
  } else {
    key = 0;
  }
  for (ClassDecl* c = (ClassDecl*)self->m_impl->b; c; c = c->next) {
    int idx = 0;
    for (int64_t i = 0; i < c->numMembers; i++) {
      if (c->members[i].name == key) {
        Member* m = (Member*)((char*)c->members + (int64_t)idx * 32);
        if (m) { ret->m_handle = m; ret->m_impl = self; return ret; }
        goto fail;
      }
      idx++;
    }
  }
fail:
  ret->m_impl = 0;
  ret->m_handle = 0;
  return ret;
}
}   // namespace f4m_1417d1930

// @f4 0x1417d1a30
// hkDataObjectDict::accessByName   hkdataobjectdict.cpp:1041
namespace f4m_1417d1a40 {
__int64 hkString_strDup(__int64);
__int64 hkCachedHashMap_getWithDefault(__int64, __int64, int, __int64);
__int64 hkCachedHashMap_insert(__int64, __int64, __int64);

__int64 hkDataObjectDict_accessByName(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    unsigned int index;
    __int64 index2;
    __int64 cursor;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 0x10);
    ptr2 = *(__int64*)((char*)ptr + 0x10);
    value2 = *(__int64*)((char*)ptr2 + 0x10);
    if (value != 0) {
        ptr = hkCachedHashMap_getWithDefault(value2 + 120, value, 0, ptr2);
        value3 = ptr;
        if (ptr != 0) goto done;
        value4 = hkString_strDup(value);
        value5 = value2 + 120;
        value6 = value4;
        value7 = value4;
        value3 = value4;
        ptr = hkCachedHashMap_insert(value5, value7, value6);
        goto done;
    }
    value3 = 0;
    done:
    ptr3 = *(__int64*)((char*)obj + 0x10);
    if (ptr3 != 0) {
        do {
            value8 = *(int*)((char*)ptr3 + 0x48);
            index = 0;
            index2 = 0;
            if (value8 > 0) {
                cursor = *(__int64*)((char*)ptr3 + 0x40);
                do {
                    if (*(__int64*)cursor == value3) goto done2;
                    ++index2;
                    ++index;
                    cursor += 32;
                } while (index2 < value8);
            }
            ptr3 = *(__int64*)((char*)ptr3 + 0x28);
        } while (ptr3 != 0);
    }
    again:
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
    done2:
    value9 = ((__int64)(int)index << 5) + *(__int64*)((char*)ptr3 + 0x40);
    if (value9 == 0) goto again;
    *(__int64*)((char*)obj2 + 8) = value9;
    *(__int64*)obj2 = obj;
    return obj2;
}
}   // namespace f4m_1417d1a40

// @f4 0x1417d1b30
// StructArrayImplementation::addMember   hkdataobjectdict.cpp:2344
namespace f4m_1417d1b40 {
class DispatchInterface1417d1b40_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t StructArrayImplementation_addMember(uint64_t, uint64_t, uint32_t);

uint64_t StructArrayImplementation_addMember_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1417d1b40_13*>(arg1)->Invoke();
    return StructArrayImplementation_addMember(arg1, arg2, static_cast<uint32_t>(callResult1));
}
}   // namespace f4m_1417d1b40

// @f4 0x1417d1b60
// hkDataClassDict::addMember   hkdataobjectdict.cpp:624
namespace f4m_1417d1b70 {
struct hkDataWorldDict;

namespace hkTypeManager
{
    struct Type;
}

namespace
{
    struct InternedString
    {
        void* m0;
    };
}

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        void* m4;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr);

private:
    char pad00[16];
    hkDataWorldDict* m_world;
    char pad18[40];
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    } m_memberInfo;
    Array m_hiddenMemberInfo;
};

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x1417d1b70
void hkDataClassDict::addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
{
    int capacity = m_memberInfo.m_capacityAndFlags & 0x3fffffff;
    Array* members = &m_memberInfo;
    InternedString memberName = name;
    hkTypeManager::Type* memberType = type;
    const void* memberValue = valuePtr;
    if (members->m_size == capacity)
    {
        void* allocator = *(void**)((char*)m_world + 0x18);
        hkArrayUtil_reserveMore(allocator, members, 0x20);
    }
    MemberInfo* slot = &members->m_data[members->m_size];
    if (slot)
    {
        slot->m_name = memberName;
        slot->m4 = 0;
        slot->m_type = memberType;
        slot->m_valuePtr = memberValue;
    }
    ++members->m_size;
}
}   // namespace f4m_1417d1b70

// @f4 0x1417d1be0
// ArrayArrayImplementation::asArray   hkdataobjectdict.cpp:2173
namespace f4m_1417d1bf0 {
struct hkDataWorldImpl_1417d1bf0;
struct hkDataTypeInfo_1417d1bf0 { void* pad; void* typeData; };

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    int pad08;
    int m_refCount;     // 0x0c (inc dword [+0xc])
};
extern "C" hkDataArrayImpl* hkDataArrayDict_create_f(hkDataWorldImpl_1417d1bf0* world, void* type, int a);

struct BaseArr_1417d1bf0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual hkDataArrayImpl* asArray(int i) const;
    void* pad08;
    hkDataArrayImpl** m_data;                 // 0x10
    int m_size, m_cap;
    hkDataWorldImpl_1417d1bf0* m_world;       // 0x20
    hkDataTypeInfo_1417d1bf0* m_type;         // 0x28
};

// src: PC_PDB_2019 0x1417d1bf0
hkDataArrayImpl* BaseArr_1417d1bf0::asArray(int i) const
{
    hkDataArrayImpl* a = m_data[i];
    if (!a)
    {
        void* t = m_type->typeData; a = hkDataArrayDict_create_f(m_world, t, 0);
        a->m_refCount++;
        m_data[i] = a;
    }
    return a;
}
}   // namespace f4m_1417d1bf0

// @f4 0x1417d1c40
// ArrayOfTuplesImplementation::asArray   hkdataobjectdict.cpp:1837
namespace f4m_1417d1c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ArrayOfTuplesImplementation
{
public:
    class View : public hkDataRefCounted
    {
    public:
        View(ArrayOfTuplesImplementation* i, uint32_t idx) : impl(i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual void Dummy58();

        ArrayOfTuplesImplementation* impl;  // 0x10
        uint32_t index;                     // 0x18
    };

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual View* ArrayOfTuplesImplementation_asArray(uint32_t n);    // slot 23

    char pad08[0x18];
    uint32_t stride;                    // 0x20
};

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::ArrayOfTuplesImplementation_asArray(uint32_t n)
{
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(this, stride * n);
    return (View*)memory;
}
}   // namespace f4m_1417d1c50

// @f4 0x1417d1cb0
// StructArrayImplementation::Object::asArray   hkdataobjectdict.cpp:2494
namespace f4m_1417d1cc0 {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct FUN_1417d1cc0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_asArray(FUN_1417d1cc0_Struct* self)
{
    int index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(base + 0x10);
    void* entry = *reinterpret_cast<void**>(table + (static_cast<int64_t>(index) * 2) * 8 + 8);
    uint32_t arg = self->unk18;
    void** vtable = *reinterpret_cast<void***>(entry);
    typedef void (*Func)(void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x17]);
    func(entry, arg);
}
}   // namespace f4m_1417d1cc0

// @f4 0x1417d1cf0
// VecArrayImplementation::asArray   hkdataobjectdict.cpp:2018
namespace f4m_1417d1d00 {
extern "C" int hkTypeManager_Type_getTupleSize(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(uint32_t);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" uint8_t DAT_142dc8918[];

struct Cls_1417d1d00 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    void* unk28;
};

struct Tls_1417d1d00 {
    uint8_t unk00[0x58];
    void* unk58;
};

struct Alloc_1417d1d00 {
    void** vtbl;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void* VecArrayImplementation_asArray(Cls_1417d1d00* self, int count)
{
    void* owner = self->unk28;
    int stride = hkTypeManager_Type_getTupleSize(owner);
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Tls_1417d1d00* t = static_cast<Tls_1417d1d00*>(tls);
    void* obj = t->unk58;
    void** vtbl = *reinterpret_cast<void***>(obj);
    Alloc_1417d1d00* mem = static_cast<Alloc_1417d1d00*>(
        reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0x28));
    if (mem != nullptr) {
        int total = stride * count;
        void* end = reinterpret_cast<uint8_t*>(self->unk10) + static_cast<int64_t>(total) * 4;
        void* src = self->unk20;
        mem->unk08 = 0xffff0000U;
        mem->unk0c = 0;
        mem->vtbl = reinterpret_cast<void**>(DAT_142dc8918);
        mem->unk10 = src;
        mem->unk18 = end;
        mem->unk20 = static_cast<uint32_t>(stride);
        return mem;
    }
    return nullptr;
}
}   // namespace f4m_1417d1d00

// @f4 0x1417d1d90
// ArrayOfTuplesImplementation::View::asArray   hkdataobjectdict.cpp:1741
namespace f4m_1417d1da0 {
class Target_1417d1da0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void* Slot23(int index);
};

struct Owner_1417d1da0 {
    char unk00[0x18];
    Target_1417d1da0* target;  // 18
};

struct View_1417d1da0 {
    void* unk00;            // 00
    void* unk08;            // 08
    Owner_1417d1da0* owner; // 10
    int base;               // 18
};

// src: reasoned; slot 23 of the owner's target with the index offset by this view's base. Name unknown.
void* ArrayOfTuplesImplementation_View_asArray(const View_1417d1da0* view, int index)
{
    return view->owner->target->Slot23(index + view->base);
}
}   // namespace f4m_1417d1da0

// @f4 0x1417d1db0
// hkDataArrayImpl::asArray   hkdataobjectimpl.h:140
namespace f4m_1417d1dc0 {
class hkDataArrayImpl
{
public:
    virtual hkDataArrayImpl* asArray(int index) const;
};

// src: PC_PDB_2019 0x1417d1dc0
hkDataArrayImpl* hkDataArrayImpl::asArray(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d1dc0

// @f4 0x1417d1dc0
// hkDataObjectDict::asArray   hkdataobjectdict.cpp:1058
namespace f4m_1417d1dd0 {
struct SearchResult_1417d1dd0 {
    uint64_t unk00;    
    int32_t index;     
};

struct Entry_1417d1dd0 {
    uint64_t unk00;    
    void* unk08;       
};

struct Container_1417d1dd0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    Entry_1417d1dd0* entries;  
};

void hkDataObjectDict_readAccess(Container_1417d1dd0* self, SearchResult_1417d1dd0* result, void* arg, uint32_t count);

void* hkDataObjectDict_asArray(Container_1417d1dd0* self, void* arg)
{
    SearchResult_1417d1dd0 result;
    hkDataObjectDict_readAccess(self, &result, arg, 8);
    return self->entries[result.index].unk08;
}
}   // namespace f4m_1417d1dd0

// @f4 0x1417d1e00
// StructArrayImplementation::Object::asHalf   hkdataobjectdict.cpp:2497
namespace f4m_1417d1e10 {
struct Value {
    Value(const Value& other);

    uint64_t data[2];
};

class Source {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual Value GetValue(uint32_t key);
};

struct SourceEntry {
    uint64_t unk00;
    Source* source;
};

struct SourceList {
    int32_t StructArrayImplementation_findOrAdd(void* id);

    uint8_t unk00[0x10];
    SourceEntry* entries;
};

struct SourceRef {
    Value StructArrayImplementation_Object_asHalf(void* id);

    uint8_t unk00[0x10];
    SourceList* list;
    uint32_t key;
};

// Reads the value from the source registered for id.
Value SourceRef::StructArrayImplementation_Object_asHalf(void* id) {
    int32_t index = list->StructArrayImplementation_findOrAdd(id);
    return list->entries[index].source->GetValue(key);
}
}   // namespace f4m_1417d1e10

// @f4 0x1417d1e50
// VariableIntArrayImplementation::asHalf   hkdataobjectdict.cpp:1484
namespace f4m_1417d1e60 {
// src: reasoned; a 4-byte entry whose first 16 bits are returned
struct Entry_1417d1e60 {
    unsigned short id;    // 00
    unsigned short unk02; // 02
};

struct Table_1417d1e60 {
    char unk00[0x20];
    Entry_1417d1e60* entries;  // 20
};

// src: reasoned; writes entry i's id to *result and returns result. Name unknown.
unsigned short* VariableIntArrayImplementation_asHalf(const Table_1417d1e60* table, unsigned short* result, int i)
{
    *result = table->entries[i].id;
    return result;
}
}   // namespace f4m_1417d1e60

// @f4 0x1417d1e70
// hkDataArrayImpl::asHalf   hkdataobjectimpl.h:142
namespace f4m_1417d1e80 {
// hkDataArrayImpl::asHalf, from the PDB 1.10.155 symbol.

class hkHalf
{
public:
    hkHalf() {}
    uint16_t m_value;
};

class hkDataArrayImpl
{
public:
    hkHalf* asHalf(hkHalf* dst);
};

hkHalf* hkDataArrayImpl::asHalf(hkHalf* dst)
{
    hkHalf value;
    *dst = value;
    return dst;
}
}   // namespace f4m_1417d1e80

// @f4 0x1417d1e80
// ByteArrayImplementation::asInt64   hkdataobjectdict.cpp:1623
namespace f4m_1417d1e90 {
uint32_t ByteArrayImplementation_asInt64(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_1417d1e90

// @f4 0x1417d1ec0
// ArrayOfTuplesImplementation::View::asInt64   hkdataobjectdict.cpp:1739
namespace f4m_1417d1ed0 {
// src: reasoned; the object the view forwards to
class Target_1417d1ed0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Owner_1417d1ed0 {
    char unk00[0x18];
    Target_1417d1ed0* target;  // 18
};

struct View_1417d1ed0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d1ed0* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 19 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt64(const View_1417d1ed0* view, int index)
{
    return view->owner->target->Slot19(index + view->base);
}
}   // namespace f4m_1417d1ed0

// @f4 0x1417d1ee0
// hkDataArrayImpl::asInt64   hkdataobjectimpl.h:138
namespace f4m_1417d1ef0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual __int64 asInt64(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1ef0
__int64 hkDataArrayImpl::asInt64(int index) const
{
    return 0;
}
}   // namespace f4m_1417d1ef0

// @f4 0x1417d1ef0
// ByteArrayImplementation::asInt   hkdataobjectdict.cpp:1622
namespace f4m_1417d1f00 {
uint32_t ByteArrayImplementation_asInt(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_1417d1f00

// @f4 0x1417d1f00
// StructArrayImplementation::Object::asInt   hkdataobjectdict.cpp:2495
namespace f4m_1417d1f10 {
class Target_1417d1f10 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Entry_1417d1f10 {
    void* unk00;            // 00
    Target_1417d1f10* target;      // 08
};

struct Inner_1417d1f10 {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry_1417d1f10* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View_1417d1f10 {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner_1417d1f10* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 19 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asInt(const View_1417d1f10* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot19(view->index);
}
}   // namespace f4m_1417d1f10

// @f4 0x1417d1f70
// ArrayOfTuplesImplementation::View::asInt   hkdataobjectdict.cpp:1738
namespace f4m_1417d1f80 {
// src: reasoned; the object the view forwards to
class Target_1417d1f80 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void* Slot17(int index);
};

struct Owner_1417d1f80 {
    char unk00[0x18];
    Target_1417d1f80* target;  // 18
};

struct View_1417d1f80 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d1f80* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 17 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt(const View_1417d1f80* view, int index)
{
    return view->owner->target->Slot17(index + view->base);
}
}   // namespace f4m_1417d1f80

// @f4 0x1417d1f90
// hkDataArrayImpl::asInt   hkdataobjectimpl.h:137
namespace f4m_1417d1fa0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual int asInt(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1fa0
int hkDataArrayImpl::asInt(int index) const
{
    return 0;
}
}   // namespace f4m_1417d1fa0

// @f4 0x1417d1fa0
// hkDataObjectDict::asInt   hkdataobjectdict.cpp:1072
namespace f4m_1417d1fb0 {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4
    };

    struct Type
    {
        SubType m_subType;
    };
};

struct _hkDataObject_MemberHandle
{
    const char* m_name;
    const char* m_description;
    const hkTypeManager::Type* m_type;
    const void* m_defaultValue;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataClassDict;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d1fb0
hkInt64 hkDataObjectDict::asInt(const _hkDataObject_MemberHandle* handle)
{
    const MemberAccess access = _readAccess(handle, hkTypeManager::SUB_TYPE_VOID);
    const hkInt64& integer = m_members[access.m_index].m_int;
    switch (access.m_member->m_type->m_subType) {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return integer;
    default:
        return 0;
    }
}
}   // namespace f4m_1417d1fb0

// @f4 0x1417d1ff0
// StructArrayImplementation::Object::asObject   hkdataobjectdict.cpp:2501
namespace f4m_1417d2000 {
class Target_1417d2000 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Entry_1417d2000 {
    void* unk00;            // 00
    Target_1417d2000* target;      // 08
};

struct Inner_1417d2000 {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry_1417d2000* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View_1417d2000 {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner_1417d2000* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 21 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asObject(const View_1417d2000* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot21(view->index);
}
}   // namespace f4m_1417d2000

// @f4 0x1417d2030
// PointerArrayImplementation::asObject   hkdataobjectdict.cpp:2089
namespace f4m_1417d2040 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d2040 {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* PointerArrayImplementation_asObject(const Array_1417d2040* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d2040

// @f4 0x1417d2040
// StructArrayImplementation::asObject   hkdataobjectdict.cpp:2617
namespace f4m_1417d2050 {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0000) {}
    virtual ~hkReferencedObject() {}
    uint32_t m_memSizeAndRefCount;   // 08 (low 16: reference count, high 16: memory size)
    int m_externalCount;             // 0c (hkDataObjectImpl's count, packed into the base's tail)
};
class hkDataObjectImpl : public hkReferencedObject {
public:
    hkDataObjectImpl() { m_externalCount = 0; }
    virtual ~hkDataObjectImpl() {}
};
class StructArrayImplementation {
public:
    virtual hkDataObjectImpl* asObject(int i) const;
    class Object : public hkDataObjectImpl {
    public:
        static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        static void operator delete(void* p, size_t nbytes);
        Object(const StructArrayImplementation* impl, int index) : m_impl(impl), m_index(index) {}
        virtual ~Object();
        const StructArrayImplementation* m_impl;   // 10
        int m_index;                               // 18
    };
};

// src: PC_PDB_2019 0x1417d2050
hkDataObjectImpl* StructArrayImplementation::asObject(int i) const {
    return new Object(this, i);
}
}   // namespace f4m_1417d2050

// @f4 0x1417d20b0
// ArrayOfTuplesImplementation::View::asObject   hkdataobjectdict.cpp:1740
namespace f4m_1417d20c0 {
// src: reasoned; the object the view forwards to
class Target_1417d20c0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Owner_1417d20c0 {
    char unk00[0x18];
    Target_1417d20c0* target;  // 18
};

struct View_1417d20c0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d20c0* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 21 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asObject(const View_1417d20c0* view, int index)
{
    return view->owner->target->Slot21(index + view->base);
}
}   // namespace f4m_1417d20c0

// @f4 0x1417d20d0
// hkDataArrayImpl::asObject   hkdataobjectimpl.h:139
namespace f4m_1417d20e0 {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
};

// The base data array holds no objects.
// src: PC_PDB_2019 0x1417d20e0
hkDataObjectImpl* hkDataArrayImpl::asObject(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d20e0

// @f4 0x1417d20e0
// hkDataObjectDict::asObject   hkdataobjectdict.cpp:1084
namespace f4m_1417d20f0 {
struct LookupResult_1417d20f0 {
    uint64_t unk00;    
    int32_t index;     
};

struct Owner_1417d20f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    void** table;      
};

void hkDataObjectDict_readAccess(Owner_1417d20f0* owner, LookupResult_1417d20f0* result, void* key, int count);

void* hkDataObjectDict_asObject(Owner_1417d20f0* owner, void* key)
{
    LookupResult_1417d20f0 result;
    hkDataObjectDict_readAccess(owner, &result, key, 6);
    int64_t index = result.index;
    return owner->table[index * 2 + 1];
}
}   // namespace f4m_1417d20f0

// @f4 0x1417d2120
// StructArrayImplementation::Object::asReal   hkdataobjectdict.cpp:2496
namespace f4m_1417d2130 {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[15])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t StructArrayImplementation_findOrAdd(StructArray* array, const PropertyName& name);

void StructArrayImplementation_Object_asReal(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace f4m_1417d2130

// @f4 0x1417d2160
// RealArrayImplementation::asReal   hkdataobjectdict.cpp:1905
namespace f4m_1417d2170 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d2170 {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; float element i. Name unknown.
float RealArrayImplementation_asReal(const Array_1417d2170* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d2170

// @f4 0x1417d2170
// RealArrayView::asReal   hkdataobjectdict.cpp:1938
namespace f4m_1417d2180 {
// src: reasoned layout: an element array at +0x18
struct Array_1417d2180 {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; float element i. Name unknown.
float RealArrayView_asReal(const Array_1417d2180* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d2180

// @f4 0x1417d2180
// ArrayOfTuplesImplementation::View::asReal   hkdataobjectdict.cpp:1737
namespace f4m_1417d2190 {
struct IndexedStore;


struct IndexedStoreDispatch
{
    void (*otherOperations[15])();
    void (*SelectEntry)(IndexedStore* store, uint32_t index);
};

struct IndexedStore
{
    const IndexedStoreDispatch* dispatch;
};

struct StoreBinding
{
    void* owner;
    void* source;
    void* runtime;
    IndexedStore* store;
};

struct StoreRange
{
    void* owner;
    void* descriptor;
    StoreBinding* binding;
    uint32_t firstIndex;
};

void ArrayOfTuplesImplementation_View_asReal(StoreRange* range, uint32_t index)
{
    StoreBinding* binding = range->binding;
    index += range->firstIndex;
    IndexedStore* store = binding->store;
    return store->dispatch->SelectEntry(store, index);
}
}   // namespace f4m_1417d2190

// @f4 0x1417d21a0
// hkDataArrayImpl::asReal   hkdataobjectimpl.h:136
namespace f4m_1417d21b0 {
// src: PC_PDB_2019 0x1417d21b0  hkDataArrayImpl::asReal
struct hkDataArrayImpl
{
    void** vtbl;              // 0x00
    float asReal(int index) const;
};

float hkDataArrayImpl::asReal(int index) const
{
    return 0.0f;
}
}   // namespace f4m_1417d21b0

// @f4 0x1417d21b0
// hkDataObjectDict::asReal   hkdataobjectdict.cpp:1099
namespace f4m_1417d21c0 {
struct LookupResult_1417d20f0;
struct Owner_1417d20f0;

struct MatchResult_1417d21c0 {
    uint64_t unk00;    
    int32_t index;     
    uint32_t unk0c;    
};

struct Element_1417d21c0 {
    uint64_t unk00;    
    float value;       
    uint32_t unk0c;    
};

struct Object_1417d21c0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    Element_1417d21c0* elements;    
};
void hkDataObjectDict_readAccess(Owner_1417d20f0*,LookupResult_1417d20f0*,void*,int);

float hkDataObjectDict_asReal(Object_1417d21c0* self, void* arg)
{
    MatchResult_1417d21c0 result;
    hkDataObjectDict_readAccess((Owner_1417d20f0*)self, (LookupResult_1417d20f0*)&result, arg, 3);
    int64_t index = result.index;
    return self->elements[index].value;
}
}   // namespace f4m_1417d21c0

// @f4 0x1417d21f0
// ArrayArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:2185
namespace f4m_1417d2200 {
// A four-byte result returned through memory.
struct Result_1417d2200
{
    Result_1417d2200(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2200
{
    Result_1417d2200 ArrayArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result_1417d2200 Object_1417d2200::ArrayArrayImplementation_asStridedBasicArray()
{
    return Result_1417d2200(1);
}
}   // namespace f4m_1417d2200

// @f4 0x1417d2200
// ArrayOfTuplesImplementation::asStridedBasicArray   hkdataobjectdict.cpp:1891
namespace f4m_1417d2210 {
// A four-byte result returned through memory.
struct Result_1417d2210
{
    Result_1417d2210(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2210
{
    Result_1417d2210 ArrayOfTuplesImplementation_asStridedBasicArray();
};

// Always returns 1.
Result_1417d2210 Object_1417d2210::ArrayOfTuplesImplementation_asStridedBasicArray()
{
    return Result_1417d2210(1);
}
}   // namespace f4m_1417d2210

// @f4 0x1417d2210
// ByteArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:1628
namespace f4m_1417d2220 {
struct Arg2;
struct Object;
struct Arg1;

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};



Arg1* ByteArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = 4;
	unsigned int v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u10 = v0;
	unsigned __int64 v1 = apThis->u10;
	apArg2->u4 = 1;
	apArg2->u8 = v1;
	apArg2->u14 = 1;
	return apArg1;
}
}   // namespace f4m_1417d2220

// @f4 0x1417d2240
// CstringArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:2117
namespace f4m_1417d2250 {
// A four-byte result returned through memory.
struct Result_1417d2250
{
    Result_1417d2250(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2250
{
    Result_1417d2250 CstringArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result_1417d2250 Object_1417d2250::CstringArrayImplementation_asStridedBasicArray()
{
    return Result_1417d2250(1);
}
}   // namespace f4m_1417d2250

// @f4 0x1417d2250
// PointerArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:2098
namespace f4m_1417d2260 {
// A four-byte result returned through memory.
struct Result_1417d2260
{
    Result_1417d2260(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2260
{
    Result_1417d2260 PointerArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result_1417d2260 Object_1417d2260::PointerArrayImplementation_asStridedBasicArray()
{
    return Result_1417d2260(1);
}
}   // namespace f4m_1417d2260

// @f4 0x1417d2260
// RealArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:1909
namespace f4m_1417d2270 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};



Arg1* RealArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u18;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u0 = 0xb;
	apArg2->u4 = 1;
	return apArg1;
}
}   // namespace f4m_1417d2270

// @f4 0x1417d2290
// RealArrayView::asStridedBasicArray   hkdataobjectdict.cpp:1953
namespace f4m_1417d22a0 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};



Arg1* RealArrayView_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u20;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u4 = 1;
	apArg2->u0 = 0xb;
	return apArg1;
}
}   // namespace f4m_1417d22a0

// @f4 0x1417d22c0
// StructArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:2319
namespace f4m_1417d22d0 {
// A four-byte result returned through memory.
struct Result_1417d22d0
{
    Result_1417d22d0(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d22d0
{
    Result_1417d22d0 StructArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result_1417d22d0 Object_1417d22d0::StructArrayImplementation_asStridedBasicArray()
{
    return Result_1417d22d0(1);
}
}   // namespace f4m_1417d22d0

// @f4 0x1417d22d0
// VariableIntArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:1389
namespace f4m_1417d22e0 {
struct Source_1417d22e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint32_t unk38;
};

struct Result_1417d22e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t value;
    uint32_t unk10;
    uint32_t unk14;
};

Result_1417d22e0* VariableIntArrayImplementation_asStridedBasicArray(Source_1417d22e0* source, Result_1417d22e0* out, Result_1417d22e0* result)
{
    if (source->unk18 == 0) {
        result->unk00 = 7;
        result->unk10 = source->unk28;
        result->value = source->unk20;
        result->unk14 = 4;
    } else {
        result->unk00 = 9;
        result->unk10 = source->unk38;
        result->value = source->unk30;
        result->unk14 = 8;
    }
    result->unk04 = 1;
    out->unk00 = 0;
    return out;
}
}   // namespace f4m_1417d22e0

// @f4 0x1417d2330
// VecArrayImplementation::asStridedBasicArray   hkdataobjectdict.cpp:2047
namespace f4m_1417d2340 {
struct Source_FUN_1417d2340 {
    void* field00;
    void* field08;
    void* data10;
    int32_t total18;
    uint32_t field1c;
    void* field20;
    void* group28;
};

struct Info_FUN_1417d2340 {
    uint32_t kind00;
    uint32_t count04;
    void* data08;
    uint32_t perItem10;
    uint32_t bytes14;
};

int32_t hkTypeManager_Type_getTupleSize(void* group) throw();

uint32_t* VecArrayImplementation_asStridedBasicArray(Source_FUN_1417d2340* self, uint32_t* result, Info_FUN_1417d2340* info)
{
    info->data08 = self->data10;
    int32_t total = self->total18;
    info->perItem10 = total / hkTypeManager_Type_getTupleSize(self->group28);
    info->bytes14 = hkTypeManager_Type_getTupleSize(self->group28) << 2;
    info->kind00 = 0xb;
    info->count04 = hkTypeManager_Type_getTupleSize(self->group28);
    *result = 0;
    return result;
}
}   // namespace f4m_1417d2340

// @f4 0x1417d23b0
// ArrayOfTuplesImplementation::View::asStridedBasicArray   hkdataobjectdict.cpp:1730
namespace f4m_1417d23c0 {
// A four-byte result returned through memory.
struct Result_1417d23c0
{
    Result_1417d23c0(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d23c0
{
    Result_1417d23c0 ArrayOfTuplesImplementation_View_asStridedBasicArray();
};

// Always returns 1.
Result_1417d23c0 Object_1417d23c0::ArrayOfTuplesImplementation_View_asStridedBasicArray()
{
    return Result_1417d23c0(1);
}
}   // namespace f4m_1417d23c0

// @f4 0x1417d23c0
// CstringArrayImplementation::asString   hkdataobjectdict.cpp:2111
namespace f4m_1417d23d0 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d23d0 {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* CstringArrayImplementation_asString(const Array_1417d23d0* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d23d0

// @f4 0x1417d23d0
// StructArrayImplementation::Object::asString   hkdataobjectdict.cpp:2493
namespace f4m_1417d23e0 {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[13])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t StructArrayImplementation_findOrAdd(StructArray* array, const PropertyName& name);

void StructArrayImplementation_Object_asString(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace f4m_1417d23e0

// @f4 0x1417d2410
// ArrayOfTuplesImplementation::View::asString   hkdataobjectdict.cpp:1736
namespace f4m_1417d2420 {
// A tuple-access interface.  src: RTTI (ArrayOfTuplesImplementation vtable)
struct TupleAccess {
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
    virtual void unk60();
    virtual void GetTuple(int index);
};

// Holds the tuple-access interface.  src: reasoned layout (tuple array implementation)
struct TupleAccessHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    TupleAccess* access;
};

struct ArrayOfTuplesImplementation {
    // A bounded view over the tuple array.  src: RTTI (??_7View@ArrayOfTuplesImplementation@@6B@)
    struct View {
        void* vtable;
        void* unk08;
        TupleAccessHolder* holder;
        int firstIndex;

        void GetTuple(int index);
    };
};

// Forwards a tuple lookup to the underlying array, shifted by the view's start.
// src: RTTI (View vtable slot 13), reasoned name from the forwarded tuple index.
void ArrayOfTuplesImplementation::View::GetTuple(int index)
{
    holder->access->GetTuple(index + firstIndex);
}
}   // namespace f4m_1417d2420

// @f4 0x1417d2430
// hkDataArrayImpl::asString   hkdataobjectimpl.h:135
namespace f4m_1417d2440 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const char* asString(int index) const;
};

// The base data array holds no strings.
// src: PC_PDB_2019 0x1417d2440
const char* hkDataArrayImpl::asString(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d2440

// @f4 0x1417d2440
// hkDataObjectDict::asString   hkdataobjectdict.cpp:1065
namespace f4m_1417d2450 {
struct Result_1417d2450 {
    uint64_t unk00;       
    int32_t index;        
};

struct Owner_1417d2450 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t* entries;    
};

void hkDataObjectDict_readAccess(Owner_1417d2450* self, Result_1417d2450* result, void* arg, int count);

uint64_t hkDataObjectDict_asString(Owner_1417d2450* self, void* arg)
{
    Result_1417d2450 result;
    hkDataObjectDict_readAccess(self, &result, arg, 5);
    int64_t index = result.index;
    uint64_t* entries = self->entries;
    return entries[index * 2 + 1];
}
}   // namespace f4m_1417d2450

// @f4 0x1417d2480
// StructArrayImplementation::Object::asVec   hkdataobjectdict.cpp:2482
namespace f4m_1417d2490 {
class Target_1417d2490 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* Slot11(int index);
};

struct Entry_1417d2490 {
    void* unk00;            // 00
    Target_1417d2490* target;      // 08
};

struct Inner_1417d2490 {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry_1417d2490* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct View_1417d2490 {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner_1417d2490* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 11 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asVec(const View_1417d2490* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->Slot11(view->index);
}
}   // namespace f4m_1417d2490

// @f4 0x1417d24c0
// VecArrayImplementation::asVec   hkdataobjectdict.cpp:1988
namespace f4m_1417d24d0 {
int hkTypeManager_Type_getTupleSize(void* layout);

// Vector array: element data at 0x10, layout description at 0x28.
struct VecArrayImplementation
{
    virtual void Unk00();
    void* unk08;
    float* data;    // 0x10
    void* unk18;
    void* unk20;
    void* layout;   // 0x28

    float* VecArrayImplementation_asVec(int index);
};

// Returns the first component of the vector at index.
float* VecArrayImplementation::VecArrayImplementation_asVec(int index)
{
    return &data[hkTypeManager_Type_getTupleSize(layout) * index];
}
}   // namespace f4m_1417d24d0

// @f4 0x1417d2500
// ArrayOfTuplesImplementation::View::asVec   hkdataobjectdict.cpp:1735
namespace f4m_1417d2510 {
// src: reasoned; the object the view forwards to
class Target_1417d2510 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* Slot11(int index);
};

struct Owner_1417d2510 {
    char unk00[0x18];
    Target_1417d2510* target;  // 18
};

struct View_1417d2510 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d2510* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 11 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asVec(const View_1417d2510* view, int index)
{
    return view->owner->target->Slot11(index + view->base);
}
}   // namespace f4m_1417d2510

// @f4 0x1417d2520
// hkDataArrayImpl::asVec   hkdataobjectimpl.h:134
namespace f4m_1417d2530 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const float* asVec(int index) const;
};

// The base data array holds no vectors.
// src: PC_PDB_2019 0x1417d2530
const float* hkDataArrayImpl::asVec(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d2530

// @f4 0x1417d2530
// hkDataObjectDict::asVec   hkdataobjectdict.cpp:1090
namespace f4m_1417d2540 {
// addr: 0x1417d2540
// src: reasoned; reads vector member handle from dictionary object and returns vector data pointer

struct MemberAccess_1417d2540
{
    uint64_t unk00;
    int32_t index;
    int32_t unk0C;
};

struct MemberEntry_1417d2540
{
    uint64_t unk00;
    uintptr_t value;
};

struct ObjectDict_1417d2540
{
    uint8_t unk00[0x18];
    MemberEntry_1417d2540* entries;
};

extern "C" void hkDataObjectDict_readAccess(ObjectDict_1417d2540* self, MemberAccess_1417d2540* out, const void* handle, int32_t subType);
extern "C" __declspec(noalias) const float* hkRealArrayImplementation_getReals_f(uintptr_t value, int32_t count);

const float* hkDataObjectDict_asVec(ObjectDict_1417d2540* self, const void* handle, int32_t count)
{
    MemberAccess_1417d2540 access;
    hkDataObjectDict_readAccess(self, &access, handle, 9);
    return hkRealArrayImplementation_getReals_f(self->entries[access.index].value, count);
}
}   // namespace f4m_1417d2540

// @f4 0x1417d2580
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2507
namespace f4m_1417d2590 {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);
extern "C" void hkDataArrayImpl_set(void* self, uint32_t index, void* out);

struct FUN_1417d2590_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign(FUN_1417d2590_Struct* self, void* unused, void* out)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint32_t count = self->unk18;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + (static_cast<int64_t>(index) * 2) * 8 + 8);
    hkDataArrayImpl_set(entry, count, out);
}
}   // namespace f4m_1417d2590

// @f4 0x1417d25d0
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2549
namespace f4m_1417d25e0 {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct FUN_1417d25e0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_2(FUN_1417d25e0_Struct* self, int32_t unused, int8_t flag)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    int64_t idx = static_cast<int64_t>(index);
    void* obj = *reinterpret_cast<void**>(table + (idx * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, int32_t, int32_t);
    Func func = reinterpret_cast<Func>(vtable[0x90 / 8]);
    func(obj, self->unk18, flag);
}
}   // namespace f4m_1417d25e0

// @f4 0x1417d2620
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2555
namespace f4m_1417d2630 {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct Cls_1417d2630 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint32_t unk18;
};

extern "C" void StructArrayImplementation_Object_assign_3(Cls_1417d2630* self, uint32_t a2, int16_t a3)
{
    int idx = StructArrayImplementation_findOrAdd(self->ptr10);
    void* p = self->ptr10;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* obj = table[idx * 2 + 1];
    uint32_t edx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(obj);
    void (*fn)(void*, uint32_t, int) = reinterpret_cast<void (*)(void*, uint32_t, int)>(vtbl[0x90 / 8]);
    fn(obj, edx, a3);
}
}   // namespace f4m_1417d2630

// @f4 0x1417d2670
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2561
namespace f4m_1417d2680 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_4(int64_t argument1,uint64_t argument2,uint32_t argument3)

{
  int64_t *value1;
  int value2;
  
  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);
                    
                    
  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1417d2680

// @f4 0x1417d26c0
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2531
namespace f4m_1417d26d0 {
struct Elem {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Apply(uint32_t a, float c);
};

struct Pair { void* a; Elem* e; };

struct Inner {
    char pad[0x10];
    Pair* items;
};

int StructArrayImplementation_findOrAdd(Inner* p);

struct Outer {
    char pad[0x8];
    Inner* inner;
    uint32_t value;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void StructArrayImplementation_Object_assign_5(uint64_t unused, float x);
};

void Outer::StructArrayImplementation_Object_assign_5(uint64_t unused, float x)
{
    int idx = StructArrayImplementation_findOrAdd(inner);
    inner->items[idx].e->Apply(value, x);
}
}   // namespace f4m_1417d26d0

// @f4 0x1417d2710
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2519
namespace f4m_1417d2720 {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct FUN_1417d2720_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_6(FUN_1417d2720_Struct* self, void* param_rdx, void* param_r8)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* obj = *reinterpret_cast<void**>(base + (static_cast<int64_t>(index) * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = self->unk18;
    reinterpret_cast<void(*)(void*, uint32_t, void*)>(vtable[0x18])(obj, value, param_r8);
}
}   // namespace f4m_1417d2720

// @f4 0x1417d2760
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2513
namespace f4m_1417d2770 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_7(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;
  
  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);
                    
                    
  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb0)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1417d2770

// @f4 0x1417d27b0
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2525
namespace f4m_1417d27c0 {
struct MemberValue;

// One column of a struct array: slot 14 writes the value of one element.
class MemberColumn
{
public:
    virtual ~MemberColumn();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool SetElementValue(uint32_t element, MemberValue* value);
};

// Column table entry: name key, column.
struct ColumnEntry
{
    uint64_t key;
    MemberColumn* column;  // 0x08
};

// Shared implementation of a struct array: the column table.
struct StructArrayData
{
    uint8_t unk00[0x10];
    ColumnEntry* columns;  // 0x10
};

// One element of a struct array (StructArrayImplementation::Object).
struct StructArrayObject
{
    void* vtable;
    uint64_t unk08;
    StructArrayData* array;  // 0x10
    uint32_t element;        // 0x18

    bool StructArrayImplementation_Object_assign_8(const char* name, MemberValue* value);
};

int StructArrayImplementation_findOrAdd(StructArrayData* array, const char* name);

// Sets the named member of this element.
bool StructArrayObject::StructArrayImplementation_Object_assign_8(const char* name, MemberValue* value)
{
    int column = StructArrayImplementation_findOrAdd(array, name);
    return array->columns[column].column->SetElementValue(element, value);
}
}   // namespace f4m_1417d27c0

// @f4 0x1417d2800
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2543
namespace f4m_1417d2810 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_9(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;
  
  value2 = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);
                    
                    
  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1417d2810

// @f4 0x1417d2850
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2537
namespace f4m_1417d2860 {
struct Options_1417d2860 { uint16_t value; };

class Element_1417d2860
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void Apply(uint32_t index, Options_1417d2860 options);
};

struct Slot_1417d2860 { uint64_t pad; Element_1417d2860* element; };

struct Table_1417d2860
{
    char pad[0x10];
    Slot_1417d2860* slots;      // 0x10
};

int StructArrayImplementation_findOrAdd(Table_1417d2860* table);

class Object_1417d2860
{
public:
    char pad[0x10];
    Table_1417d2860* table;     // 0x10
    uint32_t index;             // 0x18
    void StructArrayImplementation_Object_assign_10(void* unused, Options_1417d2860 options);
};

void Object_1417d2860::StructArrayImplementation_Object_assign_10(void* unused, Options_1417d2860 options)
{
    int slot = StructArrayImplementation_findOrAdd(table);
    table->slots[slot].element->Apply(index, options);
}
}   // namespace f4m_1417d2860

// @f4 0x1417d28a0
// StructArrayImplementation::Object::assign   hkdataobjectdict.cpp:2567
namespace f4m_1417d28b0 {
struct DispatchTable_1417d28b0
{
    uint8_t unk00[0x10];
    void* entries;
};

struct DispatchEntry_1417d28b0
{
    uint8_t unk00[8];
    void* object;
};

struct DispatchObjectVtbl_1417d28b0
{
    uint8_t unk00[0xa0];
    void* (*dispatch)(void* self, uint32_t value, void* arg);
};

struct DispatchObject_1417d28b0
{
    DispatchObjectVtbl_1417d28b0* vtbl;
};

struct DispatchHolder_1417d28b0
{
    uint8_t unk00[0x10];
    DispatchTable_1417d28b0* table;
    uint32_t value;
};

int StructArrayImplementation_findOrAdd(void* table, void* key);

void* StructArrayImplementation_Object_assign_11(DispatchHolder_1417d28b0* self, void* key, void* arg)
{
    int index = StructArrayImplementation_findOrAdd(self->table, key);

    DispatchEntry_1417d28b0* entries = (DispatchEntry_1417d28b0*)self->table->entries;
    DispatchObject_1417d28b0* object = (DispatchObject_1417d28b0*)entries[index].object;

    return object->vtbl->dispatch(object, self->value, arg);
}
}   // namespace f4m_1417d28b0

// @f4 0x1417d28f0
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1106
namespace f4m_1417d2900 {
// src: PC_PDB_2019 0x1417d2900

struct _hkDataObject_MemberHandle;
class hkDataObject_Value;

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subtype;                         // 0x00
    };
}

// hkDataClass::MemberDecl: declared member type lives at +0x10.
struct hkDataClass_MemberDecl
{
    void* unk00;                                   // 0x00
    void* unk08;                                   // 0x08
    hkTypeManager::Type* m_type;                   // 0x10
};

// Reference-counted base of Havok data dictionary objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { m_referenceCount++; }

    unsigned short m_externalReferenceCount;       // 0x08
    unsigned short unk0A;                          // 0x0A
    mutable int m_referenceCount;                  // 0x0C
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
};

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;                      // 0x00
    const _hkDataObject_MemberHandle* m_handle;    // 0x08
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClass_MemberDecl* m_decl;      // 0x00
        int m_offset;                              // 0x08
    };

    // Tagged-union payload stored in each member slot (Havok Union in hkDataObjectDict.cpp).
    union MemberValue
    {
        hkInt64 i;
        hkReal r;
        const char* s;
        hkDataRefCounted* rc;
    };

    struct MemberData
    {
        const _hkDataObject_MemberHandle* m_handle; // 0x00
        MemberValue m_value;                        // 0x08
    };

    // Q14: In hkDataObjectDict.cpp, _readAccess and _writeAccess are defined in the same translation unit, so the
    // compiler knows their hidden return-value buffers (&src and &dst) do not escape. Declaring them noalias here
    // preserves that intra-TU non-escape information (and drops out once all three share a unit).
    __declspec(noalias) MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    __declspec(noalias) MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);

    void* m_class;                                 // 0x10 hkRefPtr<hkDataClassDict const>
    hkArrayBase<MemberData> m_memberData;          // 0x18
    unsigned int m_createdDuringPatching;          // 0x28
};

// src: PC_PDB_2019 0x1417d2900
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value)
{
    hkDataObjectDict* srcObject = static_cast<hkDataObjectDict*>(value.m_impl);
    MemberAccess src = srcObject->_readAccess(value.m_handle, hkTypeManager::SUB_TYPE_VOID);
    MemberAccess dst = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    // Q14: Reading the source union value before the type pointers keeps it in rax while the member decls use rcx.
    MemberValue srcValue = srcObject->m_memberData[src.m_offset].m_value;
    hkTypeManager::Type* srcType = src.m_decl->m_type;
    hkTypeManager::Type* dstType = dst.m_decl->m_type;

    if (srcType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || srcType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
    {
        if (dstType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || dstType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
        {
            if (srcValue.rc)
            {
                srcValue.rc->addReference();
            }
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_POINTER && dstType->m_subtype == hkTypeManager::SUB_TYPE_POINTER)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_CLASS && srcType == dstType)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }

    m_memberData[dst.m_offset].m_value = srcObject->m_memberData[src.m_offset].m_value;
}
}   // namespace f4m_1417d2900

// @f4 0x1417d29c0
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1249
namespace f4m_1417d29d0 {
// src: PC_PDB_2019 0x1417d29d0

struct _hkDataObject_MemberHandle;
struct hkDataClassDict;

namespace hkTypeManager
{
	enum SubType
	{
		SUB_TYPE_INVALID = 0,
	};
}

class hkDataObjectImpl
{
public:
	virtual ~hkDataObjectImpl();
	void* m_impl;
};

template <typename T>
class hkRefPtr
{
public:
	T* m_p;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		void* m_member;
		uint64_t m_value;
	};

	struct MemberAccess
	{
		_hkDataObject_MemberHandle* m_handle;
		int m_index;
		int _pad;
	};

	hkRefPtr<const hkDataClassDict> m_class;      // +0x10
	MemberData* m_memberData;                       // +0x18
	int m_memberDataSize;                           // +0x20
	int m_memberDataCapacity;                       // +0x24
	uint32_t m_createdDuringPatching;               // +0x28
	uint32_t _pad2c;                                // +0x2C

	virtual void assign(const _hkDataObject_MemberHandle* handle, int valueIn);
	MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, int valueIn)
{
	MemberAccess mem = _writeAccess(handle, (hkTypeManager::SubType)1);
	int subType = *(int*)(*(uintptr_t*)((char*)mem.m_handle + 0x10));
	MemberData* data = &m_memberData[mem.m_index];
	switch (subType)
	{
	case 2:
	case 4:
		data->m_value = (int64_t)valueIn;
		break;
	case 3:
		*(float*)&data->m_value = (float)valueIn;
		break;
	}
}
}   // namespace f4m_1417d29d0

// @f4 0x1417d2a30
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1192
namespace f4m_1417d2a40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkTypeManager {
enum SubType {
    TYPE_FLOAT = 3
};
}

struct _hkDataObject_MemberHandle;

struct Entry {
    uint64_t unknown000;
    float value;
};

class hkDataObjectDict {
public:
    struct MemberAccess {
        uint8_t unknown000[0x8];
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

    uint8_t unknown000[0x18];
    Entry* unknown018;

    void assign(const _hkDataObject_MemberHandle* handle, float value);
};

void hkDataObjectDict_assign(hkDataObjectDict* object, const _hkDataObject_MemberHandle* handle, float value)
{
    hkDataObjectDict::MemberAccess access = object->_writeAccess(handle, hkTypeManager::TYPE_FLOAT);
    object->unknown018[access.index].value = value;
}
}   // namespace f4m_1417d2a40

// @f4 0x1417d2a80
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1160
namespace f4m_1417d2a90 {
struct hkTypeManager {
    enum SubType { SUB_TYPE_ARRAY = 1 };
    struct Type {
        int m_subType;
        hkBool isEqual(const Type* other) const;
    };
};
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* t);   // hkTypeManager::Type::getTypeName (not in the symbol map)

struct hkDataRefCounted {
    virtual void dtor0();
    virtual const hkTypeManager::Type* getType();
    int pad;
    int m_refCount;
    void addReference() { ++m_refCount; }
};
struct hkDataArrayImpl : hkDataRefCounted {};
struct _hkDataObject_MemberHandle;

struct MemberInfo { void* a; const hkTypeManager::Type* type; };
struct MemberEntry { void* a; void* b; MemberInfo* info; };

struct hkDataObjectImpl { virtual void v0(); char pad[8]; };

struct hkDataObjectDict : hkDataObjectImpl {
    struct MemberAccess { MemberEntry* entry; int index; };
    struct MemberData { void* name; hkDataRefCounted* value; };
    void* m_class;
    MemberData* m_memberData;
    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType st);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
};

// src: PC_PDB_2019 0x1417d2a90
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value)
{
    value->addReference();
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_ARRAY);
    const hkTypeManager::Type* vt = value->getType();
    const hkTypeManager::Type* mt = mem.entry->info->type;
    if (mt->isEqual(vt))
    {
        m_memberData[mem.index].value = value;
    }
    else if (mt->m_subType == 6 && hkTypeManager_Type_getTypeName(mt) == 0 && vt->m_subType == 6)
    {
        m_memberData[mem.index].value = value;
    }
}
}   // namespace f4m_1417d2a90

// @f4 0x1417d2b20
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1150
namespace f4m_1417d2b30 {
struct RefCounter_1417d2b30
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t count;      
};

struct MatchResult_1417d2b30
{
    uint64_t unk00;      
    int32_t index;       
};

struct Owner_1417d2b30
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** entries;      
};

void hkDataObjectDict_writeAccess(Owner_1417d2b30* self, MatchResult_1417d2b30* result, void* value, int mode);

void hkDataObjectDict_assign_2(Owner_1417d2b30* self, void* value, RefCounter_1417d2b30* counted)
{
    if (counted != 0)
        ++counted->count;

    MatchResult_1417d2b30 result;
    hkDataObjectDict_writeAccess(self, &result, value, 6);

    int index = result.index;
    self->entries[index * 2 + 1] = counted;
}
}   // namespace f4m_1417d2b30

// @f4 0x1417d2ca0
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1198
namespace f4m_1417d2cb0 {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_REAL = 3
    };
};

struct _hkDataObject_MemberHandle;
class hkDataClassDict;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d2cb0
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkHalf value)
{
    const MemberAccess access = _writeAccess(handle, hkTypeManager::SUB_TYPE_REAL);
    hkReal real;
    value.store(&real);
    m_members[access.m_index].m_real = real;
}
}   // namespace f4m_1417d2cb0

// @f4 0x1417d2cf0
// hkDataObjectDict::assign   hkdataobjectdict.cpp:1230
namespace f4m_1417d2d00 {
struct MatchResult_1417d2b30;
struct Owner_1417d2b30;

struct TypeInfo_1417d2d00
{
    int32_t type;                       
};

struct Node_1417d2d00
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    TypeInfo_1417d2d00* typeInfo;       
};

struct LookupResult_1417d2d00
{
    Node_1417d2d00* node;               
    int32_t index;                      
};

struct Object_1417d2d00
{
    uint64_t unk00;                     
    uint64_t value;                     
};

struct Owner_1417d2d00
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Object_1417d2d00* entries;           
};
void hkDataObjectDict_writeAccess(Owner_1417d2b30*,MatchResult_1417d2b30*,void*,int);

void hkDataObjectDict_assign_3(Owner_1417d2d00* owner, void* arg, int64_t value)
{
    LookupResult_1417d2d00 result;
    hkDataObjectDict_writeAccess((Owner_1417d2b30*)owner, (MatchResult_1417d2b30*)&result, arg, 1);

    int32_t type = result.node->typeInfo->type;
    Object_1417d2d00* entry = &owner->entries[result.index];

    switch (type)
    {
    case 2:
    case 4:
        entry->value = (uint64_t)value;
        break;
    case 3:
        *(float*)&entry->value = (float)value;
        break;
    }
}
}   // namespace f4m_1417d2d00

// @f4 0x1417d2d80
// BasicArrayImplementation<unsigned char>::clear   hkdataobjectdict.cpp:1306
namespace f4m_1417d2d90 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_clear(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2d90

// @f4 0x1417d2d90
// BasicArrayImplementation<float>::clear   hkdataobjectdict.cpp:1306
namespace f4m_1417d2da0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_clear_2(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2da0

// @f4 0x1417d2da0
// BasicArrayImplementation<char *>::clear   hkdataobjectdict.cpp:1306
namespace f4m_1417d2db0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_clear_3(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2db0

// @f4 0x1417d2db0
// BasicArrayImplementation<hkDataArrayImpl *>::clear   hkdataobjectdict.cpp:1306
namespace f4m_1417d2dc0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_clear_4(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2dc0

// @f4 0x1417d2dc0
// BasicArrayImplementation<hkDataObjectImpl *>::clear   hkdataobjectdict.cpp:1306
namespace f4m_1417d2dd0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_clear_5(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2dd0

// @f4 0x1417d2dd0
// hkArrayBase<hkDataClassDict::Enum *>::clear   hkarray.inl:90
namespace f4m_1417d2de0 {
// src: REASONED sets the field to the observed constant.
void hkArrayBase_clear(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1417d2de0

// @f4 0x1417d2de0
// hkArrayBase<hkDataArrayImpl *>::clear   hkarray.inl:90
namespace f4m_1417d2df0 {
struct Object_1417d2df0
{
    void hkArrayBase_clear_2();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object_1417d2df0::hkArrayBase_clear_2()
{
    value = 0;
}
}   // namespace f4m_1417d2df0

// @f4 0x1417d2df0
// hkArrayBase<hkDataClassDict *>::clear   hkarray.inl:90
namespace f4m_1417d2e00 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0_1417d2e00(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1417d2e00

// @f4 0x1417d2e00
// hkArrayBase<hkDataObjectDict *>::clear   hkarray.inl:90
namespace f4m_1417d2e10 {
// hkArrayBase_clear_3: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e10 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_3();
};

void Object_1417d2e10::hkArrayBase_clear_3()
{
    value = 0;
}
}   // namespace f4m_1417d2e10

// @f4 0x1417d2e10
// hkArrayBase<hkDataObjectImpl *>::clear   hkarray.inl:90
namespace f4m_1417d2e20 {
// hkArrayBase_clear_4: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e20 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_4();
};

void Object_1417d2e20::hkArrayBase_clear_4()
{
    value = 0;
}
}   // namespace f4m_1417d2e20

// @f4 0x1417d2e20
// hkArrayBase<hkDataClassDict::Enum::Item>::clear   hkarray.inl:90
namespace f4m_1417d2e30 {
// hkArrayBase_clear_5: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e30 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_5();
};

void Object_1417d2e30::hkArrayBase_clear_5()
{
    value = 0;
}
}   // namespace f4m_1417d2e30

// @f4 0x1417d2e30
// hkArrayBase<hkDataClass::Cinfo::Member>::clear   hkarray.inl:90
namespace f4m_1417d2e40 {
struct Object_1417d2e40
{
    void hkArrayBase_clear_6();

    uint64_t unk00;
    uint32_t count; // 0x08
};

// Resets the count.
void Object_1417d2e40::hkArrayBase_clear_6()
{
    count = 0;
}
}   // namespace f4m_1417d2e40

// @f4 0x1417d2e40
// hkArrayBase<StructArrayImplementation::MemberData>::clear   hkarray.inl:90
namespace f4m_1417d2e50 {
// hkArrayBase_clear_7: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e50 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_7();
};

void Object_1417d2e50::hkArrayBase_clear_7()
{
    value = 0;
}
}   // namespace f4m_1417d2e50

// @f4 0x1417d2e50
// hkArrayBase<hkDataObjectDict::MemberData>::clear   hkarray.inl:90
namespace f4m_1417d2e60 {
// hkArrayBase_clear_8: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e60 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_8();
};

void Object_1417d2e60::hkArrayBase_clear_8()
{
    value = 0;
}
}   // namespace f4m_1417d2e60

// @f4 0x1417d2e60
// hkArrayBase<hkDataClassDict::MemberInfo>::clear   hkarray.inl:90
namespace f4m_1417d2e70 {
// hkArrayBase_clear_9: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e70 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_9();
};

void Object_1417d2e70::hkArrayBase_clear_9()
{
    value = 0;
}
}   // namespace f4m_1417d2e70

// @f4 0x1417d2e70
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::clear   hkarray.inl:90
namespace f4m_1417d2e80 {
// hkArrayBase_clear_10: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e80 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_10();
};

void Object_1417d2e80::hkArrayBase_clear_10()
{
    value = 0;
}
}   // namespace f4m_1417d2e80

// @f4 0x1417d2e80
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::clear   hkarray.inl:90
namespace f4m_1417d2e90 {
// hkArrayBase_clear_11: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e90 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_11();
};

void Object_1417d2e90::hkArrayBase_clear_11()
{
    value = 0;
}
}   // namespace f4m_1417d2e90

// @f4 0x1417d2e90
// hkArrayBase<hkDataClass_MemberInfo>::clear   hkarray.inl:90
namespace f4m_1417d2ea0 {
struct Object_1417d2ea0
{
    void hkArrayBase_clear_12();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object_1417d2ea0::hkArrayBase_clear_12()
{
    value = 0;
}
}   // namespace f4m_1417d2ea0

// @f4 0x1417d2ea0
// hkArrayBase<__int64>::clear   hkarray.inl:90
namespace f4m_1417d2eb0 {
// hkArrayBase_clear_13: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2eb0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_13();
};

void Object_1417d2eb0::hkArrayBase_clear_13()
{
    value = 0;
}
}   // namespace f4m_1417d2eb0

// @f4 0x1417d2eb0
// hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator>::clear   hkpointermap.h:281
namespace f4m_1417d2ec0 {
void hkMapBase_clear();

void hkPointerMap_clear(void)
{
    hkMapBase_clear();
    return;
}
}   // namespace f4m_1417d2ec0

// @f4 0x1417d2ec0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::clear   hkserializemultimap.inl:68
namespace f4m_1417d2ed0 {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned int u20;
};
void hkMapBase_clear(void* apThis);

void hkSerializeMultiMap_clear(Object* apThis)
{
	apThis->u8 = 0;
	hkMapBase_clear(&apThis->k10);
	apThis->u20 = 0xffffffff;
}
}   // namespace f4m_1417d2ed0

// @f4 0x1417d2ef0
// ArrayArrayImplementation::clear   hkdataobjectdict.cpp:2134
namespace f4m_1417d2f00 {
struct Cls_1417d2f00 {
    uint8_t unk00[0x10];
    void** items;
    int32_t count;
};

struct RefObj_1417d2f00 {
    void** vtable;
    uint32_t unk08;
    uint32_t refCount;
};

extern "C" void ArrayArrayImplementation_clear(Cls_1417d2f00* self)
{
    int32_t i = 0;
    if (self->count <= 0) {
        return;
    }
    do {
        RefObj_1417d2f00* obj = static_cast<RefObj_1417d2f00*>(self->items[i]);
        if (obj != nullptr) {
            if (--obj->refCount == 0) {
                void** vt = obj->vtable;
                typedef void (*DtorFn)(RefObj_1417d2f00*, int);
                reinterpret_cast<DtorFn>(vt[0])(obj, 1);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace f4m_1417d2f00

// @f4 0x1417d2f50
// ArrayOfTuplesImplementation::clear   hkdataobjectdict.cpp:1820
namespace f4m_1417d2f60 {
// ArrayOfTuplesImplementation_clear: calls virtual function 2 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner_1417d2f60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1417d2f60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_1417d2f60* inner;  // 18

    void ArrayOfTuplesImplementation_clear();
};

void Object_1417d2f60::ArrayOfTuplesImplementation_clear()
{
    inner->Unk02();
}
}   // namespace f4m_1417d2f60

// @f4 0x1417d2f60
// `anonymous namespace'::InternedStringHandle::clear   hkdataobjectdict.cpp:95
namespace f4m_1417d2f70 {
// The reference word: a 16-bit count with 16 bits of flags.  src: reasoned name
union RefWord
{
    volatile long m_iWord;
    struct
    {
        unsigned short m_uCount;
        unsigned short m_uFlags;
    };
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();
    virtual void m_vfunc10();
    virtual void m_vfunc18();

    RefWord m_uRef;  // 0x08
};

// The object holding the reference.  src: reasoned name
struct RefHolder
{
    RefObject* m_pField0;  // 0x00
};

extern "C" RefObject InternedNullRefCounted_f;

// Adds one to the low 16 bits, preserving the high 16.  src: reasoned name
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// Subtracts one from the low 16 bits, preserving the high 16.  src: reasoned name
inline long DecrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
    return next;
}

// src: reasoned name — releases the held object and stores the empty sentinel.
void InternedStringHandle_clear(RefHolder* self)
{
    if (InternedNullRefCounted_f.m_uRef.m_uFlags != 0)
        IncrementRef(&InternedNullRefCounted_f.m_uRef.m_iWord);

    RefObject* target = self->m_pField0;
    if (target && target->m_uRef.m_uFlags != 0)
    {
        long next = DecrementRef(&target->m_uRef.m_iWord);
        if ((unsigned short)next == 0)
            target->m_vfunc18();
    }

    self->m_pField0 = &InternedNullRefCounted_f;
}
}   // namespace f4m_1417d2f70

// @f4 0x1417d3000
// RealArrayView::clear   hkdataobjectdict.cpp:1950
namespace f4m_1417d3010 {
class RealArrayView;

void RealArrayView_clear(RealArrayView*)
{
}
}   // namespace f4m_1417d3010

// @f4 0x1417d3010
// StructArrayImplementation::clear   hkdataobjectdict.cpp:2642
namespace f4m_1417d3020 {
struct Entry_1417d3020 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

struct EntryPair_1417d3020 {
    uint64_t unk00;
    Entry_1417d3020* entry;
};

struct Notifier_1417d3020 {
    uint64_t unk00;
    uint64_t unk08;
    EntryPair_1417d3020* entries;
    int count;
    int unk1c;
    uint64_t unk20;
    uint64_t unk28;
    int state;
};

void StructArrayImplementation_clear(Notifier_1417d3020* notifier)
{
    int i = 0;
    if (notifier->count > 0) {
        do {
            notifier->entries[i].entry->unk10();
            ++i;
        } while (i < notifier->count);
    }
    notifier->state = 0;
}
}   // namespace f4m_1417d3020

// @f4 0x1417d3090
// VariableIntArrayImplementation::clear   hkdataobjectdict.cpp:1360
namespace f4m_1417d30a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


void VariableIntArrayImplementation_clear(Object* apArg1)
{
    Object2* value = apArg1->m10;
    apArg1->m28 = 0;
    Object3* value3 = value->m18;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m30, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m40 = 0;
}
}   // namespace f4m_1417d30a0

// @f4 0x1417d30f0
// VecArrayImplementation::clear   hkdataobjectdict.cpp:2009
namespace f4m_1417d3100 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void VecArrayImplementation_clear(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d3100

// @f4 0x1417d3100
// ArrayOfTuplesImplementation::View::clear   hkdataobjectdict.cpp:1687
namespace f4m_1417d3110 {
// The inner object only needs the virtual slot at +0x10.  src: reasoned name
struct Target
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void* Call();   // vtable +0x10
};

struct Middle { unsigned char pad18[0x18]; Target* target; };
struct Outer { unsigned char pad10[0x10]; Middle* middle; };

// Calls the target's virtual method through the two levels of indirection.
extern "C" void* ArrayOfTuplesImplementation_View_clear(Outer* self)
{
    return self->middle->target->Call();
}
}   // namespace f4m_1417d3110

// @f4 0x1417d3110
// hkDataObjectDict::clear   hkdataobjectdict.cpp:867
namespace f4m_1417d3120 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    void clear(int oindex, hkBool32 destroyStructs = false);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;
};

void hkDataObjectDict::clear(int oindex, hkBool32 destroyStructs)
{
    if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
    {
        Union& value = m_memberData[oindex].m_value;
        value.clear(minfo->m_type, destroyStructs);
    }
}
}   // namespace f4m_1417d3120

// @f4 0x1417d31a0
// hkArray<hkDataArrayImpl *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d31b0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d31b0

// @f4 0x1417d3200
// hkArray<hkDataClassDict *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d3210 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d3210

// @f4 0x1417d3260
// hkArray<hkDataObjectDict *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d3270 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_3();
};

void BufferStub::hkArray_clearAndDeallocate_3()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d3270

// @f4 0x1417d32c0
// hkArray<hkDataObjectImpl *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d32d0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_4();
};

void BufferStub::hkArray_clearAndDeallocate_4()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d32d0

// @f4 0x1417d3320
// hkArray<hkDataClass::Cinfo::Member,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d3330 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_5(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1417d3330

// @f4 0x1417d3380
// hkArray<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d3390 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1417d3390 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1417d3390 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1417d3390 {
    Item1417d3390* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_6();
};

// hkArray::clearAndDeallocate.
void HavokArray1417d3390::hkArray_clearAndDeallocate_6()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1417d3390*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417d3390)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1417d3390

// @f4 0x1417d33e0
// hkArray<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d33f0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1417d33f0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1417d33f0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1417d33f0 {
    Item1417d33f0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_7();
};

// hkArray::clearAndDeallocate.
void HavokArray1417d33f0::hkArray_clearAndDeallocate_7()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1417d33f0*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417d33f0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1417d33f0

// @f4 0x1417d3440
// hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417d3450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_8(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417d3450

// @f4 0x1417d34a0
// `anonymous namespace'::Union::clearArray   hkdataobjectdict.cpp:115
namespace f4m_1417d34b0 {
// src: PC_PDB_2019 0x1417d34b0
// Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

void hkString_strFree(char* s);

namespace hkTypeManager {

enum SubType
{
	SUBTYPE_VOID = 0,
	SUBTYPE_BYTE,
	SUBTYPE_INT,
	SUBTYPE_REAL,
	SUBTYPE_VEC_4,
	SUBTYPE_VEC_8,
	SUBTYPE_VEC_12,
	SUBTYPE_VEC_16,
	SUBTYPE_OBJECT,
	SUBTYPE_STRUCT,
	SUBTYPE_CSTRING,
	SUBTYPE_CLASS,
	SUBTYPE_POINTER,
	SUBTYPE_TUPLE
};

struct Type
{
	int m_subType;
	Type* m_parent;
	void* m_extra;
};

}

struct DictRefObject
{
	void** vfptr;
	int memSizeAndFlags;
	int referenceCount;
};

static void releaseOne(DictRefObject* obj)
{
	if (!obj)
		return;
	if (--obj->referenceCount == 0)
	{
		typedef void (__fastcall *DtorFn)(DictRefObject*, int);
		(*(DtorFn*)obj->vfptr)(obj, 1);
	}
}

namespace {

class Union
{
public:
	static void clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs);
};

// src: PC_PDB_2019 0x1417d34b0
void Union::clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs)
{
	int subType = typeIn->m_subType;
	if ((unsigned)(subType - 8) > 1u)
	{
		switch (subType)
		{
		case 7:
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		case 6:
		{
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (destroyStructs)
					{
						typedef void (__fastcall *DestroyFn)(DictRefObject*);
						(*(DestroyFn*)((char*)obj->vfptr + 0xe0))(obj);
					}
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		}
		case 5:
			for (int i = 0; i < n; ++i)
			{
				char** slot = (char**)u + i;
				hkString_strFree(*slot);
				*slot = 0;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		releaseOne(*(DictRefObject**)u);
		*(void**)u = 0;
	}
}

}
}   // namespace f4m_1417d34b0

// @f4 0x1417d35d0
// StructArrayImplementation::Object::createdDuringPatching   hkdataobjectdict.cpp:2579
namespace f4m_1417d35e0 {
int StructArrayImplementation_Object_createdDuringPatching()
{
    return 0;
}
}   // namespace f4m_1417d35e0

// @f4 0x1417d35e0
// hkDataObjectDict::createdDuringPatching   hkdataobjectdict.cpp:779
namespace f4m_1417d35f0 {
// src: PC_PDB_2019 0x1417d35f0  virtual unsigned int hkDataObjectDict::createdDuringPatching() const
struct hkDataObjectDict_createdDuringPatching
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int hkDataObjectDict_createdDuringPatching::get() const
{
    return value;
}
}   // namespace f4m_1417d35f0

// @f4 0x1417d35f0
// StructArrayImplementation::Object::destroy   hkdataobjectdict.cpp:2478
namespace f4m_1417d3600 {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroy()
{
}
}   // namespace f4m_1417d3600

// @f4 0x1417d3600
// hkDataObjectDict::destroy   hkdataobjectdict.cpp:811
namespace f4m_1417d3610 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    inline hkMemoryAllocator& getAllocator() { return *m_class->m_world->m_allocator; }

    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;

    struct MemberAccess
    {
        MemberAccess(const MemberInfo* m, int i) : info(m), index(i) {}
        const MemberInfo* info;
        int index;
    };

    virtual void destroy();

    void clear(int oindex, hkBool32 destroyStructs = false)
    {
        if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
        {
            Union& value = m_memberData[oindex].m_value;
            value.clear(minfo->m_type, destroyStructs);
        }
    }

    MemberAccess _readAccess(MemberHandle handle, hkTypeManager::SubType subType);
    MemberAccess _writeAccess(MemberHandle handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::destroy()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        clear(i, true);
    }
    m_memberData._clearAndDeallocate(getAllocator());
}
}   // namespace f4m_1417d3610

// @f4 0x1417d36f0
// StructArrayImplementation::Object::destroyMember   hkdataobjectdict.cpp:2585
namespace f4m_1417d3700 {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroyMember()
{
}
}   // namespace f4m_1417d3700

// @f4 0x1417d3700
// hkDataObjectDict::destroyMember   hkdataobjectdict.cpp:1273
namespace f4m_1417d3710 {
struct Container_1417d4f10;

struct Inner_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint64_t unk70;                       
    uint8_t unk78;                        
};

struct Intermediate_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Inner_1417d3710* inner;               
};

struct Mid_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Intermediate_1417d3710* intermediate; 
};

struct Outer_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Mid_1417d3710* mid;                   
};
void* hkCachedHashMap_getWithDefault(Container_1417d4f10*,void*,void*);
void* hkString_strDup(void* key);
void hkCachedHashMap_insert(Container_1417d4f10*,void*,void*);
void hkDataObjectDict_removeMember(Outer_1417d3710* self, void* entry, bool flag);

void hkDataObjectDict_destroyMember(Outer_1417d3710* self, void* key)
{
    Inner_1417d3710* inner = self->mid->intermediate->inner;
    void* entry;

    if (key != 0)
    {
        entry = hkCachedHashMap_getWithDefault((Container_1417d4f10*)&inner->unk78, key, (void*)0);
        if (entry == 0)
        {
            void* created = hkString_strDup(key);
            entry = created;
            hkCachedHashMap_insert((Container_1417d4f10*)&inner->unk78, created, created);
        }
    }
    else
    {
        entry = 0;
    }

    hkDataObjectDict_removeMember(self, entry, true);
}
}   // namespace f4m_1417d3710

// @f4 0x1417d37a0
// hkArray<hkDataArrayImpl *,hkContainerTempAllocator>::expandBy   hkarray.h:352
namespace f4m_1417d37b0 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element1417d37b0
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d37b0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase1417d37b0<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray1417d37b0 : public hkArrayBase1417d37b0<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerTempAllocator_s_alloc, n); }
};

template class hkArray1417d37b0<Element1417d37b0>;
}   // namespace f4m_1417d37b0

// @f4 0x1417d3810
// hkArray<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1417d3820 {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1417d3820

// @f4 0x1417d3860
// hkArray<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1417d3870 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_2(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_1417d3870

// @f4 0x1417d38e0
// hkDataWorldDict::ObjectTracker::findTrackedClasses   hkdataobjectdict.cpp:2932
namespace f4m_1417d38f0 {
extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(__int64, __int64, __int64, int, int);
__int64 hkCachedHashMap_getIterator(__int64);
__int64 hkCachedHashMap_getNext(__int64, __int64);
__int64 hkCachedHashMap_getValue(__int64, __int64);
void hkCachedHashMap_isValid(__int64, __int64, __int64);

void hkDataWorldDict_ObjectTracker_findTrackedClasses(__int64 a0, __int64 a1)
{
    unsigned char valid;
    unsigned int cap = *(unsigned int*)((char*)a1 + 12) & (unsigned int)0x3fffffff;
    unsigned int rsrv = *(unsigned int*)((char*)a0 + 16);
    if ((int)cap < (int)rsrv) {
        unsigned int doubled = cap + cap;
        if ((int)rsrv < (int)doubled) {
            rsrv = doubled;
        }
        hkArrayUtil_reserve((__int64)&valid, (__int64)hkContainerTempAllocator_s_alloc, a1, (int)rsrv, 8);
    }
    __int64 map = a0 + 8;
    __int64 iter = hkCachedHashMap_getIterator(map);
    hkCachedHashMap_isValid(map, (__int64)&valid, iter);
    if (valid != 0) {
        do {
            __int64 value = hkCachedHashMap_getValue(map, iter);
            __int64* data = *(__int64**)a1;
            int index = *(int*)((char*)a1 + 8);
            data[index] = value;
            ++*(int*)((char*)a1 + 8);
            iter = hkCachedHashMap_getNext(map, iter);
            hkCachedHashMap_isValid(map, (__int64)&valid, iter);
        } while (valid != 0);
    }
    return;
}
}   // namespace f4m_1417d38f0

// @f4 0x1417d39a0
// hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase   hkdataobjectdict.cpp:2942
namespace f4m_1417d39b0 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;
class hkStridedBasicArray;
class hkDataWorld;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const { return 0; }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual const hkReal* asVec(int index) const { return 0; }
    virtual void setVec(int index, const hkReal* val) {}
    virtual const char* asString(int index) const { return 0; }
    virtual void setString(int index, const char* val) {}
    virtual hkReal asReal(int index) const { return (hkReal)0; }
    virtual void setReal(int index, hkReal val) {}
    virtual int asInt(int index) const { return 0; }
    virtual void setInt(int index, int val) {}
    virtual hkInt64 asInt64(int index) const { return 0; }
    virtual void setInt64(int index, hkInt64 val) {}
    virtual hkDataObjectImpl* asObject(int index) const { return 0; }
};

class hkDataObjectDict : public hkDataObjectImpl
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex and
// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at these addresses).
int hkSerializeMultiMap_getFirstIndex(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);
int hkSerializeMultiMap_getFirstIndex_2(const hkDataWorldDict::ObjectTracker::ObjectsFromClassMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const
{
    hkDataClassDict* c = findTrackedClass(className);
    if (c)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_2(&m_objectsFromClass, c); i != -1; i = m_objectsFromClass.getNextIndex(i))
        {
            objectsOut.pushBack(m_objectsFromClass.getValue(i));
        }
        if (addStructs)
        {
            ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
            if (map && map->getSize() > 0)
            {
                ArrayMap::Iterator iter = map->getIterator();
                for (; map->isValid(iter); iter = map->getNext(iter))
                {
                    hkDataArrayImpl* a = map->getKey(iter);

                    for (int j = 0; j < a->getSize(); ++j)
                    {
                        objectsOut.pushBack(a->asObject(j));
                    }
                }
            }
        }
        if (baseClass)
        {
            for (int i = hkSerializeMultiMap_getFirstIndex(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                findTrackedObjectsByBase(m_derivedFromParent.getValue(i)->getName(), baseClass, addStructs, objectsOut);
            }
        }
    }
}
}   // namespace f4m_1417d39b0

// @f4 0x1417d3c20
// StructArrayImplementation::Object::getAllMemberHandles   hkdataobjectdict.cpp:2470
namespace f4m_1417d3c30 {
void StructArrayImplementation_Object_getAllMemberHandles(int64_t argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  int64_t value4;

  int64_t value5;

  

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;

  for (value2 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x20); value2 != 0;

      value2 = *(int64_t *)(value2 + 0x28)) {

    value5 = (int64_t)*(int *)(value2 + 0x48);

    value4 = *(int64_t *)(value2 + 0x40);

    value1 = value1 + value5 * -8;

    value3 = 0;

    if (0 < value5) {

      do {

        *(int64_t *)(value1 + value3 * 8) = value4;

        value3 = value3 + 1;

        value4 = value4 + 0x20;

      } while (value3 < value5);

    }

  }

  return;

}
}   // namespace f4m_1417d3c30

// @f4 0x1417d3c80
// hkDataObjectDict::getAllMemberHandles   hkdataobjectdict.cpp:797
namespace f4m_1417d3c90 {
void hkDataObjectDict_getAllMemberHandles(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t value5;

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;
  for (value2 = *(int64_t *)(argument1 + 0x10); value2 != 0; value2 = *(int64_t *)(value2 + 0x28)) {
    value5 = (int64_t)*(int *)(value2 + 0x48);
    value4 = *(int64_t *)(value2 + 0x40);
    value1 = value1 + value5 * -8;
    value3 = 0;
    if (0 < value5) {
      do {
        *(int64_t *)(value1 + value3 * 8) = value4;
        value3 = value3 + 1;
        value4 = value4 + 0x20;
      } while (value3 < value5);
    }
  }
  return;
}
}   // namespace f4m_1417d3c90

// @f4 0x1417d3ce0
// hkDataClassDict::getAllMemberInfo   hkdataobjectdict.cpp:554
namespace f4m_1417d3cf0 {
struct Record_1417d3cf0
{
    uint64_t unk00;                
    void* owner;                   
    uint64_t unk10;                
    uint64_t unk18;                
};

struct Node_1417d3cf0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    Node_1417d3cf0* next;          
    uint64_t unk30;                
    uint64_t unk38;                
    Record_1417d3cf0* records;     
    int32_t count;                 
};

struct Context_1417d3cf0
{
    Record_1417d3cf0* records;     
    int32_t index;                 
};

void hkDataClassDict_getAllMemberInfo(Node_1417d3cf0* head, Context_1417d3cf0* context)
{
    Record_1417d3cf0* dest = context->records + context->index;
    Node_1417d3cf0* current = head;
    while (current != 0)
    {
        int32_t count = current->count;
        Record_1417d3cf0* source = current->records;
        dest -= count;
        for (int32_t i = 0; i < count; ++i)
        {
            dest[i].unk00 = source[i].unk00;
            dest[i].owner = head;
            dest[i].unk10 = source[i].unk10;
            dest[i].unk18 = source[i].unk18;
        }
        current = current->next;
    }
}
}   // namespace f4m_1417d3cf0

// @f4 0x1417d3d70
// BasicArrayImplementation<unsigned char>::getAllocator   hkdataobjectdict.cpp:1290
namespace f4m_1417d3d80 {
// src: reasoned - chained pointer 0x20 -> 0x18
void* BasicArrayImplementation_getAllocator(void* self)
{
    void* inner = *(void**)((char*)self + 0x20);
    return *(void**)((char*)inner + 0x18);
}
}   // namespace f4m_1417d3d80

// @f4 0x1417d3d80
// BasicArrayImplementation<float>::getAllocator   hkdataobjectdict.cpp:1290
namespace f4m_1417d3d90 {
struct Inner1417d3d90 {
    uint8_t unk00[0x18];
    void *value;             // 0x18
};

struct Self1417d3d90 {
    uint8_t unk00[0x20];
    Inner1417d3d90 *inner;   // 0x20
};

void *BasicArrayImplementation_getAllocator_2(Self1417d3d90 *self)
{
    return self->inner->value;
}
}   // namespace f4m_1417d3d90

// @f4 0x1417d3d90
// BasicArrayImplementation<char *>::getAllocator   hkdataobjectdict.cpp:1290
namespace f4m_1417d3da0 {
// BasicArrayImplementation_getAllocator_3: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3da0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3da0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3da0* inner;  // 20

    void* BasicArrayImplementation_getAllocator_3();
};

void* Object_1417d3da0::BasicArrayImplementation_getAllocator_3()
{
    return inner->value;
}
}   // namespace f4m_1417d3da0

// @f4 0x1417d3da0
// BasicArrayImplementation<hkDataArrayImpl *>::getAllocator   hkdataobjectdict.cpp:1290
namespace f4m_1417d3db0 {
// BasicArrayImplementation_getAllocator_4: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3db0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3db0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3db0* inner;  // 20

    void* BasicArrayImplementation_getAllocator_4();
};

void* Object_1417d3db0::BasicArrayImplementation_getAllocator_4()
{
    return inner->value;
}
}   // namespace f4m_1417d3db0

// @f4 0x1417d3db0
// BasicArrayImplementation<hkDataObjectImpl *>::getAllocator   hkdataobjectdict.cpp:1290
namespace f4m_1417d3dc0 {
// BasicArrayImplementation_getAllocator_5: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3dc0* inner;  // 20

    void* BasicArrayImplementation_getAllocator_5();
};

void* Object_1417d3dc0::BasicArrayImplementation_getAllocator_5()
{
    return inner->value;
}
}   // namespace f4m_1417d3dc0

// @f4 0x1417d3dc0
// StructArrayImplementation::getAllocator   hkdataobjectdict.cpp:2204
namespace f4m_1417d3dd0 {
// StructArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x38.
// src: reasoned (name unknown)
struct Inner_1417d3dd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3dd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_1417d3dd0* inner;  // 38

    void* StructArrayImplementation_getAllocator();
};

void* Object_1417d3dd0::StructArrayImplementation_getAllocator()
{
    return inner->value;
}
}   // namespace f4m_1417d3dd0

// @f4 0x1417d3dd0
// VecArrayImplementation::getAllocator   hkdataobjectdict.cpp:1985
namespace f4m_1417d3de0 {
// VecArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3de0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3de0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3de0* inner;  // 20

    void* VecArrayImplementation_getAllocator();
};

void* Object_1417d3de0::VecArrayImplementation_getAllocator()
{
    return inner->value;
}
}   // namespace f4m_1417d3de0

// @f4 0x1417d3de0
// hkDataClassDict::getAllocator   hkdataobjectdict.cpp:354
namespace f4m_1417d3df0 {
// hkDataClassDict_getAllocator: returns the pointer at +0x18 of the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1417d3df0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3df0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1417d3df0* inner;  // 10

    void* hkDataClassDict_getAllocator();
};

void* Object_1417d3df0::hkDataClassDict_getAllocator()
{
    return inner->value;
}
}   // namespace f4m_1417d3df0

// @f4 0x1417d3df0
// hkDataObjectDict::getAllocator   hkdataobjectdict.cpp:733
namespace f4m_1417d3e00 {
// src: REASONED follows the stored pointers and returns the final field.
uint64_t ReadNestedQwordAt10And10And18(const void* const* fields) {
    const void* const* level1 = static_cast<const void* const*>(fields[2]);
    const uint64_t* level2 = static_cast<const uint64_t*>(level1[2]);
    return level2[3];
}
}   // namespace f4m_1417d3e00

// @f4 0x1417d3e00
// hkArrayBase<hkDataClassDict::Enum *>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e10 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e10

// @f4 0x1417d3e10
// hkArrayBase<hkDataArrayImpl *>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e20 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_2(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e20

// @f4 0x1417d3e20
// hkArrayBase<hkDataClassDict *>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e30 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_3(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e30

// @f4 0x1417d3e30
// hkArrayBase<hkDataObjectDict *>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e40 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_4(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e40

// @f4 0x1417d3e40
// hkArrayBase<hkDataObjectImpl *>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e50 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_5(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e50

// @f4 0x1417d3e50
// hkArrayBase<hkDataClassDict::Enum::Item>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e60 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_6(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e60

// @f4 0x1417d3e60
// hkArrayBase<hkDataClass::Cinfo::Member>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e70 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_7(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e70

// @f4 0x1417d3e70
// hkArrayBase<StructArrayImplementation::MemberData>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e80 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_8(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e80

// @f4 0x1417d3e80
// hkArrayBase<hkDataObjectDict::MemberData>::getCapacity   hkarray.inl:47
namespace f4m_1417d3e90 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_9(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e90

// @f4 0x1417d3e90
// hkArrayBase<hkDataClassDict::MemberInfo>::getCapacity   hkarray.inl:47
namespace f4m_1417d3ea0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_10(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ea0

// @f4 0x1417d3ea0
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::getCapacity   hkarray.inl:47
namespace f4m_1417d3eb0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_11(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3eb0

// @f4 0x1417d3eb0
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::getCapacity   hkarray.inl:47
namespace f4m_1417d3ec0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_12(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ec0

// @f4 0x1417d3ec0
// hkArrayBase<hkDataClass_MemberInfo>::getCapacity   hkarray.inl:47
namespace f4m_1417d3ed0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_13(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ed0

// @f4 0x1417d3ed0
// hkArrayBase<__int64>::getCapacity   hkarray.inl:47
namespace f4m_1417d3ee0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_14(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ee0

// @f4 0x1417d3ee0
// BasicArrayImplementation<unsigned char>::getClass   hkdataobjectdict.cpp:1302
namespace f4m_1417d3ef0 {
class ByteArrayImplementation;

int BasicArrayImplementation_getClass(const ByteArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3ef0

// @f4 0x1417d3ef0
// BasicArrayImplementation<float>::getClass   hkdataobjectdict.cpp:1302
namespace f4m_1417d3f00 {
class RealArrayImplementation;

int BasicArrayImplementation_getClass_2(const RealArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f00

// @f4 0x1417d3f00
// BasicArrayImplementation<char *>::getClass   hkdataobjectdict.cpp:1302
namespace f4m_1417d3f10 {
class CstringArrayImplementation;

int BasicArrayImplementation_getClass_3(const CstringArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f10

// @f4 0x1417d3f10
// BasicArrayImplementation<hkDataArrayImpl *>::getClass   hkdataobjectdict.cpp:1302
namespace f4m_1417d3f20 {
class ArrayArrayImplementation;

int BasicArrayImplementation_getClass_4(const ArrayArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f20

// @f4 0x1417d3f20
// BasicArrayImplementation<hkDataObjectImpl *>::getClass   hkdataobjectdict.cpp:1302
namespace f4m_1417d3f30 {
class PointerArrayImplementation;

int BasicArrayImplementation_getClass_5(const PointerArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f30

// @f4 0x1417d3f30
// ArrayOfTuplesImplementation::getClass   hkdataobjectdict.cpp:1809
namespace f4m_1417d3f40 {
// Tuple metadata returned by the slot-1 accessor.  src: RTTI
struct TupleHeader {
    uint32_t elementCount;   // 6 selects the handled case
};

// Explicit callback table; the accept entry lives at offset 0x50.  src: RTTI
struct CallbackTable {
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* (*accept)(void* self, void* value);
};

// A consumer whose first member points at its callback table.  src: RTTI
struct TupleConsumer {
    CallbackTable* callbacks;
};

// ArrayOfTuplesImplementation, virtual function slot 6.  src: RTTI
class ArrayOfTuplesImplementation {
public:
    virtual void* slot0();
    virtual TupleHeader* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    void* ArrayOfTuplesImplementation_getClass();

private:
    void* m_ownedNode;
    TupleConsumer* m_consumer;
};

void* hkTypeManager_Type_getTypeName(void* tuple, TupleConsumer* consumer);

void* ArrayOfTuplesImplementation::ArrayOfTuplesImplementation_getClass()
{
    TupleHeader* header = slot1();
    if (header->elementCount == 6) {
        CallbackTable* table = m_consumer->callbacks;
        void* value = hkTypeManager_Type_getTypeName(header, m_consumer);
        return table->accept(m_consumer, value);
    }
    return nullptr;
}
}   // namespace f4m_1417d3f40

// @f4 0x1417d3f80
// StructArrayImplementation::Object::getClass   hkdataobjectdict.cpp:2396
namespace f4m_1417d3f90 {
// StructArrayImplementation_Object_getClass: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1417d3f90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_1417d3f90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1417d3f90* inner;  // 10

    void StructArrayImplementation_Object_getClass();
};

void Object_1417d3f90::StructArrayImplementation_Object_getClass()
{
    inner->Unk06();
}
}   // namespace f4m_1417d3f90

// @f4 0x1417d3f90
// RealArrayView::getClass   hkdataobjectdict.cpp:1947
namespace f4m_1417d3fa0 {
class RealArrayView;

int RealArrayView_getClass(const RealArrayView*)
{
    return 0;
}
}   // namespace f4m_1417d3fa0

// @f4 0x1417d3fa0
// StructArrayImplementation::getClass   hkdataobjectdict.cpp:2613
namespace f4m_1417d3fb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* StructArrayImplementation_getClass(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d3fb0

// @f4 0x1417d3fb0
// VariableIntArrayImplementation::getClass   hkdataobjectdict.cpp:1598
namespace f4m_1417d3fc0 {
class VariableIntArrayImplementation;

int VariableIntArrayImplementation_getClass(const VariableIntArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3fc0

// @f4 0x1417d3fc0
// VecArrayImplementation::getClass   hkdataobjectdict.cpp:2006
namespace f4m_1417d3fd0 {
class VecArrayImplementation;

int VecArrayImplementation_getClass(const VecArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3fd0

// @f4 0x1417d3fd0
// ArrayOfTuplesImplementation::View::getClass   hkdataobjectdict.cpp:1671
namespace f4m_1417d3fe0 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t hkTypeManager_Type_getTypeName(uint64_t);

uint64_t ArrayOfTuplesImplementation_View_getClass(int64_t *argument1)

{
  int64_t value1;
  int *destination2;
  uint64_t value3;
  
  destination2 = (int *)(*reinterpret_cast<const StoredCallback1*>((*argument1 + 8)))();
  if (*destination2 == 6) {
    value1 = **(int64_t **)(argument1[2] + 0x10);
    value3 = hkTypeManager_Type_getTypeName((uint64_t)(destination2));
                    
                    
    value3 = (*reinterpret_cast<const StoredCallback2*>((value1 + 0x50)))((uint64_t)(*(uint64_t *)(argument1[2] + 0x10)), (uint64_t)(value3));
    return value3;
  }
  return 0;
}
}   // namespace f4m_1417d3fe0

// @f4 0x1417d4020
// hkDataObjectDict::getClass   hkdataobjectdict.cpp:792
namespace f4m_1417d4030 {
// hkDataObjectDict_getClass: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataObjectDict_getClass(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417d4030

// @f4 0x1417d4030
// hkDataClassDict::getDeclaredMemberIndexByName   hkdataobjectdict.cpp:482
namespace f4m_1417d4040 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;
    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

int hkDataClassDict::getDeclaredMemberIndexByName(const char* nameIn) const
{
    InternedString internedMemberName = intern(nameIn);
    for (int i = 0; i < m_memberInfo.getSize(); ++i)
    {
        if (m_memberInfo[i].m_name == internedMemberName)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_1417d4040

// @f4 0x1417d40f0
// hkDataClassDict::getDeclaredMemberInfo   hkdataobjectdict.cpp:494
namespace f4m_1417d4100 {
void hkDataClassDict_getDeclaredMemberInfo(int64_t argument1,int argument2,uint64_t *argument3)
{
  uint64_t value1;
  uint64_t *value2;

  value2 = (uint64_t *)((int64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x40));
  value1 = *value2;
  argument3[1] = argument1;
  *argument3 = value1;
  argument3[2] = value2[2];
  argument3[3] = value2[3];
  return;
}
}   // namespace f4m_1417d4100

// @f4 0x1417d4120
// hkDataRefCounted::getExternalReferenceCount   hkdataobjectimpl.h:93
namespace f4m_1417d4130 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int hkDataRefCounted_getExternalReferenceCount(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1417d4130

// @f4 0x1417d4130
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getFirstIndex   hkserializemultimap.inl:27
namespace f4m_1417d4140 {
void* hkMapBase_getWithDefault(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner_1417d4140 {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault on the +0x10 member with the whole text (length -1). Name unknown.
void* hkSerializeMultiMap_getFirstIndex(Owner_1417d4140* owner, const char* text)
{
    return hkMapBase_getWithDefault(owner->text, text, (unsigned long long)-1);
}
}   // namespace f4m_1417d4140

// @f4 0x1417d4140
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getFirstIndex   hkserializemultimap.inl:27
namespace f4m_1417d4150 {
void* hkMapBase_getWithDefault(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner_1417d4150 {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault on the +0x10 member with the whole text (length -1), a second copy. Name unknown.
void* hkSerializeMultiMap_getFirstIndex_2(Owner_1417d4150* owner, const char* text)
{
    return hkMapBase_getWithDefault(owner->text, text, (unsigned long long)-1);
}
}   // namespace f4m_1417d4150

// @f4 0x1417d4150
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417d4160 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls_1417d4160 {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t hkSerializeMultiMap_getFreeIndex(Cls_1417d4160* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace f4m_1417d4160

// @f4 0x1417d41c0
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getFreeIndex   hkserializemultimap.inl:10
namespace f4m_1417d41d0 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls_1417d4160 {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t hkSerializeMultiMap_getFreeIndex_2(Cls_1417d4160* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace f4m_1417d41d0

// @f4 0x1417d4230
// StructArrayImplementation::Object::getHandle   hkdataobjectdict.cpp:2441
namespace f4m_1417d4240 {
// src: reasoned; an (object, index) cursor returned by value
struct Cursor_1417d4240 {
    void* object;              // 00
    unsigned long long index;  // 08
};

class Container_1417d4240 {
public:
    Cursor_1417d4240 StructArrayImplementation_Object_getHandle();
};

// src: reasoned; a cursor at the start of this container. Name unknown.
Cursor_1417d4240 Container_1417d4240::StructArrayImplementation_Object_getHandle()
{
    Cursor_1417d4240 cursor;
    cursor.object = this;
    cursor.index = 0;
    return cursor;
}
}   // namespace f4m_1417d4240

// @f4 0x1417d4240
// hkDataObjectDict::getHandle   hkdataobjectdict.cpp:784
namespace f4m_1417d4250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hkDataObjectDict_getHandle(void* apArg1, Object* apArg2)
{
    apArg2->m0 = apArg1;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1417d4250

// @f4 0x1417d4250
// hkDataArray::getImplementation   hkdataobject.h:332
namespace f4m_1417d4260 {
__int64 hkDataArray_getImplementation(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1417d4260

// @f4 0x1417d4260
// hkDataClass::getImplementation   hkdataobject.h:418
namespace f4m_1417d4270 {
__int64 hkDataClass_getImplementation(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1417d4270

// @f4 0x1417d4270
// hkDataClass::getImplementation   hkdataobject.h:416
namespace f4m_1417d4280 {
struct Object_1417d4280
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkDataClass_getImplementation_2(const Object_1417d4280* object)
{
    return object->value;
}
}   // namespace f4m_1417d4280

// @f4 0x1417d4280
// hkDataObject::getImplementation   hkdataobject.h:141
namespace f4m_1417d4290 {
__int64 hkDataObject_getImplementation(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1417d4290

// @f4 0x1417d4290
// hkDataObjectDict::getInnerWorld   hkdataobjectdict.cpp:738
namespace f4m_1417d42a0 {
struct Inner_1417d42a0
{
    uint8_t unk00[0x10];
    void* value; // 0x10
};

struct Object_1417d42a0
{
    void* hkDataObjectDict_getInnerWorld() const;

    uint8_t unk00[0x10];
    Inner_1417d42a0* inner; // 0x10
};

// Returns the inner object's value.
void* Object_1417d42a0::hkDataObjectDict_getInnerWorld() const
{
    return inner->value;
}
}   // namespace f4m_1417d42a0

// @f4 0x1417d42a0
// VariableIntArrayImplementation::getIntType   hkdataobjectdict.cpp:1603
namespace f4m_1417d42b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int VariableIntArrayImplementation_getIntType(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_1417d42b0

// @f4 0x1417d42b0
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::getIterator   hkpointermap.h:245
namespace f4m_1417d42c0 {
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

int64_t hkPointerMap_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace f4m_1417d42c0

// @f4 0x1417d42e0
// hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::getIterator   hkpointermap.h:245
namespace f4m_1417d42f0 {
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

int64_t hkPointerMap_getIterator_2(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace f4m_1417d42f0

// @f4 0x1417d4310
// hkStringMap<char *,hkContainerHeapAllocator>::getIterator   hkstringmap.h:130
namespace f4m_1417d4320 {
void hkCachedHashMap_getIterator();

void hkStringMap_getIterator(void)
{
    hkCachedHashMap_getIterator();
    return;
}
}   // namespace f4m_1417d4320

// @f4 0x1417d4320
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::getIterator   hkstringmap.h:130
namespace f4m_1417d4330 {
void hkCachedHashMap_getIterator();

void hkStringMap_getIterator_2(void)
{
    hkCachedHashMap_getIterator();
    return;
}
}   // namespace f4m_1417d4330

// @f4 0x1417d4330
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::getIterator   hkstringmap.h:130
namespace f4m_1417d4340 {
void hkCachedHashMap_getIterator();

void hkStringMap_getIterator_3(void)
{
    hkCachedHashMap_getIterator();
    return;
}
}   // namespace f4m_1417d4340

// @f4 0x1417d4340
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::getKey   hkpointermap.h:251
namespace f4m_1417d4350 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry_1417d4350 {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array_1417d4350 {
    Entry_1417d4350* entries;  // 00
};

// src: reasoned; the pointer of entry i. Name unknown.
void* hkPointerMap_getKey(const Array_1417d4350* array, int i)
{
    return array->entries[i].pointer;
}
}   // namespace f4m_1417d4350

// @f4 0x1417d4350
// hkDataClassDict::getMemberIndexByName   hkdataobjectdict.cpp:516
namespace f4m_1417d4360 {
typedef uint64_t hkUlong;

struct hkStringMapOperations
{
    void* m_unused;
};

struct hkContainerHeapAllocator;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// hkString::strDup; the allocator argument is not passed at this call site
char* hkString_strDup(const char* src);

namespace
{
    struct InternedStringHandle
    {
        const char* m_cachedString;
        bool operator==(const InternedStringHandle& o) const { return m_cachedString == o.m_cachedString; }
    };
}

struct hkDataObjectDictTracker_FUN_1417d4360
{
    char pad0[0x78];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interned;  // +0x78

    InternedStringHandle intern(const char* s)
    {
        InternedStringHandle h;
        if (s)
        {
            const char* r = (const char*)m_interned.getWithDefault((hkUlong)s, 0);
            if (r == 0)
            {
                r = hkString_strDup(s);
                m_interned.insert((hkUlong)r, (hkUlong)r);
            }
            h.m_cachedString = r;
        }
        else
        {
            h.m_cachedString = 0;
        }
        return h;
    }
};

class hkDataWorldDict
{
public:
    char pad0[0x10];
    hkDataObjectDictTracker_FUN_1417d4360* m_tracker;  // +0x10
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
};

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl();
    virtual void* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual bool isSuperClass(const hkDataClassImpl* k) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int i, void* info) const;
    virtual int getDeclaredMemberIndexByName(const char* name) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int i, void* info) const;
    virtual int getMemberIndexByName(const char* nameIn) const;

    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    T* val() const { return m_pntr; }
    operator T*() const { return m_pntr; }
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo
    {
        InternedStringHandle m_name;
        char pad[0x18];
    };

    virtual int getMemberIndexByName(const char* nameIn) const;

    hkDataWorldDict* m_world;                       // +0x10
    const char* m_name;                             // +0x18
    int m_version;                                  // +0x20
    hkRefPtr<hkDataClassDict> m_parent;             // +0x28
    hkArrayBase<Enum*> m_enums;                     // +0x30
    hkArrayBase<MemberInfo> m_memberInfo;           // +0x40
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;     // +0x50
};

// src: PC_PDB_2019 0x1417d4360
int hkDataClassDict::getMemberIndexByName(const char* nameIn) const
{
    InternedStringHandle name = m_world->m_tracker->intern(nameIn);
    for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
    {
        for (int i = 0; i < c->m_memberInfo.getSize(); ++i)
        {
            if (c->m_memberInfo[i].m_name == name)
            {
                return i - c->getNumDeclaredMembers() + c->getNumMembers();
            }
        }
    }
    return -1;
}
}   // namespace f4m_1417d4360

// @f4 0x1417d4430
// StructArrayImplementation::Object::getMemberInfo   hkdataobjectdict.cpp:2573
namespace f4m_1417d4440 {
// StructArrayImplementation::Object, virtual function slot 25.  src: RTTI
struct StructArrayObject {
    uint64_t data0;  // 0x00
    uint64_t data1;  // 0x08
    uint64_t data2;  // 0x10
    uint64_t data3;  // 0x18

    void copyInto(const StructArrayObject* src, StructArrayObject* dst) const;
};

// Copy the object's fields into the destination, leaving the second field clear.
void StructArrayObject::copyInto(const StructArrayObject* src, StructArrayObject* dst) const {
    dst->data0 = src->data0;
    dst->data1 = 0;
    dst->data2 = src->data2;
    dst->data3 = src->data3;
}
}   // namespace f4m_1417d4440

// @f4 0x1417d4450
// hkDataClassDict::getMemberInfo   hkdataobjectdict.cpp:534
namespace f4m_1417d4460 {
// src: PC_PDB_2019 0x1417d4460

struct hkDataClass_MemberInfo
{
    const char* m_name;
    const void* m_owner;
    void* m_type;
    const void* m_valuePtr;
};

struct hkMemberInfoArray
{
    hkDataClass_MemberInfo* m_data;
    int m_size;
    int m_capacity;
};

struct hkDataClassDict;

struct hkDataClassImplVTable
{
    void* m_slots[9];
    int (*m_getNumMembers)(const hkDataClassDict*);
};

struct hkDataClassDict
{
    const hkDataClassImplVTable* m_vtable;  // 0
    char m_pad0[32];                        // 8
    hkDataClassDict* m_parent;              // 40
    char m_pad1[16];                        // 48
    hkMemberInfoArray m_memberInfo;         // 64
};

void hkDataClassDict_getMemberInfo(const hkDataClassDict* self, int memberIndex, hkDataClass_MemberInfo& info)
{
    int index = memberIndex - self->m_vtable->m_getNumMembers(self);
    const hkDataClassDict* dict = self;
    while (dict)
    {
        index += dict->m_memberInfo.m_size;
        if (index >= 0)
            break;
        dict = dict->m_parent;
    }
    if (!dict)
        return;
    const hkDataClass_MemberInfo& member = dict->m_memberInfo.m_data[index];
    info.m_name = member.m_name;
    info.m_owner = dict;
    info.m_type = member.m_type;
    info.m_valuePtr = member.m_valuePtr;
}
}   // namespace f4m_1417d4460

// @f4 0x1417d44d0
// hkDataObjectDict::getMemberInfo   hkdataobjectdict.cpp:1267
namespace f4m_1417d44e0 {
void hkDataObjectDict_getMemberInfo(uint64_t argument1,uint64_t *argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = *argument2;
  argument3[1] = 0;
  *argument3 = value1;
  argument3[2] = argument2[2];
  argument3[3] = argument2[3];
  return;
}
}   // namespace f4m_1417d44e0

// @f4 0x1417d45a0
// StructArrayImplementation::Object::getMemberIterator   hkdataobjectdict.cpp:2449
namespace f4m_1417d45b0 {
int StructArrayImplementation_Object_getMemberIterator()
{
    return 0;
}
}   // namespace f4m_1417d45b0

// @f4 0x1417d45b0
// hkDataObjectDict::getMemberIterator   hkdataobjectdict.cpp:845
namespace f4m_1417d45c0 {
// src: PC_PDB_2019 (hkDataObjectDict), 48 bytes
class hkDataObjectDict {
public:
    virtual int getMemberIterator() const;
};

// No member iterator is available for the base dictionary.
// src: PC_PDB_2019 0x1417d45c0
int hkDataObjectDict::getMemberIterator() const
{
    return 0;
}
}   // namespace f4m_1417d45c0

// @f4 0x1417d45c0
// StructArrayImplementation::Object::getMemberName   hkdataobjectdict.cpp:2461
namespace f4m_1417d45d0 {
// StructArrayImplementation::Object, virtual function slot 8.  src: RTTI
// Reads the first word of the element at the given index.  src: reasoned name
struct StructArrayElement {
    uint64_t value;  // 0x00
    uint64_t unk08;  // 0x08
};

struct StructArrayStorage {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayElement* elements;  // 0x10
};

struct StructArrayObject {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayStorage* storage;  // 0x10

    uint64_t getElement(int index) const;
};

uint64_t StructArrayObject::getElement(int index) const {
    return storage->elements[index].value;
}
}   // namespace f4m_1417d45d0

// @f4 0x1417d45e0
// hkDataObjectDict::getMemberName   hkdataobjectdict.cpp:858
namespace f4m_1417d45f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MemberData
{
    char const* m_name;
    uint8_t unknown008[8];
};

struct hkArrayBase
{
    MemberData* m_data;
    uint32_t m_size;
    uint32_t m_capacity;
};

struct hkDataObjectDict
{
    uint8_t unknown000[0x18];
    hkArrayBase m_memberData;
    uint32_t m_createdDuringPatching;
};

char const* hkDataObjectDict_getMemberName(hkDataObjectDict const* object, int it)
{
    return object->m_memberData.m_data[it].m_name;
}
}   // namespace f4m_1417d45f0

// @f4 0x1417d45f0
// StructArrayImplementation::Object::getMemberValue   hkdataobjectdict.cpp:2465
namespace f4m_1417d4600 {
struct StructInstance;

struct ArrayElement
{
    StructInstance* value;
    uint64_t metadata;
};

struct StructArrayStorage
{
    uint64_t size;
    uint64_t capacity;
    const ArrayElement* entries;
};

struct ElementHandle;

struct StructArrayObject
{
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* storage;

    ElementHandle StructArrayImplementation_Object_getMemberValue(int32_t index) const;
};

struct ElementHandle
{
    const StructArrayObject* owner;
    StructInstance* value;
};

ElementHandle StructArrayObject::StructArrayImplementation_Object_getMemberValue(int32_t index) const
{
    ElementHandle result = { this, storage->entries[index].value };
    return result;
}
}   // namespace f4m_1417d4600

// @f4 0x1417d4610
// hkDataObjectDict::getMemberValue   hkdataobjectdict.cpp:862
namespace f4m_1417d4620 {
struct Pair {
    void* first;
    void* second;
};

struct Owner {
    char m_space[0x18];
    void** m_table;
    Pair hkDataObjectDict_getMemberValue(int index);
};

Pair Owner::hkDataObjectDict_getMemberValue(int index) {
    Pair result = {this, m_table[index * 2]};
    return result;
}
}   // namespace f4m_1417d4620

// @f4 0x1417d4630
// hkDataClassDict::getName   hkdataobjectdict.cpp:447
namespace f4m_1417d4640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* hkDataClassDict_getName(Object* apArg1)
{
    return apArg1->m18->m10;
}
}   // namespace f4m_1417d4640

// @f4 0x1417d4640
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::getNext   hkpointermap.h:269
namespace f4m_1417d4650 {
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
}   // namespace f4m_1417d4650

// @f4 0x1417d4680
// hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::getNext   hkpointermap.h:269
namespace f4m_1417d4690 {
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

int64_t hkPointerMap_getNext_2(Container* object, int32_t startIndex)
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
}   // namespace f4m_1417d4690

// @f4 0x1417d46c0
// hkStringMap<char *,hkContainerHeapAllocator>::getNext   hkstringmap.h:155
namespace f4m_1417d46d0 {
void hkCachedHashMap_getNext();

void hkStringMap_getNext(void)
{
    hkCachedHashMap_getNext();
    return;
}
}   // namespace f4m_1417d46d0

// @f4 0x1417d46d0
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::getNext   hkstringmap.h:155
namespace f4m_1417d46e0 {
void hkCachedHashMap_getNext();

void hkStringMap_getNext_2(void)
{
    hkCachedHashMap_getNext();
    return;
}
}   // namespace f4m_1417d46e0

// @f4 0x1417d46e0
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::getNext   hkstringmap.h:155
namespace f4m_1417d46f0 {
void hkCachedHashMap_getNext();

void hkStringMap_getNext_3(void)
{
    hkCachedHashMap_getNext();
    return;
}
}   // namespace f4m_1417d46f0

// @f4 0x1417d46f0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getNextIndex   hkserializemultimap.h:53
namespace f4m_1417d4700 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry_1417d4700 {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array_1417d4700 {
    Entry_1417d4700* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex(const Array_1417d4700* array, int i)
{
    return array->entries[i].value;
}
}   // namespace f4m_1417d4700

// @f4 0x1417d4700
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getNextIndex   hkserializemultimap.h:53
namespace f4m_1417d4710 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry_1417d4710 {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array_1417d4710 {
    Entry_1417d4710* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i, a second accessor. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_2(const Array_1417d4710* array, int i)
{
    return array->entries[i].value;
}
}   // namespace f4m_1417d4710

// @f4 0x1417d4710
// StructArrayImplementation::Object::getNextMember   hkdataobjectdict.cpp:2457
namespace f4m_1417d4720 {
unsigned int StructArrayImplementation_Object_getNextMember(const void* context, unsigned int value)
{
    return value + 1;
}
}   // namespace f4m_1417d4720

// @f4 0x1417d4720
// hkDataObjectDict::getNextMember   hkdataobjectdict.cpp:853
namespace f4m_1417d4730 {
// src: PC_PDB_2019 0x1417d4730  StructArrayImplementation::Object::getNextMember
struct Object
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int Object::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace f4m_1417d4730

// @f4 0x1417d4730
// hkDataClass::getNumDeclaredMembers   hkdataobject.inl:46
namespace f4m_1417d4740 {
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
};


void hkDataClass_getNumDeclaredMembers(Object* apArg1)
{
    apArg1->m0->vf6();
}
}   // namespace f4m_1417d4740

// @f4 0x1417d4740
// hkDataClassDict::getNumDeclaredMembers   hkdataobjectdict.cpp:478
namespace f4m_1417d4750 {
// src: PC_PDB_2019 0x1417d4750  virtual int hkDataClassDict::getNumDeclaredMembers() const
struct hkDataClassDict_getNumDeclaredMembers
{
    uint8_t pad0[0x48];   // 0x00
    int value;                // 0x48
    int get() const;
};

int hkDataClassDict_getNumDeclaredMembers::get() const
{
    return value;
}
}   // namespace f4m_1417d4750

// @f4 0x1417d4750
// hkDataClassDict::getNumMembers   hkdataobjectdict.cpp:504
namespace f4m_1417d4760 {
struct Node_1417d4760 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node_1417d4760* next;   
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t value;         
};

uint32_t hkDataClassDict_getNumMembers(Node_1417d4760* node)
{
    Node_1417d4760* child = node->next;
    uint32_t total = node->value;
    while (child)
    {
        total += child->value;
        child = child->next;
    }
    return total;
}
}   // namespace f4m_1417d4760

// @f4 0x1417d4770
// hkTypeManager::Type::getParent   hktypemanager.h:169
namespace f4m_1417d4780 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkTypeManager_Type_getParent();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkTypeManager_Type_getParent()
{
    return form;
}
}   // namespace f4m_1417d4780

// @f4 0x1417d4780
// hkDataClass::getParent   hkdataobject.inl:32
namespace f4m_1417d4790 {
class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClass getParent() const;

private:
    hkDataClassImpl* m_impl;   // +0x00
};

class hkDataClassImpl {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();

    virtual hkDataClassImpl* getParent() const;   // slot 4
};

// src: PC_PDB_2019 0x1417d4790
hkDataClass hkDataClass::getParent() const
{
    return hkDataClass(m_impl->getParent());
}
}   // namespace f4m_1417d4790

// @f4 0x1417d47a0
// hkDataClassDict::getParent   hkdataobjectdict.cpp:457
namespace f4m_1417d47b0 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkDataClassDict_getParent(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1417d47b0

// @f4 0x1417d47b0
// BasicArrayImplementation<unsigned char>::getSize   hkdataobjectdict.cpp:1318
namespace f4m_1417d47c0 {
struct Object_1417d47c0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_getSize(const Object_1417d47c0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47c0

// @f4 0x1417d47c0
// BasicArrayImplementation<float>::getSize   hkdataobjectdict.cpp:1318
namespace f4m_1417d47d0 {
struct Object_1417d47d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_getSize_2(const Object_1417d47d0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47d0

// @f4 0x1417d47d0
// BasicArrayImplementation<char *>::getSize   hkdataobjectdict.cpp:1318
namespace f4m_1417d47e0 {
struct Object_1417d47e0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_getSize_3(const Object_1417d47e0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47e0

// @f4 0x1417d47e0
// BasicArrayImplementation<hkDataArrayImpl *>::getSize   hkdataobjectdict.cpp:1318
namespace f4m_1417d47f0 {
struct Object_1417d47f0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_getSize_4(const Object_1417d47f0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47f0

// @f4 0x1417d47f0
// BasicArrayImplementation<hkDataObjectImpl *>::getSize   hkdataobjectdict.cpp:1318
namespace f4m_1417d4800 {
struct Object_1417d4800
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_getSize_5(const Object_1417d4800* object)
{
    return object->value;
}
}   // namespace f4m_1417d4800

// @f4 0x1417d4800
// hkArrayBase<hkDataClassDict::Enum *>::getSize   hkarray.inl:41
namespace f4m_1417d4810 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4810

// @f4 0x1417d4810
// hkArrayBase<hkDataArrayImpl *>::getSize   hkarray.inl:41
namespace f4m_1417d4820 {
struct Object_1417d4820
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_getSize_2(const Object_1417d4820* object)
{
    return object->value;
}
}   // namespace f4m_1417d4820

// @f4 0x1417d4820
// hkArrayBase<hkDataClassDict *>::getSize   hkarray.inl:41
namespace f4m_1417d4830 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4830

// @f4 0x1417d4830
// hkArrayBase<hkDataObjectDict *>::getSize   hkarray.inl:41
namespace f4m_1417d4840 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_4(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4840

// @f4 0x1417d4840
// hkArrayBase<hkDataObjectImpl *>::getSize   hkarray.inl:41
namespace f4m_1417d4850 {
struct Object_1417d4850
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_getSize_5(const Object_1417d4850* object)
{
    return object->value;
}
}   // namespace f4m_1417d4850

// @f4 0x1417d4850
// hkArrayBase<hkDataClass::Cinfo::Member>::getSize   hkarray.inl:41
namespace f4m_1417d4860 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_6(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4860

// @f4 0x1417d4860
// hkArrayBase<StructArrayImplementation::MemberData>::getSize   hkarray.inl:41
namespace f4m_1417d4870 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_7(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4870

// @f4 0x1417d4870
// hkArrayBase<hkDataObjectDict::MemberData>::getSize   hkarray.inl:41
namespace f4m_1417d4880 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_8(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4880

// @f4 0x1417d4880
// hkArrayBase<hkDataClassDict::MemberInfo>::getSize   hkarray.inl:41
namespace f4m_1417d4890 {
struct Object_1417d4890
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_getSize_9(const Object_1417d4890* object)
{
    return object->value;
}
}   // namespace f4m_1417d4890

// @f4 0x1417d4890
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::getSize   hkarray.inl:41
namespace f4m_1417d48a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_10(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48a0

// @f4 0x1417d48a0
// hkArrayBase<hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::Value>::getSize   hkarray.inl:41
namespace f4m_1417d48b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_11(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48b0

// @f4 0x1417d48b0
// hkArrayBase<hkDataClass_MemberInfo>::getSize   hkarray.inl:41
namespace f4m_1417d48c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_12(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48c0

// @f4 0x1417d48c0
// hkArrayBase<__int64>::getSize   hkarray.inl:41
namespace f4m_1417d48d0 {
struct Object_1417d48d0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_getSize_13(const Object_1417d48d0* object)
{
    return object->value;
}
}   // namespace f4m_1417d48d0

// @f4 0x1417d48d0
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::getSize   hkpointermap.h:215
namespace f4m_1417d48e0 {
// Object whose flags word lives at offset 8.
struct Unk1417d48e0 {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t hkPointerMap_getSize(Unk1417d48e0* obj) {
    return obj->unk08 & ~(1u << 31);
}
}   // namespace f4m_1417d48e0

// @f4 0x1417d48e0
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::getSize   hkstringmap.h:118
namespace f4m_1417d48f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkStringMap_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48f0

// @f4 0x1417d48f0
// ArrayOfTuplesImplementation::getSize   hkdataobjectdict.cpp:1832
namespace f4m_1417d4900 {
class Source_1417d4900 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual int Slot05();
};

// src: reasoned layout from this function
struct View_1417d4900 {
    void* unk00;               // 00
    void* unk08;               // 08
    void* unk10;               // 10
    Source_1417d4900* source;  // 18
    int stride;                // 20
};

// src: reasoned; the source slot 5 size divided by the stride (an element count). Name unknown.
int ArrayOfTuplesImplementation_getSize(const View_1417d4900* view)
{
    return view->source->Slot05() / view->stride;
}
}   // namespace f4m_1417d4900

// @f4 0x1417d4910
// RealArrayView::getSize   hkdataobjectdict.cpp:1946
namespace f4m_1417d4920 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int RealArrayView_getSize(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_1417d4920

// @f4 0x1417d4920
// StructArrayImplementation::getSize   hkdataobjectdict.cpp:2665
namespace f4m_1417d4930 {
struct UnknownRecord
{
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
    int unk28;
    int unk2c;
    int unk30;
};
int StructArrayImplementation_getSize(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1417d4930

// @f4 0x1417d4930
// VariableIntArrayImplementation::getSize   hkdataobjectdict.cpp:1429
namespace f4m_1417d4940 {
// src: reasoned layout from this function
struct View_1417d4940 {
    char unk00[0x18];
    int kind;          // 18
    int unk1c;         // 1c
    void* unk20;       // 20
    int first;         // 28
    int unk2c;         // 2c
    void* unk30;       // 30
    int second;        // 38
};

// src: reasoned; the value that goes with the kind (0: +0x28, 1: +0x38, otherwise 0). Name unknown.
int VariableIntArrayImplementation_getSize(const View_1417d4940* view)
{
    switch (view->kind) {
    case 0:
        return view->first;
    case 1:
        return view->second;
    }
    return 0;
}
}   // namespace f4m_1417d4940

// @f4 0x1417d4950
// VecArrayImplementation::getSize   hkdataobjectdict.cpp:2015
namespace f4m_1417d4960 {
int hkTypeManager_Type_getTupleSize(void* format);

// src: reasoned layout from this function
struct View_1417d4960 {
    char unk00[0x18];
    int size;         // 18
    int unk1c;        // 1c
    void* unk20;      // 20
    void* format;     // 28
};

// src: reasoned; the size divided by hkTypeManager_Type_getTupleSize of the format (an element count). Name unknown.
int VecArrayImplementation_getSize(const View_1417d4960* view)
{
    int size = view->size;
    return size / hkTypeManager_Type_getTupleSize(view->format);
}
}   // namespace f4m_1417d4960

// @f4 0x1417d4970
// ArrayOfTuplesImplementation::View::getSize   hkdataobjectdict.cpp:1699
namespace f4m_1417d4980 {
int hkTypeManager_Type_getTupleSize(void* format);

class Source_1417d4980 {
public:
    virtual void Slot00();
    virtual void* Slot01();
};

struct View_1417d4980 {
    void* unk00;               // 00
    void* unk08;               // 08
    Source_1417d4980* source;  // 10
};

// src: reasoned; hkTypeManager_Type_getTupleSize of the source slot 1 result. Name unknown.
int ArrayOfTuplesImplementation_View_getSize(const View_1417d4980* view)
{
    return hkTypeManager_Type_getTupleSize(view->source->Slot01());
}
}   // namespace f4m_1417d4980

// @f4 0x1417d4a10
// hkDataWorldDict::ObjectTracker::getTrackedStructArrays   hkdataobjectdict.cpp:2884
namespace f4m_1417d4a20 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex (the shared map has no name at this address).
int hkSerializeMultiMap_getFirstIndex(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut)
{
    {
        ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
        if (map && map->getSize() > 0)
        {
            hkDataArrayImpl** dst = arraysOut.expandBy(map->getSize());
            ArrayMap::Iterator iter = map->getIterator();
            for (; map->isValid(iter); iter = map->getNext(iter))
            {
                *dst++ = map->getKey(iter);
            }
        }
    }

    if (baseClass)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
        {
            getTrackedStructArrays(m_derivedFromParent.getValue(i), baseClass, arraysOut);
        }
    }
}
}   // namespace f4m_1417d4a20

// @f4 0x1417d4b80
// BasicArrayImplementation<unsigned char>::getType   hkdataobjectdict.cpp:1294
namespace f4m_1417d4b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4b90

// @f4 0x1417d4b90
// BasicArrayImplementation<float>::getType   hkdataobjectdict.cpp:1294
namespace f4m_1417d4ba0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_getType_2(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4ba0

// @f4 0x1417d4ba0
// BasicArrayImplementation<char *>::getType   hkdataobjectdict.cpp:1294
namespace f4m_1417d4bb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_getType_3(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4bb0

// @f4 0x1417d4bb0
// BasicArrayImplementation<hkDataArrayImpl *>::getType   hkdataobjectdict.cpp:1294
namespace f4m_1417d4bc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_getType_4(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4bc0

// @f4 0x1417d4bc0
// BasicArrayImplementation<hkDataObjectImpl *>::getType   hkdataobjectdict.cpp:1294
namespace f4m_1417d4bd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_getType_5(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4bd0

// @f4 0x1417d4bd0
// ArrayOfTuplesImplementation::getType   hkdataobjectdict.cpp:1799
namespace f4m_1417d4be0 {
void* hkTypeManager_makeTuple(void* target, void* source, int value);

class Source_1417d4be0 {
public:
    virtual void Slot00();
    virtual void* Slot01();
};

class Target_1417d4be0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* Slot12();
};

struct View_1417d4be0 {
    void* unk00;                 // 00
    void* unk08;                 // 08
    Target_1417d4be0* target;    // 10
    Source_1417d4be0* source;    // 18
    int value;                   // 20
};

// src: reasoned; hkTypeManager_makeTuple on the target slot 12 result with the source slot 1 result and the +0x20 value. Name unknown.
void* ArrayOfTuplesImplementation_getType(const View_1417d4be0* view)
{
    void* source = view->source->Slot01();
    return hkTypeManager_makeTuple(view->target->Slot12(), source, view->value);
}
}   // namespace f4m_1417d4be0

// @f4 0x1417d4c10
// RealArrayView::getType   hkdataobjectdict.cpp:1942
namespace f4m_1417d4c20 {
// src: reasoned; the record slot 12 returns keeps its value at +0x30
struct Record_1417d4c20 {
    char unk00[0x30];
    void* value;  // 30
};

class Source_1417d4c20 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual Record_1417d4c20* Slot12();
};

struct View_1417d4c20 {
    void* unk00;               // 00
    void* unk08;               // 08
    Source_1417d4c20* source;  // 10
};

// src: reasoned; the +0x30 value of the record the source slot 12 returns. Name unknown.
void* RealArrayView_getType(const View_1417d4c20* view)
{
    return view->source->Slot12()->value;
}
}   // namespace f4m_1417d4c20

// @f4 0x1417d4c30
// StructArrayImplementation::getType   hkdataobjectdict.cpp:2634
namespace f4m_1417d4c40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* StructArrayImplementation_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4c40

// @f4 0x1417d4c40
// VariableIntArrayImplementation::getType   hkdataobjectdict.cpp:1343
namespace f4m_1417d4c50 {
struct Inner_1417d4c50
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object_1417d4c50
{
    void* VariableIntArrayImplementation_getType() const;

    uint8_t unk00[0x10];
    Inner_1417d4c50* inner; // 0x10
};

// Returns the inner object's value.
void* Object_1417d4c50::VariableIntArrayImplementation_getType() const
{
    return inner->value;
}
}   // namespace f4m_1417d4c50

// @f4 0x1417d4c50
// VecArrayImplementation::getType   hkdataobjectdict.cpp:1998
namespace f4m_1417d4c60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* VecArrayImplementation_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4c60

// @f4 0x1417d4c60
// ArrayOfTuplesImplementation::View::getType   hkdataobjectdict.cpp:1663
namespace f4m_1417d4c70 {
// src: RTTI (ArrayOfTuplesImplementation::View, virtual function slot 1)

namespace ArrayOfTuplesImplementation {

// The tuple-array accessor held by a View.  Its second virtual slot returns
// the array object.  src: RTTI
class TupleArrayAccess {
public:
    virtual void* First() = 0;
    virtual void* GetArray() = 0;
};

// Header of a tuple array: the element store is kept at +8.  src: RTTI
struct TupleArray {
    char reserved[8];
    void* storage;
};

class View {
public:
    void* GetStorage();

private:
    char reserved[0x10];
    TupleArrayAccess* access;
};

void* View::GetStorage() {
    TupleArray* const array = static_cast<TupleArray*>(access->GetArray());
    return array->storage;
}

} // namespace ArrayOfTuplesImplementation
}   // namespace f4m_1417d4c70

// @f4 0x1417d4c80
// hkDataWorldDict::getTypeManager   hkdataobjectdict.h:91
namespace f4m_1417d4c90 {
// src: PC_PDB_2019 0x1417d4c90
class hkTypeManager;
class hkDataWorldDict {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldDict::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace f4m_1417d4c90

// @f4 0x1417d4c90
// VariableIntArrayImplementation::getUnderlyingIntegerSize   hkdataobjectdict.cpp:1348
namespace f4m_1417d4ca0 {
// src: reasoned layout: a flag at +0x18
struct View_1417d4ca0 {
    char unk00[0x18];
    int wide;  // 18
};

// src: reasoned; 8 when the flag is set, else 4 (an element size). Name unknown.
int VariableIntArrayImplementation_getUnderlyingIntegerSize(const View_1417d4ca0* view)
{
    return view->wide == 0 ? 4 : 8;
}
}   // namespace f4m_1417d4ca0

// @f4 0x1417d4cb0
// hkDataArrayImpl::getUnderlyingIntegerSize   hkdataobjectimpl.h:125
namespace f4m_1417d4cc0 {
class hkDataArrayImpl
{
public:
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d4cc0
int hkDataArrayImpl::getUnderlyingIntegerSize() const
{
    return 0;
}
}   // namespace f4m_1417d4cc0

// @f4 0x1417d4cc0
// hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator>::getValue   hkpointermap.h:257
namespace f4m_1417d4cd0 {
struct MapStorage
{
    uint8_t unknown000[0x8];
    int32_t value;
    uint8_t unknown00c[0x4];
};

struct PointerMap
{
    MapStorage* storage;
};

int32_t hkPointerMap_getValue(const PointerMap* object, int32_t index)
{
    return object->storage[index].value;
}
}   // namespace f4m_1417d4cd0

// @f4 0x1417d4cd0
// hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::getValue   hkpointermap.h:257
namespace f4m_1417d4ce0 {
struct Table_1417d4ce0
{
    void** entries;   
};

void* hkPointerMap_getValue_2(Table_1417d4ce0* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_1417d4ce0

// @f4 0x1417d4ce0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getValue   hkserializemultimap.h:50
namespace f4m_1417d4cf0 {
struct Table_1417d4cf0
{
    void* data;
};

void* hkSerializeMultiMap_getValue(Table_1417d4cf0* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_1417d4cf0

// @f4 0x1417d4cf0
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::getValue   hkserializemultimap.h:50
namespace f4m_1417d4d00 {
struct Table_1417d4d00
{
    void* data;
};

void* hkSerializeMultiMap_getValue_2(Table_1417d4d00* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_1417d4d00

// @f4 0x1417d4d00
// hkStringMap<char *,hkContainerHeapAllocator>::getValue   hkstringmap.h:143
namespace f4m_1417d4d10 {
void hkCachedHashMap_getValue();

void hkStringMap_getValue(void)
{
    hkCachedHashMap_getValue();
    return;
}
}   // namespace f4m_1417d4d10

// @f4 0x1417d4d10
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::getValue   hkstringmap.h:143
namespace f4m_1417d4d20 {
void hkCachedHashMap_getValue();

void hkStringMap_getValue_2(void)
{
    hkCachedHashMap_getValue();
    return;
}
}   // namespace f4m_1417d4d20

// @f4 0x1417d4d20
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::getValue   hkstringmap.h:143
namespace f4m_1417d4d30 {
void hkCachedHashMap_getValue();

void hkStringMap_getValue_3(void)
{
    hkCachedHashMap_getValue();
    return;
}
}   // namespace f4m_1417d4d30

// @f4 0x1417d4d30
// hkDataClass::getVersion   hkdataobject.inl:28
namespace f4m_1417d4d40 {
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
};


void hkDataClass_getVersion(Object* apArg1)
{
    apArg1->m0->vf3();
}
}   // namespace f4m_1417d4d40

// @f4 0x1417d4d40
// hkDataClassDict::getVersion   hkdataobjectdict.cpp:452
namespace f4m_1417d4d50 {
// src: PC_PDB_2019 0x1417d4d50  virtual int hkDataClassDict::getVersion() const
struct hkDataClassDict_getVersion
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int hkDataClassDict_getVersion::get() const
{
    return value;
}
}   // namespace f4m_1417d4d50

// @f4 0x1417d4d50
// hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_1417d4d60 {
void hkMapBase_getWithDefault(void* a, void* b, int64_t value);

// Forwards with the value widened.
void hkPointerMap_getWithDefault(void* a, void* b, int32_t value)
{
    hkMapBase_getWithDefault(a, b, value);
}
}   // namespace f4m_1417d4d60

// @f4 0x1417d4d60
// hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_1417d4d70 {
void hkMapBase_getWithDefault();

void hkPointerMap_getWithDefault_2(void)
{
    hkMapBase_getWithDefault();
    return;
}
}   // namespace f4m_1417d4d70

// @f4 0x1417d4d70
// hkStringMap<char *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_1417d4d80 {
void hkCachedHashMap_getWithDefault();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault();
    return;
}
}   // namespace f4m_1417d4d80

// @f4 0x1417d4d80
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_1417d4d90 {
void hkCachedHashMap_getWithDefault();

void hkStringMap_getWithDefault_2(void)
{
    hkCachedHashMap_getWithDefault();
    return;
}
}   // namespace f4m_1417d4d90

// @f4 0x1417d4d90
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::getWithDefault   hkstringmap.h:87
namespace f4m_1417d4da0 {
// src: PC_PDB_2019 0x1417d4da0
class hkDataClassDict;
struct hkStringMapOperations;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
};

template <typename Value, typename Allocator>
class hkStringMap
{
public:
    Value getWithDefault(const char* key, Value def) const;

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x1417d4da0
template <>
hkDataClassDict* hkStringMap<hkDataClassDict*, hkContainerHeapAllocator>::getWithDefault(
    const char* key, hkDataClassDict* def) const
{
    return reinterpret_cast<hkDataClassDict*>(
        m_map.getWithDefault(reinterpret_cast<hkUlong>(key), reinterpret_cast<hkUlong>(def)));
}
}   // namespace f4m_1417d4da0

// @f4 0x1417d4da0
// BasicArrayImplementation<unsigned char>::getWorld   hkdataobjectdict.cpp:1298
namespace f4m_1417d4db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4db0

// @f4 0x1417d4db0
// BasicArrayImplementation<float>::getWorld   hkdataobjectdict.cpp:1298
namespace f4m_1417d4dc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_getWorld_2(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4dc0

// @f4 0x1417d4dc0
// BasicArrayImplementation<char *>::getWorld   hkdataobjectdict.cpp:1298
namespace f4m_1417d4dd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_getWorld_3(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4dd0

// @f4 0x1417d4dd0
// BasicArrayImplementation<hkDataArrayImpl *>::getWorld   hkdataobjectdict.cpp:1298
namespace f4m_1417d4de0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_getWorld_4(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4de0

// @f4 0x1417d4de0
// BasicArrayImplementation<hkDataObjectImpl *>::getWorld   hkdataobjectdict.cpp:1298
namespace f4m_1417d4df0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_getWorld_5(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4df0

// @f4 0x1417d4df0
// ArrayOfTuplesImplementation::getWorld   hkdataobjectdict.cpp:1804
namespace f4m_1417d4e00 {
struct StructArrayStorage;

struct StructArrayObject {
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* storage;

    const StructArrayStorage* ArrayOfTuplesImplementation_getWorld() const;
};

const StructArrayStorage* StructArrayObject::ArrayOfTuplesImplementation_getWorld() const
{
    return storage;
}
}   // namespace f4m_1417d4e00

// @f4 0x1417d4e00
// RealArrayView::getWorld   hkdataobjectdict.cpp:1945
namespace f4m_1417d4e10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* RealArrayView_getWorld(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1417d4e10

// @f4 0x1417d4e10
// StructArrayImplementation::getWorld   hkdataobjectdict.cpp:2638
namespace f4m_1417d4e20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* StructArrayImplementation_getWorld(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1417d4e20

// @f4 0x1417d4e20
// VariableIntArrayImplementation::getWorld   hkdataobjectdict.cpp:1369
namespace f4m_1417d4e30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* VariableIntArrayImplementation_getWorld(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1417d4e30

// @f4 0x1417d4e30
// VecArrayImplementation::getWorld   hkdataobjectdict.cpp:2002
namespace f4m_1417d4e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* VecArrayImplementation_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4e40

// @f4 0x1417d4e40
// ArrayOfTuplesImplementation::View::getWorld   hkdataobjectdict.cpp:1667
namespace f4m_1417d4e50 {
// ArrayOfTuplesImplementation_View_getWorld: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1417d4e50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_1417d4e50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1417d4e50* inner;  // 10

    void ArrayOfTuplesImplementation_View_getWorld();
};

void Object_1417d4e50::ArrayOfTuplesImplementation_View_getWorld()
{
    inner->Unk07();
}
}   // namespace f4m_1417d4e50

// @f4 0x1417d4e50
// hkDataClassDict::getWorld   hkdataobjectdict.cpp:442
namespace f4m_1417d4e60 {
// hkDataClassDict_getWorld: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkDataClassDict_getWorld(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417d4e60

// @f4 0x1417d4e60
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::hasKey   hkstringmap.h:75
namespace f4m_1417d4e70 {
unsigned __int64 hkCachedHashMap_findKey(unsigned __int64, unsigned __int64);
void hkCachedHashMap_isValid(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 hkStringMap_hasKey(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = hkCachedHashMap_findKey(auiArg0, auiArg2);
	hkCachedHashMap_isValid(auiArg0, auiArg1, r0);
	return auiArg1;
}
}   // namespace f4m_1417d4e70

// @f4 0x1417d4ea0
// StructArrayImplementation::Object::hasMember   hkdataobjectdict.cpp:2415
namespace f4m_1417d4eb0 {
struct _hkDataObject_MemberHandle;
struct hkDataObject_Handle;
struct hkDataClass_MemberInfo;
class hkDataObject_Value;
class hkDataClassImpl;
class hkDataArrayImpl;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char* name) = 0;
    virtual unsigned hasMember(const char* name) const = 0;
    virtual int getMemberIterator() const = 0;
    virtual unsigned isValid(int iterator) const = 0;
    virtual int getNextMember(int iterator) const = 0;
    virtual const char* getMemberName(int iterator) const = 0;
    virtual const hkDataObject_Value getMemberValue(int iterator) const = 0;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const char* asString(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const hkReal* asVec(const _hkDataObject_MemberHandle* handle, int size) = 0;
    virtual hkReal asReal(const _hkDataObject_MemberHandle* handle) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkInt64 value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, int value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkReal* value, int size) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkReal value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value) = 0;
    virtual void getMemberInfo(const _hkDataObject_MemberHandle* handle, hkDataClass_MemberInfo& info) = 0;
    virtual unsigned isSet(const _hkDataObject_MemberHandle* handle) = 0;
    virtual unsigned createdDuringPatching() const = 0;
    virtual void destroy() = 0;
    virtual void destroyMember(const char* name) = 0;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle*>& handles) const = 0;
};

namespace
{
struct InternedString
{
    const char* m_string;
};
}

class hkDataArrayImpl : public hkDataRefCounted
{};

struct StructArrayImplementation : hkDataArrayImpl
{
    struct Object : hkDataObjectImpl
    {
        virtual unsigned hasMember(const char* name) const;
        virtual InternedString internString(const char* name) const;

        StructArrayImplementation* m_array;
    };

    struct Member
    {
        InternedString m_name;
        hkDataArrayImpl* m_values;
    };

    hkArrayBase<Member> m_members;
};

// src: PC_PDB_2019 0x1417d4eb0
unsigned StructArrayImplementation::Object::hasMember(const char* name) const
{
    const InternedString key = internString(name);
    for (int i = 0; i < m_array->m_members.getSize(); ++i)
    {
        if (key.m_string == m_array->m_members[i].m_name.m_string)
            return 1;
    }
    return 0;
}
}   // namespace f4m_1417d4eb0

// @f4 0x1417d4f00
// hkDataObjectDict::hasMember   hkdataobjectdict.cpp:1015
namespace f4m_1417d4f10 {
struct Inner_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Middle_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    Inner_1417d4f10* unk10;
};

struct Outer_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    Middle_1417d4f10* unk10;
};

struct Container_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

void* hkCachedHashMap_getWithDefault(Container_1417d4f10* container, void* key, void* unused);
void* hkString_strDup(void* key);
void hkCachedHashMap_insert(Container_1417d4f10* container, void* key, void* value);
void hkDataObjectDict_hasMember(Outer_1417d4f10* outer, void* value);

void hkDataObjectDict_hasMember_2(Outer_1417d4f10* outer, void* key)
{
    Middle_1417d4f10* middle = outer->unk10;
    Inner_1417d4f10* inner = middle->unk10;
    Container_1417d4f10* container = (Container_1417d4f10*)inner->unk10;

    void* value;
    if (key != 0)
    {
        value = hkCachedHashMap_getWithDefault((Container_1417d4f10*)((uint8_t*)container + 0x78), key, 0);
        if (value == 0)
        {
            void* created = hkString_strDup(key);
            value = created;
            hkCachedHashMap_insert((Container_1417d4f10*)((uint8_t*)container + 0x78), created, created);
        }
    }
    else
    {
        value = 0;
    }

    hkDataObjectDict_hasMember(outer, value);
}
}   // namespace f4m_1417d4f10

// @f4 0x1417d4fe0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417d4ff0 {
struct hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Open-addressing pointer map: key -> chain head index.
struct IndexMap {
    void* elem;
    int numElems;
    int hashMod;

    uint64_t hkMapBase_getWithDefault(uint64_t key, uint64_t defaultValue) const;
    int hkMapBase_insert(hkMemoryAllocator* allocator, uint64_t key, uint64_t value);
};

// One value in a key's chain; next is the index of the following value or -1.
struct ChainValue {
    uint64_t value;
    int next;
};

// A multi-map: each key owns a linked chain of values stored in one array.
struct MultiMap {
    ChainValue* valueChain;
    int size;
    int capacityAndFlags;
    IndexMap indexMap;
    int freeChainStart;

    int hkSerializeMultiMap_getFreeIndex();
    int hkSerializeMultiMap_insert(uint64_t key, const uint64_t& value);
};

// Adds value to the front of key's chain.
int MultiMap::hkSerializeMultiMap_insert(uint64_t key, const uint64_t& value)
{
    int next = static_cast<int>(indexMap.hkMapBase_getWithDefault(key, static_cast<uint64_t>(-1)));
    int index = hkSerializeMultiMap_getFreeIndex();
    ChainValue& entry = valueChain[index];
    entry.value = value;
    entry.next = next;
    return indexMap.hkMapBase_insert(&hkContainerHeapAllocator_s_alloc, key, index);
}
}   // namespace f4m_1417d4ff0

// @f4 0x1417d5060
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::insert   hkserializemultimap.inl:33
namespace f4m_1417d5070 {
// hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*,hkPointerMap<...> >::insert  // src: PDB 1.10.155

typedef uint64_t hkUint64;
typedef uint32_t hkResult;

class hkDataClassDict;
class hkDataObjectDict;

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
	VALUE getWithDefault(KEY key, VALUE defaultValue) const;
	hkResult insert(hkMemoryAllocator& allocator, KEY key, VALUE value);
};

template <typename KEY, typename VALUE, typename ALLOCATOR>
class hkPointerMap : public hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> >
{
public:
	typedef hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > Base;

	hkUint64 getWithDefault(KEY key, VALUE defaultValue) const
	{
		return Base::getWithDefault((hkUint64)key, (hkUint64)defaultValue);
	}

	hkResult insert(hkMemoryAllocator& allocator, KEY key, VALUE value)
	{
		return Base::insert(allocator, (hkUint64)key, (hkUint64)value);
	}
};

template <typename T>
class hkArray
{
public:
	T& operator[](int index)
	{
		return m_data[index];
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename KEY, typename VALUE, typename MAP>
class hkSerializeMultiMap
{
public:
	struct Pair
	{
		VALUE m_value;
		int m_next;
	};

	hkResult hkSerializeMultiMap_insert_2(KEY key, VALUE& value);

protected:
	int getFreeIndex();

	hkArray<Pair> m_pairs;
	MAP m_map;
};

template <typename KEY, typename VALUE, typename MAP>
hkResult hkSerializeMultiMap<KEY, VALUE, MAP>::hkSerializeMultiMap_insert_2(KEY key, VALUE& value)
{
	hkUint64 next = m_map.getWithDefault(key, -1);
	int nextIndex = (int)next;
	int index = getFreeIndex();
	Pair& pair = m_pairs[index];
	pair.m_value = value;
	pair.m_next = nextIndex;
	hkResult result = m_map.insert(hkContainerHeapAllocator_s_alloc, key, index);
	return result;
}

typedef hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> hkDataClassDictMap;
typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkDataClassDictMap> hkDataClassMultiMap;

template hkResult hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkDataClassDictMap>::hkSerializeMultiMap_insert_2(hkDataClassDict*, hkDataObjectDict*&);
}   // namespace f4m_1417d5070

// @f4 0x1417d5110
// StructArrayImplementation::Object::intern   hkdataobjectdict.cpp:2474
namespace f4m_1417d5120 {
struct Object;
struct Type1_10;
struct Type2_20;
struct Type3_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkDataWorldDict_ObjectTracker_intern(unsigned __int64);

unsigned __int64 StructArrayImplementation_Object_intern(Object* apThis, unsigned __int64 auiArg1)
{
	hkDataWorldDict_ObjectTracker_intern(apThis->p10->p20->p10->u10);
	return auiArg1;
}
}   // namespace f4m_1417d5120

// @f4 0x1417d5140
// hkDataWorldDict::ObjectTracker::intern   hkdataobjectdict.cpp:3172
namespace f4m_1417d5150 {
struct InternedString
{
    const char* text;
};

struct StringTable
{
    void* entries;
};

struct StringPool
{
    uint8_t poolState[0x78];
    StringTable strings;

    InternedString* hkDataWorldDict_ObjectTracker_intern(InternedString* result, const char* text);
};

const char* hkCachedHashMap_getWithDefault(StringTable* strings, const char* key, const char* fallback);
char* hkString_strDup(const char* text);
void hkCachedHashMap_insert(StringTable* strings, const char* key, const char* value);

InternedString* StringPool::hkDataWorldDict_ObjectTracker_intern(InternedString* result, const char* text)
{
    if (text)
    {
        const char* interned = hkCachedHashMap_getWithDefault(&strings, text, 0);
        if (!interned)
        {
            interned = hkString_strDup(text);
            hkCachedHashMap_insert(&strings, interned, interned);
        }
        result->text = interned;
    }
    else
    {
        result->text = 0;
    }
    return result;
}
}   // namespace f4m_1417d5150

// @f4 0x1417d51d0
// StructArrayImplementation::intern   hkdataobjectdict.cpp:2209
namespace f4m_1417d51e0 {
struct Object;
struct Type1_20;
struct Type2_10;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
};

struct Type1_20
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Type2_10
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkDataWorldDict_ObjectTracker_intern(unsigned __int64);

unsigned __int64 StructArrayImplementation_intern(Object* apThis, unsigned __int64 auiArg1)
{
	hkDataWorldDict_ObjectTracker_intern(apThis->p20->p10->u10);
	return auiArg1;
}
}   // namespace f4m_1417d51e0

// @f4 0x1417d5200
// hkDataClassDict::intern   hkdataobjectdict.cpp:360
namespace f4m_1417d5210 {
struct Inner_1417d5210 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* data;    // 10
};

struct View_1417d5210 {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner_1417d5210* inner;  // 10
};

void hkDataWorldDict_ObjectTracker_intern(void* data, void* result);

// src: reasoned; hkDataWorldDict_ObjectTracker_intern on the inner object +0x10 data into *result; returns result. Name unknown.
void* hkDataClassDict_intern(const View_1417d5210* view, void* result)
{
    hkDataWorldDict_ObjectTracker_intern(view->inner->data, result);
    return result;
}
}   // namespace f4m_1417d5210

// @f4 0x1417d5220
// hkDataObjectDict::intern   hkdataobjectdict.cpp:876
namespace f4m_1417d5230 {
struct Object;
struct Type1_10;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Type2_10
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkDataWorldDict_ObjectTracker_intern(unsigned __int64);

unsigned __int64 hkDataObjectDict_intern(Object* apThis, unsigned __int64 auiArg1)
{
	hkDataWorldDict_ObjectTracker_intern(apThis->p10->p10->u10);
	return auiArg1;
}
}   // namespace f4m_1417d5230

// @f4 0x1417d5250
// hkDataWorldDict::ObjectTracker::internClassNameHandle   hkdataobjectdict.cpp:3190
namespace f4m_1417d5260 {
// src: PC_PDB_2019 0x1417d5260

extern "C" void InternedStringHandle_ctor_2(void* sret);
extern "C" uint64_t hkCachedHashMap_getWithDefault(void* map, uint64_t key, uint64_t def);
extern "C" void hkCachedHashMap_insert(void* map, uint64_t key, uint64_t value);
extern "C" char* hkString_strDup(char const* str);
extern "C" void* DAT_142dc7e18[];

struct RefCounted_1417d5260 {
    void* vtable;
    union {
        uint32_t both;
        struct { uint16_t refCount; uint16_t memSize; } parts;
    } count;
    uint8_t pad[4];
    char* string;
};
struct Handle_1417d5260 {
    void* object;
    uint64_t pad;
    Handle_1417d5260() { InternedStringHandle_ctor_2(this); }
};
struct Tracker_1417d5260 {
    uint8_t pad00[0x78];
    uint8_t m_interns[0x18];
    uint8_t m_internedClassNames[0x18];
    uint8_t m_arraysFromClass[0x10];
    Handle_1417d5260 internClassNameHandle(char const* sin);
};

static inline void addref(RefCounted_1417d5260* o) {
    if (o->count.parts.memSize != 0) {
        long* word = (long*)&o->count.both;
        long oldv, newv;
        do {
            oldv = *word;
            newv = (oldv & 0xffff0000) | ((oldv + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newv, oldv) != oldv);
    }
}
static inline void releaseref(RefCounted_1417d5260* o) {
    if (o->count.parts.memSize != 0) {
        long* word = (long*)&o->count.both;
        long oldv, newv;
        do {
            oldv = *word;
            newv = (oldv & 0xffff0000) | ((oldv - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newv, oldv) != oldv);
        if ((newv & 0xffff) == 0) {
            void** vt = (void**)o->vtable;
            void (__fastcall* destroy)(void*) = (void (__fastcall*)(void*))vt[3];
            destroy(o);
        }
    }
}

Handle_1417d5260 Tracker_1417d5260::internClassNameHandle(char const* sin)
{
    Handle_1417d5260 result;
    if (sin == 0) return result;
    void* names = &m_internedClassNames;
    RefCounted_1417d5260* obj = (RefCounted_1417d5260*)hkCachedHashMap_getWithDefault(names, (uint64_t)sin, 0);
    if (obj == 0) {
        hkMemoryRouter* router = hkMemoryRouter::getInstancePtr();
        RefCounted_1417d5260* allocd = (RefCounted_1417d5260*)router->heap().blockAlloc(0x18);
        obj = allocd;
        if (obj != 0) {
            void* interns = &m_interns;
            char* s = (char*)hkCachedHashMap_getWithDefault(interns, (uint64_t)sin, 0);
            if (s == 0) {
                s = hkString_strDup(sin);
                hkCachedHashMap_insert(interns, (uint64_t)s, (uint64_t)s);
            }
            obj->count.both = 0xffff0001u;
            obj->vtable = DAT_142dc7e18;
            obj->string = s;
        } else {
            obj = 0;
        }
        hkCachedHashMap_insert(names, (uint64_t)obj->string, (uint64_t)obj);
    }
    addref(obj);
    if (result.object != 0) releaseref((RefCounted_1417d5260*)result.object);
    result.object = obj;
    return result;
}
}   // namespace f4m_1417d5260

// @f4 0x1417d53a0
// hkDataClassDict::internClassNameHandle   hkdataobjectdict.cpp:365
namespace f4m_1417d53b0 {
struct Inner_1417d53b0 {
    void* unk00;   // 00
    void* unk08;   // 08
    void* data;    // 10
};

struct View_1417d53b0 {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner_1417d53b0* inner;  // 10
};

void hkDataWorldDict_ObjectTracker_internClassNameHandle(void* data, void* result);

// src: reasoned; hkDataWorldDict_ObjectTracker_internClassNameHandle on the inner object +0x10 data into *result; returns result. Name unknown.
void* hkDataClassDict_internClassNameHandle(const View_1417d53b0* view, void* result)
{
    hkDataWorldDict_ObjectTracker_internClassNameHandle(view->inner->data, result);
    return result;
}
}   // namespace f4m_1417d53b0

// @f4 0x1417d5440
// StructArrayImplementation::Object::isSet   hkdataobjectdict.cpp:2427
namespace f4m_1417d5450 {
// A 16-byte slot in the array of struct objects; only the first pointer is
// inspected by the lookup.
struct StructArrayEntry {
    void* key;
    void* value;
};

// The array header reached from the object: data pointer then element count.
struct StructArrayHeader {
    void* allocator;
    void* reserved;
    StructArrayEntry* data;
    int32_t count;
};

// StructArrayImplementation::Object, virtual slot 26: linear search for a key.
struct StructArrayObject {
    void* reserved0;
    void* reserved1;
    StructArrayHeader* array;
};

int StructArrayImplementation_Object_isSet(StructArrayObject* thisPtr, void** keyPtr)
{
    StructArrayHeader* header = thisPtr->array;
    int64_t index = 0;
    int64_t count = header->count;
    if (count <= 0)
        return false;

    void* key = *keyPtr;
    StructArrayEntry* entry = header->data;
    do {
        if (key == entry->key)
            return true;
        ++index;
        ++entry;
    } while (index < count);
    return false;
}
}   // namespace f4m_1417d5450

// @f4 0x1417d5470
// hkDataObjectDict::isSet   hkdataobjectdict.cpp:1020
namespace f4m_1417d5480 {
struct _hkDataObject_MemberHandle
{
    void* field00;
    uint64_t field08;
    int64_t field10;
    void* field18;
};

struct hkDataObjectDictMemberData1407d5480
{
    void* field00;
    uint64_t field08;
};

struct hkDataObjectDict1407d5480
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    hkDataObjectDictMemberData1407d5480* field18;
    int field20;
    uint32_t field24;
    uint32_t field28;
};

class hkDataObjectDict
{
public:
    // src: PC_PDB_2019 0x1417d5480
    virtual unsigned int isSet(_hkDataObject_MemberHandle const* handle);
};

unsigned int hkDataObjectDict::isSet(_hkDataObject_MemberHandle const* handle)
{
    _hkDataObject_MemberHandle const* memberHandle = handle;
    hkDataObjectDict1407d5480* obj = reinterpret_cast<hkDataObjectDict1407d5480*>(this);
    if (memberHandle->field18)
        return 1;

    uint64_t index = 0;
    int64_t count = static_cast<int32_t>((obj->field20));
    if (count > 0)
    {
        void* key = memberHandle->field00;
        hkDataObjectDictMemberData1407d5480* members;
        members = obj->field18;
        do
        {
            if (members->field00 == key)
                return 1;
            ++index;
            members = reinterpret_cast<hkDataObjectDictMemberData1407d5480*>(reinterpret_cast<int8_t*>(members) + 0x10);
        } while (static_cast<int64_t>(index) < count);
    }
    return 0;
}
}   // namespace f4m_1417d5480

// @f4 0x1417d55a0
// hkStringMap<char *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_1417d55b0 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d55b0

// @f4 0x1417d55c0
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_1417d55d0 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_2(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d55d0

// @f4 0x1417d55e0
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_1417d55f0 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_3(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d55f0

// @f4 0x1417d5600
// StructArrayImplementation::Object::isValid   hkdataobjectdict.cpp:2453
namespace f4m_1417d5610 {
struct Inner_1417d5610 {
    char unk00[0x18];
    int count;  // 18
};

struct View_1417d5610 {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner_1417d5610* inner;  // 10
};

// src: reasoned; 1 when the index is below the inner count. Name unknown.
int StructArrayImplementation_Object_isValid(const View_1417d5610* view, int index)
{
    return index < view->inner->count;
}
}   // namespace f4m_1417d5610

// @f4 0x1417d5610
// hkDataObjectDict::isValid   hkdataobjectdict.cpp:849
namespace f4m_1417d5620 {
class hkDataClassDict;

// Ref-counted object base: vtable, memory size and reference count.
class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl();

    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    virtual unsigned int isValid(int it) const;

    const hkDataClassDict* m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d5620
// A member iterator is valid while it indexes one of the stored members.
unsigned int hkDataObjectDict::isValid(int it) const
{
    return it < m_memberData.m_size;
}
}   // namespace f4m_1417d5620

// @f4 0x1417d5620
// hkTypeManager::Type::isVoid   hktypemanager.h:146
namespace f4m_1417d5630 {
// src: reasoned; writes whether the first 32-bit value is 1 to *result and returns result. Name unknown.
bool* hkTypeManager_Type_isVoid(const int* value, bool* result)
{
    *result = *value == 1;
    return result;
}
}   // namespace f4m_1417d5630

// @f4 0x1417d5630
// hkArray<hkDataClassDict *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417d5640 {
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
}   // namespace f4m_1417d5640

// @f4 0x1417d5690
// hkArray<hkDataObjectDict *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417d56a0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1417d56a0

// @f4 0x1417d56f0
// hkArray<hkDataObjectImpl *,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1417d5700 {
// hkArray_pushBack_3: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void hkArray_pushBack_3(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_3(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_3(const uint64_t& t);
}   // namespace f4m_1417d5700

// @f4 0x1417d5790
// hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator>::remove   hkpointermap.h:209
namespace f4m_1417d57a0 {
void hkMapBase_remove(void*, void*);

void* hkPointerMap_remove(void* apArg1, void* apArg2)
{
    hkMapBase_remove(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d57a0

// @f4 0x1417d57c0
// hkStringMap<`anonymous namespace'::InternedStringRefCounted *,hkContainerHeapAllocator>::remove   hkstringmap.h:112
namespace f4m_1417d57d0 {
void hkCachedHashMap_remove(void*, void*);

void* hkStringMap_remove(void* apArg1, void* apArg2)
{
    hkCachedHashMap_remove(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d57d0

// @f4 0x1417d57e0
// hkStringMap<hkDataClassDict *,hkContainerHeapAllocator>::remove   hkstringmap.h:112
namespace f4m_1417d57f0 {
void hkCachedHashMap_remove(void*, void*);

void* hkStringMap_remove_2(void* apArg1, void* apArg2)
{
    hkCachedHashMap_remove(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417d57f0

// @f4 0x1417d58f0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::removeByIndex   hkserializemultimap.inl:76
namespace f4m_1417d5900 {
typedef unsigned __int64 hkUlong;

class Dummy;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void setValue(Iterator it, VAL val) { m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val = val; }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

struct hkContainerHeapAllocator;

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    typedef Dummy* Iterator;

    Iterator findKey(K key) const { return m_map.findKey(hkUlong(key)); }

    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    void setValue(Iterator it, V val) { m_map.setValue(it, hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Unlinks the value at index from the chain of key, recycling a slot. Returns the index that now
    // holds the element which followed it, or -1 when it was the last one.
    // src: PC_PDB_2019 0x1417d5900
    int removeByIndex(K key, int index)
    {
        int next = m_valueChain[index].next;
        int freed = next;
        if (next != -1)
        {
            // pull the following element into this slot and recycle its slot instead
            m_valueChain[index] = m_valueChain[next];
            next = index;
        }
        else
        {
            typename M::Iterator it = m_indexMap.findKey(key);
            int head = m_indexMap.getValue(it);
            if (head == index)
            {
                m_indexMap.setValue(it, -1);
                freed = index;
            }
            else if (m_valueChain[head].next == index)
            {
                m_valueChain[head].next = -1;
                freed = index;
            }
            else
            {
                // the chain has three or more links: move the head's value here and drop the head
                m_indexMap.setValue(it, m_valueChain[head].next);
                m_valueChain[index].value = m_valueChain[head].value;
                freed = head;
            }
        }
        m_valueChain[freed].next = m_freeChainStart;
        m_freeChainStart = freed;
        return next;
    }

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkDataClassDict;

template int hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::removeByIndex(hkDataClassDict* key, int index);
}   // namespace f4m_1417d5900

// @f4 0x1417d59d0
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::removeByIndex   hkserializemultimap.inl:76
namespace f4m_1417d59e0 {
struct Bucket_1417d59e0 { uint64_t key; int64_t value; };
struct Node_1417d59e0 { uint64_t data; int next; int pad; };

struct BucketMap_1417d59e0 { Bucket_1417d59e0* data; };

int hkMapBase_findKey(BucketMap_1417d59e0* map, void* key);

class Table_1417d59e0
{
public:
    Node_1417d59e0* nodes;      // 0x00
    uint64_t pad08;
    BucketMap_1417d59e0 map;    // 0x10
    uint64_t pad18;
    int freeHead;               // 0x20

    int hkSerializeMultiMap_removeByIndex(void* key, int index);
};

int Table_1417d59e0::hkSerializeMultiMap_removeByIndex(void* key, int index)
{
    Node_1417d59e0* node = &nodes[index];
    int result = node->next;
    int slot = result;
    if (result != -1) {
        *node = nodes[result];
        result = index;
    } else {
        int b = hkMapBase_findKey(&map, key);
        Bucket_1417d59e0* bucket = &map.data[b];
        slot = (int)bucket->value;
        if (slot == index) {
            bucket->value = -1;
            slot = index;
        } else {
            Node_1417d59e0* prev = &nodes[slot];
            int prevNext = prev->next;
            if (prevNext == index) {
                prev->next = -1;
                slot = index;
            } else {
                bucket->value = prevNext;
                nodes[index].data = nodes[slot].data;
            }
        }
    }
    nodes[slot].next = freeHead;
    freeHead = slot;
    return result;
}
}   // namespace f4m_1417d59e0

// @f4 0x1417d5ab0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::removeByValue   hkserializemultimap.inl:131
namespace f4m_1417d5ac0 {
struct TableEntry
{
    void* key;
    int32_t next;
    int32_t unk0C;
};

struct TableOwner
{
    TableEntry* entries;
};

struct KeyRecord
{
    void* key;
};

int32_t hkSerializeMultiMap_getFirstIndex(TableOwner* owner, void* key);
void hkSerializeMultiMap_removeByIndex_2(TableOwner* owner, void* argument, int32_t index);

// Looks up the chain head for the argument, walks the chain for the record's key and applies that entry.
void hkSerializeMultiMap_removeByValue(TableOwner* owner, void* argument, KeyRecord* record)
{
    int32_t index = hkSerializeMultiMap_getFirstIndex(owner, argument);
    if (index != -1)
    {
        void* key = record->key;
        TableEntry* entries = owner->entries;
        do
        {
            if (entries[index].key == key)
            {
                hkSerializeMultiMap_removeByIndex_2(owner, argument, index);
                return;
            }
            index = entries[index].next;
        } while (index != -1);
    }
}
}   // namespace f4m_1417d5ac0

// @f4 0x1417d5b30
// hkDataWorldDict::ObjectTracker::removeClassContent   hkdataobjectdict.cpp:2995
namespace f4m_1417d5b40 {
// src: RTTI for the data dictionary, stream and allocator types.
// src: Reasoned names for the dictionary member layouts and operations.
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataClassImpl* getParent() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual const void* getHandle() const;
    virtual hkDataClassImpl* getClass() const;

    int getExternalReferenceCount() const
    {
        return externalReferenceCount;
    }

    unsigned int externalReferenceCount : 16;
    int referenceCount;
};

struct ClassNameMap {
    void* entries;
    int size;
    int hashMask;
    void* stringStorage;
};

template <class T>
struct DictionaryMultiMap {
    struct Entry {
        T* value;
        int next;
    };

    Entry* entries;
    int size;
    int capacityAndFlags;
    void* keyEntries;
    int keyCount;
    int keyMask;
    int firstFree;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* memory, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void bufFree(void* memory, int bytes) = 0;
};

struct ObjectArray {
    hkDataObjectImpl** data;
    int size;
    int capacityAndFlags;

    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE = (-2147483647 - 1)
    };
};

struct LocalObjectArray : ObjectArray {
    hkDataObjectImpl** localMemory;
    int initialCapacity;
};

struct hkLifoAllocator {
    void* vtable;
    void* slabAllocator;
    int slabSize;
    char* cursor;
    char* end;
    char* firstNonLifoEnd;
};

struct hkOstream {
    void* vtable;
    int referenceState;
    void* writer;
    void* writerStorage;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern const char DAT_142dc95a0[];
extern const char DAT_142dc9610[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern const char* hkCachedHashMap_getWithDefault(const ClassNameMap* names, const char* name, const char* fallback);
extern int hkSerializeMultiMap_getFirstIndex(const DictionaryMultiMap<hkDataClassImpl>* classes, hkDataClassImpl* parent);
extern int hkSerializeMultiMap_getFirstIndex_2(const DictionaryMultiMap<hkDataObjectImpl>* objects, const char* name);
extern void hkSerializeMultiMap_removeKey(DictionaryMultiMap<hkDataObjectImpl>* objects, const char* name);
extern void hkDataObjectDict_selfDestruct(hkDataObjectImpl* object);
extern char* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int bytes);
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, char* memory, int bytes);
extern void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, ObjectArray* array, int elementSize);
extern void hkErrStream_ctor(hkOstream* stream, char* buffer, int capacity);
extern void hkErrStream_dtor(hkOstream* stream);
extern hkOstream& hkOstream_op_shift_left(hkOstream& stream, const char* text);
extern hkOstream& hkOstream_op_shift_left_2(hkOstream& stream, int value);
extern void hkError_messageWarning(int id, const char* message, const char* file, int line);

class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    void removeClass(hkDataClassImpl* dataClass);

private:
    ClassNameMap classNames;
    DictionaryMultiMap<hkDataClassImpl> subclasses;
    hkDataObjectImpl* worldObject;
    DictionaryMultiMap<hkDataObjectImpl> classObjects;
};

// src: Reasoned name from recursively removing a class's subclasses and instances.
void hkDataWorldDict::removeClass(hkDataClassImpl* dataClass)
{
    const char* name = dataClass->getName();
    const char* classKey = name ? hkCachedHashMap_getWithDefault(&classNames, name, 0) : 0;

    for (int index = hkSerializeMultiMap_getFirstIndex(&subclasses, dataClass); index != -1;
         index = subclasses.entries[index].next) {
        removeClass(subclasses.entries[index].value);
    }

    DictionaryMultiMap<hkDataObjectImpl>& objects = classObjects;
    int index = hkSerializeMultiMap_getFirstIndex_2(&objects, classKey);
    if (index == -1) {
        return;
    }

    LocalObjectArray instances;
    instances.data = 0;
    instances.size = 0;
    instances.capacityAndFlags = ObjectArray::DONT_DEALLOCATE;
    const int initialCapacity = 512;
    instances.initialCapacity = initialCapacity;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    char* memory = stack->cursor;
    char* next = memory + initialCapacity * sizeof(hkDataObjectImpl*);
    if (stack->slabSize >= initialCapacity * static_cast<int>(sizeof(hkDataObjectImpl*)) &&
        next <= stack->end) {
        stack->cursor = next;
    } else {
        memory = hkLifoAllocator_allocateFromNewSlab(stack, initialCapacity * sizeof(hkDataObjectImpl*));
    }

    instances.data = reinterpret_cast<hkDataObjectImpl**>(memory);
    instances.localMemory = instances.data;
    instances.capacityAndFlags = initialCapacity | ObjectArray::DONT_DEALLOCATE;
    do {
        hkDataObjectImpl* instance = objects.entries[index].value;
        if (instances.size == (instances.capacityAndFlags & ObjectArray::CAPACITY_MASK)) {
            hkArrayUtil_reserveMore(reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc), &instances, sizeof(instance));
        }
        instances.data[instances.size] = instance;
        ++instances.size;
        index = objects.entries[index].next;
    } while (index != -1);

    for (int i = 0; i < instances.size; ++i) {
        if (worldObject == instances.data[i]) {
            worldObject = 0;
        }
        const int externalReferences = instances.data[i]->getExternalReferenceCount();
        if (externalReferences > 0) {
            char message[512];
            hkOstream stream;
            hkErrStream_ctor(&stream, message, sizeof(message));
            hkDataClassImpl* instanceClass = instances.data[i]->getClass();
            int references = instances.data[i]->getExternalReferenceCount();
            const char* instanceName = instanceClass->getName();
            hkOstream_op_shift_left(
                hkOstream_op_shift_left_2(
                    hkOstream_op_shift_left(
                        hkOstream_op_shift_left(hkOstream_op_shift_left(stream, "The object of class "), instanceName),
                        DAT_142dc95a0),
                    references),
                DAT_142dc9610);
            hkError_messageWarning(0x760d3794, message, "Data\\Dict\\hkDataObjectDict.cpp", 3028);
            hkErrStream_dtor(&stream);
        }
        hkDataObjectDict_selfDestruct(instances.data[i]);
    }

    for (int i = 0; i < instances.size; ++i) {
        hkDataObjectImpl* instance = instances.data[i];
        if (--instance->referenceCount == 0) {
            delete instance;
        }
    }

    hkSerializeMultiMap_removeKey(&objects, classKey);

    memory = reinterpret_cast<char*>(instances.localMemory);
    instances.size = instances.localMemory == instances.data ? 0 : instances.size;
    unsigned long stackTlsIndex = hkMemoryRouter_s_memoryRouter;
    int allocationSize = (instances.initialCapacity * static_cast<int>(sizeof(hkDataObjectImpl*)) + 127) & -128;
    stack = static_cast<hkLifoAllocator*>(TlsGetValue(stackTlsIndex));
    int alignedSize = (allocationSize + 15) & -16;
    if (allocationSize <= stack->slabSize && memory + alignedSize == stack->cursor &&
        stack->firstNonLifoEnd != memory) {
        stack->cursor = memory;
    } else {
        hkLifoAllocator_slowBlockFree(stack, memory, alignedSize);
    }

    instances.size = 0;
    if (instances.capacityAndFlags >= 0) {
        reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(instances.data,
                              (instances.capacityAndFlags & ObjectArray::CAPACITY_MASK) *
                                  sizeof(hkDataObjectImpl*));
    }
}
}   // namespace f4m_1417d5b40

// @f4 0x1417d5ed0
// hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::removeKey   hkserializemultimap.inl:147
namespace f4m_1417d5ee0 {
// hkSerializeMultiMap_removeKey_2
// hkSerializeMultiMap<hkDataClassDict * __ptr64,hkDataClassDict * __ptr64,
//   hkPointerMap<hkDataClassDict * __ptr64,int,hkContainerHeapAllocator> >::removeKey
// src: PDB 1.10.155

class Dummy;

template<class T>
struct hkMapOperations {};

template<class K, class V, class Ops>
struct hkMapBase;

struct Entry {
    unsigned __int64 key;
    int value;
    int pad;
};

template<>
struct hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > {
    Entry* m_data;
    int m_size;
    int m_capacity;
    Dummy* findKey(unsigned __int64 key) const;
    void remove(Dummy* index);
};

struct ValueMap {
    Entry* m_data;
    int m_size;
    int m_capacity;
};

struct MultiMap {
    ValueMap m_values;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_keys;
    int m_firstFree;
};

void hkSerializeMultiMap_removeKey_2(MultiMap* self, unsigned __int64 key)
{
    Dummy* found = self->m_keys.findKey(key);
    int index = (int)found;
    int valueIndex = (int)self->m_keys.m_data[index].value;
    self->m_keys.remove(found);
    if (valueIndex == -1)
        return;

    Entry* values = self->m_values.m_data;
    int last = valueIndex;
    if (values[last].value != -1) {
        do {
            last = values[last].value;
        } while (values[last].value != -1);
    }
    values[last].value = self->m_firstFree;
    self->m_firstFree = valueIndex;
}
}   // namespace f4m_1417d5ee0

// @f4 0x1417d5f60
// hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> >::removeKey   hkserializemultimap.inl:147
namespace f4m_1417d5f70 {
typedef unsigned __int64 hkUlong;

class Dummy;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

struct hkContainerHeapAllocator;

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    typedef Dummy* Iterator;

    Iterator findKey(K key) const { return m_map.findKey(hkUlong(key)); }

    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    void remove(Iterator it) { m_map.remove(it); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Removes key and every value chained to it; the chain goes onto the free list.
    // src: PC_PDB_2019 0x1417d5f70
    void removeKey(K key)
    {
        typename M::Iterator it = m_indexMap.findKey(key);
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_valueChain[last].next != -1)
            {
                last = m_valueChain[last].next;
            }
            m_valueChain[last].next = m_freeChainStart;
            m_freeChainStart = index;
        }
    }

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkDataClassDict;

class hkDataObjectDict;

template void hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::removeKey(hkDataClassDict* key);
}   // namespace f4m_1417d5f70

// @f4 0x1417d5ff0
// StructArrayImplementation::removeMember   hkdataobjectdict.cpp:2362
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1417d6000 {
// StructArrayImplementation_removeMember: 156 bytes.
// Real name (PC_PDB_2019): StructArrayImplementation::removeMember
// Declaration: void StructArrayImplementation::removeMember(`anonymous namespace'::InternedString s)
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417d6000   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417d6000` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#define HK_FORCE_INLINE __forceinline

// src: Havok (hkMemUtil::memCpy<ELEMENT_SIZE>: copies whole aligned words, front to back)
namespace hkMemUtil {
template <int ELEMENT_SIZE, class T>
HK_FORCE_INLINE void memCpy(void* dst, const void* src, int nbytes)
{
    T* dstTyped = static_cast<T*>(dst);
    const T* srcTyped = static_cast<const T*>(src);
    for (int i = 0, j = 0; i < nbytes; i += ELEMENT_SIZE, j++)
    {
        dstTyped[j] = srcTyped[j];
    }
}
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    HK_FORCE_INLINE void removeAtAndCopy(int index)
    {
        m_size--;
        hkMemUtil::memCpy<8, unsigned __int64>(m_data + index, m_data + index + 1, (m_size - index) * sizeof(T));
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: Havok (hkDataRefCounted: reference counted, deleted through its virtual destructor)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    int m_externalCount;        // 08
    mutable int m_count;        // 0c
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::InternedString: a pooled name, equal when the pointers are)
struct InternedString
{
    bool operator==(const InternedString& other) const { return m_string == other.m_string; }

    const char* m_string;
};
}

// src: PC_PDB_2019 0x1417d6000
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        InternedString m_name;              // 00
        hkDataArrayImpl* m_values;          // 08
    };

    void removeMember(InternedString s);

    hkArrayBase<MemberData> m_memberData;   // 10
};

void StructArrayImplementation::removeMember(InternedString s)
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        MemberData& member = m_memberData[i];
        if (member.m_name == s)
        {
            member.m_values->removeReference();
            m_memberData.removeAtAndCopy(i);
            return;
        }
    }
}
}   // namespace f4m_1417d6000
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417d6090
// hkDataClassDict::removeMember   hkdataobjectdict.cpp:635
namespace f4m_1417d60a0 {
namespace {
typedef const char* InternedStringHandle;
struct InternedString { InternedStringHandle m_handle; };
}

class hkDataWorldDict;
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    void removeReference() const;
    void addReference() const;
private:
    int m_externalCount;
    int m_count;
};

class hkDataClassDict : public hkDataClassImpl {
    struct Enum;
    struct MemberInfo {
        InternedStringHandle m_name;
        const hkDataClassDict* m_owner;
        const void* m_type;
        const void* m_valuePtr;
    };
    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    // Q14: Pass the array to the reverse lookup so its size is reused for removal.
    static int findDeclaredMemberIndex(const hkArrayBase<MemberInfo>& members, InternedString name) {
        for (int i = members.getSize() - 1; i >= 0; --i) {
            if (members[i].m_name == name.m_handle)
                return i;
        }
        return -1;
    }

    const MemberInfo* findMember(InternedString name) const {
        const hkDataClassDict* cls = this;
        do {
            for (int i = 0; i < cls->m_memberInfo.getSize(); ++i) {
                if (cls->m_memberInfo[i].m_name == name.m_handle)
                    return &cls->m_memberInfo[i];
            }
            cls = cls->m_parent;
        } while (cls);
        return 0;
    }
public:
    hkResult removeMember(InternedString name);
};

// src: PC_PDB_2019 0x1417d60a0
hkResult hkDataClassDict::removeMember(InternedString name)
{
    const int index = findDeclaredMemberIndex(m_memberInfo, name);
    m_memberInfo.removeAtAndCopy(index);
    return findMember(name) ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace f4m_1417d60a0

// @f4 0x1417d6370
// hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle   hkdataobjectdict.cpp:3206
namespace f4m_1417d6380 {
struct Object;
struct Local10;
struct Result0;

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

Result0* hkCachedHashMap_getWithDefault(void*, unsigned __int64, unsigned int);
void hkCachedHashMap_remove(void*, void*, unsigned __int64);
void hkCachedHashMap_insert(void*, unsigned __int64, Result0*);

void hkDataWorldDict_ObjectTracker_replaceClassNameInInternHandle(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local10 kLocal10;
	if (auiArg1 != auiArg2)
	{
	Result0* r0 = hkCachedHashMap_getWithDefault(&apThis->k90, auiArg1, 0);
	hkCachedHashMap_remove(&apThis->k90, &kLocal10, auiArg1);
	r0->u10 = auiArg2;
	hkCachedHashMap_insert(&apThis->k90, auiArg2, r0);
	}
}
}   // namespace f4m_1417d6380

// @f4 0x1417d63e0
// BasicArrayImplementation<unsigned char>::reserve   hkdataobjectdict.cpp:1310
namespace f4m_1417d63f0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h, Common/Base/Types/hkBaseTypes.h

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserve(hkMemoryAllocator& alloc, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
    }

    return HK_SUCCESS;
}

struct Entry
{
    uint8_t unknown000[0x18];
    hkMemoryAllocator* unknown018;
};

// src: PDB 1.10.155 (member layout: the array's element type)
struct Object
{
    uint8_t unknown000[0x10];
    hkArrayBase<unsigned char> unknown010;
    Entry* unknown020;
};

void BasicArrayImplementation_reserve(Object* object, int value)
{
    object->unknown010._reserve(*object->unknown020->unknown018, value);
}
}   // namespace f4m_1417d63f0

// @f4 0x1417d6420
// BasicArrayImplementation<float>::reserve   hkdataobjectdict.cpp:1310
namespace f4m_1417d6430 {
struct hkArray_1417d6430
{
    float* data;                // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_1417d6430_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray_1417d6430* array, int newCapacity, int elemSize);

class BasicArrayImplementation_1417d6430
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray_1417d6430 array;    // 0x10
    Impl_1417d6430_Inner* owner;   // 0x20
};

void BasicArrayImplementation_1417d6430::Reserve(int n)
{
    hkArray_1417d6430* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, owner->allocator, arr, newCap, 4);
    }
}
}   // namespace f4m_1417d6430

// @f4 0x1417d6460
// BasicArrayImplementation<char *>::reserve   hkdataobjectdict.cpp:1310
namespace f4m_1417d6470 {
struct hkMemoryAllocator;
void hkArrayUtil_reserve(void* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t elementSize);

struct hkMemoryRouter {
    uint8_t unk00[0x18];
    hkMemoryAllocator* heap;
};

template <class T>
struct hkArray {
    __forceinline void reserve(hkMemoryAllocator* allocator, int32_t count) {
        int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < count) {
            int32_t doubled = capacity * 2;
            int32_t result;
            hkArrayUtil_reserve(&result, allocator, this, count < doubled ? doubled : count, sizeof(T));
        }
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Container {
    void BasicArrayImplementation_reserve_2(int32_t count);

    uint8_t unk00[0x10];
    hkArray<void*> items;
    hkMemoryRouter* router;
};

// Makes room for count items.
void Container::BasicArrayImplementation_reserve_2(int32_t count) {
    items.reserve(router->heap, count);
}
}   // namespace f4m_1417d6470

// @f4 0x1417d64a0
// BasicArrayImplementation<hkDataArrayImpl *>::reserve   hkdataobjectdict.cpp:1310
namespace f4m_1417d64b0 {
class hkMemoryAllocator;

struct hkResult
{
	hkResult() {}

	int m_enum;
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template <class T>
class hkArray
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void reserve(hkMemoryAllocator& alloc, int n)
	{
		const int capacity = getCapacity();
		if (capacity < n)
		{
			int doubled = capacity * 2;
			int newCapacity = n < doubled ? doubled : n;
			hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
		}
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkDataWorldDict
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	const void* const* vtable;
	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
	void* m_unk10;
	hkMemoryAllocator* m_allocator;
};

class hkDataArrayImpl
{
public:
	virtual ~hkDataArrayImpl();
	virtual void V01();
	virtual void V02();
	virtual void reserve(int n);

	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl
{
public:
	virtual void reserve(int n);

	hkArray<T> m_data;
	hkDataWorldDict* m_world;
};

// src: PC_PDB_2019 0x1417d64b0
template <>
void BasicArrayImplementation<hkDataArrayImpl*>::reserve(int n)
{
	m_data.reserve(m_world->getAllocator(), n);
}
}   // namespace f4m_1417d64b0

// @f4 0x1417d64e0
// BasicArrayImplementation<hkDataObjectImpl *>::reserve   hkdataobjectdict.cpp:1310
namespace f4m_1417d64f0 {
struct hkArray_1417d64f0
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_1417d64f0_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray_1417d64f0* array, int newCapacity, int elemSize);

class BasicArrayImplementation_1417d64f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray_1417d64f0 array;    // 0x10
    Impl_1417d64f0_Inner* owner;   // 0x20
};

void BasicArrayImplementation_1417d64f0::Reserve(int n)
{
    hkArray_1417d64f0* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, owner->allocator, arr, newCap, 8);
    }
}
}   // namespace f4m_1417d64f0

// @f4 0x1417d6520
// hkArray<hkDataClassImpl *,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1417d6530 {
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerTempAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d6530

// @f4 0x1417d6580
// hkArray<hkDataClass::Cinfo::Member,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1417d6590 {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct ArrayRecord
{
    uintptr_t key;
    void* value;
    void* context;
};

struct RecordArray
{
    ArrayRecord* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, RecordArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* hkArray_reserve_2(RecordArray* array, ArrayResult* result, int32_t requestedCapacity)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, array,
                       requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity,
                       sizeof(ArrayRecord));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace f4m_1417d6590

// @f4 0x1417d65e0
// ArrayOfTuplesImplementation::reserve   hkdataobjectdict.cpp:1824
namespace f4m_1417d65f0 {
class Target_1417d65f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(int offset);
};

struct View_1417d65f0 {
    char unk00[0x18];
    Target_1417d65f0* target;  // 18
    int stride;                // 20
};

// src: reasoned; slot 3 of the target with the index scaled by the stride. Name unknown.
void* ArrayOfTuplesImplementation_reserve(const View_1417d65f0* view, int index)
{
    return view->target->Slot03(view->stride * index);
}
}   // namespace f4m_1417d65f0

// @f4 0x1417d6600
// RealArrayView::reserve   hkdataobjectdict.cpp:1948
namespace f4m_1417d6610 {
class RealArrayView;

void RealArrayView_reserve(RealArrayView*)
{
}
}   // namespace f4m_1417d6610

// @f4 0x1417d6610
// StructArrayImplementation::reserve   hkdataobjectdict.cpp:2650
namespace f4m_1417d6620 {
struct Handler_1417d6620 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(uint32_t arg);
};

struct HandlerEntry_1417d6620 {
    uint64_t unk00;
    Handler_1417d6620* handler;
};

struct HandlerList_1417d6620 {
    uint64_t unk00;
    uint64_t unk08;
    HandlerEntry_1417d6620* entries;
    uint32_t unk18;
};

void StructArrayImplementation_reserve(HandlerList_1417d6620* list, uint32_t arg)
{
    for (int32_t i = 0; i < (int32_t)list->unk18; ++i) {
        list->entries[i].handler->unk18(arg);
    }
}
}   // namespace f4m_1417d6620

// @f4 0x1417d6670
// VariableIntArrayImplementation::reserve   hkdataobjectdict.cpp:1374
namespace f4m_1417d6680 {
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const
    {
        return **reinterpret_cast<hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x18);
    }
};

class hkDataArrayImpl : public hkReferencedObject {};

struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void reserve(int n);

    hkDataWorldDict* m_world;
    int m_arrayType;
    hkArrayBase<int> m_int32Array;
    hkArrayBase<hkInt64> m_int64Array;
    hkBool m_assigned;
};

// src: PC_PDB_2019 0x1417d6680
void VariableIntArrayImplementation::reserve(int n)
{
    switch (m_arrayType) {
    case 0:
        m_int32Array._reserve(m_world->getAllocator(), n);
        break;
    case 1:
        m_int64Array._reserve(m_world->getAllocator(), n);
        break;
    }
}
}   // namespace f4m_1417d6680

// @f4 0x1417d66e0
// VecArrayImplementation::reserve   hkdataobjectdict.cpp:2010
namespace f4m_1417d66f0 {
// src: PDB 1.10.155
class hkTypeManager
{
public:
    struct Type
    {
        // The type query gives the number of floats in each tuple.
        int hkTypeManager_Type_getTupleSize() const;
    };
};

// src: RTTI. The two counts track internal and external references.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: RTTI
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void reserve(int n) = 0;
};

// src: PDB 1.10.155
class hkDataWorldDict : public hkReferencedObject
{
public:
    class ObjectTracker;
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    // src: reasoned. Access to the allocator shared by arrays in this world.
    hkMemoryAllocator& getAllocator() const
    {
        return *m_allocator;
    }
};

// src: PC_PDB_2019 0x1417d66f0
struct VecArrayImplementation : hkDataArrayImpl
{
    hkArrayBase<float> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;

    virtual void reserve(int n);
};

// src: PC_PDB_2019 0x1417d66f0
void VecArrayImplementation::reserve(int n)
{
    const int tupleSize = m_type->hkTypeManager_Type_getTupleSize();
    m_data._reserve(m_world->getAllocator(), n * tupleSize);
}
}   // namespace f4m_1417d66f0

// @f4 0x1417d6740
// ArrayOfTuplesImplementation::View::reserve   hkdataobjectdict.cpp:1691
namespace f4m_1417d6750 {
// Does nothing (an empty override or callback).
void ArrayOfTuplesImplementation_View_reserve()
{
}
}   // namespace f4m_1417d6750

// @f4 0x1417d6750
// hkDataWorldDict::ObjectTracker::retrackDerivedClass   hkdataobjectdict.cpp:3105
namespace f4m_1417d6760 {
struct hkDataClassDict
{
    virtual void unusedSlot0() = 0;
    virtual void unusedSlot1() = 0;
    virtual void unusedSlot2() = 0;
    virtual void unusedSlot3() = 0;
    virtual hkDataClassDict* getParent() = 0;
};

struct hkDataWorldDict;

struct hkPointerMapNode1417d6760
{
    hkDataClassDict* m_value;
    int m_next;
};

int hkSerializeMultiMap_getFirstIndex(void* map, hkDataClassDict* key);
__declspec(noalias) int hkSerializeMultiMap_insert(void* map, hkDataClassDict* key, hkDataClassDict* const& value);
int hkSerializeMultiMap_removeByIndex_2(void* map, hkDataClassDict* key, int index);

struct hkSerializeMultiMap1417d6760
{
    hkPointerMapNode1417d6760* m_data;
    int m_count;

    int getFirstIndex(hkDataClassDict* key)
    {
        return hkSerializeMultiMap_getFirstIndex(this, key);
    }

    void removeByIndex(hkDataClassDict* key, int index)
    {
        hkSerializeMultiMap_removeByIndex_2(this, key, index);
    }

    void insert(hkDataClassDict* key, hkDataClassDict* const& value)
    {
        hkSerializeMultiMap_insert(this, key, value);
    }
};

struct hkDataWorldDict
{
    struct ObjectTracker
    {
        hkMemoryAllocator* m_allocator;
        char pad08[24];
        hkSerializeMultiMap1417d6760 m_derivedFromParent;

        void retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass);
    };
};

// src: PC_PDB_2019 0x1417d6760
void hkDataWorldDict::ObjectTracker::retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass)
{
    if (oldParent)
    {
        int index = m_derivedFromParent.getFirstIndex(oldParent);
        if (index != -1)
        {
            hkPointerMapNode1417d6760* entries = m_derivedFromParent.m_data;
            do
            {
                if (entries[index].m_value == klass)
                {
                    m_derivedFromParent.removeByIndex(oldParent, index);
                    break;
                }
                index = entries[index].m_next;
            } while (index != -1);
        }
    }
    hkDataClassDict* parent = klass->getParent();
    if (parent)
        m_derivedFromParent.insert(parent, klass);
}
}   // namespace f4m_1417d6760

// @f4 0x1417d67f0
// hkDataWorldDict::ObjectTracker::retrackRenamedClass   hkdataobjectdict.cpp:3129
namespace f4m_1417d6800 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

void hkDataWorldDict::ObjectTracker::retrackRenamedClass(const char* oldName, const char* newName)
{
    hkDataClassDict* c = findTrackedClass(oldName);
    const char* newNameIntern = intern(newName).getString();
    replaceClassNameInInternHandle(oldName, newNameIntern);
    m_classes.remove(oldName);
    m_classes.insert(newNameIntern, c);
}
}   // namespace f4m_1417d6800

// @f4 0x1417d68e0
// hkDataWorldDict::ObjectTracker::retractCastedObject   hkdataobjectdict.cpp:3146
namespace f4m_1417d68f0 {
// src: RTTI
class hkDataClassDict;

// src: RTTI
class hkDataObjectDict {
public:
    virtual void unk00();
    virtual void unk08();
    virtual hkDataClassDict* unk10() const;
};

// src: symbol map
struct hkContainerHeapAllocator;

// src: symbol map
template <class K, class V, class A>
class hkPointerMap;

// src: symbol map
template <class K, class V, class M>
class hkSerializeMultiMap {
public:
    // src: symbol map
    struct Entry {
        V value;
        int next;
    };

    int getNextIndex(int index) const { return m_entries[index].next; }
    V getValue(int index) const { return m_entries[index].value; }
    int removeByIndex(K key, int index);
    unsigned int insert(K key, const V& value);

    Entry* m_entries;
};

// The map's getFirstIndex(key): the map is the first argument.
int hkSerializeMultiMap_getFirstIndex_2(void* map, hkDataClassDict* key);

// src: RTTI
class hkDataWorldDict {
public:
    // src: PC_PDB_2019 hkDataWorldDict::ObjectTracker
    class ObjectTracker {
    public:
        void retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass);

        char unk00[0x50];
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                            hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };
};

// src: PC_PDB_2019 0x1417d68f0
void hkDataWorldDict::ObjectTracker::retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass)
{
    // The object being looked for; insert() below takes the parameter itself by reference.
    hkDataObjectDict* const target = obj;
    hkDataClassDict* oldClass = obj->unk10();
    for (int i = hkSerializeMultiMap_getFirstIndex_2(&m_objectsFromClass, oldClass); oldClass && i != -1;
         i = m_objectsFromClass.getNextIndex(i)) {
        if (target == m_objectsFromClass.getValue(i)) {
            m_objectsFromClass.removeByIndex(oldClass, i);
            m_objectsFromClass.insert(newClass, obj);
            oldClass = 0;
        }
    }
}
}   // namespace f4m_1417d68f0

// @f4 0x1417d6980
// StructArrayImplementation::Object::selfDestruct   hkdataobjectdict.cpp:2475
namespace f4m_1417d6990 {
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_selfDestruct()
{
}
}   // namespace f4m_1417d6990

// @f4 0x1417d6990
// hkDataClassDict::selfDestruct   hkdataobjectdict.cpp:714
namespace f4m_1417d69a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
    unsigned char m18;
    uint8_t pad19[0x17];
    void* m30;
    int m38;
    int m3c;
    void* m40;
    int m48;
    int m4c;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object4*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void InternedStringHandle_clear(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkDataClassDict_selfDestruct(Object* apArg1)
{
    int value2 = apArg1->m4c;
    Object3* value3 = apArg1->m10->m18;
    int value4 = 0;
    apArg1->m48 = value4;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m40, (value2 & 0x3fffffff) * 0x20);
    }
    apArg1->m40 = 0;
    apArg1->m4c = 0x80000000;
    int value13 = 0;
    if (apArg1->m38 > 0)
    {
        __int64 cur = 0;
        Object4* sub;
        do
        {
            sub = (Object4*)(*(void**)((uint8_t*)apArg1->m30 + cur));
            int value9 = sub->m14;
            sub->m10 = 0;
            if (value9 >= 0)
            {
                value3->vf4(sub->m8, (value9 & 0x3fffffff) * 0x10);
            }
            sub->m8 = 0;
            sub->m14 = 0x80000000;
            Object5* result3 = (Object5*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            result3->m58->vf2(sub, 0x18);
            cur = cur + 8;
            value13 = value13 + 1;
        } while (value13 < apArg1->m38);
    }
    int value14 = apArg1->m3c;
    apArg1->m38 = 0;
    if (value14 >= 0)
    {
        value3->vf4(apArg1->m30, (value14 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    InternedStringHandle_clear(&apArg1->m18);
}
}   // namespace f4m_1417d69a0

// @f4 0x1417d6ac0
// hkDataObjectDict::selfDestruct   hkdataobjectdict.cpp:802
namespace f4m_1417d6ad0 {
// Stand-ins for the Havok 2014 data-dictionary classes (hkDataObjectDict.cpp); layouts from PC_PDB_2019 and the
// game's field accesses.
namespace hkTypeManager
{
	struct Type;
}

class hkDataWorldDict : public hkReferencedObject
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	void* m_typeManager;               // 10
	hkMemoryAllocator* m_allocator;    // 18
};

class hkDataClassDict : public hkReferencedObject
{
public:
	struct MemberInfo
	{
		const char* m_name;            // 00
		const char* m_typeName;        // 08
		hkTypeManager::Type* m_type;   // 10
		const void* m_valuePtr;        // 18
	};

	hkDataWorldDict* getWorld() const { return m_world; }

	const MemberInfo* getMemberInfoByName(const char* name) const
	{
		for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
		{
			for (int i = 0; i < c->m_memberInfo.getSize(); i++)
			{
				if (c->m_memberInfo[i].m_name == name)
					return &c->m_memberInfo[i];
			}
		}
		return 0;
	}

	hkDataWorldDict* m_world;                   // 10
	const char* m_name;                         // 18
	int m_version;                              // 20
	hkRefPtr<hkDataClassDict> m_parent;         // 28
	hkArray<const char*> m_interfaces;          // 30
	hkArray<MemberInfo> m_memberInfo;           // 40
};

// Q14: hand-shaped. A by-value aggregate around the member name; it stands for the original's name handle/inline
// layer and makes MSVC colour the name first (rax), as the game's search loop does.
struct NameKey
{
	const char* m_name;
};

namespace
{
	class Union
	{
	public:
		void* m_p;
	};
}

// `anonymous namespace'::Union::clearArray(hkTypeManager::Type*, Union*, int, unsigned int)
void Union_clearArray(hkTypeManager::Type* type, Union* values, int count, unsigned int stride);

class hkDataObjectImpl : public hkReferencedObject
{
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		const char* m_memberName;   // 00
		Union m_value;              // 08
	};

	void hkDataObjectDict_selfDestruct();

	hkRefPtr<const hkDataClassDict> m_class;    // 10
	hkArrayBase<MemberData> m_memberData;       // 18
	hkUint32 m_createdDuringPatching;           // 28
};

// src: PC_PDB_2019 0x1417d6ad0
// hkDataObjectDict::selfDestruct
void hkDataObjectDict::hkDataObjectDict_selfDestruct()
{
	for (int i = 0; i < m_memberData.getSize(); i++)
	{
		const NameKey key = { m_memberData[i].m_memberName };
		const hkDataClassDict::MemberInfo* minfo = m_class->getMemberInfoByName(key.m_name);
		if (minfo)
		{
			Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
		}
	}
	m_memberData._clearAndDeallocate(m_class->getWorld()->getAllocator());
}
}   // namespace f4m_1417d6ad0

// @f4 0x1417d6bb0
// ByteArrayImplementation::setAll   hkdataobjectdict.cpp:1639
namespace f4m_1417d6bc0 {
class hkMemoryAllocator;

struct hkByteArray
{
    uint8_t* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t itemSize);

class ByteArrayImplementation
{
public:
    virtual ~ByteArrayImplementation();
    virtual void setAll(const uint8_t* vals, int n);

    uint8_t pad00[0x8];
    hkByteArray bytes;
    void* owner;
};

void hkString_memCpy(void* destination, const void* source, int count);

// src: PC_PDB_2019 0x1417d6bc0
void ByteArrayImplementation::setAll(const uint8_t* vals, int n)
{
    hkByteArray& array = bytes;
    int32_t capacity = static_cast<int32_t>(array.capacityAndFlags & 0x3FFFFFFFu);
    if (capacity < n)
    {
        hkResult result;
        int32_t doubled = capacity + capacity;
        int32_t newCapacity = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, *reinterpret_cast<hkMemoryAllocator**>(reinterpret_cast<uint8_t*>(owner) + 0x18), &array, newCapacity, 1);
    }
    (&array.size)[0] = n;
    hkString_memCpy(array.data, vals, n);
}
}   // namespace f4m_1417d6bc0

// @f4 0x1417d6c20
// RealArrayImplementation::setAll   hkdataobjectdict.cpp:1921
namespace f4m_1417d6c30 {
struct hkResult
{
	hkResult() {}
	int m_enum;
};

class hkMemoryAllocator;

struct hkContainerAllocator_1417d6c30
{
	char pad00[0x18];
	hkMemoryAllocator* m_allocator;   // 0x18
};

namespace hkArrayUtil
{
	hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
	void hkString_memCpy(void* dst, const void* src, int n);
}

template <class T>
struct hkArray_1417d6c30
{
	int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

	void _setSize(hkMemoryAllocator& alloc, int n)
	{
		int cap = getCapacity();
		if (cap < n)
		{
			int cap2 = 2 * cap;
			int newCap = (n < cap2) ? cap2 : n;
			hkArrayUtil::hkArrayUtil_reserve(alloc, this, newCap, sizeof(T));
		}
		m_size = n;
	}

	T* m_data;                  // 0x00
	int m_size;                 // 0x08
	int m_capacityAndFlags;     // 0x0c
};

// src: RTTI (class name)
class RealArrayImplementation
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void setAll(const float* vals, int n);

	char pad08[8];
	hkArray_1417d6c30<float> m_data;            // 0x10
	hkContainerAllocator_1417d6c30* m_world;    // 0x20
};

// src: PC_PDB_2019 0x1417d6c30
void RealArrayImplementation::setAll(const float* vals, int n)
{
	m_data._setSize(*m_world->m_allocator, n);
	hkString::hkString_memCpy(m_data.m_data, vals, n * sizeof(float));
}
}   // namespace f4m_1417d6c30

// @f4 0x1417d6ca0
// RealArrayView::setAll   hkdataobjectdict.cpp:1965
namespace f4m_1417d6cb0 {
void* hkString_memCpy(void* target, void* data, int bytes);

struct View_1417d6cb0 {
    char unk00[0x18];
    void* target;  // 18
};

// src: reasoned; hkString_memCpy on the target with the count scaled to bytes (4 per element). Name unknown.
void* RealArrayView_setAll(const View_1417d6cb0* view, void* data, int count)
{
    return hkString_memCpy(view->target, data, count * 4);
}
}   // namespace f4m_1417d6cb0

// @f4 0x1417d6cc0
// VariableIntArrayImplementation::setAll   hkdataobjectdict.cpp:1566
namespace f4m_1417d6cd0 {
// Allocator interface used by the arrays below.
class IMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

struct AllocatorOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    IMemoryAllocator* allocator;
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage;
ArrayResult hkArrayUtil_reserve(IMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Array storage whose capacity carries flags in its top bits; a negative capacity means the buffer is not owned.
struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Free(IMemoryAllocator* allocator)
    {
        storage.size = 0;
        if (storage.capacity >= 0) {
            allocator->Free(storage.data, GetCapacity() * sizeof(T));
        }
        storage.data = nullptr;
        storage.capacity = (int32_t)0x80000000;
    }

    void Reserve(IMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            hkArrayUtil_reserve(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

class ShortValueList {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void SetValue(int32_t index, int32_t value);

    void VariableIntArrayImplementation_setAll(const int16_t* values, int32_t count);

    uint64_t unk08;
    AllocatorOwner* owner;
    int32_t pending;
    FlaggedArray<int32_t> values;
    FlaggedArray<uint64_t> extra;
};

void ShortValueList::VariableIntArrayImplementation_setAll(const int16_t* source, int32_t count)
{
    if (pending != 0) {
        pending = 0;
        extra.Free(owner->allocator);
    }
    FlaggedArray<int32_t>& array = values;
    array.Reserve(owner->allocator, count);
    int32_t size = array.storage.size;
    int32_t n = count - size;
    int32_t* p = array.GetData() + size;
    for (int32_t i = 0; i < n; ++i) {
        p[i] = 0;
    }
    array.storage.size = count;
    for (int32_t i = 0; i < count; ++i) {
        SetValue(i, source[i]);
    }
}
}   // namespace f4m_1417d6cd0

// @f4 0x1417d6dc0
// VariableIntArrayImplementation::setAll   hkdataobjectdict.cpp:1580
namespace f4m_1417d6dd0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill) {
        _reserve(alloc, n);
        const int numToFill = n - m_size;
        T* dst = m_data + m_size;
        for (int i = 0; i < numToFill; ++i)
            dst[i] = fill;
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    hkMemoryAllocator* m_allocator;   // 18
};
class hkDataArrayImpl {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void setInt(int index, int val);

    uint64_t m_externalCount;   // 08
};
struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void setAll(const uint16_t* in, int size);
    hkDataWorldDict* m_world;            // 10
    int m_arrayType;                     // 18
    hkArrayBase<int> m_int32Array;       // 20
    hkArrayBase<int64_t> m_int64Array;   // 30
    bool m_assigned;                     // 40
};

// src: PC_PDB_2019 0x1417d6dd0
void VariableIntArrayImplementation::setAll(const uint16_t* in, int size) {
    if (m_arrayType != 0) {
        m_arrayType = 0;
        m_int64Array._clearAndDeallocate(m_world->getAllocator());
    }
    m_int32Array._setSize(m_world->getAllocator(), size, 0);
    for (int i = 0; i < size; ++i)
        setInt(i, in[i]);
}
}   // namespace f4m_1417d6dd0

// @f4 0x1417d6ec0
// VariableIntArrayImplementation::setAll   hkdataobjectdict.cpp:1550
namespace f4m_1417d6ed0 {
struct hkResult
{
    hkResult()
    {
    }
    int m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Deallocate(void* p, int size);
};

struct hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elemSize);
void hkString_memCpy(void* dst, const void* src, int size);

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Clear(hkMemoryAllocator& allocator)
    {
        int flags = m_capacityAndFlags;
        m_size = 0;
        if (flags >= 0)
        {
            void** vtbl = *(void***)&allocator;
            ((void(__cdecl*)(hkMemoryAllocator*, void*, int))vtbl[4])(&allocator, m_data, (flags & 0x3fffffff) * 8);
        }
    }
};

class hkDataWorldDict
{
public:
    char pad00[0x18];
    hkMemoryAllocator* m_allocator;
};

class hkDataArrayImpl
{
};

class VariableIntArrayImplementation : public hkDataArrayImpl
{
public:
    char pad08[8];
    hkDataWorldDict* m_world;
    int m_arrayType;
    char pad1c[4];
    hkArrayBase<int> m_int32Array;
    hkArrayBase<int64_t> m_int64Array;
    char m_assigned;

    // src: PC_PDB_2019 0x1417d6ed0
    virtual void setAll(const int* in, int size);
};

// src: PC_PDB_2019 0x1417d6ed0
void VariableIntArrayImplementation::setAll(const int* in, int size)
{
    if (m_arrayType)
    {
        hkDataWorldDict* world = m_world;
        m_arrayType = 0;
        hkMemoryAllocator* allocator = world->m_allocator;
        int capacity = m_int64Array.m_capacityAndFlags;
        m_int64Array.Clear(*allocator);
        m_int64Array.m_data = 0;
        m_int64Array.m_capacityAndFlags = 0x80000000;
    }

    hkArrayBase<int>& array = m_int32Array;
    int capacity = array.m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int newCapacity = size;
        if (size < capacity * 2)
            newCapacity = capacity * 2;
        hkMemoryAllocator* allocator = m_world->m_allocator;
        hkArrayUtil_reserve(*allocator, &array, newCapacity, 4);
    }

    int oldSize = array.m_size;
    int remaining = size - oldSize;
    int* end = array.m_data + oldSize;
    for (int i = 0; i < remaining; ++i)
        end[i] = 0;
    int& stored = array.m_size;
    stored = size;
    hkString_memCpy(array.m_data, in, size * 4);
}
}   // namespace f4m_1417d6ed0

// @f4 0x1417d6fa0
// VariableIntArrayImplementation::setAll   hkdataobjectdict.cpp:1561
namespace f4m_1417d6fb0 {
struct Object;

struct Object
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
};


void VariableIntArrayImplementation_setAll_2(Object* apArg1)
{
    apArg1->vf32();
}
}   // namespace f4m_1417d6fb0

// @f4 0x1417d6fb0
// VariableIntArrayImplementation::setAll   hkdataobjectdict.cpp:1536
namespace f4m_1417d6fc0 {
class FUN_1417d6fc0_Writer {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Reserve(int count);
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void WriteItem(int index, uint64_t value);

    void VariableIntArrayImplementation_setAll_3(const uint64_t* values, int count);
};

// Reserves room for the values, then writes each one in order.
void FUN_1417d6fc0_Writer::VariableIntArrayImplementation_setAll_3(const uint64_t* values, int count)
{
    Reserve(count);
    for (int index = 0; index < count; index++) {
        WriteItem(index, *values);
        values++;
    }
}
}   // namespace f4m_1417d6fc0

// @f4 0x1417d7010
// VariableIntArrayImplementation::setAll   hkdataobjectdict.cpp:1545
namespace f4m_1417d7020 {
struct Object;

struct Object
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void VariableIntArrayImplementation_setAll_4(Object* apArg1)
{
    apArg1->vf30();
}
}   // namespace f4m_1417d7020

// @f4 0x1417d7020
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2035
namespace f4m_1417d7030 {
class VecArrayImplementation;

void VecArrayImplementation_setAll(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7030

// @f4 0x1417d7030
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2034
namespace f4m_1417d7040 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_2(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7040

// @f4 0x1417d7040
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2036
namespace f4m_1417d7050 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_3(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7050

// @f4 0x1417d7050
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2037
namespace f4m_1417d7060 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_4(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7060

// @f4 0x1417d7060
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2038
namespace f4m_1417d7070 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_5(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7070

// @f4 0x1417d7070
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2039
namespace f4m_1417d7080 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_6(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7080

// @f4 0x1417d7080
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2040
namespace f4m_1417d7090 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_7(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7090

// @f4 0x1417d7090
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2024
namespace f4m_1417d70a0 {
namespace hkString
{
    void memCpy(void* dst, const void* src, int nbytes);
}

namespace hkTypeManager
{
    struct Type;
}

// Tuple size of an element type: the type's field at +0x10 when its tag (+0x00) is 9, otherwise -1.
int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* type);

// hkDataWorldDict (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.h): the dictionary that owns the array and
// allocates its storage. Only its start is known; the allocator pointer is what this function reads.
struct hkDataWorldDict
{
    void* vtable;                                   // 0x00
    unsigned short m_externalReferenceCount;        // 0x08  decremented by removeExternalReference
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
    void* unk10;                                    // 0x10
    hkMemoryAllocator* m_allocator;                 // 0x18
};

// hkDataArrayImpl: the array interface of the data dictionaries (hkDataRefCounted with the two reference counts,
// then 38 more virtuals in the game's vtable; setAll(const float*, int) is its slot 28). The reference counts
// are all this function needs of it.
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();

    unsigned short m_externalReferenceCount;        // 0x08
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
};

// src: PC_PDB_2019 0x1417d70a0
class VecArrayImplementation : public hkDataArrayImpl
{
public:
    hkArrayBase<float> m_data;                      // 0x10
    hkDataWorldDict* m_world;                       // 0x20
    hkTypeManager::Type* m_type;                    // 0x28

    virtual void setAll(const float* data, int size);
};

// Replaces the array's contents with size tuples of floats (tupleSize floats each), copied from data. New elements
// are zero filled first: the inlined _setSize reserves (doubling the capacity) and appends the default value.
// src: PC_PDB_2019 0x1417d70a0
void VecArrayImplementation::setAll(const float* data, int size)
{
    const int tupleSize = hkTypeManager_Type_getTupleSize(m_type);

    // Q14: the element count is spelled out at both uses. With a named count the compiler keeps the capacity in
    // edx and loads the allocator only after the cmovl of the inlined reserve (the original: ecx, loads first).
    m_data._setSize(*m_world->m_allocator, tupleSize * size, 0.0f);
    hkString::memCpy(m_data.begin(), data, tupleSize * size * sizeof(float));
}
}   // namespace f4m_1417d70a0

// @f4 0x1417d7140
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2033
namespace f4m_1417d7150 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_8(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7150

// @f4 0x1417d7150
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2043
namespace f4m_1417d7160 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_9(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7160

// @f4 0x1417d7160
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2041
namespace f4m_1417d7170 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_10(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7170

// @f4 0x1417d7170
// VecArrayImplementation::setAll   hkdataobjectdict.cpp:2042
namespace f4m_1417d7180 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_11(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7180

// @f4 0x1417d7180
// ArrayOfTuplesImplementation::View::setAll   hkdataobjectdict.cpp:1706
namespace f4m_1417d7190 {
struct VirtualObject_1417d7190;

struct Vtable_1417d7190 {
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
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void (*unk90)(VirtualObject_1417d7190* self, uint32_t value, uint8_t code);
};

struct VirtualObject_1417d7190 {
    Vtable_1417d7190* vtable;
};

struct Inner_1417d7190 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    VirtualObject_1417d7190* unk18;
};

struct Container_1417d7190 {
    uint64_t unk00;
    uint64_t unk08;
    Inner_1417d7190* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

void ArrayOfTuplesImplementation_View_setAll(Container_1417d7190* container, uint8_t* data, int count)
{
    uint32_t offset = 0;
    int64_t i = 0;
    while (i < count) {
        VirtualObject_1417d7190* vobj = container->unk10->unk18;
        vobj->vtable->unk90(vobj, container->unk18 + offset, data[i]);
        ++i;
        ++offset;
    }
}
}   // namespace f4m_1417d7190

// @f4 0x1417d7200
// ArrayOfTuplesImplementation::View::setAll   hkdataobjectdict.cpp:1722
namespace f4m_1417d7210 {
// src: reasoned (the backing array: Set in slot 18)
class Backing_14148a080
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Set(int32_t index, int32_t value); // slot 18
};

// src: reasoned
struct Impl_1417d7210
{
    uint8_t            unk00[0x18];
    Backing_14148a080* backing; // 0x18
};

// src: RTTI (ArrayOfTuplesImplementation::View)
struct ArrayOfTuplesView_1417d7210
{
    void ArrayOfTuplesImplementation_View_setAll_2(const int32_t* values, int32_t count);

    uint8_t         unk00[0x10];
    Impl_1417d7210* impl;  // 0x10
    int32_t         start; // 0x18
};

// Virtual slot 32: writes the values into the view's range of the backing array.
void ArrayOfTuplesView_1417d7210::ArrayOfTuplesImplementation_View_setAll_2(const int32_t* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        impl->backing->Set(start + i, values[i]);
    }
}
}   // namespace f4m_1417d7210

// @f4 0x1417d7280
// ArrayOfTuplesImplementation::View::setAll   hkdataobjectdict.cpp:1714
namespace f4m_1417d7290 {
// The object that receives one value per tuple.  The called entry is vtable
// slot 16 (offset 0x80).  src: reasoned name
class TupleSink {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void SetValue(int32_t index, float value);
};

// The implementation object behind a tuple view; its +0x18 member is the sink.
// src: reasoned name
struct TupleImpl {
    uint8_t m_pad[0x18];
    TupleSink* m_sink;  // +0x18
};

// The tuple view, whose 29th virtual function (slot 28) is below.
// src: RTTI (ArrayOfTuplesImplementation::View)
class View {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void SetValues(const float* values, int32_t count);

    uint8_t m_pad[0x08];
    TupleImpl* m_impl;  // +0x10
    int32_t m_base;     // +0x18
};

// Writes count values through the tuple sink, starting at the view's base index.
// src: reasoned name
void View::SetValues(const float* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        TupleSink* sink = m_impl->m_sink;
        sink->SetValue(m_base + i, values[i]);
    }
}
}   // namespace f4m_1417d7290

// @f4 0x1417d7300
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:148
namespace f4m_1417d7310 {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7310
void hkDataArrayImpl::setAll(unsigned char const* p, int n)
{
}
}   // namespace f4m_1417d7310

// @f4 0x1417d7310
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:147
namespace f4m_1417d7320 {
class hkDataArrayImpl
{
public:
    virtual void setAll(char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7320
void hkDataArrayImpl::setAll(char const* p, int n)
{
}
}   // namespace f4m_1417d7320

// @f4 0x1417d7320
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:149
namespace f4m_1417d7330 {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7330
void hkDataArrayImpl::setAll(unsigned short const* p, int n)
{
}
}   // namespace f4m_1417d7330

// @f4 0x1417d7330
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:150
namespace f4m_1417d7340 {
class hkDataArrayImpl
{
public:
    virtual void setAll(short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7340
void hkDataArrayImpl::setAll(short const* p, int n)
{
}
}   // namespace f4m_1417d7340

// @f4 0x1417d7340
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:151
namespace f4m_1417d7350 {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7350
void hkDataArrayImpl::setAll(unsigned int const* p, int n)
{
}
}   // namespace f4m_1417d7350

// @f4 0x1417d7350
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:152
namespace f4m_1417d7360 {
class hkDataArrayImpl
{
public:
    virtual void setAll(int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7360
void hkDataArrayImpl::setAll(int const* p, int n)
{
}
}   // namespace f4m_1417d7360

// @f4 0x1417d7360
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:153
namespace f4m_1417d7370 {
// src: PC_PDB_2019 (hkBool), 1 byte
class hkBool {
public:
    uint8_t m_bValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkBool* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7370
void hkDataArrayImpl::setAll(const hkBool* apValues, int n)
{
}
}   // namespace f4m_1417d7370

// @f4 0x1417d7370
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:156
namespace f4m_1417d7380 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const float* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7380
void hkDataArrayImpl::setAll(const float* apValues, int n)
{
}
}   // namespace f4m_1417d7380

// @f4 0x1417d7380
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:146
namespace f4m_1417d7390 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7390
void hkDataArrayImpl::setAll(const __int64* apValues, int n)
{
}
}   // namespace f4m_1417d7390

// @f4 0x1417d7390
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:157
namespace f4m_1417d73a0 {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkHalf* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73a0
void hkDataArrayImpl::setAll(const hkHalf* apValues, int n)
{
}
}   // namespace f4m_1417d73a0

// @f4 0x1417d73a0
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:154
namespace f4m_1417d73b0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73b0
void hkDataArrayImpl::setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace f4m_1417d73b0

// @f4 0x1417d73b0
// hkDataArrayImpl::setAll   hkdataobjectimpl.h:155
namespace f4m_1417d73c0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void hkDataArrayImpl_setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73c0
void hkDataArrayImpl::hkDataArrayImpl_setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace f4m_1417d73c0

// @f4 0x1417d73c0
// ArrayArrayImplementation::setArray   hkdataobjectdict.cpp:2145
namespace f4m_1417d73d0 {
// hkDataRefCounted: base with vtable and reference count  // src: PDB 1.10.155
class hkDataRefCounted {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;  // offset 0xC
};

// hkDataArrayImpl: array of pointers  // src: PDB 1.10.155
class hkDataArrayImpl : public hkDataRefCounted {
public:
    hkDataArrayImpl **m_data;  // offset 0x10
};

// BasicArrayImplementation<hkDataArrayImpl*> base  // src: PDB 1.10.155
class BasicArrayImplementation_hkDataArrayImpl {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;
    hkDataArrayImpl **m_data;  // offset 0x10
};

// ArrayArrayImplementation  // src: PDB 1.10.155
class ArrayArrayImplementation : public BasicArrayImplementation_hkDataArrayImpl {
public:
    void __fastcall ArrayArrayImplementation_setArray(int index, hkDataArrayImpl *impl);
};

// ArrayArrayImplementation::setArray  // src: PDB 1.10.155
void __fastcall ArrayArrayImplementation::ArrayArrayImplementation_setArray(int index, hkDataArrayImpl *impl)
{
    if (impl != nullptr)
        ++impl->m_count;
    hkDataArrayImpl *old = this->m_data[index];
    if (old != nullptr)
    {
        if (--old->m_count == 0)
        {
            void (**vtable)(hkDataRefCounted *, int) = (void (**)(hkDataRefCounted *, int))old->__vtable;
            vtable[0](old, 1);
        }
    }
    this->m_data[index] = impl;
}
}   // namespace f4m_1417d73d0

// @f4 0x1417d7420
// ArrayOfTuplesImplementation::setArray   hkdataobjectdict.cpp:1844
namespace f4m_1417d7430 {
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorld;
class hkDataWorldDict;
class hkHalf;
class hkBool;
struct hkResult;
struct hkStridedBasicArray;

// src: PDB 1.10.155 for the type names. The subtype names describe the values copied below.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER
    };

    struct Type
    {
        SubType m_subType;
    };
};

// src: RTTI and the reference-counted base layout.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

private:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: PDB 1.10.155 for the accessors and mutators.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual int getSize() const;
    virtual void clear();
    virtual void reserve(int size);
    virtual void setSize(int size);
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual hkHalf asHalf(int index) const;
    virtual void setHalf(int index, hkHalf value);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& array);

    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual int64_t asInt64(int index) const;
    virtual void setInt64(int index, int64_t value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* source);

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual void setAll(const signed char* values, int size);
    virtual void setAll(const char* values, int size);
    virtual void setAll(const unsigned char* values, int size);
    virtual void setAll(const short* values, int size);
    virtual void setAll(const unsigned short* values, int size);
    virtual void setAll(const int* values, int size);
    virtual void setAll(const unsigned int* values, int size);
    virtual void setAll(const int64_t* values, int size);
    virtual void setAll(const uint64_t* values, int size);
    virtual void setAll(const float* values, int size);
    virtual void setAll(const hkBool* values, int size);
    virtual void setAll(const hkHalf* values, int size);
    virtual void reservedArraySlot();
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d7430 for the tuple array layout.
struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    virtual void setArray(int idx, hkDataArrayImpl* src);

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

// src: PC_PDB_2019 0x1417d7430
void ArrayOfTuplesImplementation::setArray(int idx, hkDataArrayImpl* src)
{
    // Q14: Keep a reference to the tuple width for the start calculation and the loop bounds.
    const int& tupleCount = m_tupleCount;
    // Q14: Use the same local for the incoming tuple index and each element loop.
    int element = idx;
    const int tupleStart = tupleCount * element;
    const int subtype = src->getType()->m_subType;
    switch (subtype)
    {
    case hkTypeManager::SUB_TYPE_BYTE:
        for (element = 0; element < tupleCount; ++element)
        {
            const int value = src->asInt(element);
            m_impl->setInt(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_REAL:
        for (element = 0; element < tupleCount; ++element)
        {
            const float value = src->asReal(element);
            m_impl->setReal(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CLASS:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CSTRING:
        for (element = 0; element < tupleCount; ++element)
        {
            const char* value = src->asString(element);
            m_impl->setString(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_POINTER:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_INT:
        for (element = 0; element < tupleCount; ++element)
        {
            if (src->getUnderlyingIntegerSize() == 0)
            {
                const int value = src->asInt(element);
                m_impl->setInt(tupleStart + element, value);
            }
            else
            {
                const int64_t value = src->asInt64(element);
                m_impl->setInt64(tupleStart + element, value);
            }
        }
        break;

    default:
        break;
    }
}
}   // namespace f4m_1417d7430

// @f4 0x1417d7640
// ArrayOfTuplesImplementation::View::setArray   hkdataobjectdict.cpp:1741
namespace f4m_1417d7650 {
// src: reasoned; the object the view forwards to
class Target_1417d7650 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24(int index, void* value);
};

struct Owner_1417d7650 {
    char unk00[0x18];
    Target_1417d7650* target;  // 18
};

struct View_1417d7650 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d7650* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 24 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setArray(const View_1417d7650* view, int index, void* value)
{
    view->owner->target->Slot24(index + view->base, value);
}
}   // namespace f4m_1417d7650

// @f4 0x1417d7660
// hkDataArrayImpl::setArray   hkdataobjectimpl.h:140
namespace f4m_1417d7670 {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7670
void hkDataArrayImpl::setHalf(int index, hkHalf val)
{
}
}   // namespace f4m_1417d7670

// @f4 0x1417d7670
// VariableIntArrayImplementation::setHalf   hkdataobjectdict.cpp:1474
namespace f4m_1417d7680 {
// VariableIntArrayImplementation, virtual function slot 26: writes one element of the array this
// object holds data for, and says nothing back. The index is signed and is not checked, so the
// caller is trusted to stay inside the array; the element count is left alone, which is why this is
// a write into an array that already exists rather than an append.
// src: RTTI (VariableIntArrayImplementation, virtual function slot 26)
// The slot was measured, not taken: this address is the entry 26 slots into the table at
// 0x142dc7fc8, and the complete object locator in the slot before that table names the same class
// (its type descriptor reads ".?AUVariableIntArrayImplementation@@", so the class is a struct). The
// entry holds this address itself rather than a thunk. Nothing in the image words the operation - the
// only symbols for this class are its vtable and its descriptor - so the member keeps its
// placeholder name.

// What the caller hands over to be stored: one value. Only this field is read.
struct ShortValue
{
    uint16_t value;
};

// The array, as far as this write reaches: the data pointer, and nothing else. The bytes before it
// are not touched here, so they stay unnamed.
struct VariableIntArrayImplementation
{
    uint8_t unknown00[0x20];   // +0x00
    int* elements;             // +0x20

    void VariableIntArrayImplementation_setHalf(int index, ShortValue value);
};

// Puts value into the element at index.
void VariableIntArrayImplementation::VariableIntArrayImplementation_setHalf(int index, ShortValue value)
{
    elements[index] = value.value;
}
}   // namespace f4m_1417d7680

// @f4 0x1417d7680
// hkDataArrayImpl::setHalf   hkdataobjectimpl.h:143
namespace f4m_1417d7690 {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void hkDataArrayImpl_setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7690
void hkDataArrayImpl::hkDataArrayImpl_setHalf(int index, hkHalf val)
{
}
}   // namespace f4m_1417d7690

// @f4 0x1417d7690
// ArrayOfTuplesImplementation::setImpl   hkdataobjectdict.cpp:1772
namespace f4m_1417d76a0 {
struct Cls_1417d76a0;

struct RefCounted_1417d76a0 {
    virtual void Release(int flag);
    uint8_t unk08[4];
    long refCount;
};

struct Cls_1417d76a0 {
    uint8_t unk00[0x18];
    RefCounted_1417d76a0* ptr18;
};

extern "C" void ArrayOfTuplesImplementation_setImpl(Cls_1417d76a0* self, RefCounted_1417d76a0* obj)
{
    if (obj != nullptr) {
        ++obj->refCount;
    }
    RefCounted_1417d76a0* old = self->ptr18;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            old->Release(1);
        }
    }
    self->ptr18 = obj;
}
}   // namespace f4m_1417d76a0

// @f4 0x1417d76e0
// ByteArrayImplementation::setInt64   hkdataobjectdict.cpp:1625
namespace f4m_1417d76f0 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d76f0 {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* elements;  // 10
};

// src: reasoned; stores byte i. Name unknown.
void ByteArrayImplementation_setInt64(Array_1417d76f0* array, int i, unsigned char value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d76f0

// @f4 0x1417d76f0
// VariableIntArrayImplementation::setInt64   hkdataobjectdict.cpp:1524
namespace f4m_1417d7700 {
struct IndexedPointerTable_1417d7700 {
    uint8_t unk00[0x18];
    int32_t state;          
    uint8_t unk1C[0x14];
    void** entries;         
    uint8_t unk38[0x08];
    uint8_t dirty;          
};

void VariableIntArrayImplementation_reallocateArray(IndexedPointerTable_1417d7700* table);

void VariableIntArrayImplementation_setInt64(IndexedPointerTable_1417d7700* table, int index, void* value)
{
    IndexedPointerTable_1417d7700& ref = *table;
    if (ref.state != 1)
        VariableIntArrayImplementation_reallocateArray(table);
    ref.dirty = 1;
    void*** slot = &ref.entries;
    size_t offset = static_cast<size_t>(static_cast<int64_t>(index));
    (*slot)[offset] = value;
}
}   // namespace f4m_1417d7700

// @f4 0x1417d7730
// ArrayOfTuplesImplementation::View::setInt64   hkdataobjectdict.cpp:1739
namespace f4m_1417d7740 {
// src: reasoned; the object the view forwards to
class Target_1417d7740 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20(int index, void* value);
};

struct Owner_1417d7740 {
    char unk00[0x18];
    Target_1417d7740* target;  // 18
};

struct View_1417d7740 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d7740* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 20 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setInt64(const View_1417d7740* view, int index, void* value)
{
    view->owner->target->Slot20(index + view->base, value);
}
}   // namespace f4m_1417d7740

// @f4 0x1417d7750
// hkDataArrayImpl::setInt64   hkdataobjectimpl.h:138
namespace f4m_1417d7760 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt64(int index, __int64 val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7760
void hkDataArrayImpl::setInt64(int index, __int64 val)
{
}
}   // namespace f4m_1417d7760

// @f4 0x1417d7760
// ByteArrayImplementation::setInt   hkdataobjectdict.cpp:1624
namespace f4m_1417d7770 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d7770 {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* elements;  // 10
};

// src: reasoned; stores byte i (a second accessor). Name unknown.
void ByteArrayImplementation_setInt(Array_1417d7770* array, int i, unsigned char value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d7770

// @f4 0x1417d7770
// VariableIntArrayImplementation::setInt   hkdataobjectdict.cpp:1494
namespace f4m_1417d7780 {
class DispatchInterface1417d7780_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t VariableIntArrayImplementation_setInt(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        *reinterpret_cast<uint32_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 4)) = static_cast<uint32_t>(arg3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 1;
        return value2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1417d7780_2a*>(arg1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 1;
    return callResult1;
}
}   // namespace f4m_1417d7780

// @f4 0x1417d77b0
// ArrayOfTuplesImplementation::View::setInt   hkdataobjectdict.cpp:1738
namespace f4m_1417d77c0 {
// src: reasoned; the object the view forwards to
class Target_1417d77c0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18(int index, void* value);
};

struct Owner_1417d77c0 {
    char unk00[0x18];
    Target_1417d77c0* target;  // 18
};

struct View_1417d77c0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d77c0* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 18 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setInt(const View_1417d77c0* view, int index, void* value)
{
    view->owner->target->Slot18(index + view->base, value);
}
}   // namespace f4m_1417d77c0

// @f4 0x1417d77d0
// hkDataArrayImpl::setInt   hkdataobjectimpl.h:137
namespace f4m_1417d77e0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt(int index, int val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d77e0
void hkDataArrayImpl::setInt(int index, int val)
{
}
}   // namespace f4m_1417d77e0

// @f4 0x1417d77e0
// hkDataClassDict::setMemberDefault   hkdataobjectdict.cpp:666
namespace f4m_1417d77f0 {
struct hkDataClassDict
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
};

struct Object2
{
    void* m0;
};

void hkDataClassDict_setMemberDefault(hkDataClassDict* apThis, void* name, void* valuePtr)
{
    int value7;
    int value;
    __int64 value2;
    void* value3;
    int cur;
    __int64 cur2;
    Object2* cur3;
    void* value8;
    value = apThis->m48 - 1;
    value2 = (__int64)value;
    value3 = (uint8_t*)apThis->m40 + (value2 << 5);
    if (value >= 0)
    {
        cur = value;
        cur2 = value2;
        cur3 = (Object2*)value3;
        do
        {
            if ((void*)cur3->m0 == (void*)name)
            {
                value7 = cur;
                goto L_35;
            }
            cur = cur - 1;
            cur2 = cur2 - 1;
            cur3 = (Object2*)((uint8_t*)cur3 - 0x20);
        } while ((cur2) >= 0);
    }
    value7 = -1;
L_35: ;
    value8 = apThis->m40;
    (*(void**)((uint8_t*)value8 + ((__int64)value7 << 5) + 0x18)) = valuePtr;
}
}   // namespace f4m_1417d77f0

// @f4 0x1417d7830
// PointerArrayImplementation::setObject   hkdataobjectdict.cpp:2093
namespace f4m_1417d7840 {
struct Counted1417d7840 {
    virtual ~Counted1417d7840();

    uint32_t unk08;
    uint32_t refCount;
};

struct Array1417d7840 {
    uint8_t unk00[0x10];
    Counted1417d7840** items;
};

// Stores a counted object at the index, taking a reference to it and dropping the old one.
void PointerArrayImplementation_setObject(Array1417d7840* array, int32_t index, Counted1417d7840* object)
{
    if (object)
        ++object->refCount;
    Counted1417d7840* old = array->items[index];
    if (old && --old->refCount == 0)
        delete old;
    array->items[index] = object;
}
}   // namespace f4m_1417d7840

// @f4 0x1417d7890
// StructArrayImplementation::setObject   hkdataobjectdict.cpp:2621
namespace f4m_1417d78a0 {
struct Entry_1417d78a0 {
    void* key;
    void* target;
};

struct Value_1417d78a0 {
    void* a;
    void* b;
    Value_1417d78a0() {}
    Value_1417d78a0(const Value_1417d78a0& o) : a(o.a), b(o.b) {}
};

struct Visitor_1417d78a0 {
    virtual void Delete(uint32_t flags);
    virtual void v1();
    virtual void v2();
    virtual Value_1417d78a0 Get(void* key);

    uint32_t pad08;
    int32_t refCount;
};

void hkDataArrayImpl_set(void* target, uint32_t id, const Value_1417d78a0& value);

class StructArrayImplementation_1417d78a0 {
public:
    char pad00[0x10];
    Entry_1417d78a0* entries;
    int32_t count;

    void StructArrayImplementation_setObject(uint32_t id, Visitor_1417d78a0* visitor);
};

void StructArrayImplementation_1417d78a0::StructArrayImplementation_setObject(uint32_t id, Visitor_1417d78a0* visitor)
{
    ++visitor->refCount;
    for (int i = 0; i < count; ++i) {
        Entry_1417d78a0* e = &entries[i];
        hkDataArrayImpl_set(e->target, id, visitor->Get(e->key));
    }
    if (--visitor->refCount == 0)
        visitor->Delete(1);
}
}   // namespace f4m_1417d78a0

// @f4 0x1417d7940
// ArrayOfTuplesImplementation::View::setObject   hkdataobjectdict.cpp:1740
namespace f4m_1417d7950 {
// src: reasoned; the object the view forwards to
class Target_1417d7950 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22(int index, void* value);
};

struct Owner_1417d7950 {
    char unk00[0x18];
    Target_1417d7950* target;  // 18
};

struct View_1417d7950 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d7950* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 22 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setObject(const View_1417d7950* view, int index, void* value)
{
    view->owner->target->Slot22(index + view->base, value);
}
}   // namespace f4m_1417d7950

// @f4 0x1417d7960
// hkDataArrayImpl::setObject   hkdataobjectimpl.h:139
namespace f4m_1417d7970 {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7970
void hkDataArrayImpl::setObject(int index, hkDataObjectImpl* val)
{
}
}   // namespace f4m_1417d7970

// @f4 0x1417d7970
// hkDataClassDict::setParent   hkdataobjectdict.cpp:709
namespace f4m_1417d7980 {
struct Parent
{
    virtual ~Parent();
    int state;
    int references;
};
struct Node
{
    virtual ~Node();
    void* type;
    void* name;
    void* members;
    void* defaults;
    Parent* parent;
    void hkDataClassDict_setParent(Parent* replacement);
};
// src: New Vegas Havok reference-counted parent assignment.
void Node::hkDataClassDict_setParent(Parent* replacement)
{
    if (replacement)
        ++replacement->references;
    Parent* previous = parent;
    if (previous && --previous->references == 0)
        delete previous;
    parent = replacement;
}
}   // namespace f4m_1417d7980

// @f4 0x1417d79c0
// RealArrayImplementation::setReal   hkdataobjectdict.cpp:1906
namespace f4m_1417d79d0 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d79d0 {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; stores float element i. Name unknown.
void RealArrayImplementation_setReal(Array_1417d79d0* array, int i, float value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d79d0

// @f4 0x1417d79d0
// RealArrayView::setReal   hkdataobjectdict.cpp:1939
namespace f4m_1417d79e0 {
// src: reasoned layout: an element array at +0x18
struct Array_1417d79e0 {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; stores float element i. Name unknown.
void RealArrayView_setReal(Array_1417d79e0* array, int i, float value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d79e0

// @f4 0x1417d79e0
// ArrayOfTuplesImplementation::View::setReal   hkdataobjectdict.cpp:1737
namespace f4m_1417d79f0 {
// src: reasoned; the object the view forwards to
class Target_1417d79f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16(int index, float value);
};

struct Owner_1417d79f0 {
    char unk00[0x18];
    Target_1417d79f0* target;  // 18
};

struct View_1417d79f0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d79f0* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 16 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setReal(const View_1417d79f0* view, int index, float value)
{
    view->owner->target->Slot16(index + view->base, value);
}
}   // namespace f4m_1417d79f0

// @f4 0x1417d7a00
// hkDataArrayImpl::setReal   hkdataobjectimpl.h:136
namespace f4m_1417d7a10 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setReal(int index, float val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7a10
void hkDataArrayImpl::setReal(int index, float val)
{
}
}   // namespace f4m_1417d7a10

// @f4 0x1417d7a10
// BasicArrayImplementation<unsigned char>::setSize   hkdataobjectdict.cpp:1314
namespace f4m_1417d7a20 {
// Resizes the owner's byte array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct1417d7a20(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d7a20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1417d7a20<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct1417d7a20(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context1417d7a20
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner1417d7a20
{
    void Resize(int n);

    char unk00[0x10];
    hkArrayBase1417d7a20<uint8_t> values;   // 10
    Context1417d7a20* context;              // 20
};

void Owner1417d7a20::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace f4m_1417d7a20

// @f4 0x1417d7a90
// BasicArrayImplementation<float>::setSize   hkdataobjectdict.cpp:1314
namespace f4m_1417d7aa0 {
// Resizes the owner's 32-bit array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct1417d7aa0(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d7aa0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1417d7aa0<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct1417d7aa0(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context1417d7aa0
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner1417d7aa0
{
    void Resize(int n);

    char unk00[0x10];
    hkArrayBase1417d7aa0<uint32_t> values;  // 10
    Context1417d7aa0* context;              // 20
};

void Owner1417d7aa0::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace f4m_1417d7aa0

// @f4 0x1417d7b10
// BasicArrayImplementation<char *>::setSize   hkdataobjectdict.cpp:1314
namespace f4m_1417d7b20 {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

struct AllocatorHolder
{
    uint8_t unknown000[0x18];
    void* allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    AllocatorHolder* holder;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void BasicArrayImplementation_setSize(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->allocator;
        hkArrayUtil_reserve(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace f4m_1417d7b20

// @f4 0x1417d7b90
// BasicArrayImplementation<hkDataArrayImpl *>::setSize   hkdataobjectdict.cpp:1314
namespace f4m_1417d7ba0 {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

struct AllocatorHolder
{
    uint8_t unknown000[0x18];
    void* allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    AllocatorHolder* holder;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void BasicArrayImplementation_setSize_2(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->allocator;
        hkArrayUtil_reserve(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace f4m_1417d7ba0

// @f4 0x1417d7c10
// BasicArrayImplementation<hkDataObjectImpl *>::setSize   hkdataobjectdict.cpp:1314
namespace f4m_1417d7c20 {
// Havok growable array base; the low 30 bits of m_capacityAndFlags hold the
// element capacity. // src: PDB 1.10.155
struct hkArrayBaseImpl {
	void** m_data;             // +0x00
	int m_size;                // +0x08
	int m_capacityAndFlags;    // +0x0c
};

struct hkResult {
	uint32_t code;
};

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

struct WorldImpl {
	char pad[0x18];
	void* m_allocator;         // +0x18
};

struct BasicArrayImplementationImpl {
	char pad[0x10];
	hkArrayBaseImpl m_data;    // +0x10
	WorldImpl* m_world;        // +0x20
};

// BasicArrayImplementation<hkDataObjectImpl*>::setSize  // src: PDB 1.10.155
void BasicArrayImplementation_setSize_3(BasicArrayImplementationImpl* thisPtr, int size)
{
	hkArrayBaseImpl* p_m_data = &thisPtr->m_data;
	int capacity = p_m_data->m_capacityAndFlags & 0x3FFFFFFF;
	if (capacity < size)
	{
		int doubled = capacity + capacity;
		int newCapacity = size;
		if (size < doubled)
			newCapacity = doubled;
		hkResult result;
		hkArrayUtil_reserve(&result, thisPtr->m_world->m_allocator, (void**)p_m_data, newCapacity, 8);
	}
	int oldSize = p_m_data->m_size;
	int added = size - oldSize;
	void** destination = p_m_data->m_data + oldSize;
	for (int i = 0; i < added; ++i)
		destination[i] = nullptr;
	p_m_data->m_size = size;
}
}   // namespace f4m_1417d7c20

// @f4 0x1417d7c90
// ArrayArrayImplementation::setSize   hkdataobjectdict.cpp:2157
namespace f4m_1417d7ca0 {
// src: PC_PDB_2019 0x1417d7ca0

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    unsigned short m_memSize;
    unsigned short m_flags;
    mutable int m_count;

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

struct hkDataWorldDict
{
    char m_pad[0x18];
    hkMemoryAllocator* m_allocator;
};

template <class T>
struct BasicArrayImplementation : public hkDataRefCounted
{
    hkArrayBase<T> m_data;       // +0x10
    hkDataWorldDict* m_world;    // +0x20

    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void setSize(int n) {}
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    void* m_extra;               // +0x28 (size 48)
    virtual void setSize(int n);
};

void ArrayArrayImplementation::setSize(int n)
{
    int sz = m_data.getSize();
    if (n < sz)
    {
        for (int i = n; i < m_data.getSize(); ++i)
        {
            if (m_data[i])
            {
                m_data[i]->removeReference();
            }
        }
    }
    m_data._setSize(*m_world->m_allocator, n, (hkDataArrayImpl*)0);
}
}   // namespace f4m_1417d7ca0

// @f4 0x1417d7d60
// ArrayOfTuplesImplementation::setSize   hkdataobjectdict.cpp:1828
namespace f4m_1417d7d70 {
class Target_1417d7d70 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(int offset);
};

struct View_1417d7d70 {
    char unk00[0x18];
    Target_1417d7d70* target;  // 18
    int stride;                // 20
};

// src: reasoned; slot 4 of the target with the index scaled by the stride. Name unknown.
void* ArrayOfTuplesImplementation_setSize(const View_1417d7d70* view, int index)
{
    return view->target->Slot04(view->stride * index);
}
}   // namespace f4m_1417d7d70

// @f4 0x1417d7d80
// RealArrayView::setSize   hkdataobjectdict.cpp:1949
namespace f4m_1417d7d90 {
class RealArrayView;

void RealArrayView_setSize(RealArrayView*)
{
}
}   // namespace f4m_1417d7d90

// @f4 0x1417d7d90
// StructArrayImplementation::setSize   hkdataobjectdict.cpp:2657
namespace f4m_1417d7da0 {
struct ChildEntry_1417d7da0 {
    uint64_t unk00;
    void* node;
};

struct ChildContainer_1417d7da0 {
    uint64_t unk00;
    uint64_t unk08;
    ChildEntry_1417d7da0* entries;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t mode;
    uint32_t unk34;
    uint32_t unk38;
};

struct ChildNodeVtable_1417d7da0 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*apply)(void* self, uint32_t mode);
};

struct ChildNode_1417d7da0 {
    ChildNodeVtable_1417d7da0* vtable;
};

void StructArrayImplementation_setSize(ChildContainer_1417d7da0* container, uint32_t mode)
{
    container->mode = mode;
    for (int i = 0; i < (int)container->unk18; ++i) {
        ChildNode_1417d7da0* node = (ChildNode_1417d7da0*)container->entries[i].node;
        node->vtable->apply(node, mode);
    }
}
}   // namespace f4m_1417d7da0

// @f4 0x1417d7e00
// VariableIntArrayImplementation::setSize   hkdataobjectdict.cpp:1409
namespace f4m_1417d7e10 {
// A growable array: element block, count and a capacity with flag bits.
struct IntArray
{
    void* data;              // 0x00
    int32_t size;            // 0x08
    uint32_t capacityFlags;  // 0x0c
};

// The variant array: a kind tag and one array per element width.
struct VariableIntArrayImplementation
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    void* allocatorOwner;    // 0x10
    int32_t kind;            // 0x18
    unsigned char pad1c[4];
    IntArray values32;       // 0x20
    IntArray values64;       // 0x30
    unsigned char empty;     // 0x40
};

// Grows the array to at least minCount elements of itemSize bytes.
extern "C" int32_t* hkArrayUtil_reserve(int32_t* result, void* functor, IntArray* array,
                                  int32_t minCount, uint32_t itemSize);

// Resizes one of the two arrays, zero-filling the new elements.
template <class T>
static __forceinline void ResizeArray(VariableIntArrayImplementation* self, IntArray& arrayRef, int32_t newSize)
{
    IntArray* array = &arrayRef;
    int32_t capacity = (int32_t)(array->capacityFlags & 0x3fffffff);
    if (capacity < newSize)
    {
        int32_t minCount = newSize;
        capacity += capacity;
        if (newSize < capacity)
            minCount = capacity;
        int32_t status;
        hkArrayUtil_reserve(&status, *(void**)((char*)self->allocatorOwner + 0x18), array, minCount, sizeof(T));
    }

    int32_t oldSize = array->size;
    int32_t count = newSize - oldSize;
    T* p = (T*)array->data + oldSize;
    for (int32_t i = 0; i < count; ++i)
        p[i] = 0;
    array->size = newSize;
}

// Sets the element count of the active array, growing it when needed.
extern "C" void VariableIntArrayImplementation_setSize(VariableIntArrayImplementation* self, int32_t newSize)
{
    switch (self->kind)
    {
    case 1:
        ResizeArray<int64_t>(self, self->values64, newSize);
        break;
    case 0:
        ResizeArray<int32_t>(self, self->values32, newSize);
        break;
    }

    if (newSize == 0)
        self->empty = 0;
}
}   // namespace f4m_1417d7e10

// @f4 0x1417d7f00
// VecArrayImplementation::setSize   hkdataobjectdict.cpp:2012
namespace f4m_1417d7f10 {
// VecArrayImplementation::setSize(int)
// src: PC_PDB_2019 0x1417d7f10 (function name, parameter names)
// src: PDB 1.10.155 (struct, class, member and method names, layouts and virtual slots of the stand-in types below)
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp (VecArrayImplementation: getAllocator, _getNumReal, setSize)

// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (private stand-in until include/ has it)
class hkTypeManager
{
public:
    class Type;
};

// hkTypeManager::Type::getTupleSize (src: PDB 1.10.155)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

// src: PDB 1.10.155 (class, member m_allocator)
class hkDataWorldDict
{
public:
    unsigned char unknown000[0x18];
    hkMemoryAllocator* m_allocator;
};

// src: Havok 2013.2.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (hkDataArrayImpl: its virtual slots up to setSize, in the SDK's order)
// src: PDB 1.10.155 (the class's layout; the 8 bytes after the table pointer are hkDataRefCounted's counts)
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;

    unsigned char unknown008[8];
};

// src: PDB 1.10.155 (struct, base, members m_data, m_world and m_type); Havok 2013.2.0 SDK hkDataObjectDict.cpp
struct VecArrayImplementation : public hkDataArrayImpl
{
    virtual hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int n);

    hkMemoryAllocator& getAllocator() const { return *m_world->m_allocator; }
    int _getNumReal() const { return hkTypeManager_Type_getTupleSize(m_type); }

    hkArrayBase<hkReal> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;
};

void VecArrayImplementation::setSize(int n)
{
    m_data._setSize(getAllocator(), n * _getNumReal(), 0);
}
}   // namespace f4m_1417d7f10

// @f4 0x1417d7fa0
// ArrayOfTuplesImplementation::View::setSize   hkdataobjectdict.cpp:1695
namespace f4m_1417d7fb0 {
// Does nothing (an empty override or callback).
void ArrayOfTuplesImplementation_View_setSize()
{
}
}   // namespace f4m_1417d7fb0

// @f4 0x1417d7fb0
// CstringArrayImplementation::setString   hkdataobjectdict.cpp:2113
namespace f4m_1417d7fc0 {
// A string array owned by an implementation object.  src: RTTI (CstringArrayImplementation)
class CstringArrayImplementation
{
public:
    void* m_unknown00;  // +0x00
    void* m_unknown08;  // +0x08
    char** m_pData;     // +0x10

    void SetAt(int aIndex, const char* apValue);  // virtual slot 14
};

extern "C" void hkString_strFree(void* apOld);
extern "C" char* hkString_strDup(const char* apValue);

// Replaces one entry, freeing the old string and duplicating the new one.
// src: reasoned name
void CstringArrayImplementation::SetAt(int aIndex, const char* apValue)
{
    hkString_strFree(m_pData[aIndex]);
    m_pData[aIndex] = apValue ? hkString_strDup(apValue) : 0;
}
}   // namespace f4m_1417d7fc0

// @f4 0x1417d8020
// ArrayOfTuplesImplementation::View::setString   hkdataobjectdict.cpp:1736
namespace f4m_1417d8030 {
// src: reasoned; the object the view forwards to
class Target_1417d8030 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14(int index, void* value);
};

struct Owner_1417d8030 {
    char unk00[0x18];
    Target_1417d8030* target;  // 18
};

struct View_1417d8030 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d8030* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 14 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setString(const View_1417d8030* view, int index, void* value)
{
    view->owner->target->Slot14(index + view->base, value);
}
}   // namespace f4m_1417d8030

// @f4 0x1417d8040
// hkDataArrayImpl::setString   hkdataobjectimpl.h:135
namespace f4m_1417d8050 {
void hkDataArrayImpl_setString()
{
}
}   // namespace f4m_1417d8050

// @f4 0x1417d8050
// hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator>::setValue   hkpointermap.h:263
namespace f4m_1417d8060 {
// src: reasoned; a 16-byte entry (pointer, then a 64-bit value)
struct Entry_1417d8060 {
    void* pointer;    // 00
    long long value;  // 08
};

struct Array_1417d8060 {
    Entry_1417d8060* entries;  // 00
};

// src: reasoned; stores the value of entry i. Name unknown.
void hkPointerMap_setValue(Array_1417d8060* array, int i, int value)
{
    array->entries[i].value = value;
}
}   // namespace f4m_1417d8060

// @f4 0x1417d8070
// VecArrayImplementation::setVec   hkdataobjectdict.cpp:1990
namespace f4m_1417d8080 {
// src: PC_PDB_2019 0x1417d8080 VecArrayImplementation::setVec
struct hkTypeManagerType;
int hkTypeManager_Type_getTupleSize(hkTypeManagerType* t);
struct VecArrayImplementation { char pad[0x10]; float* m_data; int m_size; int m_cap; void* m_world; hkTypeManagerType* m_type; };
void VecArrayImplementation_setVec(VecArrayImplementation* self, int index, const float* val)
{
  int n = hkTypeManager_Type_getTupleSize(self->m_type);
  for (int i = 0; i < n; i++) {
    self->m_data[index * n + i] = val[i];
  }
}
}   // namespace f4m_1417d8080

// @f4 0x1417d8180
// ArrayOfTuplesImplementation::View::setVec   hkdataobjectdict.cpp:1735
namespace f4m_1417d8190 {
// src: reasoned; the object the view forwards to
class Target_1417d8190 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(int index, void* value);
};

struct Owner_1417d8190 {
    char unk00[0x18];
    Target_1417d8190* target;  // 18
};

struct View_1417d8190 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d8190* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 12 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setVec(const View_1417d8190* view, int index, void* value)
{
    view->owner->target->Slot12(index + view->base, value);
}
}   // namespace f4m_1417d8190

// @f4 0x1417d81a0
// hkDataArrayImpl::setVec   hkdataobjectimpl.h:134
namespace f4m_1417d81b0 {
struct Obj_1417d81b0
{
    void hkDataArrayImpl_setVec();
};

void Obj_1417d81b0::hkDataArrayImpl_setVec()
{
}
}   // namespace f4m_1417d81b0

// @f4 0x1417d81b0
// hkDataClassDict::setVersion   hkdataobjectdict.cpp:606
namespace f4m_1417d81c0 {
struct Object_1417d81c0
{
    uint8_t unk00[0x20];
    uint32_t value; // 0x20
};

// Sets the 32-bit field at offset 0x20.
void hkDataClassDict_setVersion(Object_1417d81c0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_1417d81c0

// @f4 0x1417d81c0
// ArrayOfTuplesImplementation::swizzleObjectMember   hkdataobjectdict.cpp:1788
namespace f4m_1417d81d0 {
class hkDataWorldDict;

class hkDataRefCounted {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_externalCount;
    int m_count;

    hkDataRefCounted() : m_memSizeAndFlags(0), m_externalCount(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() {
        ++m_count;
    }

    void removeExternalReference() {
        if (--m_count == 0) {
            delete this;
        }
    }

    static void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkDataRefCounted));
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl {
    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    mutable ArrayOfTuplesImplementation* m_swizzle;

    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* impl, int tupleCount)
        : m_world(world)
        , m_impl(impl)
        , m_tupleCount(tupleCount)
        , m_swizzle(0)
    {}

    void setImpl(hkDataArrayImpl* impl) {
        if (impl) {
            impl->addExternalReference();
        }
        if (m_impl) {
            m_impl->removeExternalReference();
        }
        m_impl = impl;
    }

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
};

// src: PC_PDB_2019 0x1417d81d0
hkDataArrayImpl* ArrayOfTuplesImplementation::swizzleObjectMember(const char* name) const {
    if (!m_swizzle) {
        m_swizzle = new ArrayOfTuplesImplementation(m_world, 0, m_tupleCount);
        m_swizzle->addExternalReference();
    }
    m_swizzle->setImpl(m_impl->swizzleObjectMember(name));
    return m_swizzle;
}
}   // namespace f4m_1417d81d0

// @f4 0x1417d8290
// StructArrayImplementation::swizzleObjectMember   hkdataobjectdict.cpp:2682
namespace f4m_1417d82a0 {
int StructArrayImplementation_find(void* object);

struct Entry_1417d82a0 {
    void* unk00;   // 00
    void* value;   // 08
};

struct Object_1417d82a0 {
    void* unk00;               // 00
    void* unk08;               // 08
    Entry_1417d82a0* entries;  // 10
};

// src: reasoned; the value of the entry StructArrayImplementation_find selects. Name unknown.
void* StructArrayImplementation_swizzleObjectMember(Object_1417d82a0* object)
{
    return object->entries[StructArrayImplementation_find(object)].value;
}
}   // namespace f4m_1417d82a0

// @f4 0x1417d82c0
// ArrayOfTuplesImplementation::View::swizzleObjectMember   hkdataobjectdict.cpp:1657
namespace f4m_1417d82d0 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ImplBase_1417d82d0
{
public:
    virtual void Dummy00();
    virtual void Dummy08();
    virtual void Dummy10();
    virtual void Dummy18();
    virtual void Dummy20();
    virtual void Dummy28();
    virtual void Dummy30();
    virtual void Dummy38();
    virtual void Dummy40();
    virtual void Dummy48();
    virtual void* GetImpl();            // 0x50
};

namespace ArrayOfTuplesImplementation
{
    class View : public hkDataRefCounted
    {
    public:
        View(void* i, uint32_t idx) : impl((ImplBase_1417d82d0*)i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual View* ArrayOfTuplesImplementation_View_swizzleObjectMember();  // slot 10

        ImplBase_1417d82d0* impl;       // 0x10
        uint32_t index;                 // 0x18
    };
}

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::View::ArrayOfTuplesImplementation_View_swizzleObjectMember()
{
    void* source = impl->GetImpl();
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(source, index);
    return (View*)memory;
}
}   // namespace f4m_1417d82d0

// @f4 0x1417d8340
// hkDataArrayImpl::swizzleObjectMember   hkdataobjectimpl.h:129
namespace f4m_1417d8350 {
struct Obj_1417d8350
{
    void* hkDataArrayImpl_swizzleObjectMember();
};

void* Obj_1417d8350::hkDataArrayImpl_swizzleObjectMember()
{
    return 0;
}
}   // namespace f4m_1417d8350

// @f4 0x1417d8350
// hkDataWorldDict::ObjectTracker::trackClass   hkdataobjectdict.cpp:2908
namespace f4m_1417d8360 {
// src: PC_PDB_2019 0x1417d8360

struct hkStringMapOperations;
class hkDataWorldDict;

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorldDict* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
};

class hkDataClassDict : public hkDataClassImpl {
};

// src: PC_PDB_2019 0x1417c8ad0
template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int unk10;
};

template <typename V, typename ALLOC = hkContainerHeapAllocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, ALLOC>::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// src: PC_PDB_2019 0x1417d4ff0
template <typename K, typename V, typename M>
class hkSerializeMultiMap {
public:
    // Q14: noalias keeps the address-taken parameter in its register across the calls before it (the game's build knew this of the callee)
    unsigned int __declspec(noalias) insert(K k, const V& v);
};

// src: PC_PDB_2019 0x1417d8360
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        void trackClass(hkDataClassDict* klass);

        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
    };
};

// src: PC_PDB_2019 0x1417d8360
void hkDataWorldDict::ObjectTracker::trackClass(hkDataClassDict* klass)
{
    hkDataClassDict* parent = static_cast<hkDataClassDict*>(klass->getParent());
    if (!m_classes.isValid(m_classes.findKey(klass->getName()))) {
        m_classes.insert(klass->getName(), klass);
        if (parent) {
            m_derivedFromParent.insert(parent, klass);
        }
    }
}
}   // namespace f4m_1417d8360

// @f4 0x1417d83e0
// hkDataWorldDict::ObjectTracker::trackObject   hkdataobjectdict.cpp:2849
namespace f4m_1417d83f0 {
// addr: 0x1417d83f0
// src: reasoned; adds a class dictionary entry for an object and remembers the first object

class hkDataClassDict;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class DictObjBase_1417d83f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual hkDataClassDict* getClass();
};

class hkDataObjectDict : public DictObjBase_1417d83f0
{
};

class MapBase_1417d83f0
{
public:
    void* storage;
};

template <class K, class V, class M>
class hkSerializeMultiMap : public MapBase_1417d83f0
{
public:
    unsigned int insert(K key, V const& value);
};

typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > ClassMap_1417d83f0;

struct Holder_1417d83f0
{
    unsigned char unk00[0x48];
    hkDataObjectDict* first;
    ClassMap_1417d83f0 map;
};

void hkDataWorldDict_ObjectTracker_trackObject(Holder_1417d83f0* self, hkDataObjectDict* obj)
{
    hkDataObjectDict* o = obj;
    self->map.insert(obj->getClass(), obj);
    if (self->first == 0)
        self->first = o;
}
}   // namespace f4m_1417d83f0

// @f4 0x1417d8430
// hkDataWorldDict::ObjectTracker::trackStructArray   hkdataobjectdict.cpp:2860
namespace f4m_1417d8440 {
struct Key_1417d8440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void* unk30();   
};

struct Object_1417d8440
{
    void* unk00;               
    uint32_t unk08;            
    uint32_t unk0c;            
};

struct Map_1417d8440
{
    uint8_t unk00[0xa8];
    uint8_t table[1];          
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc;

void* hkMapBase_getWithDefault(void* map, void* key, uint32_t flags);
void* hkMapBase_insert(void* map, void* keyType, void* key, Object_1417d8440* entry);

void* hkDataWorldDict_ObjectTracker_trackStructArray(Map_1417d8440* map, Key_1417d8440* key)
{
    void* hash = key->unk30();
    Object_1417d8440* entry = (Object_1417d8440*)hkMapBase_getWithDefault(map->table, hash, 0);

    if (entry == 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *(void**)((uint8_t*)tls + 0x58);
        void* vtable = *(void**)allocator;
        typedef void* (__fastcall *AllocFn_1417d8440)(void*, int);
        entry = (Object_1417d8440*)((AllocFn_1417d8440)(*(void**)((uint8_t*)vtable + 8)))(allocator, 0x10);

        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk0c = 0xffffffff;
        }
        else
        {
            entry = 0;
        }

        hkMapBase_insert(map->table, &hkContainerHeapAllocator_s_alloc, hash, entry);
    }

    return hkMapBase_insert(entry, &hkContainerHeapAllocator_s_alloc, key, 0);
}
}   // namespace f4m_1417d8440

// @f4 0x1417d87c0
// hkDataWorldDict::ObjectTracker::untrackStructArray   hkdataobjectdict.cpp:2875
namespace f4m_1417d87d0 {
// addr: 0x1417d87d0
// src: reasoned from the pointer map lookup and removal calls

struct Result_1417d87d0
{
    int m_enum;
};

struct PointerMap_1417d87d0
{
    unsigned __int64 hkMapBase_getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
    Result_1417d87d0 hkMapBase_remove(unsigned __int64 key);
};

struct Keyed_1417d87d0
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual unsigned __int64 getKey();
};

struct Owner_1417d87d0
{
    char pad[0xa8];
    PointerMap_1417d87d0 m_map;
};

void hkDataWorldDict_ObjectTracker_untrackStructArray(Owner_1417d87d0* self, Keyed_1417d87d0* obj)
{
    PointerMap_1417d87d0* inner = (PointerMap_1417d87d0*)self->m_map.hkMapBase_getWithDefault(obj->getKey(), 0);
    inner->hkMapBase_remove((unsigned __int64)obj);
}
}   // namespace f4m_1417d87d0

// @f4 0x142ae1e00
// `anonymous namespace'::`dynamic initializer for 'InternedNullRefCounted''   hkdataobjectdict.cpp:86
namespace f4m_142ae1e10 {
extern uint32_t DAT_143830480;
extern uint8_t destroy_InternedNullRefCounted;
void atexit_f(uint32_t*);

void init_InternedNullRefCounted()
{
    uint32_t oldValue;
    do {
        oldValue = DAT_143830480;
    } while (_InterlockedCompareExchange((long*)&DAT_143830480, (oldValue & 0xFFFF) | 0x180000, oldValue) != oldValue);

    atexit_f((uint32_t*)&destroy_InternedNullRefCounted);
}
}   // namespace f4m_142ae1e10

// @f4 0x142bfca80
// `anonymous namespace'::`dynamic atexit destructor for 'InternedNullRefCounted''
namespace f4m_142bfca90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* InternedNullRefCounted_f;

void destroy_InternedNullRefCounted_2()
{
    InternedNullRefCounted_f = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfca90
