#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a5e470
// finishLoadedObjecthknpMaterial   hknpmaterialreflection.cpp:135
namespace f4m_141a5e480 {
void hknpMaterial_ctor(void* object);

void finishLoadedObjecthknpMaterial_f(void* object)
{
    if (object != 0)
        hknpMaterial_ctor(object);
}
}   // namespace f4m_141a5e480

// @f4 0x141a5e490
// cleanupLoadedObjecthknpMaterial   hknpmaterialreflection.cpp:141
namespace f4m_141a5e4a0 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthknpMaterial_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141a5e4a0

// @f4 0x141a5e4a0
// finishLoadedObjecthknpMaterialDescriptor   hknpmaterialreflection.cpp:189
namespace f4m_141a5e4b0 {
void hknpMaterialDescriptor_ctor(void* object);

void finishLoadedObjecthknpMaterialDescriptor_f(void* object)
{
    if (object != 0)
        hknpMaterialDescriptor_ctor(object);
}
}   // namespace f4m_141a5e4b0

// @f4 0x141a5e4c0
// cleanupLoadedObjecthknpMaterialDescriptor   hknpmaterialreflection.cpp:195
namespace f4m_141a5e4d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void hkStringPtr_dtor(void*);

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

void cleanupLoadedObjecthknpMaterialDescriptor_f(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_141a5e4d0

// @f4 0x141a5e520
// finishLoadedObjecthknpRefMaterial   hknpmaterialreflection.cpp:242
namespace f4m_141a5e530 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpRefMaterial_ctor(void* apThis);

void finishLoadedObjecthknpRefMaterial_f(void* apThis)
{
	if (apThis)
		hknpRefMaterial_ctor(apThis);
}
}   // namespace f4m_141a5e530

// @f4 0x141a5e540
// cleanupLoadedObjecthknpRefMaterial   hknpmaterialreflection.cpp:248
namespace f4m_141a5e550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpRefMaterial_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a5e550

// @f4 0x141a5e550
// getVtablehknpRefMaterial   hknpmaterialreflection.cpp:252
namespace f4m_141a5e560 {
// src: REASONED 0x141a5e560

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hknpRefMaterial
{
public:
    hknpRefMaterial(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthknpRefMaterialName()
{
    hknpRefMaterial data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141a5e560

// @f4 0x141a5e570
// hknpMaterialDescriptor::~hknpMaterialDescriptor
namespace f4m_141a5e580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


void hkStringPtr_dtor(void*);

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

void hknpMaterialDescriptor_dtor(Object* apArg1)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    hkStringPtr_dtor(apArg1);
}
}   // namespace f4m_141a5e580

// @f4 0x141a5e600
// hknpMaterialDescriptor::operator delete   hknpmaterial.h:298
namespace f4m_141a5e610 {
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

void hknpMaterialDescriptor_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141a5e610

// @f4 0x141a5e640
// hknpMaterialDescriptor::`scalar deleting destructor'
namespace f4m_141a5e650 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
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
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(Object*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

Object* hknpMaterialDescriptor_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = 0;
    hkStringPtr_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_141a5e650

// @f4 0x142ae7400
// `dynamic initializer for 'hknpMaterial::Members''   hknpmaterialreflection.cpp:91
namespace f4m_142ae7410 {
extern void* hknpMaterialCombinePolicyEnum;
extern void* hknpMaterialMassChangerCategoryEnum;
extern void* hknpMaterialTriggerTypeEnum;
extern void* DAT_14383d808;
extern void* DAT_14383d8d0;
extern void* DAT_14383d8f8;
extern void* DAT_14383d998;

void* init_Members()
{
    DAT_14383d808 = hknpMaterialTriggerTypeEnum;
    DAT_14383d8d0 = hknpMaterialCombinePolicyEnum;
    DAT_14383d8f8 = hknpMaterialCombinePolicyEnum;
    DAT_14383d998 = hknpMaterialMassChangerCategoryEnum;
    return hknpMaterialMassChangerCategoryEnum;
}
}   // namespace f4m_142ae7410

// @f4 0x142ae7440
// `dynamic initializer for 'hknpMaterialClass''   hknpmaterialreflection.cpp:125
namespace f4m_142ae7450 {
extern unsigned char hknpMaterialEnums[];
extern unsigned char hknpMaterial_Members[];
extern unsigned char hknpMaterialClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpMaterialClass()
{
    hkClass_ctor(hknpMaterialClass_f, "hknpMaterial", 0, 80, 0, 0, hknpMaterialEnums, 3, hknpMaterial_Members, 22, 0, 0, 0, 1);
}
}   // namespace f4m_142ae7450

// @f4 0x142ae74b0
// `dynamic initializer for 'hknpMaterialDescriptorClass''   hknpmaterialreflection.cpp:179
namespace f4m_142ae74c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hknpMaterialDescriptorClass_f;
extern hkClassMember const hknpMaterialDescriptorClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hknpMaterialDescriptor"); named like the bound hkClassInit_ siblings
void hkClassInit_hknpMaterialDescriptor()
{
    hkClass_ctor(&hknpMaterialDescriptorClass_f, "hknpMaterialDescriptor", 0, 0x18, 0, 0, 0, 0, hknpMaterialDescriptorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae74c0

// @f4 0x142ae7510
// `dynamic initializer for 'hknpRefMaterialClass''   hknpmaterialreflection.cpp:232
namespace f4m_142ae7520 {
extern unsigned char hknpRefMaterialClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpRefMaterialClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRefMaterialClass()
{
    hkClass_ctor(hknpRefMaterialClass_f, "hknpRefMaterial", hkReferencedObjectClass_f, 96, 0, 0, 0, 0, hknpRefMaterialClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7520

// @f4 0x142ae7580
// `dynamic initializer for 'hknpRefMaterialTypeInfo''   hknpmaterialreflection.cpp:274
namespace f4m_142ae7590 {
extern const char* hknpRefMaterialTypeInfo_f;
extern const char* DAT_145b0a608;
extern void* DAT_145b0a610;
extern void* DAT_145b0a618;
extern void* DAT_145b0a620;
extern unsigned __int64 DAT_145b0a628;
void* getVtablehknpRefMaterial_f();
void finishLoadedObjecthknpRefMaterial_f(void* apObject);
void cleanupLoadedObjecthknpRefMaterial_f(void* apObject);

void init_hknpRefMaterialTypeInfo()
{
	void* pType = getVtablehknpRefMaterial_f();
	hknpRefMaterialTypeInfo_f = "hknpRefMaterial";
	DAT_145b0a608 = "!hknpRefMaterial";
	DAT_145b0a610 = finishLoadedObjecthknpRefMaterial_f;
	DAT_145b0a618 = cleanupLoadedObjecthknpRefMaterial_f;
	DAT_145b0a620 = pType;
	DAT_145b0a628 = 0x60;
}
}   // namespace f4m_142ae7590
