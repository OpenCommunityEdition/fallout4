#include "f4_common.h"
#include <cstdint>

// @f4 0x141e098a0
// finishLoadedObjecthknpVehicleInstance   hknpvehicleinstancereflection.cpp:175
namespace f4m_141e098b0 {
extern uint8_t DAT_142e95528[];

void finishLoadedObjecthknpVehicleInstance_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    argument1[4] = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e95528);
  }
  return;
}
}   // namespace f4m_141e098b0

// @f4 0x141e098d0
// getVtablehknpVehicleInstance   hknpvehicleinstancereflection.cpp:185
namespace f4m_141e098e0 {
extern unsigned char DAT_142e95528[];

void* getVtablehknpVehicleInstance_f()
{
    return DAT_142e95528;
}
}   // namespace f4m_141e098e0

// @f4 0x141e09930
// hknpVehicleInstance::hknpVehicleInstance   hknpvehicleinstance.h:135
namespace f4m_141e09940 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern unsigned char DAT_142e95528[];

Object* hknpVehicleInstance_ctor(Object* apArg1)
{
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142e95528;
    return apArg1;
}
}   // namespace f4m_141e09940

// @f4 0x141e09a20
// hknpVehicleInstance::`scalar deleting destructor'
namespace f4m_141e09a30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleInstance_dtor(void* self);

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

hkObj* target_141e09a30(hkObj* self, uint32_t flags) {
    hknpVehicleInstance_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e09a30
