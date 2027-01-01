#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07160
// hknpTyremarkPoint::staticClass   hknptyremarksinforeflection.cpp:62
namespace f4m_141e07170 {
extern unsigned char hknpTyremarkPointClass_f[];

void* hknpTyremarkPoint_staticClass()
{
    return hknpTyremarkPointClass_f;
}
}   // namespace f4m_141e07170

// @f4 0x141e07170
// hknpTyremarksWheel::staticClass   hknptyremarksinforeflection.cpp:187
namespace f4m_141e07180 {
extern unsigned char hknpTyremarksWheelClass_f[];

void* hknpTyremarksWheel_staticClass()
{
    return hknpTyremarksWheelClass_f;
}
}   // namespace f4m_141e07180

// @f4 0x141e07180
// hknpTyremarksInfo::staticClass   hknptyremarksinforeflection.cpp:118
namespace f4m_141e07190 {
extern unsigned char hknpTyremarksInfoClass_f[];

void* hknpTyremarksInfo_staticClass()
{
    return hknpTyremarksInfoClass_f;
}
}   // namespace f4m_141e07190

// @f4 0x141e07190
// finishLoadedObjecthknpTyremarkPoint   hknptyremarksinforeflection.cpp:69
namespace f4m_141e071a0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpTyremarkPoint_f() {
}
}   // namespace f4m_141e071a0

// @f4 0x141e071a0
// cleanupLoadedObjecthknpTyremarkPoint   hknptyremarksinforeflection.cpp:75
namespace f4m_141e071b0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpTyremarkPoint_f() {
}
}   // namespace f4m_141e071b0

// @f4 0x141e071b0
// finishLoadedObjecthknpTyremarksInfo   hknptyremarksinforeflection.cpp:125
namespace f4m_141e071c0 {
extern uint8_t DAT_142e92598;

void finishLoadedObjecthknpTyremarksInfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92598;
    }
}
}   // namespace f4m_141e071c0

// @f4 0x141e071d0
// cleanupLoadedObjecthknpTyremarksInfo   hknptyremarksinforeflection.cpp:131
namespace f4m_141e071e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e071e0

// @f4 0x141e071e0
// getVtablehknpTyremarksInfo   hknptyremarksinforeflection.cpp:135
namespace f4m_141e071f0 {
extern unsigned char DAT_142e92598[];

void* getVtablehknpTyremarksInfo_f()
{
    return DAT_142e92598;
}
}   // namespace f4m_141e071f0

// @f4 0x141e071f0
// finishLoadedObjecthknpTyremarksWheel   hknptyremarksinforeflection.cpp:194
namespace f4m_141e07200 {
extern uint8_t DAT_142e92570;

void finishLoadedObjecthknpTyremarksWheel_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e92570;
    }
}
}   // namespace f4m_141e07200

// @f4 0x141e07210
// cleanupLoadedObjecthknpTyremarksWheel   hknptyremarksinforeflection.cpp:200
namespace f4m_141e07220 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksWheel_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e07220

// @f4 0x141e07220
// getVtablehknpTyremarksWheel   hknptyremarksinforeflection.cpp:204
namespace f4m_141e07230 {
extern unsigned char DAT_142e92570[];

void* getVtablehknpTyremarksWheel_f()
{
    return DAT_142e92570;
}
}   // namespace f4m_141e07230

// @f4 0x141e07290
// hknpTyremarkPoint::hknpTyremarkPoint   hknptyremarksinfo.h:36
namespace f4m_141e072a0 {
struct Obj_141e072a0
{
    void* hknpTyremarkPoint_ctor();
};

void* Obj_141e072a0::hknpTyremarkPoint_ctor()
{
    return this;
}
}   // namespace f4m_141e072a0

// @f4 0x141e072a0
// hknpTyremarksInfo::hknpTyremarksInfo   hknptyremarksinfo.h:104
namespace f4m_141e072b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92598[];

Object* hknpTyremarksInfo_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92598;
    return apArg1;
}
}   // namespace f4m_141e072b0

// @f4 0x141e072b0
// hknpTyremarksWheel::hknpTyremarksWheel   hknptyremarksinfo.h:65
namespace f4m_141e072c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e92570[];

Object* hknpTyremarksWheel_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92570;
    return apArg1;
}
}   // namespace f4m_141e072c0

// @f4 0x141e073a0
// hknpTyremarksWheel::~hknpTyremarksWheel   hknptyremarksinfo.h:68
namespace f4m_141e073b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e92570[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpTyremarksWheel_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142e92570;
    int value = (&apArg1->m24)[0];
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e073b0

// @f4 0x141e074e0
// hknpTyremarksInfo::`scalar deleting destructor'
namespace f4m_141e074f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpTyremarksInfo_dtor(void* self);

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

hkObj* target_141e074f0(hkObj* self, uint32_t flags) {
    hknpTyremarksInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e074f0

// @f4 0x142b11b50
// `dynamic initializer for 'hknpTyremarkPointClass''   hknptyremarksinforeflection.cpp:59
namespace f4m_142b11b60 {
extern unsigned char hknpTyremarkPointClass_Members[];
extern unsigned char hknpTyremarkPointClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarkPointClass()
{
    hkClass_ctor(hknpTyremarkPointClass_f, "hknpTyremarkPoint", 0, 32, 0, 0, 0, 0, hknpTyremarkPointClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11b60

// @f4 0x142b11bb0
// `dynamic initializer for 'hknpTyremarksInfoClass''   hknptyremarksinforeflection.cpp:115
namespace f4m_142b11bc0 {
extern unsigned char hknpTyremarksInfoClass_Members[];
extern unsigned char hknpTyremarksInfoClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksInfoClass()
{
    hkClass_ctor(hknpTyremarksInfoClass_f, "hknpTyremarksInfo", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hknpTyremarksInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11bc0

// @f4 0x142b11c20
// `dynamic initializer for 'hknpTyremarksInfoTypeInfo''   hknptyremarksinforeflection.cpp:157
namespace f4m_142b11c30 {
extern uint64_t DAT_146575588;
extern const char* hknpTyremarksInfoTypeInfo_f;
extern void* DAT_146575580;
extern const char* DAT_146575568;
extern void (*DAT_146575570)();
extern void (*DAT_146575578)();

void* getVtablehknpTyremarksInfo_f();
void finishLoadedObjecthknpTyremarksInfo_f();
void cleanupLoadedObjecthknpTyremarksInfo_f();

// Fills a global class descriptor record.
void init_hknpTyremarksInfoTypeInfo()
{
    void* parent = getVtablehknpTyremarksInfo_f();
    DAT_146575588 = 0x28;
    hknpTyremarksInfoTypeInfo_f = "hknpTyremarksInfo";
    DAT_146575568 = "!hknpTyremarksInfo";
    DAT_146575570 = finishLoadedObjecthknpTyremarksInfo_f;
    DAT_146575578 = cleanupLoadedObjecthknpTyremarksInfo_f;
    DAT_146575580 = parent;
}
}   // namespace f4m_142b11c30

// @f4 0x142b11c80
// `dynamic initializer for 'hknpTyremarksWheelClass''   hknptyremarksinforeflection.cpp:184
namespace f4m_142b11c90 {
extern unsigned char hknpTyremarksWheelClass_Members[];
extern unsigned char hknpTyremarksWheelClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksWheelClass()
{
    hkClass_ctor(hknpTyremarksWheelClass_f, "hknpTyremarksWheel", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hknpTyremarksWheelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b11c90

// @f4 0x142b11cf0
// `dynamic initializer for 'hknpTyremarksWheelTypeInfo''   hknptyremarksinforeflection.cpp:226
namespace f4m_142b11d00 {
extern uint64_t DAT_146575608;
extern const char* hknpTyremarksWheelTypeInfo_f;
extern void* DAT_146575600;
extern const char* DAT_1465755e8;
extern void (*DAT_1465755f0)();
extern void (*DAT_1465755f8)();

void* getVtablehknpTyremarksWheel_f();
void finishLoadedObjecthknpTyremarksWheel_f();
void cleanupLoadedObjecthknpTyremarksWheel_f();

// Fills a global class descriptor record.
void init_hknpTyremarksWheelTypeInfo()
{
    void* parent = getVtablehknpTyremarksWheel_f();
    DAT_146575608 = 0x28;
    hknpTyremarksWheelTypeInfo_f = "hknpTyremarksWheel";
    DAT_1465755e8 = "!hknpTyremarksWheel";
    DAT_1465755f0 = finishLoadedObjecthknpTyremarksWheel_f;
    DAT_1465755f8 = cleanupLoadedObjecthknpTyremarksWheel_f;
    DAT_146575600 = parent;
}
}   // namespace f4m_142b11d00
