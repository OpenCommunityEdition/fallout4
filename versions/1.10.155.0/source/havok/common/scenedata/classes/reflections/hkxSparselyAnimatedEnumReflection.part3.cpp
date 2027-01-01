#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab89c0
// finishLoadedObjecthkxEnumItem   hkxsparselyanimatedenumreflection.cpp:69
namespace f4m_141ab89d0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkxEnumItem_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 8);
}
}   // namespace f4m_141ab89d0

// @f4 0x141ab89e0
// cleanupLoadedObjecthkxEnumItem   hkxsparselyanimatedenumreflection.cpp:75
namespace f4m_141ab89f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxEnumItem_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace f4m_141ab89f0

// @f4 0x141ab89f0
// finishLoadedObjecthkxEnum   hkxsparselyanimatedenumreflection.cpp:122
namespace f4m_141ab8a00 {
extern uint8_t DAT_142e073e8;

void finishLoadedObjecthkxEnum_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e073e8;
    }
}
}   // namespace f4m_141ab8a00

// @f4 0x141ab8a10
// cleanupLoadedObjecthkxEnum   hkxsparselyanimatedenumreflection.cpp:128
namespace f4m_141ab8a20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxEnum_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a20

// @f4 0x141ab8a20
// getVtablehkxEnum   hkxsparselyanimatedenumreflection.cpp:132
namespace f4m_141ab8a30 {
extern unsigned char DAT_142e073e8[];

void* getVtablehkxEnum_f()
{
    return DAT_142e073e8;
}
}   // namespace f4m_141ab8a30

// @f4 0x141ab8a30
// finishLoadedObjecthkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:191
namespace f4m_141ab8a40 {
extern uint8_t DAT_142e07410;

void finishLoadedObjecthkxSparselyAnimatedEnum_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07410;
    }
}
}   // namespace f4m_141ab8a40

// @f4 0x141ab8a50
// cleanupLoadedObjecthkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:197
namespace f4m_141ab8a60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxSparselyAnimatedEnum_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a60

// @f4 0x141ab8a60
// getVtablehkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:201
namespace f4m_141ab8a70 {
extern unsigned char DAT_142e07410[];

void* getVtablehkxSparselyAnimatedEnum_f()
{
    return DAT_142e07410;
}
}   // namespace f4m_141ab8a70

// @f4 0x141ab8ae0
// hkxEnum::Item::Item   hkxsparselyanimatedenum.h:49
namespace f4m_141ab8af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkxEnum_Item_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141ab8af0

// @f4 0x141ab8e90
// hkxEnum::`scalar deleting destructor'
namespace f4m_141ab8ea0 {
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

extern void hkxEnum_dtor(hkReferencedObject* self);

void* hkxEnum_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkxEnum_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141ab8ea0

// @f4 0x141ab8ef0
// hkxSparselyAnimatedEnum::`scalar deleting destructor'
namespace f4m_141ab8f00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x2];
    unsigned short ma;
    uint8_t padc[0x24];
    void* m30;
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

extern "C" void hkxSparselyAnimatedInt_dtor(Object* a);

Object* hkxSparselyAnimatedEnum_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        HkRemoveReference(apArg1->m30);
    }
    apArg1->m30 = 0;
    hkxSparselyAnimatedInt_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value = 0x38;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace f4m_141ab8f00

// @f4 0x142aea810
// `dynamic initializer for 'hkxEnumClass''   hkxsparselyanimatedenumreflection.cpp:112
namespace f4m_142aea820 {
extern unsigned char hkxEnumClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxEnumClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumClass()
{
    hkClass_ctor(hkxEnumClass_f, "hkxEnum", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkxEnumClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea820

// @f4 0x142aea880
// `dynamic initializer for 'hkxEnumItemClass''   hkxsparselyanimatedenumreflection.cpp:59
namespace f4m_142aea890 {
extern unsigned char hkxEnum_ItemClass_Members[];
extern unsigned char hkxEnumItemClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumItemClass()
{
    hkClass_ctor(hkxEnumItemClass_f, "hkxEnumItem", 0, 16, 0, 0, 0, 0, hkxEnum_ItemClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea890

// @f4 0x142aea8e0
// `dynamic initializer for 'hkxEnumTypeInfo''   hkxsparselyanimatedenumreflection.cpp:154
namespace f4m_142aea8f0 {
extern const char* hkxEnumTypeInfo_f;
extern const char* DAT_145b0cb18;
extern void* DAT_145b0cb20;
extern void* DAT_145b0cb28;
extern void* DAT_145b0cb30;
extern unsigned __int64 DAT_145b0cb38;
void* getVtablehkxEnum_f();
void finishLoadedObjecthkxEnum_f(void* apObject);
void cleanupLoadedObjecthkxEnum_f(void* apObject);

void init_hkxEnumTypeInfo()
{
	void* pType = getVtablehkxEnum_f();
	hkxEnumTypeInfo_f = "hkxEnum";
	DAT_145b0cb18 = "!hkxEnum";
	DAT_145b0cb20 = finishLoadedObjecthkxEnum_f;
	DAT_145b0cb28 = cleanupLoadedObjecthkxEnum_f;
	DAT_145b0cb30 = pType;
	DAT_145b0cb38 = 0x20;
}
}   // namespace f4m_142aea8f0

// @f4 0x142aea940
// `dynamic initializer for 'hkxSparselyAnimatedEnumClass''   hkxsparselyanimatedenumreflection.cpp:181
namespace f4m_142aea950 {
extern unsigned char hkxSparselyAnimatedEnumClass_Members[];
extern unsigned char hkxSparselyAnimatedIntClass[];
extern unsigned char hkxSparselyAnimatedEnumClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedEnumClass()
{
    hkClass_ctor(hkxSparselyAnimatedEnumClass_f, "hkxSparselyAnimatedEnum", hkxSparselyAnimatedIntClass, 56, 0, 0, 0, 0, hkxSparselyAnimatedEnumClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea950

// @f4 0x142aea9b0
// `dynamic initializer for 'hkxSparselyAnimatedEnumTypeInfo''   hkxsparselyanimatedenumreflection.cpp:223
namespace f4m_142aea9c0 {
extern const char* hkxSparselyAnimatedEnumTypeInfo_f;
extern const char* DAT_145b0cb98;
extern void* DAT_145b0cba0;
extern void* DAT_145b0cba8;
extern void* DAT_145b0cbb0;
extern unsigned __int64 DAT_145b0cbb8;
void* getVtablehkxSparselyAnimatedEnum_f();
void finishLoadedObjecthkxSparselyAnimatedEnum_f(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedEnum_f(void* apObject);

void init_hkxSparselyAnimatedEnumTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedEnum_f();
	hkxSparselyAnimatedEnumTypeInfo_f = "hkxSparselyAnimatedEnum";
	DAT_145b0cb98 = "!hkxSparselyAnimatedEnum";
	DAT_145b0cba0 = finishLoadedObjecthkxSparselyAnimatedEnum_f;
	DAT_145b0cba8 = cleanupLoadedObjecthkxSparselyAnimatedEnum_f;
	DAT_145b0cbb0 = pType;
	DAT_145b0cbb8 = 0x38;
}
}   // namespace f4m_142aea9c0
