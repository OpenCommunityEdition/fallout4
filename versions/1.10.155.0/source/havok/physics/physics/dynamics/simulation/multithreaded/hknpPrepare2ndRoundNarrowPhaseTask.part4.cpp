#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418fd170
// hknpPrepare2ndRoundNarrowPhaseTask::~hknpPrepare2ndRoundNarrowPhaseTask
namespace f4m_1418fd180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpPrepare2ndRoundNarrowPhaseTask_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418fd180

// @f4 0x1418fd180
// hknpPrepare2ndRoundNarrowPhaseTask::operator delete   hknpprepare2ndroundnarrowphasetask.h:26
namespace f4m_1418fd190 {
// src: PC_PDB_2019 0x1418fd190

// The thread's memory allocator: the free entry is the third virtual function of the interface.
class HkMemoryAllocator
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Free(void* pData, int numBytes);
};

// The thread-local memory state; the thread's allocator sits at offset 0x58.
struct HkThreadMemory
{
    uint8_t m_reserved[0x58];
    HkMemoryAllocator* m_allocator;
};

// The size of a heap block is kept in a 16-bit field at offset 0xa.
struct HkAllocatedBlock
{
    uint8_t m_prefix[0xa];
    uint16_t m_size;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hknpPrepare2ndRoundNarrowPhaseTask
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418fd190
void hknpPrepare2ndRoundNarrowPhaseTask::operator delete(void* p, size_t nbytes)
{
    size_t size = nbytes;
    uint16_t storedSize = static_cast<HkAllocatedBlock*>(p)->m_size;
    if (storedSize != 0xffff)
        size = storedSize;

    HkThreadMemory* pThreadMemory = static_cast<HkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    pThreadMemory->m_allocator->Free(p, static_cast<int>(size));
}
}   // namespace f4m_1418fd190

// @f4 0x1418fd1d0
// hknpPrepare2ndRoundNarrowPhaseTask::`scalar deleting destructor'
namespace f4m_1418fd1e0 {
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

hkObj* target_1418fd1e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418fd1e0
