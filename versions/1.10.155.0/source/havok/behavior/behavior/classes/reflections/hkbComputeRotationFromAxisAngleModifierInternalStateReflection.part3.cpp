#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1420
// hkbComputeRotationFromAxisAngleModifierInternalState::~hkbComputeRotationFromAxisAngleModifierInternalState
namespace f4m_141de1430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbComputeRotationFromAxisAngleModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141de1430

// @f4 0x141de1430
// hkbComputeRotationFromAxisAngleModifierInternalState::operator new   hkbcomputerotationfromaxisanglemodifierinternalstate.h:24
namespace f4m_141de1440 {
// src: PC_PDB_2019 0x141de1440  static void* hkbComputeRotationFromAxisAngleModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeRotationFromAxisAngleModifierInternalState_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de1440

// @f4 0x141de1440
// hkbComputeRotationFromAxisAngleModifierInternalState::operator delete   hkbcomputerotationfromaxisanglemodifierinternalstate.h:24
namespace f4m_141de1450 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbComputeRotationFromAxisAngleModifierInternalState_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141de1450

// @f4 0x141de1490
// hkbComputeRotationFromAxisAngleModifierInternalState::`scalar deleting destructor'
namespace f4m_141de14a0 {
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

hkObj* target_141de14a0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141de14a0
