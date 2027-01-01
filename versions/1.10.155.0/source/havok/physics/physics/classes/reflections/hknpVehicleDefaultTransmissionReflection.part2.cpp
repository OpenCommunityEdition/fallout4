#include "f4_common.h"
#include <cstdint>

// @f4 0x141e093f0
// finishLoadedObjecthknpVehicleDefaultTransmission   hknpvehicledefaulttransmissionreflection.cpp:73
namespace f4m_141e09400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e94918;

void finishLoadedObjecthknpVehicleDefaultTransmission_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e94918;
    }
}
}   // namespace f4m_141e09400

// @f4 0x141e09410
// cleanupLoadedObjecthknpVehicleDefaultTransmission   hknpvehicledefaulttransmissionreflection.cpp:79
namespace f4m_141e09420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultTransmission_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09420

// @f4 0x141e09420
// getVtablehknpVehicleDefaultTransmission   hknpvehicledefaulttransmissionreflection.cpp:83
namespace f4m_141e09430 {
extern unsigned char DAT_142e94918[];

void* getVtablehknpVehicleDefaultTransmission_f()
{
    return DAT_142e94918;
}
}   // namespace f4m_141e09430

// @f4 0x141e09430
// hknpVehicleDefaultTransmission::hknpVehicleDefaultTransmission   hknpvehicledefaulttransmission.h:30
namespace f4m_141e09440 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e94918[];

Object* hknpVehicleDefaultTransmission_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e94918;
    return apArg1;
}
}   // namespace f4m_141e09440

// @f4 0x141e09440
// hknpVehicleTransmission::hknpVehicleTransmission   hknpvehicletransmission.h:62
namespace f4m_141e09450 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e948e0[];

Object* hknpVehicleTransmission_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e948e0;
    return apArg1;
}
}   // namespace f4m_141e09450

// @f4 0x141e095b0
// hknpVehicleDefaultTransmission::`scalar deleting destructor'
namespace f4m_141e095c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleDefaultTransmission_dtor(void* self);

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

hkObj* target_141e095c0(hkObj* self, uint32_t flags) {
    hknpVehicleDefaultTransmission_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e095c0

// @f4 0x142b129e0
// `dynamic initializer for 'hknpVehicleDefaultTransmissionClass''   hknpvehicledefaulttransmissionreflection.cpp:63
namespace f4m_142b129f0 {
extern unsigned char hknpVehicleDefaultTransmissionClass_Members[];
extern unsigned char hknpVehicleTransmissionClass[];
extern unsigned char hknpVehicleDefaultTransmissionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultTransmissionClass()
{
    hkClass_ctor(hknpVehicleDefaultTransmissionClass_f, "hknpVehicleDefaultTransmission", hknpVehicleTransmissionClass, 72, 0, 0, 0, 0, hknpVehicleDefaultTransmissionClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace f4m_142b129f0

// @f4 0x142b12a50
// `dynamic initializer for 'hknpVehicleDefaultTransmissionTypeInfo''   hknpvehicledefaulttransmissionreflection.cpp:105
namespace f4m_142b12a60 {
extern const void* hknpVehicleDefaultTransmissionTypeInfo_f;
extern const void* DAT_146575f68;
extern void (*DAT_146575f70)();
extern void (*DAT_146575f78)();
extern void* DAT_146575f80;
extern unsigned __int64 DAT_146575f88;
extern char DAT_142e94968[];
extern char DAT_142e94988[];
void* getVtablehknpVehicleDefaultTransmission_f();
void finishLoadedObjecthknpVehicleDefaultTransmission_f();
void cleanupLoadedObjecthknpVehicleDefaultTransmission_f();

void init_hknpVehicleDefaultTransmissionTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultTransmission_f();
	hknpVehicleDefaultTransmissionTypeInfo_f = DAT_142e94968;
	DAT_146575f68 = DAT_142e94988;
	DAT_146575f70 = finishLoadedObjecthknpVehicleDefaultTransmission_f;
	DAT_146575f78 = cleanupLoadedObjecthknpVehicleDefaultTransmission_f;
	DAT_146575f80 = pResult;
	DAT_146575f88 = 0x48;
}
}   // namespace f4m_142b12a60
