#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <cstdint>
#include <windows.h>
#include <Windows.h>

// @f4 0x1418c4340
// hkAllocateChunk<hkbWorld::StepWorkingData>   hkmemoryrouter.h:320
namespace f4m_1418c4350 {
// src: PC_PDB_2019 0x1418c4350

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct StepWorkingData
{
    void* m_contexts;             // 0x00
    void* m_generatorOutputs;     // 0x08
    void* m_generateWorkingData;  // 0x10
    int m_numCharacters;          // 0x18
    float m_deltaTime;            // 0x1c
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::StepWorkingData* hkAllocateChunk<hkbWorld::StepWorkingData>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace f4m_1418c4350

// @f4 0x1418c43a0
// hkAllocateChunk<hkbContext>   hkmemoryrouter.h:320
namespace f4m_1418c43b0 {
// src: PC_PDB_2019 0x1418c43b0
// Allocates a chunk of hkbContext objects from the thread-local memory manager.

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Manager
{
    virtual void* v00();
    virtual void* allocate(unsigned int bytes);
};

struct ThreadData
{
    char before[0x58];
    Manager* manager;
};

void* hkAllocateChunk_f(int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    (void)cl;
    return data->manager->allocate((unsigned int)(numberOfObjects * 96));
}
}   // namespace f4m_1418c43b0

// @f4 0x1418c43d0
// hkAllocateChunk<hkbGeneratorOutput>   hkmemoryrouter.h:320
namespace f4m_1418c43e0 {
// src: PC_PDB_2019 0x1418c43e0

// The per-thread allocator index and the allocator interface it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkChunkAllocator
{
public:
    virtual void* Alloc(int numBytes, int alignment);
    virtual void* AllocateChunk(int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];   // 0x00
    hkChunkAllocator* m_allocator;  // 0x58
};

namespace hkbWorld
{

struct GeneratorOutput
{
    void* m_tracks;      // 0x00
    bool m_deleteTracks;  // 0x08
};

}  // namespace hkbWorld

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int chunkLimit)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)tls->m_allocator->AllocateChunk(numberOfObjects * (int)sizeof(T));
}

template hkbWorld::GeneratorOutput* hkAllocateChunk<hkbWorld::GeneratorOutput>(int numberOfObjects,
                                                                               int chunkLimit);
}   // namespace f4m_1418c43e0

// @f4 0x1418c4400
// hkAllocateStack<hkbCharacter *>   hkmemoryrouter.h:372
namespace f4m_1418c4410 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbCharacter;

class hkLifoAllocator {
public:
    uint8_t pad00[0x10];
    int m_slabSize;
    uint8_t pad14[0x04];
    void* m_cur;
    void* m_end;

    void* allocate(int numBytes) {
        char* cur = static_cast<char*>(m_cur);
        char* next = cur + numBytes;
        if (numBytes <= m_slabSize && next <= static_cast<char*>(m_end)) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

// src: PC_PDB_2019 0x1418c4410
template <typename T>
T* hkAllocateStack(int n, const char* what) {
    (void)what;
    hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = ((n * static_cast<int>(sizeof(T))) + 127) & ~127;
    return static_cast<T*>(alloc->allocate(numBytes));
}

template hkbCharacter** hkAllocateStack<hkbCharacter*>(int n, const char* what);
}   // namespace f4m_1418c4410

// @f4 0x1418c44f0
// hkDeallocateChunk<hkbWorld::StepWorkingData>   hkmemoryrouter.h:327
namespace f4m_1418c4500 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct DispatchObject_1418c4500
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t offset);
};

struct ThreadData_1418c4500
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
    uint64_t unk50;   
    DispatchObject_1418c4500* dispatcher;   
};

void hkDeallocateChunk_f(void* arg, uint32_t index)
{
    ThreadData_1418c4500* data = (ThreadData_1418c4500*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    data->dispatcher->unk10(arg, index << 5);
}
}   // namespace f4m_1418c4500

// @f4 0x1418c4570
// hkDeallocateChunk<hkbContext>   hkmemoryrouter.h:327
namespace f4m_1418c4580 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Target_1418c4580
{
    virtual void unk00();
    virtual void unk08();
    virtual void invoke(void* arg, uint32_t count);
};

struct TlsBlock_1418c4580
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
    uint64_t unk50;                       
    Target_1418c4580* target;             
};

void hkDeallocateChunk_3(void* arg, uint32_t count)
{
    TlsBlock_1418c4580* tlsBlock = (TlsBlock_1418c4580*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    tlsBlock->target->invoke(arg, count * 96);
}
}   // namespace f4m_1418c4580

// @f4 0x1418c45b0
// hkDeallocateChunk<hkbGeneratorOutput>   hkmemoryrouter.h:327
namespace f4m_1418c45c0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct DispatchInterface_1418c45c0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* arg, uint32_t tableIndex) = 0;
};

struct ThreadContext_1418c45c0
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
    DispatchInterface_1418c45c0* dispatcher; 
};

void hkDeallocateChunk_4(void* arg, uint32_t index)
{
    ThreadContext_1418c45c0* context = (ThreadContext_1418c45c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    context->dispatcher->unk10(arg, index << 4);
}
}   // namespace f4m_1418c45c0

// @f4 0x1418c45f0
// hkDeallocateStack<hkbCharacter *>   hkmemoryrouter.h:385
namespace f4m_1418c4600 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c4600)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1418c4600 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_1418c4600* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1418c4600* s = reinterpret_cast<StackAlloc_1418c4600*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_1418c4600

// @f4 0x1418c49d0
// hkLocalPointerMap<hkbCharacter const *,int,hkContainerHeapAllocator>::hkLocalPointerMap<hkbCharacter const *,int,hkContainerHeapAllocator>   hklocalpointermap.h:21
namespace f4m_1418c49e0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418c49e0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_1418c49e0 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1418c49e0* hkLocalPointerMap_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init(void* self, void* buf, int bytes);

hkLocalPointerMap_1418c49e0* hkLocalPointerMap_1418c49e0::hkLocalPointerMap_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1418c49e0* stack = (hkLifoAllocator_1418c49e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1418c49e0

// @f4 0x1418c4a50
// hkLocalPointerMap<hkbCharacter const *,hkbEventQueue *,hkContainerHeapAllocator>::hkLocalPointerMap<hkbCharacter const *,hkbEventQueue *,hkContainerHeapAllocator>   hklocalpointermap.h:21
namespace f4m_1418c4a60 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418c4a60 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_1418c4a60 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1418c4a60* hkLocalPointerMap_ctor_2(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init(void* self, void* buf, int bytes);

hkLocalPointerMap_1418c4a60* hkLocalPointerMap_1418c4a60::hkLocalPointerMap_ctor_2(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1418c4a60* stack = (hkLifoAllocator_1418c4a60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1418c4a60

// @f4 0x1418c5110
// hkLocalPointerMap<hkbCharacter const *,int,hkContainerHeapAllocator>::~hkLocalPointerMap<hkbCharacter const *,int,hkContainerHeapAllocator>   hklocalpointermap.h:28
namespace f4m_1418c5120 {
// src: PC_PDB_2019 0x1418c5120
extern "C" void hkMapBase_clearAndDeallocate(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(this);
}
}   // namespace f4m_1418c5120

// @f4 0x1418c51a0
// hkLocalPointerMap<hkbCharacter const *,hkbEventQueue *,hkContainerHeapAllocator>::~hkLocalPointerMap<hkbCharacter const *,hkbEventQueue *,hkContainerHeapAllocator>   hklocalpointermap.h:28
namespace f4m_1418c51b0 {
// src: PC_PDB_2019 0x1418c51b0
extern "C" void hkMapBase_clearAndDeallocate(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
class hkbEventQueue;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, hkbEventQueue*, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(this);
}
}   // namespace f4m_1418c51b0

// @f4 0x1418c5230
// hkPointerMap<hkbCharacter const *,int,hkContainerHeapAllocator>::~hkPointerMap<hkbCharacter const *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1418c5240 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1418c5240

// @f4 0x1418c5260
// hkPointerMap<hkbCharacter const *,hkbEventQueue *,hkContainerHeapAllocator>::~hkPointerMap<hkbCharacter const *,hkbEventQueue *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1418c5270 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1418c5270
