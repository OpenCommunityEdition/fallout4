#include "f4_common.h"


// @f4 0x141df2700
// hkpLinearParametricCurve::staticClass   hkplinearparametriccurvereflection.cpp:67
namespace f4m_141df2710 {
extern unsigned char hkpLinearParametricCurveClass_f[];

void* hkpLinearParametricCurve_staticClass()
{
    return hkpLinearParametricCurveClass_f;
}
}   // namespace f4m_141df2710

// @f4 0x141df2710
// finishLoadedObjecthkpLinearParametricCurve   hkplinearparametriccurvereflection.cpp:74
namespace f4m_141df2720 {
extern uint8_t DAT_142e7e458;

void finishLoadedObjecthkpLinearParametricCurve_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e7e458;
    }
}
}   // namespace f4m_141df2720

// @f4 0x141df2730
// cleanupLoadedObjecthkpLinearParametricCurve   hkplinearparametriccurvereflection.cpp:80
namespace f4m_141df2740 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpLinearParametricCurve_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df2740

// @f4 0x141df2740
// getVtablehkpLinearParametricCurve   hkplinearparametriccurvereflection.cpp:84
namespace f4m_141df2750 {
extern unsigned char DAT_142e7e458[];

void* getVtablehkpLinearParametricCurve_f()
{
    return DAT_142e7e458;
}
}   // namespace f4m_141df2750

// @f4 0x141df2750
// hkpLinearParametricCurve::hkpLinearParametricCurve   hkplinearparametriccurve.h:102
namespace f4m_141df2760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7e458[];

Object* hkpLinearParametricCurve_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e7e458;
    return apArg1;
}
}   // namespace f4m_141df2760

// @f4 0x141df2760
// hkpParametricCurve::hkpParametricCurve   hkpparametriccurve.h:59
namespace f4m_141df2770 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e7e3d8[];

Object* hkpParametricCurve_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e7e3d8;
    return apArg1;
}
}   // namespace f4m_141df2770

// @f4 0x141df28d0
// hkpLinearParametricCurve::`scalar deleting destructor'
namespace f4m_141df28e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLinearParametricCurve_dtor(void* self);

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

hkObj* target_141df28e0(hkObj* self, uint32_t flags) {
    hkpLinearParametricCurve_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141df28e0

// @f4 0x142b08a90
// `dynamic initializer for 'hkpLinearParametricCurveClass''   hkplinearparametriccurvereflection.cpp:64
namespace f4m_142b08aa0 {
extern unsigned char hkpLinearParametricCurveClass_Members[];
extern unsigned char hkpParametricCurveClass[];
extern unsigned char hkpLinearParametricCurveClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinearParametricCurveClass()
{
    hkClass_ctor(hkpLinearParametricCurveClass_f, "hkpLinearParametricCurve", hkpParametricCurveClass, 80, 0, 0, 0, 0, hkpLinearParametricCurveClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b08aa0

// @f4 0x142b08b00
// `dynamic initializer for 'hkpLinearParametricCurveTypeInfo''   hkplinearparametriccurvereflection.cpp:106
namespace f4m_142b08b10 {
extern const void* hkpLinearParametricCurveTypeInfo_f;
extern const void* DAT_14656f418;
extern void (*DAT_14656f420)();
extern void (*DAT_14656f428)();
extern void* DAT_14656f430;
extern unsigned __int64 DAT_14656f438;
extern char DAT_142e7e4d0[];
extern char DAT_142e7e4f0[];
void* getVtablehkpLinearParametricCurve_f();
void finishLoadedObjecthkpLinearParametricCurve_f();
void cleanupLoadedObjecthkpLinearParametricCurve_f();

void init_hkpLinearParametricCurveTypeInfo()
{
	void* pResult = getVtablehkpLinearParametricCurve_f();
	hkpLinearParametricCurveTypeInfo_f = DAT_142e7e4d0;
	DAT_14656f418 = DAT_142e7e4f0;
	DAT_14656f420 = finishLoadedObjecthkpLinearParametricCurve_f;
	DAT_14656f428 = cleanupLoadedObjecthkpLinearParametricCurve_f;
	DAT_14656f430 = pResult;
	DAT_14656f438 = 0x50;
}
}   // namespace f4m_142b08b10
