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

// @f4 0x141745200
// hkLocalBuffer<hkbGeneratorOutput const *>::~hkLocalBuffer<hkbGeneratorOutput const *>   hklocalbuffer.h:76
namespace f4m_141745210 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141745210
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141745210
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141745210>;
}   // namespace f4m_141745210

// @f4 0x141745390
// hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>::~hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417453a0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417453a0

// @f4 0x1417453c0
// hkPointerMap<int,short,hkContainerHeapAllocator>::~hkPointerMap<int,short,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417453d0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417453d0

// @f4 0x1417453f0
// hkPointerMap<hkbBehaviorGraph *,hkbBehaviorGraph *,hkContainerHeapAllocator>::~hkPointerMap<hkbBehaviorGraph *,hkbBehaviorGraph *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141745400 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_3(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141745400

// @f4 0x141745420
// hkPointerMap<hkbGenerator *,int,hkContainerHeapAllocator>::~hkPointerMap<hkbGenerator *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141745430 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_4(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141745430

// @f4 0x141745450
// hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>::~hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141745460 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_5(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141745460

// @f4 0x141745480
// hkPointerMap<hkbNode *,hkbGeneratorOutput *,hkContainerHeapAllocator>::~hkPointerMap<hkbNode *,hkbGeneratorOutput *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141745490 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_6(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141745490

// @f4 0x1417454b0
// hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>::~hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417454c0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_7(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417454c0

// @f4 0x1417454e0
// hkPointerMap<void const *,void *,hkContainerHeapAllocator>::~hkPointerMap<void const *,void *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1417454f0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_8(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1417454f0

// @f4 0x141745510
// hkRefPtr<hkbBehaviorGraphData>::~hkRefPtr<hkbBehaviorGraphData>   hkrefptr.inl:61
namespace f4m_141745520 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141745520 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141745520();
};

hkRefPtr_141745520::~hkRefPtr_141745520() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141745520

// @f4 0x141745570
// hkRefPtr<hkbGenerator>::~hkRefPtr<hkbGenerator>   hkrefptr.inl:61
namespace f4m_141745580 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141745580 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141745580();
};

hkRefPtr_141745580::~hkRefPtr_141745580() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141745580

// @f4 0x1417455d0
// hkRefPtr<hkbNodeInternalStateInfo>::~hkRefPtr<hkbNodeInternalStateInfo>   hkrefptr.inl:61
namespace f4m_1417455e0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417455e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417455e0();
};

hkRefPtr_1417455e0::~hkRefPtr_1417455e0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417455e0

// @f4 0x141745630
// hkRefPtr<hkbReferencedGeneratorSyncInfo>::~hkRefPtr<hkbReferencedGeneratorSyncInfo>   hkrefptr.inl:61
namespace f4m_141745640 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141745640 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141745640();
};

hkRefPtr_141745640::~hkRefPtr_141745640() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141745640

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

// @f4 0x1417456e0
// hkRefVariant::~hkRefVariant
namespace f4m_1417456f0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417456f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417456f0();
};

hkRefPtr_1417456f0::~hkRefPtr_1417456f0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417456f0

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

// @f4 0x141745940
// hkArrayBase<hkbNodeInfo *>::operator new   hkarray.h:74
namespace f4m_141745950 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkArrayBase_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141745950

// @f4 0x141745970
// hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>::operator new   hkpointermap.h:85
namespace f4m_141745980 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141745980

// @f4 0x1417459a0
// hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>::operator new   hkpointermap.h:85
namespace f4m_1417459b0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417459b0

// @f4 0x1417459d0
// hkPseudoRandomGenerator::operator new   hkpseudorandomgenerator.h:18
namespace f4m_1417459e0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkPseudoRandomGenerator_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace f4m_1417459e0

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

// @f4 0x141745a80
// hkbNodeInfo::operator new   hkbnodeinfo.h:53
namespace f4m_141745a90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbNodeInfo_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  return;
}
}   // namespace f4m_141745a90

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

// @f4 0x141745ae0
// hkbReferencedGeneratorSyncInfo::operator new   hkbgeneratorsyncinfo.h:175
namespace f4m_141745af0 {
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

void hkbReferencedGeneratorSyncInfo_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141745af0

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

// @f4 0x141745b40
// hkArrayBase<int>::operator delete   hkarray.h:74
namespace f4m_141745b50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141745b50

// @f4 0x141745b80
// hkArrayBase<hkbNodeInfo *>::operator delete   hkarray.h:74
namespace f4m_141745b90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_op_delete_2(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141745b90

// @f4 0x141745bc0
// hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>::operator delete   hkpointermap.h:85
namespace f4m_141745bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141745bd0

// @f4 0x141745c00
// hkPointerMap<int,short,hkContainerHeapAllocator>::operator delete   hkpointermap.h:85
namespace f4m_141745c10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_op_delete_2(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141745c10

// @f4 0x141745c40
// hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>::operator delete   hkpointermap.h:85
namespace f4m_141745c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_op_delete_3(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141745c50

// @f4 0x141745c80
// hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>::operator delete   hkpointermap.h:85
namespace f4m_141745c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_op_delete_4(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141745c90

// @f4 0x141745cc0
// hkPseudoRandomGenerator::operator delete   hkpseudorandomgenerator.h:18
namespace f4m_141745cd0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkPseudoRandomGenerator_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141745cd0

// @f4 0x141745d00
// hkRefVariant::operator delete   hkrefvariant.h:18
namespace f4m_141745d10 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkRefVariant_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141745d10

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

// @f4 0x141745e50
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator=   hkrefptr.inl:109
namespace f4m_141745e60 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141745e60 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141745e60
template <>
void hkRefPtr<Obj_141745e60>::operator=(Obj_141745e60* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141745e60

// @f4 0x141745ee0
// hkRefPtr<hkbBehaviorGraphData>::operator=   hkrefptr.inl:109
namespace f4m_141745ef0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141745ef0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141745ef0
template <>
void hkRefPtr<Obj_141745ef0>::operator=(Obj_141745ef0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141745ef0

// @f4 0x141745f70
// hkRefPtr<hkbGenerator>::operator=   hkrefptr.inl:109
namespace f4m_141745f80 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141745f80 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141745f80
template <>
void hkRefPtr<Obj_141745f80>::operator=(Obj_141745f80* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141745f80
