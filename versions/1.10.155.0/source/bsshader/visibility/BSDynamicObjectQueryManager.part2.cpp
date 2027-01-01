#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14286e570
// BSDynamicObjectQueryManager::InitSDM   bsdynamicobjectquerymanager.cpp:334
namespace f4m_14286e580 {
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) void* BSDynamicObjectQueryManager_pJobDataTLS;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* operator new(size_t size, MemoryManager& manager)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

// Sets this thread's allocation context for its lifetime and puts the previous one back afterwards.
struct Unknown14286e580ContextScope {
    Unknown14286e580ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown14286e580ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14286e580Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14286e580Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray on the heap allocator whose items are itemSize bytes.
template <uint32_t itemSize>
struct Unknown14286e580Array {
    void Reserve(uint32_t count)
    {
        Unknown14286e580Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, itemSize);
        functor.vtable = DAT_142c496c8;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The two arrays every list keeps, of 16-byte and of 12-byte items.
struct Unknown14286e580Lists {
    Unknown14286e580Array<0x10> unk00;
    Unknown14286e580Array<0xc> unk18;
};

// An entry of the three-entry table.
struct Unknown14286e580Entry {
    Unknown14286e580Lists lists;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

class Unknown14286e580Object;

Unknown14286e580Object* BSJobs_JobList_ctor(void* memory, void* unk08, void* unk10, uint32_t unk18, uint32_t unk20, uint32_t unk28, bool unk30, void* unk38, bool unk40) throw();

extern Unknown14286e580Object* BSDynamicObjectQueryManager_pJobList;
extern uint8_t JobListNameC;
extern uint8_t BSDynamicObjectQueryManager_FinishedEvent;
extern uint8_t BSDynamicObjectQueryManager_Data;
extern Unknown14286e580Lists DAT_1438c9a70;
extern Unknown14286e580Entry DAT_1467327a0[3];

// The size of the object created first.
static const size_t kUnknown14286e580ObjectSize = 8;
// The number of items each list reserves up front.
static const uint32_t kUnknown14286e580Reserve = 0x1000;

// Creates the shared object, publishes this thread's table and reserves room in every list.
void BSDynamicObjectQueryManager_InitSDM()
{
    Unknown14286e580ContextScope context(0x1e);
    void* memory = operator new(kUnknown14286e580ObjectSize, DAT_1438cc980);
    if (memory) {
        BSDynamicObjectQueryManager_pJobList = BSJobs_JobList_ctor(memory, &JobListNameC, nullptr, 3, 3, 1, false, &BSDynamicObjectQueryManager_FinishedEvent, false);
    } else {
        BSDynamicObjectQueryManager_pJobList = nullptr;
    }
    BSDynamicObjectQueryManager_pJobDataTLS = &BSDynamicObjectQueryManager_Data;
    DAT_1438c9a70.unk00.Reserve(kUnknown14286e580Reserve);
    DAT_1438c9a70.unk18.Reserve(kUnknown14286e580Reserve);
    for (uint32_t i = 0; i < 3; ++i) {
        DAT_1467327a0[i].lists.unk00.Reserve(kUnknown14286e580Reserve);
        DAT_1467327a0[i].lists.unk18.Reserve(kUnknown14286e580Reserve);
    }
}
}   // namespace f4m_14286e580

// @f4 0x14286f3d0
// BSDynamicObjectQueryManager::ExecuteQueries<Umbra::OcclusionBuffer>   bsdynamicobjectquerymanager.cpp:293
namespace f4m_14286f3e0 {
extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

class NiAVObject;
class NiCamera;

namespace Umbra
{
class ShadowCullerExt;
class OcclusionBuffer;
class Vector3;
}

namespace BSPreCulledObjects
{
struct ObjectRecord;
}

namespace BSPrecomputedVisibility
{
// src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
class MultiCellVisibilityData
{
public:
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
};
}

// The visibility data singleton (BSPrecomputedVisibility::MultiCellVisibilityData::pInstance).
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 (BSDynamicObjectQueryManager::DeferredTasks, size only)
class DeferredTasks
{
public:
    char m_data[0x70];
};

// src: PC_PDB_2019 (BSDynamicObjectQueryManager::JobData)
class JobData
{
public:
    DeferredTasks Deferred;                                                          // 00
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA; // 70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;                   // 88
};

// One queued object query and where its results went in the job's arrays.
struct QueryData
{
    NiAVObject* pObject;        // 00
    bool bVisible;              // 08
    JobData* pJobData;          // 10
    uint32_t uiObjectStart;     // 18
    uint32_t uiObjectCount;     // 1c
    uint32_t uiBoundsStart;     // 20
    uint32_t uiBoundsCount;     // 24
};

template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject);
}

// src: PC_PDB_2019 (BSDynamicObjectQueryManager_QueryDataArrayScrap, the members used here)
struct BSDynamicObjectQueryManager_QueryDataArrayScrapBlock
{
    BSDynamicObjectQueryManager::QueryData* pData;   // 00
    uint32_t uiAllocSize;                            // 08
};

struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSDynamicObjectQueryManager_QueryDataArrayScrapBlock, BSTArrayBase
{
};

extern const NiCamera* BSDynamicObjectQueryManager_pCamera;                                     // camera of the current queries
extern bool BSDynamicObjectQueryManager_UpdateFadeNodes;                                                // passed through to each query
extern bool BSDynamicObjectQueryManager_WantDynamicBounds;                                                // collect the dynamic object bounds too
extern volatile long BSDynamicObjectQueryManager_QueryIndex;                                       // next query to run
extern BSDynamicObjectQueryManager_QueryDataArrayScrap DAT_146732718;     // queued queries

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f3e0
template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject)
{
    MemoryContextScope memoryContext(30);
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>& rObjectA = arJobData.DynamicObjectA;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>& rBoundsA = arJobData.DynamicBoundsA;
    for (uint32_t uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1); uiIndex < DAT_146732718.size;
         uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1))
    {
        QueryData& rQuery = DAT_146732718.pData[uiIndex];
        rQuery.pJobData = &arJobData;
        rQuery.uiObjectStart = rObjectA.GetSize();
        rQuery.uiBoundsStart = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() : 0;
        rQuery.bVisible = DAT_1458d0aa8->ExecuteDynamicObjectQuery(rQuery.pObject, BSDynamicObjectQueryManager_pCamera, apUmbraObject, BSDynamicObjectQueryManager_UpdateFadeNodes, false,
                                                                   &rObjectA, BSDynamicObjectQueryManager_WantDynamicBounds == true ? &rBoundsA : 0);
        rQuery.uiObjectCount = rObjectA.GetSize() - rQuery.uiObjectStart;
        rQuery.uiBoundsCount = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() - rQuery.uiBoundsStart : 0;
    }
}

template void ExecuteQueries<Umbra::OcclusionBuffer>(JobData& arJobData, const Umbra::OcclusionBuffer* apUmbraObject);
}
}   // namespace f4m_14286f3e0

// @f4 0x14286f510
// BSDynamicObjectQueryManager::ExecuteQueries<Umbra::ShadowCullerExt>   bsdynamicobjectquerymanager.cpp:293
namespace f4m_14286f520 {
extern __declspec(thread) uint32_t etMemContextS;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

class NiAVObject;
class NiCamera;

namespace Umbra
{
class ShadowCullerExt;
class OcclusionBuffer;
class Vector3;
}

namespace BSPreCulledObjects
{
struct ObjectRecord;
}

namespace BSPrecomputedVisibility
{
// src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
class MultiCellVisibilityData
{
public:
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
};
}

// The visibility data singleton (BSPrecomputedVisibility::MultiCellVisibilityData::pInstance).
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 (BSDynamicObjectQueryManager::DeferredTasks, size only)
class DeferredTasks
{
public:
    char m_data[0x70];
};

// src: PC_PDB_2019 (BSDynamicObjectQueryManager::JobData)
class JobData
{
public:
    DeferredTasks Deferred;                                                          // 00
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA; // 70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;                   // 88
};

// One queued object query and where its results went in the job's arrays.
struct QueryData
{
    NiAVObject* pObject;        // 00
    bool bVisible;              // 08
    JobData* pJobData;          // 10
    uint32_t uiObjectStart;     // 18
    uint32_t uiObjectCount;     // 1c
    uint32_t uiBoundsStart;     // 20
    uint32_t uiBoundsCount;     // 24
};

template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject);
}

// src: PC_PDB_2019 (BSDynamicObjectQueryManager_QueryDataArrayScrap, the members used here)
struct BSDynamicObjectQueryManager_QueryDataArrayScrapBlock
{
    BSDynamicObjectQueryManager::QueryData* pData;   // 00
    uint32_t uiAllocSize;                            // 08
};

struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSDynamicObjectQueryManager_QueryDataArrayScrapBlock, BSTArrayBase
{
};

extern const NiCamera* BSDynamicObjectQueryManager_pCamera;                                     // camera of the current queries
extern bool BSDynamicObjectQueryManager_UpdateFadeNodes;                                                // passed through to each query
extern bool BSDynamicObjectQueryManager_WantDynamicBounds;                                                // collect the dynamic object bounds too
extern volatile long BSDynamicObjectQueryManager_QueryIndex;                                       // next query to run
extern BSDynamicObjectQueryManager_QueryDataArrayScrap DAT_146732718;     // queued queries

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f520
template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject)
{
    MemoryContextScope memoryContext(30);
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>& rObjectA = arJobData.DynamicObjectA;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>& rBoundsA = arJobData.DynamicBoundsA;
    for (uint32_t uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1); uiIndex < DAT_146732718.size;
         uiIndex = _InterlockedExchangeAdd(&BSDynamicObjectQueryManager_QueryIndex, 1))
    {
        QueryData& rQuery = DAT_146732718.pData[uiIndex];
        rQuery.pJobData = &arJobData;
        rQuery.uiObjectStart = rObjectA.GetSize();
        rQuery.uiBoundsStart = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() : 0;
        rQuery.bVisible = DAT_1458d0aa8->ExecuteDynamicObjectQuery(rQuery.pObject, BSDynamicObjectQueryManager_pCamera, apUmbraObject, BSDynamicObjectQueryManager_UpdateFadeNodes, false,
                                                                   &rObjectA, BSDynamicObjectQueryManager_WantDynamicBounds == true ? &rBoundsA : 0);
        rQuery.uiObjectCount = rObjectA.GetSize() - rQuery.uiObjectStart;
        rQuery.uiBoundsCount = BSDynamicObjectQueryManager_WantDynamicBounds == true ? rBoundsA.GetSize() - rQuery.uiBoundsStart : 0;
    }
}

template void ExecuteQueries<Umbra::ShadowCullerExt>(JobData& arJobData, const Umbra::ShadowCullerExt* apUmbraObject);
}
}   // namespace f4m_14286f520
