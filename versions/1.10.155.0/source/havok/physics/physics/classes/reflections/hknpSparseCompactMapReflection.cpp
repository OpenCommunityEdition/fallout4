#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1419325a0
// finishLoadedObjecthknpSparseCompactMapunsignedshort   hknpsparsecompactmapreflection.cpp:68
namespace f4m_1419325b0 {
void finishLoadedObjecthknpSparseCompactMapunsignedshort_f()
{
}
}   // namespace f4m_1419325b0

// @f4 0x1419325b0
// cleanupLoadedObjecthknpSparseCompactMapunsignedshort   hknpsparsecompactmapreflection.cpp:74
namespace f4m_1419325c0 {
void hknpSparseCompactMap_dtor();

void cleanupLoadedObjecthknpSparseCompactMapunsignedshort_f(void)
{
    hknpSparseCompactMap_dtor();
    return;
}
}   // namespace f4m_1419325c0

// @f4 0x1419325c0
// hknpSparseCompactMap<unsigned short>::operator new   hknpsparsecompactmap.h:35
namespace f4m_1419325d0 {
// src: PC_PDB_2019 0x1419325d0  static void* hknpSparseCompactMap<unsigned short>::operator new(unsigned __int64, void* p)
void* hknpSparseCompactMap_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419325d0

// @f4 0x1419325d0
// hknpSparseCompactMap<unsigned short>::operator delete   hknpsparsecompactmap.h:35
namespace f4m_1419325e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1419325e0
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419325e0
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpSparseCompactMap_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1419325e0* threadData = (ThreadData_1419325e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419325e0*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419325e0

// @f4 0x141932610
// hknpSparseCompactMap<unsigned short>::`scalar deleting destructor'
namespace f4m_141932620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSparseCompactMap_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141932620(void* self, uint32_t flags) {
    hknpSparseCompactMap_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141932620

// @f4 0x142ae3130
// `dynamic initializer for 'hknpSparseCompactMapunsignedshortClass''   hknpsparsecompactmapreflection.cpp:62
namespace f4m_142ae3140 {
extern unsigned char hknpSparseCompactMapunsignedshort_typenameClass_Members[];
extern unsigned char hknpSparseCompactMapunsignedshortClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpSparseCompactMapunsignedshortClass()
{
    hkClass_ctor(hknpSparseCompactMapunsignedshortClass_f, "hknpSparseCompactMapunsignedshort", 0, 40, 0, 0, 0, 0, hknpSparseCompactMapunsignedshort_typenameClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3140
