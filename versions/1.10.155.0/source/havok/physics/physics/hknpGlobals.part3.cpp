#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141802e00
// hknpGlobalscreate   hknpglobals.cpp:18
namespace f4m_141802e10 {
extern unsigned long hkMemoryRouter_s_memoryRouter;

void* hknpGlobals_ctor(void* object);

struct ThreadContext2e10_141802e10 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct Allocator2e10_141802e10 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

void* hknpGlobalscreate_f()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext2e10_141802e10* context = (ThreadContext2e10_141802e10*)tls;
    Allocator2e10_141802e10* allocator = (Allocator2e10_141802e10*)context->unk58;
    void* result = allocator->unk08(0x110);
    if (result != 0)
        return hknpGlobals_ctor(result);
    return 0;
}
}   // namespace f4m_141802e10

// @f4 0x141802f40
// hknpGlobals::`scalar deleting destructor'
namespace f4m_141802f50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpGlobals_dtor(void* self);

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

hkObj* target_141802f50(hkObj* self, uint32_t flags) {
    hknpGlobals_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x110 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141802f50

// @f4 0x142ae1f00
// `dynamic initializer for 'hkSingletonRegisterhknpGlobals''   hknpglobals.cpp:18
namespace f4m_142ae1f10 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143830d78;
    extern float hkSingletonRegisterhknpGlobals_f;
}

void init_hkSingletonRegisterhknpGlobals() {
    void* temp = hkSingletonInitList_f;
    DAT_143830d78 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhknpGlobals_f;
}
}   // namespace f4m_142ae1f10
