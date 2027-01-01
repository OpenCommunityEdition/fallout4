#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf900
// hkbCustomIdSelector::~hkbCustomIdSelector
namespace f4m_141ddf910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hkbCustomIdSelector_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ddf910

// @f4 0x141ddf990
// hkbCustomIdSelector::operator delete   hkbcustomidselector.h:22
namespace f4m_141ddf9a0 {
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

void hkbCustomIdSelector_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf9a0

// @f4 0x141ddf9e0
// hkbStateChooserWrapper::operator delete   hkbstatechooser.h:44
namespace f4m_141ddf9f0 {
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

void hkbStateChooserWrapper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ddf9f0

// @f4 0x141ddfa30
// hkbCustomIdSelector::`scalar deleting destructor'
namespace f4m_141ddfa40 {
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

hkObj* target_141ddfa40(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ddfa40

// @f4 0x141ddfa90
// hkbStateChooserWrapper::`scalar deleting destructor'
namespace f4m_141ddfaa0 {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbCustomIdSelector : public hkReferencedObject {
};

class hkbStateChooser;

class hkbStateChooserWrapper : public hkbCustomIdSelector {
public:
    hkbStateChooser* m_wrappedChooser;

    virtual ~hkbStateChooserWrapper();
};

// Runs the complete destructor; with bit 0 of flags set, frees the object's storage.
// The block size is the stored size, or sizeof the class when the field holds 0xFFFF.
void* hkbStateChooserWrapper_scalar_deleting_destructor(hkbStateChooserWrapper* self, unsigned int flags) {
    self->hkbStateChooserWrapper::~hkbStateChooserWrapper();
    if (flags & 1) {
        uint16_t memSizeAndFlags = self->m_memSizeAndFlags;
        int size = memSizeAndFlags == 0xFFFF ? sizeof(hkbStateChooserWrapper) : memSizeAndFlags;
        hkMemoryAllocator* heap =
            *reinterpret_cast<hkMemoryAllocator**>(static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_141ddfaa0
