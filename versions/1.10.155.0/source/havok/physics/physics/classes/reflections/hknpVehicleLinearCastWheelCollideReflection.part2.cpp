#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09b70
// cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState   hknpvehiclelinearcastwheelcollidereflection.cpp:73
namespace f4m_141e09b80 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState_f() {
}
}   // namespace f4m_141e09b80

// @f4 0x141e09b80
// finishLoadedObjecthknpVehicleLinearCastWheelCollide   hknpvehiclelinearcastwheelcollidereflection.cpp:124
namespace f4m_141e09b90 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95828[];

void finishLoadedObjecthknpVehicleLinearCastWheelCollide_f(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95828);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
    }
  }
  return;
}
}   // namespace f4m_141e09b90

// @f4 0x141e09bc0
// cleanupLoadedObjecthknpVehicleLinearCastWheelCollide   hknpvehiclelinearcastwheelcollidereflection.cpp:130
namespace f4m_141e09bd0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e09bd0

// @f4 0x141e09bd0
// getVtablehknpVehicleLinearCastWheelCollide   hknpvehiclelinearcastwheelcollidereflection.cpp:134
namespace f4m_141e09be0 {
extern unsigned char DAT_142e95828[];

void* getVtablehknpVehicleLinearCastWheelCollide_f()
{
    return DAT_142e95828;
}
}   // namespace f4m_141e09be0

// @f4 0x141e09c20
// hknpVehicleLinearCastWheelCollide::hknpVehicleLinearCastWheelCollide   hknpvehiclelinearcastwheelcollide.h:51
namespace f4m_141e09c30 {
extern uint8_t DAT_142e957c8[];
extern uint8_t DAT_142e95828[];

uint64_t * hknpVehicleLinearCastWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e95828);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
  }
  return argument1;
}
}   // namespace f4m_141e09c30

// @f4 0x141e09c50
// hknpVehicleWheelCollide::hknpVehicleWheelCollide   hknpvehiclewheelcollide.h:75
namespace f4m_141e09c60 {
extern uint8_t DAT_142e957c8[];

uint64_t * hknpVehicleWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e957c8);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  return argument1;
}
}   // namespace f4m_141e09c60

// @f4 0x141e09db0
// hknpVehicleLinearCastWheelCollide::`scalar deleting destructor'
namespace f4m_141e09dc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleLinearCastWheelCollide_dtor(void* self);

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

hkObj* target_141e09dc0(hkObj* self, uint32_t flags) {
    hknpVehicleLinearCastWheelCollide_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09dc0

// @f4 0x141e09e10
// hknpVehicleWheelCollide::`scalar deleting destructor'
namespace f4m_141e09e20 {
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

hkObj* target_141e09e20(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09e20

// @f4 0x142b12cb0
// `dynamic initializer for 'hknpVehicleLinearCastWheelCollideClass''   hknpvehiclelinearcastwheelcollidereflection.cpp:114
namespace f4m_142b12cc0 {
extern unsigned char hknpVehicleLinearCastWheelCollideClass_Members[];
extern unsigned char hknpVehicleWheelCollideClass[];
extern unsigned char hknpVehicleLinearCastWheelCollideClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleLinearCastWheelCollideClass()
{
    hkClass_ctor(hknpVehicleLinearCastWheelCollideClass_f, "hknpVehicleLinearCastWheelCollide", hknpVehicleWheelCollideClass, 56, 0, 0, 0, 0, hknpVehicleLinearCastWheelCollideClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12cc0

// @f4 0x142b12d20
// `dynamic initializer for 'hknpVehicleLinearCastWheelCollideTypeInfo''   hknpvehiclelinearcastwheelcollidereflection.cpp:156
namespace f4m_142b12d30 {
extern const void* hknpVehicleLinearCastWheelCollideTypeInfo_f;
extern const void* DAT_146576188;
extern void (*DAT_146576190)();
extern void (*DAT_146576198)();
extern void* DAT_1465761a0;
extern unsigned __int64 DAT_1465761a8;
extern char DAT_142e958f8[];
extern char DAT_142e95920[];
void* getVtablehknpVehicleLinearCastWheelCollide_f();
void finishLoadedObjecthknpVehicleLinearCastWheelCollide_f();
void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide_f();

void init_hknpVehicleLinearCastWheelCollideTypeInfo()
{
	void* pResult = getVtablehknpVehicleLinearCastWheelCollide_f();
	hknpVehicleLinearCastWheelCollideTypeInfo_f = DAT_142e958f8;
	DAT_146576188 = DAT_142e95920;
	DAT_146576190 = finishLoadedObjecthknpVehicleLinearCastWheelCollide_f;
	DAT_146576198 = cleanupLoadedObjecthknpVehicleLinearCastWheelCollide_f;
	DAT_1465761a0 = pResult;
	DAT_1465761a8 = 0x38;
}
}   // namespace f4m_142b12d30

// @f4 0x142b12d80
// `dynamic initializer for 'hknpVehicleLinearCastWheelCollideWheelStateClass''   hknpvehiclelinearcastwheelcollidereflection.cpp:63
namespace f4m_142b12d90 {
extern unsigned char hknpVehicleLinearCastWheelCollide_WheelStateClass_Members[];
extern unsigned char hknpVehicleLinearCastWheelCollideWheelStateClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleLinearCastWheelCollideWheelStateClass()
{
    hkClass_ctor(hknpVehicleLinearCastWheelCollideWheelStateClass_f, "hknpVehicleLinearCastWheelCollideWheelState", 0, 128, 0, 0, 0, 0, hknpVehicleLinearCastWheelCollide_WheelStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b12d90
