#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x14023e090
// Workshop::RequestScrapCallback::`scalar deleting destructor'
namespace f4m_14023e0a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632e0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Workshop_RequestScrapCallback_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632e0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14023e0a0

// @f4 0x14023e0e0
// Workshop::RequestStoreCallback::`scalar deleting destructor'
namespace f4m_14023e0f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c632f8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* Workshop_RequestStoreCallback_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m10->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c632f8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14023e0f0

// @f4 0x14023e280
// hknpCapsuleShape::`scalar deleting destructor'
namespace f4m_14023e290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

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

hkObj* target_14023e290(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14023e290

// @f4 0x14023e2e0
// Workshop::hknpCheckShelterHitsCollector::`scalar deleting destructor'
namespace f4m_14023e2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Workshop_hknpCheckShelterHitsCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14023e2f0(void* self, uint32_t flags) {
    Workshop_hknpCheckShelterHitsCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x410);
    }
    return self;
}
}   // namespace f4m_14023e2f0

// @f4 0x14023e330
// Workshop::hknpClosestConnectPointCollector::`scalar deleting destructor'
namespace f4m_14023e340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

namespace Workshop {

class hknpClosestConnectPointCollector {
public:
    virtual ~hknpClosestConnectPointCollector();
};

} // namespace Workshop

// src: PC_PDB_2019 0x14023e340
void* Workshop_hknpClosestConnectPointCollector_scalar_deleting_destructor(Workshop::hknpClosestConnectPointCollector* self, unsigned int flags) {
    self->Workshop::hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector();
    if ((flags & 1) != 0 && self != nullptr) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, 0x400);
    }
    return self;
}
}   // namespace f4m_14023e340

// @f4 0x14023e380
// hknpConvexPolytopeShape::`scalar deleting destructor'
namespace f4m_14023e390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hknpShape {
public:
    ~hknpShape();

    void* vftable;
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint8_t pad0C[0x44];
};

// src: PC_PDB_2019 0x14023e390
void* hknpConvexPolytopeShape_scalar_deleting_destructor(hknpShape* self, unsigned int flags) {
    self->~hknpShape();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x50 : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_14023e390

// @f4 0x14023e3e0
// Workshop::hknpCountIntersectingRefsCollector::`scalar deleting destructor'
namespace f4m_14023e3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Workshop_hknpCountIntersectingRefsCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14023e3f0(void* self, uint32_t flags) {
    Workshop_hknpCountIntersectingRefsCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace f4m_14023e3f0

// @f4 0x14023e550
// Workshop::hknpWorkshopCastCollector::`scalar deleting destructor'
namespace f4m_14023e560 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0;
extern void* (*imp_TlsGetValue)(uint32_t);

struct BaseObject_14023e560
{
    void* vtable; 
};

struct HeapManager_14023e560
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_14023e560
{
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
    HeapManager_14023e560* heapManager; 
};

BaseObject_14023e560* Workshop_hknpWorkshopCastCollector_scalar_deleting_destructor(BaseObject_14023e560* object, uint8_t flags)
{
    object->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        ThreadData_14023e560* threadData = (ThreadData_14023e560*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadData->heapManager->unk10(object, 0xb0);
    }

    return object;
}
}   // namespace f4m_14023e560
