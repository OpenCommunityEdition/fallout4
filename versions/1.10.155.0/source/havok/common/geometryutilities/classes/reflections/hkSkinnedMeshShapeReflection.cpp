#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141defd30
// hkSkinnedMeshShape::staticClass   hkskinnedmeshshapereflection.cpp:215
namespace f4m_141defd40 {
extern unsigned char hkSkinnedMeshShapeClass_f[];

void* hkSkinnedMeshShape_staticClass()
{
    return hkSkinnedMeshShapeClass_f;
}
}   // namespace f4m_141defd40

// @f4 0x141defd40
// hkSkinnedMeshShape::BoneSet::staticClass   hkskinnedmeshshapereflection.cpp:64
namespace f4m_141defd50 {
extern unsigned char hkSkinnedMeshShapeBoneSetClass_f[];

void* hkSkinnedMeshShape_BoneSet_staticClass()
{
    return hkSkinnedMeshShapeBoneSetClass_f;
}
}   // namespace f4m_141defd50

// @f4 0x141defd50
// hkSkinnedMeshShape::BoneSection::staticClass   hkskinnedmeshshapereflection.cpp:113
namespace f4m_141defd60 {
extern unsigned char hkSkinnedMeshShapeBoneSectionClass_f[];

void* hkSkinnedMeshShape_BoneSection_staticClass()
{
    return hkSkinnedMeshShapeBoneSectionClass_f;
}
}   // namespace f4m_141defd60

// @f4 0x141defd60
// hkSkinnedMeshShape::Part::staticClass   hkskinnedmeshshapereflection.cpp:171
namespace f4m_141defd70 {
extern unsigned char hkSkinnedMeshShapePartClass_f[];

void* hkSkinnedMeshShape_Part_staticClass()
{
    return hkSkinnedMeshShapePartClass_f;
}
}   // namespace f4m_141defd70

// @f4 0x141defd70
// hkStorageSkinnedMeshShape::staticClass   hkskinnedmeshshapereflection.cpp:250
namespace f4m_141defd80 {
extern unsigned char hkStorageSkinnedMeshShapeClass_f[];

void* hkStorageSkinnedMeshShape_staticClass()
{
    return hkStorageSkinnedMeshShapeClass_f;
}
}   // namespace f4m_141defd80

// @f4 0x141defd80
// cleanupLoadedObjecthkSkinnedMeshShapeBoneSet   hkskinnedmeshshapereflection.cpp:71
namespace f4m_141defd90 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSkinnedMeshShapeBoneSet_f() {
}
}   // namespace f4m_141defd90

// @f4 0x141defd90
// finishLoadedObjecthkSkinnedMeshShapeBoneSection   hkskinnedmeshshapereflection.cpp:120
namespace f4m_141defda0 {
void hkSkinnedMeshShape_BoneSection_ctor(void* object);

void finishLoadedObjecthkSkinnedMeshShapeBoneSection_f(void* object)
{
    if (object != 0)
        hkSkinnedMeshShape_BoneSection_ctor(object);
}
}   // namespace f4m_141defda0

// @f4 0x141defdb0
// cleanupLoadedObjecthkSkinnedMeshShapeBoneSection   hkskinnedmeshshapereflection.cpp:126
namespace f4m_141defdc0 {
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

struct hkRefPtr_141defdc0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141defdc0();
};

hkRefPtr_141defdc0::~hkRefPtr_141defdc0() {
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
}   // namespace f4m_141defdc0

// @f4 0x141defe20
// cleanupLoadedObjecthkSkinnedMeshShapePart   hkskinnedmeshshapereflection.cpp:178
namespace f4m_141defe30 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSkinnedMeshShapePart_f() {
}
}   // namespace f4m_141defe30

// @f4 0x141defe30
// finishLoadedObjecthkStorageSkinnedMeshShape   hkskinnedmeshshapereflection.cpp:257
namespace f4m_141defe40 {
void hkStorageSkinnedMeshShape_ctor(void* object);

void finishLoadedObjecthkStorageSkinnedMeshShape_f(void* object)
{
    if (object != 0)
        hkStorageSkinnedMeshShape_ctor(object);
}
}   // namespace f4m_141defe40

// @f4 0x141defe50
// cleanupLoadedObjecthkStorageSkinnedMeshShape   hkskinnedmeshshapereflection.cpp:263
namespace f4m_141defe60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkStorageSkinnedMeshShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141defe60

// @f4 0x141defe60
// getVtablehkStorageSkinnedMeshShape   hkskinnedmeshshapereflection.cpp:267
namespace f4m_141defe70 {
// src: PC_PDB_2019 0x141defe70

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkStorageSkinnedMeshShape
{
public:
    hkStorageSkinnedMeshShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkStorageSkinnedMeshShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkStorageSkinnedMeshShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141defe70

// @f4 0x141defe80
// hkRefPtr<hkMeshShape>::~hkRefPtr<hkMeshShape>   hkrefptr.inl:61
namespace f4m_141defe90 {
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

struct hkRefPtr_141defe90 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141defe90();
};

hkRefPtr_141defe90::~hkRefPtr_141defe90() {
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
}   // namespace f4m_141defe90

// @f4 0x141defee0
// hkSkinnedMeshShape::BoneSection::~BoneSection
namespace f4m_141defef0 {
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

struct hkRefPtr_141defef0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141defef0();
};

hkRefPtr_141defef0::~hkRefPtr_141defef0() {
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
}   // namespace f4m_141defef0

// @f4 0x141deff60
// hkSkinnedMeshShape::BoneSection::operator delete   hkskinnedmeshshape.h:48
namespace f4m_141deff70 {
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

void hkSkinnedMeshShape_BoneSection_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141deff70

// @f4 0x141deffa0
// hkSkinnedMeshShape::BoneSection::`scalar deleting destructor'
namespace f4m_141deffb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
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

Object* hkSkinnedMeshShape_BoneSection_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace f4m_141deffb0

// @f4 0x142b05880
// `dynamic initializer for 'hkSkinnedMeshShapeBoneSectionClass''   hkskinnedmeshshapereflection.cpp:110
namespace f4m_142b05890 {
extern unsigned char hkSkinnedMeshShape_BoneSectionClass_Members[];
extern unsigned char hkSkinnedMeshShapeBoneSectionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSkinnedMeshShapeBoneSectionClass()
{
    hkClass_ctor(hkSkinnedMeshShapeBoneSectionClass_f, "hkSkinnedMeshShapeBoneSection", 0, 16, 0, 0, 0, 0, hkSkinnedMeshShape_BoneSectionClass_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142b05890

// @f4 0x142b058f0
// `dynamic initializer for 'hkSkinnedMeshShapeBoneSetClass''   hkskinnedmeshshapereflection.cpp:61
namespace f4m_142b05900 {
extern unsigned char hkSkinnedMeshShape_BoneSetClass_Members[];
extern unsigned char hkSkinnedMeshShapeBoneSetClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSkinnedMeshShapeBoneSetClass()
{
    hkClass_ctor(hkSkinnedMeshShapeBoneSetClass_f, "hkSkinnedMeshShapeBoneSet", 0, 4, 0, 0, 0, 0, hkSkinnedMeshShape_BoneSetClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b05900

// @f4 0x142b05950
// `dynamic initializer for 'hkSkinnedMeshShapeClass''   hkskinnedmeshshapereflection.cpp:212
namespace f4m_142b05960 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkSkinnedMeshShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSkinnedMeshShapeClass()
{
    hkClass_ctor(hkSkinnedMeshShapeClass_f, "hkSkinnedMeshShape", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b05960

// @f4 0x142b059b0
// `dynamic initializer for 'hkSkinnedMeshShapePartClass''   hkskinnedmeshshapereflection.cpp:168
namespace f4m_142b059c0 {
extern unsigned char hkSkinnedMeshShape_PartClass_Members[];
extern unsigned char hkSkinnedMeshShapePartClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSkinnedMeshShapePartClass()
{
    hkClass_ctor(hkSkinnedMeshShapePartClass_f, "hkSkinnedMeshShapePart", 0, 48, 0, 0, 0, 0, hkSkinnedMeshShape_PartClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b059c0

// @f4 0x142b05a20
// `dynamic initializer for 'hkStorageSkinnedMeshShapeClass''   hkskinnedmeshshapereflection.cpp:247
namespace f4m_142b05a30 {
extern unsigned char hkStorageSkinnedMeshShape_Members[];
extern unsigned char hkSkinnedMeshShapeClass_f[];
extern unsigned char hkStorageSkinnedMeshShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkStorageSkinnedMeshShapeClass()
{
    hkClass_ctor(hkStorageSkinnedMeshShapeClass_f, "hkStorageSkinnedMeshShape", hkSkinnedMeshShapeClass_f, 88, 0, 0, 0, 0, hkStorageSkinnedMeshShape_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b05a30

// @f4 0x142b05a90
// `dynamic initializer for 'hkStorageSkinnedMeshShapeTypeInfo''   hkskinnedmeshshapereflection.cpp:289
namespace f4m_142b05aa0 {
extern const void* hkStorageSkinnedMeshShapeTypeInfo_f;
extern const void* DAT_14656d5d8;
extern void (*DAT_14656d5e0)();
extern void (*DAT_14656d5e8)();
extern void* DAT_14656d5f0;
extern unsigned __int64 DAT_14656d5f8;
extern char DAT_142e70c08[];
extern char DAT_142e70c28[];
void* getVtablehkStorageSkinnedMeshShape_f();
void finishLoadedObjecthkStorageSkinnedMeshShape_f();
void cleanupLoadedObjecthkStorageSkinnedMeshShape_f();

void init_hkStorageSkinnedMeshShapeTypeInfo()
{
	void* pResult = getVtablehkStorageSkinnedMeshShape_f();
	hkStorageSkinnedMeshShapeTypeInfo_f = DAT_142e70c08;
	DAT_14656d5d8 = DAT_142e70c28;
	DAT_14656d5e0 = finishLoadedObjecthkStorageSkinnedMeshShape_f;
	DAT_14656d5e8 = cleanupLoadedObjecthkStorageSkinnedMeshShape_f;
	DAT_14656d5f0 = pResult;
	DAT_14656d5f8 = 0x58;
}
}   // namespace f4m_142b05aa0
