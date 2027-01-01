#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"

// @f4 0x1416a6430
// hknpCharacterContext::operator delete   hknpcharactercontext.h:114
namespace f4m_1416a6440 {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long index);

struct Object
{
    uint64_t field00;
    uint16_t field08;
    uint16_t index;
};

class Handler
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void *Process(Object *object, uint32_t index);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void *hknpCharacterContext_op_delete(Object *object, uint64_t fallback)
{
    uint64_t index = object->index == 0xffff ? fallback : object->index;
    void *context = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler *handler = *reinterpret_cast<Handler **>(static_cast<char *>(context) + 0x58);
    return handler->Process(object, static_cast<uint32_t>(index));
}
}   // namespace f4m_1416a6440

// @f4 0x1416a6490
// hknpCharacterContext::`scalar deleting destructor'
namespace f4m_1416a64a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterContext_dtor(void* self);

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

hkObj* target_1416a64a0(hkObj* self, uint32_t flags) {
    hknpCharacterContext_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416a64a0
