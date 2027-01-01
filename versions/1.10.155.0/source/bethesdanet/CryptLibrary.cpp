#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fb910
// ??0ScopedBuffer@CryptLibrary@@QEAA@_K@Z
namespace f4m_1425fb920 {
extern void* (*CryptLibrary_CryptLibrary_sAllocator)(void* source); // opens a handle on the source

// src: reasoned (an opened handle and its source)
struct Handle_1425fb920
{
    Handle_1425fb920(void* source);

    void* handle; // 0x00
    void* source; // 0x08
};

// Constructor: opens the source; keeps it only when the open succeeded.
Handle_1425fb920::Handle_1425fb920(void* s) : handle(NULL), source(NULL)
{
    handle = CryptLibrary_CryptLibrary_sAllocator(s);
    if (handle)
        source = s;
}
}   // namespace f4m_1425fb920

// @f4 0x1425fb990
// ?Allocate@ScopedBuffer@CryptLibrary@@QEAA_N_K@Z
namespace f4m_1425fb9a0 {
extern "C" void* DAT_1466a3998;
extern "C" void* CryptLibrary_CryptLibrary_sAllocator;

struct Cls_1425fb9a0 {
    void* ptr;
    void* unk08;
};

extern "C" bool CryptLibrary_ScopedBuffer_Allocate(Cls_1425fb9a0* self, void* arg)
{
    void* p = self->ptr;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1466a3998)(p);
        self->unk08 = nullptr;
    }
    void* r = reinterpret_cast<void*(*)(void*)>(CryptLibrary_CryptLibrary_sAllocator)(arg);
    self->ptr = r;
    if (r != nullptr) {
        self->unk08 = arg;
        return true;
    }
    return false;
}
}   // namespace f4m_1425fb9a0

// @f4 0x1425fb9f0
// ?Get@ScopedBuffer@CryptLibrary@@QEAAPEADXZ
namespace f4m_1425fba00 {
__int64 CryptLibrary_ScopedBuffer_Get(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425fba00

// @f4 0x1425fba00
// ?Initialize@CryptLibrary@1@SAXAEBVAllocator@1@AEBVCompressionConfig@1@P6AXPEBD@Z@Z
namespace f4m_1425fba10 {
extern uint8_t CryptLibrary_CryptLibrary_sInitialized;
extern uint64_t CryptLibrary_CryptLibrary_sAllocator;
extern uint64_t DAT_1466a3998;
extern uint32_t CryptLibrary_Compressor_sConfig;
extern char DAT_14304d7a8[];
extern char DAT_14304d7e0[];

struct GlobalPair_1425fba10 {
    uint64_t first;
    uint64_t second;
};

void CryptLibrary_CryptLibrary_Initialize(GlobalPair_1425fba10* pair, const uint32_t* value)
{
    if (CryptLibrary_CryptLibrary_sInitialized)
    {
        _wassert((const wchar_t*)DAT_14304d7e0, (const wchar_t*)DAT_14304d7a8, 15);
    }
    CryptLibrary_CryptLibrary_sInitialized = 1;
    CryptLibrary_CryptLibrary_sAllocator = pair->first;
    DAT_1466a3998 = pair->second;
    CryptLibrary_Compressor_sConfig = *value;
}
}   // namespace f4m_1425fba10
