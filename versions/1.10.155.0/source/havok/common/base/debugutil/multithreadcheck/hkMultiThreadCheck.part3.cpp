#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175b030
// hkMultiThreadCheck::staticInit   hkmultithreadcheck.cpp:21
namespace f4m_14175b040 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern __int64 DAT_145b06b98;
extern int hkMemoryRouter_s_memoryRouter;
extern int DAT_145b06b88;
extern unsigned int DAT_145b06b8c;
extern void* hkMultiThreadCheck_s_stackTree;
extern void* hkMultiThreadCheck_m_criticalSection;
extern void* s_stackTreeMemory;
extern void* DAT_145b06b90;
void* hkCriticalSection_ctor(void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkMultiThreadCheck_staticInit(void* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0x28);
    if (result2 != 0)
    {
        void* result3 = hkCriticalSection_ctor(result2, 0x3e8);
        hkMultiThreadCheck_m_criticalSection = result3;
    }
    else
    {
        hkMultiThreadCheck_m_criticalSection = 0;
    }
    s_stackTreeMemory = 0;
    DAT_145b06b88 = 0;
    DAT_145b06b8c = 0x80000000;
    DAT_145b06b98 = -1;
    DAT_145b06b90 = apArg1;
    hkMultiThreadCheck_s_stackTree = &s_stackTreeMemory;
    return &s_stackTreeMemory;
}
}   // namespace f4m_14175b040

// @f4 0x14175b0d0
// hkMultiThreadCheck::staticQuit   hkmultithreadcheck.cpp:31
namespace f4m_14175b0e0 {
extern void* hkMultiThreadCheck_s_stackTree;
extern void* hkMultiThreadCheck_m_criticalSection;
extern int hkMemoryRouter_s_memoryRouter;

void hkStackTracer_CallTree_quit(void* p);
void hkStackTracer_CallTree_dtor(void* p);

struct TlsHeap_14175b0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* p, uint32_t size);
};

struct TlsData_14175b0e0 {
    uint8_t unk00[0x58];
    TlsHeap_14175b0e0* heap;
};

void hkMultiThreadCheck_staticQuit()
{
    if (hkMultiThreadCheck_s_stackTree != 0) {
        hkStackTracer_CallTree_quit(hkMultiThreadCheck_s_stackTree);
        hkStackTracer_CallTree_dtor(hkMultiThreadCheck_s_stackTree);
    }

    void* section = hkMultiThreadCheck_m_criticalSection;
    if (section != 0) {
        DeleteCriticalSection((CRITICAL_SECTION*)section);
        TlsData_14175b0e0* tls = (TlsData_14175b0e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->heap->unk10(section, 0x28);
        hkMultiThreadCheck_m_criticalSection = 0;
    }
}
}   // namespace f4m_14175b0e0

// @f4 0x14175b560
// hkStackTracer::CallTree::`scalar deleting destructor'
namespace f4m_14175b570 {
void hkStackTracer_CallTree_dtor(void*);

void* hkStackTracer_CallTree_scalar_deleting_destructor(void* apArg1)
{
    hkStackTracer_CallTree_dtor(apArg1);
    return apArg1;
}
}   // namespace f4m_14175b570

// @f4 0x14175b580
// hkCriticalSection::`scalar deleting destructor'
namespace f4m_14175b590 {
extern int hkMemoryRouter_s_memoryRouter;

struct Object_14175b590
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, uint32_t size);
};

struct AllocatorHolder_14175b590
{
    Object_14175b590* allocator;
};

struct ThreadData_14175b590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    AllocatorHolder_14175b590* holder;
};

CRITICAL_SECTION* hkCriticalSection_scalar_deleting_destructor(CRITICAL_SECTION* section, uint32_t flags)
{
    DeleteCriticalSection(section);

    if ((flags & 1) != 0 && section != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_14175b590* threadData = reinterpret_cast<ThreadData_14175b590*>(tls);
        AllocatorHolder_14175b590* holder = reinterpret_cast<AllocatorHolder_14175b590*>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        Object_14175b590* allocator = holder->allocator;
        allocator->unk10(section, 0x28);
    }

    return section;
}
}   // namespace f4m_14175b590
