#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4800
// BSBehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator   bsbehaviorgraphswapgenerator.cpp:46
namespace f4m_1418a4810 {
struct FinishLoadedObjectFlag
{
    int32_t finishing;
};

struct VariableBindingSet;
struct GeneratorPartitionInfo;
struct BehaviorGraphSwapGenerator;

extern const void* const DAT_142dc2218[];
extern const void* const DAT_142dcdc78[];

void hkbNode_ctor_2(BehaviorGraphSwapGenerator* node, FinishLoadedObjectFlag flag);
void hkbGeneratorPartitionInfo_ctor(GeneratorPartitionInfo* partitions);

struct BehaviorGraphSwapGenerator
{
    const void* const* dispatch;
    uint32_t referenceState;
    VariableBindingSet* variableBindings;
    void** cachedBindables;
    uint32_t cachedBindableCount;
    uint32_t cachedBindableCapacity;
    bool bindablesCached;
    uint64_t userData;
    const char* name;
    uint16_t nodeId;
    uint8_t cloneState;
    uint8_t nodeType;

    GeneratorPartitionInfo& PartitionInfo()
    {
        return *reinterpret_cast<GeneratorPartitionInfo*>(reinterpret_cast<char*>(this) + 0x50);
    }

    BehaviorGraphSwapGenerator* BSBehaviorGraphSwapGenerator_ctor(FinishLoadedObjectFlag flag);
};

BehaviorGraphSwapGenerator* BehaviorGraphSwapGenerator::BSBehaviorGraphSwapGenerator_ctor(FinishLoadedObjectFlag flag)
{
    hkbNode_ctor_2(this, flag);
    dispatch = DAT_142dc2218;
    hkbGeneratorPartitionInfo_ctor(&PartitionInfo());
    userData |= 1;

    dispatch = DAT_142dcdc78;
    if (flag.finishing)
    {
        nodeType = 0x16;
    }
    return this;
}
}   // namespace f4m_1418a4810

// @f4 0x1418a4850
// BSBehaviorGraphSwapGenerator::activate   bsbehaviorgraphswapgenerator.cpp:66
namespace f4m_1418a4860 {
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class Listener_145b072d0 {
public:
    virtual void Slot00();
    virtual void Slot01(void* event, void* sender);
    virtual void Slot02(void* event, void* sender);
};

extern Listener_145b072d0* IBehaviorGraphSwapSingleton_pInstance;

// src: reasoned; passes the event to slot 1 of the global listener, when there is one. Name unknown.
void BSBehaviorGraphSwapGenerator_activate(void* sender, void* event)
{
    Listener_145b072d0* listener = IBehaviorGraphSwapSingleton_pInstance;
    if (listener) {
        listener->Slot01(event, sender);
    }
}
}   // namespace f4m_1418a4860

// @f4 0x1418a4870
// BSBehaviorGraphSwapGenerator::deactivate   bsbehaviorgraphswapgenerator.cpp:72
namespace f4m_1418a4880 {
// src: reasoned; the global listener at 0x145b072d0 (slots 1 and 2 take the event and its sender)
class Listener_145b072d0 {
public:
    virtual void Slot00();
    virtual void Slot01(void* event, void* sender);
    virtual void Slot02(void* event, void* sender);
};

extern Listener_145b072d0* IBehaviorGraphSwapSingleton_pInstance;

// src: reasoned; passes the event to slot 2 of the global listener, when there is one. Name unknown.
void BSBehaviorGraphSwapGenerator_deactivate(void* sender, void* event)
{
    Listener_145b072d0* listener = IBehaviorGraphSwapSingleton_pInstance;
    if (listener) {
        listener->Slot02(event, sender);
    }
}
}   // namespace f4m_1418a4880

// @f4 0x1418a4900
// BSBehaviorGraphSwapGenerator::getChildren   bsbehaviorgraphswapgenerator.cpp:96
namespace f4m_1418a4910 {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_1418a4910 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_1418a4910() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_1418a4910(ChildInfo_1418a4910* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_1418a4910();
    }
}

struct ChildInfoArray_1418a4910 {
    ChildInfo_1418a4910* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo_1418a4910));
        }
        construct_1418a4910(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_1418a4910 {
    ChildInfoArray_1418a4910* m_childInfos;
};

struct Node_1418a4910 {
    uint8_t pad00[0x90];
    void* m_child;

    void getChildren(int flags, ChildrenInfo_1418a4910& childrenInfo);
};

// Populates the child info list with the swap generator's active child node.
// src: PC_PDB_2019 0x1418a4910
void Node_1418a4910::getChildren(int flags, ChildrenInfo_1418a4910& childrenInfo) {
    (void)flags;
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
    }
}
}   // namespace f4m_1418a4910

// @f4 0x1418a49e0
// BSBehaviorGraphSwapGenerator::generate   bsbehaviorgraphswapgenerator.cpp:112
namespace f4m_1418a49f0 {
extern "C" {
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142dcdd68[];
extern char DAT_142c630d0[];
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* existing, void* slot);
}

struct ProfileEntry_1418a49f0
{
    const char* name;    
    uint32_t timestamp;  
    uint32_t unk0C;      
};

struct ProfileStack_1418a49f0
{
    void* unk00;                     
    ProfileEntry_1418a49f0* current; 
    void* unk10;                     
    ProfileEntry_1418a49f0* end;     
};

static inline void profilePush_1418a49f0(const char* name)
{
    ProfileStack_1418a49f0* stack = (ProfileStack_1418a49f0*)TlsGetValue(hkMonitorStream_m_instance);
    ProfileEntry_1418a49f0* entry = stack->current;
    if (entry < stack->end)
    {
        entry->name = name;
        entry->timestamp = (uint32_t)__rdtsc();
        stack->current = entry + 1;
    }
}

struct Generator_1418a49f0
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
    void* unk58; 
    void* unk60; 
    void* unk68; 
    void* unk70; 
    void* unk78; 
    void* unk80; 
    void* unk88; 
    void* unk90; 
};

struct GraphState_1418a49f0
{
    int32_t unk00;  
    int32_t unk04;  
    uint64_t unk08; 
    uint32_t unk10; 
    int16_t unk14;  
    uint16_t unk16; 
    float unk18;    
    uint32_t unk1C; 
    uint64_t unk20; 
    uint64_t unk28; 
    int16_t unk30;  
    int16_t unk32;  
    int16_t unk34;  
    uint16_t unk36; 
    uint16_t unk38; 
    uint16_t unk3A; 
    uint8_t unk3C;  
};

void BSBehaviorGraphSwapGenerator_generate(Generator_1418a49f0* generator, void* unused, void** sourceSlot, GraphState_1418a49f0** graphSlot)
{
    profilePush_1418a49f0(DAT_142dcdd68);

    if (generator->unk90 != 0)
    {
        void* existing = *sourceSlot;
        if (graphSlot != existing && existing != 0)
            hkbGeneratorOutputUtils_copyGeneratorOutput(existing, graphSlot);
    }
    else
    {
        (*graphSlot)->unk18 = 1.0f;
        __m128 zero = _mm_setzero_ps();
        char* block = (char*)(*graphSlot) + (*graphSlot)->unk14;
        *(__m128*)block = zero;
        *(__m128*)(block + 0x10) = DAT_143828650;
        *(__m128*)(block + 0x20) = DAT_143828480;

        char* tail = (char*)(*graphSlot) + (int64_t)(*graphSlot)->unk32 * 0x30 + (*graphSlot)->unk34;
        for (int32_t i = 0; i < (((*graphSlot)->unk04 > 2 && ((*graphSlot)->unk3C & 0x10) == 0) ? (int32_t)(*graphSlot)->unk32 + 1 : 0); )
        {
            *(int32_t*)tail = 0;
            ++i;
            tail += 4;
        }
    }

    profilePush_1418a49f0(DAT_142c630d0);
}
}   // namespace f4m_1418a49f0

// @f4 0x1418a4b30
// BSBehaviorGraphSwapGenerator::updateSync   bsbehaviorgraphswapgenerator.cpp:145
namespace f4m_1418a4b40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" SubObj* hkbGeneratorSyncInfo_ctor(void* mem);
extern "C" void hkString_memCpy(SubObj* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(Host* self);

void BSBehaviorGraphSwapGenerator_updateSync(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = hkbBehaviorGraph_getNodeClone(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? hkbGeneratorSyncInfo_ctor(mem) : 0;
        }
        SubObj* dst = self->obj78;
        hkString_memCpy(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        hkbGenerator_updateSync(self);
    }
}
}   // namespace f4m_1418a4b40
