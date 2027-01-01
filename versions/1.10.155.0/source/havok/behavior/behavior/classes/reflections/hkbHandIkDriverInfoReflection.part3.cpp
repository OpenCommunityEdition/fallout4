#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5820
// finishLoadedObjecthkbHandIkDriverInfoHand   hkbhandikdriverinforeflection.cpp:293
namespace f4m_1419b5830 {
// addr: 0x1419b5830
// src: RTTI

void hkStringPtr_ctor(void* p);

void finishLoadedObjecthkbHandIkDriverInfoHand_f(void* obj)
{
    if (obj != 0)
        hkStringPtr_ctor((uint8_t*)obj + 0x58);
}
}   // namespace f4m_1419b5830

// @f4 0x1419b5840
// cleanupLoadedObjecthkbHandIkDriverInfoHand   hkbhandikdriverinforeflection.cpp:299
namespace f4m_1419b5850 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbHandIkDriverInfoHand_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m58);
}
}   // namespace f4m_1419b5850

// @f4 0x1419b5850
// finishLoadedObjecthkbHandIkDriverInfo   hkbhandikdriverinforeflection.cpp:380
namespace f4m_1419b5860 {
extern uint8_t DAT_142de8548;

void finishLoadedObjecthkbHandIkDriverInfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de8548;
    }
}
}   // namespace f4m_1419b5860

// @f4 0x1419b5870
// cleanupLoadedObjecthkbHandIkDriverInfo   hkbhandikdriverinforeflection.cpp:386
namespace f4m_1419b5880 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkDriverInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b5880

// @f4 0x1419b5880
// getVtablehkbHandIkDriverInfo   hkbhandikdriverinforeflection.cpp:390
namespace f4m_1419b5890 {
extern unsigned char DAT_142de8548[];

void* getVtablehkbHandIkDriverInfo_f()
{
    return DAT_142de8548;
}
}   // namespace f4m_1419b5890

// @f4 0x1419b5900
// hkbHandIkDriverInfo::Hand::Hand   hkbhandikdriverinfo.h:106
namespace f4m_1419b5910 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_ctor(void*);

void* hkbHandIkDriverInfo_Hand_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m58);
    return apArg1;
}
}   // namespace f4m_1419b5910

// @f4 0x1419b5b80
// hkbHandIkDriverInfo::`scalar deleting destructor'
namespace f4m_1419b5b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkDriverInfo_dtor(void* self);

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

hkObj* target_1419b5b90(hkObj* self, uint32_t flags) {
    hkbHandIkDriverInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419b5b90

// @f4 0x142ae5610
// `dynamic initializer for 'hkbHandIkDriverInfoClass''   hkbhandikdriverinforeflection.cpp:370
namespace f4m_142ae5620 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbHandIkDriverInfoClass_f;
extern const hkClass hkReferencedObjectClass_f;
extern hkClassMember const hkbHandIkDriverInfoClass_Members_f[];
extern unsigned char const hkbHandIkDriverInfo_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbHandIkDriverInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbHandIkDriverInfo()
{
    hkClass_ctor(&hkbHandIkDriverInfoClass_f, "hkbHandIkDriverInfo", &hkReferencedObjectClass_f, 0x28, 0, 0,
                  0, 0, hkbHandIkDriverInfoClass_Members_f, 2, hkbHandIkDriverInfo_Default, 0, 0, 0);
}
}   // namespace f4m_142ae5620

// @f4 0x142ae5680
// `dynamic initializer for 'hkbHandIkDriverInfoClass_Members''   hkbhandikdriverinforeflection.cpp:332
namespace f4m_142ae5690 {
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t DAT_14383a0a8;

void init_hkbHandIkDriverInfoClass_Members()
{
    DAT_14383a0a8 = hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace f4m_142ae5690

// @f4 0x142ae5690
// `dynamic initializer for 'hkbHandIkDriverInfoHandClass''   hkbhandikdriverinforeflection.cpp:283
namespace f4m_142ae56a0 {
extern unsigned char hkbHandIkDriverInfo_HandClass_Members[];
extern const char hkbHandIkDriverInfoHand_Default[];
extern unsigned char hkbHandIkDriverInfoHandClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkDriverInfoHandClass()
{
    hkClass_ctor(hkbHandIkDriverInfoHandClass_f, "hkbHandIkDriverInfoHand", 0, 96, 0, 0, 0, 0, hkbHandIkDriverInfo_HandClass_Members, 14, hkbHandIkDriverInfoHand_Default, 0, 0, 1);
}
}   // namespace f4m_142ae56a0

// @f4 0x142ae5700
// `dynamic initializer for 'hkbHandIkDriverInfoTypeInfo''   hkbhandikdriverinforeflection.cpp:412
namespace f4m_142ae5710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbHandIkDriverInfo_f();
void finishLoadedObjecthkbHandIkDriverInfo_f();
void cleanupLoadedObjecthkbHandIkDriverInfo_f();

extern const char* hkbHandIkDriverInfoTypeInfo_f;
extern const char* DAT_145b09618;
extern void (*DAT_145b09620)();
extern void (*DAT_145b09628)();
extern void* DAT_145b09630;
extern uint64_t DAT_145b09638;

void init_hkbHandIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbHandIkDriverInfo_f();
    DAT_145b09638 = 0x28;
    hkbHandIkDriverInfoTypeInfo_f = "hkbHandIkDriverInfo";
    DAT_145b09618 = "!hkbHandIkDriverInfo";
    DAT_145b09620 = finishLoadedObjecthkbHandIkDriverInfo_f;
    DAT_145b09628 = cleanupLoadedObjecthkbHandIkDriverInfo_f;
    DAT_145b09630 = parent;
}
}   // namespace f4m_142ae5710
