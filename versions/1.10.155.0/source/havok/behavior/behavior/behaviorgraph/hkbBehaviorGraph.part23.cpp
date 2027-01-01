#include "f4_common.h"
#include <intrin.h>

// @f4 0x14173e6e0
// hkbBehaviorGraph::requestUpdateActiveNodes   hkbbehaviorgraph.cpp:3376
namespace f4m_14173e6f0 {
extern void hkbBehaviorGraph_requestUpdateActiveNodesInternal(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setRootBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCurrentBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCharacterSetup(uint64_t, uint64_t);

void hkbBehaviorGraph_requestUpdateActiveNodes(int64_t argument1,int64_t *argument2,uint64_t argument3,char argument4)
{
  int64_t value1;
  int64_t value2;
  uint8_t buffer58 [80];

  if (argument4 != '\0') {
    value1 = argument2[7];
    if (value1 == 0) {
      hkbSyncVariableSetup_setCharacterSetup((uint64_t)(buffer58), (uint64_t)(*(uint64_t *)(*argument2 + 0x78)));
      value2 = argument2[1];
      if (value2 == 0) {
        value2 = *(int64_t *)(*argument2 + 0x80);
      }
      hkbSyncVariableSetup_setRootBehavior((uint64_t)(buffer58), (uint64_t)(value2));
      hkbSyncVariableSetup_setCurrentBehavior((uint64_t)(buffer58), (uint64_t)(argument2[2]));
      argument2[7] = (int64_t)buffer58;
    }
    hkbBehaviorGraph_requestUpdateActiveNodesInternal((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0));
    *(uint8_t *)(argument1 + 0x1ac) = 1;
    argument2[7] = value1;
  }
  return;
}
}   // namespace f4m_14173e6f0

// @f4 0x14173e790
// hkbBehaviorGraph::computeCheckSumOfActiveNodeIds   hkbbehaviorgraph.cpp:3293
namespace f4m_14173e7a0 {
// src: reasoned 0x14173e7a0
struct NodeInfo_x { char pad[0x40]; unsigned short id; };
struct NodeRef_x { char pad[8]; NodeInfo_x* info; };
struct ActiveNodes_x { NodeRef_x** data; int size; };
class hkbBehaviorGraph {
public:
    int computeCheckSumOfActiveNodeIds() const;
    char pad[0xe0];
    ActiveNodes_x* m_activeNodes;
};
int hkbBehaviorGraph::computeCheckSumOfActiveNodeIds() const
{
    int sum = 0;
    ActiveNodes_x* a = m_activeNodes;
    if (a) {
        for (int i = 0; i < a->size; ++i)
            sum += a->data[i]->info->id;
    }
    return sum;
}
}   // namespace f4m_14173e7a0

// @f4 0x14173ffb0
// hkbBehaviorGraph::clearAllJobs   hkbbehaviorgraph.cpp:510
namespace f4m_14173ffc0 {
// src: PC_PDB_2019 0x14173ffc0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" void hkMemoryRouter_easyFree(void* pool, void* p);

struct ThreadMem {
    unsigned char m_f00[0x50];
    void* m_pool;
};

struct Job {
    unsigned char m_f00[0x20];
    void* m_f20;
    void* m_f28;
    unsigned char m_f30[8];
    void* m_f38;
    unsigned char m_f40[8];
    void* m_f48;
    unsigned char m_f50[8];
    void* m_f58;
};

class hkbBehaviorGraph {
public:
    unsigned char m_f00[0x138];
    void* m_f138;
    int m_f140;
    unsigned char m_f144[0xc];
    int m_f150;
    unsigned char m_f154[4];
    Job** m_jobs_data;
    int m_jobs_size;
    int m_jobs_cap;
    void** m_other_data;
    int m_other_size;
    int m_other_cap;

    void clearAllJobs();
};

void hkbBehaviorGraph::clearAllJobs() {
    ThreadMem* tm = (ThreadMem*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    for (int i = 0; i < m_other_size; ++i) {
        hkMemoryRouter_easyFree(tm->m_pool, m_other_data[i]);
    }
    m_other_size = 0;
    hkMemoryRouter_easyFree(tm->m_pool, m_f138);
    m_f138 = 0;
    m_f150 = 0;
    m_f140 = 0;
    for (int i = 0; i < m_jobs_size; ++i) {
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_f20);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_f38);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_f48);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_f28);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]->m_f58);
        hkMemoryRouter_easyFree(tm->m_pool, m_jobs_data[i]);
        m_jobs_data[i] = 0;
    }
    m_jobs_size = 0;
}
}   // namespace f4m_14173ffc0

// @f4 0x141740490
// hkbBehaviorGraph::processGlobalTransitions   hkbbehaviorgraph.cpp:1395
namespace f4m_1417404a0 {
typedef unsigned __int64 hkUlong;

template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template <class KEY>
struct hkMapOperations;

// src: Havok (hkMapBase<KEY, VAL, OPS>)
template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: Havok (hkMap<KEY, VAL, OPS, Allocator>)
template <class KEY, class VAL, class OPS, class Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

// src: Havok (hkPointerMap<K, V, Allocator>: pointer-sized keys and values over hkMap<hkUlong, hkUlong>)
template <class K, class V, class Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;  // 08
};

template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

class hkbContext;

// src: PC_PDB_2019 (class hkbEventBase / hkbEvent, 24 bytes)
class hkbEventBase
{
public:
    int getId() const { return m_id; }

    int m_id;            // 00
    void* m_payload;     // 08
};

class hkbEvent : public hkbEventBase
{
public:
    void* m_sender;      // 10
};

// src: PC_PDB_2019 (class hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    // src: Havok (hkbBehaviorGraph::StateMachineInfo, 48 bytes; only the transition map is used here)
    struct StateMachineInfo
    {
        char unk00[0x18];
        hkPointerMap<int, short, hkContainerHeapAllocator>* m_eventToGlobalTransitionMap;  // 18
        char unk20[0x30 - 0x20];
    };

    // src: Havok (hkbBehaviorGraph::GlobalTransitionData)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo, hkContainerHeapAllocator> m_stateMachineInfos;                // 10
        char unk20[0x40 - 0x20];
        hkPointerMap<int, hkArray<int, hkContainerHeapAllocator>*, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;  // 40
    };

private:
    bool processGlobalTransition(const hkbContext& context, StateMachineInfo* smi, int toStateIndex);
    void processGlobalTransitions(const hkbContext& context, hkbEvent e);

public:
    char unk00[0xe8];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;  // e8
};

// src: PC_PDB_2019 0x1417404a0
void hkbBehaviorGraph::processGlobalTransitions(const hkbContext& context, hkbEvent e)
{
    if (m_globalTransitionData) {
        hkArray<int, hkContainerHeapAllocator>* smiIndices =
            m_globalTransitionData->m_eventToStateMachineInfoIndices.getWithDefault(e.getId(), 0);
        if (smiIndices) {
            for (int i = 0; i < smiIndices->getSize(); i++) {
                StateMachineInfo& smi = m_globalTransitionData->m_stateMachineInfos[(*smiIndices)[i]];
                int toStateIndex = smi.m_eventToGlobalTransitionMap->getWithDefault(e.getId(), -1);
                processGlobalTransition(context, &smi, toStateIndex);
            }
        }
    }
}
}   // namespace f4m_1417404a0

// @f4 0x141740560
// hkbBehaviorGraph::processEventlessGlobalTransitions   hkbbehaviorgraph.cpp:1413
namespace f4m_141740570 {
// src: PC_PDB_2019 0x141740570

class hkbContext;

template <typename T>
struct hkArrayStandIn
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        void* m_stateMachine;
        void* m_unused08;
        hkArrayStandIn<short>* m_eventlessTransitions;
        char m_pad18[0x18];
    };

    struct GlobalTransitionData
    {
        void* m_vtable;
        int m_memSizeAndRefCount;
        hkArrayStandIn<StateMachineInfo> m_stateMachineInfos;
        hkArrayStandIn<int> m_eventlessStateMachineIndices;
    };

    char m_generatorBase[0xe8];
    GlobalTransitionData* m_globalTransitionData;

    void processEventlessGlobalTransitions(const hkbContext& context);

private:
    bool processGlobalTransition(const hkbContext& context, StateMachineInfo* info, int transitionIndex);
};

void hkbBehaviorGraph::processEventlessGlobalTransitions(const hkbContext& context)
{
    GlobalTransitionData* globalData = m_globalTransitionData;
    if (globalData)
    {
        for (int i = 0; i < globalData->m_eventlessStateMachineIndices.getSize(); i++)
        {
            StateMachineInfo* info = &m_globalTransitionData->m_stateMachineInfos[globalData->m_eventlessStateMachineIndices[i]];
            hkArrayStandIn<short>* transitions = info->m_eventlessTransitions;
            for (int j = 0; j < transitions->getSize(); j++)
            {
                if (processGlobalTransition(context, info, (*transitions)[j]))
                {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_141740570

// @f4 0x141745690
// hkbBehaviorGraph::GenerateWorkingData::~GenerateWorkingData
namespace f4m_1417456a0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkbBehaviorGraph_GenerateWorkingData_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417456a0

// @f4 0x141745740
// hkbNodeInternalStateInfo::~hkbNodeInternalStateInfo
namespace f4m_141745750 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
};


extern unsigned char DAT_142c4a7c0[];
void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbNodeInternalStateInfo_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkStringPtr_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141745750

// @f4 0x141745a00
// hkaDefaultAnimationControl::operator new   hkadefaultanimationcontrol.h:24
namespace f4m_141745a10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkaDefaultAnimationControl_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141745a10

// @f4 0x141745a30
// hkbBehaviorGraph::operator new   hkbbehaviorgraph.h:45
namespace f4m_141745a40 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbBehaviorGraph_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141745a40

// @f4 0x141745ab0
// hkbNodeInternalStateInfo::operator new   hkbbehaviorgraphinternalstate.h:24
namespace f4m_141745ac0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbNodeInternalStateInfo_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141745ac0

// @f4 0x141745b10
// hkbVariableValueSet::operator new   hkbvariablevalueset.h:23
namespace f4m_141745b20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbVariableValueSet_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141745b20

// @f4 0x141745d40
// hkbBehaviorGraph::operator delete   hkbbehaviorgraph.h:45
namespace f4m_141745d50 {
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

void hkbBehaviorGraph_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141745d50

// @f4 0x141745d90
// hkbNodeInternalStateInfo::operator delete   hkbbehaviorgraphinternalstate.h:24
namespace f4m_141745da0 {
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

void hkbNodeInternalStateInfo_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141745da0

// @f4 0x141745de0
// hkbVariableValueSet::operator delete   hkbvariablevalueset.h:23
namespace f4m_141745df0 {
// src: PC_PDB_2019 0x141745df0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkReferencedObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
};

class MemoryAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    MemoryAllocator* m_allocator;
};

extern int hkMemoryRouter_s_memoryRouter;

class hkbVariableValueSet {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbVariableValueSet::operator delete(void* p, unsigned __int64 nbytes) {
    unsigned long long size = nbytes;
    unsigned short stored = static_cast<hkReferencedObject*>(p)->m_memSizeAndFlags;
    if (stored != 0xffff)
        size = stored;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_allocator->Free(p, static_cast<unsigned int>(size));
}
}   // namespace f4m_141745df0
