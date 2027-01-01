#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <utility>

// @f4 0x14286e540
// BSDynamicObjectQueryManager::SetEnabled   bsdynamicobjectquerymanager.cpp:215
namespace f4m_14286e550 {
// mov byte ptr [rip -> BSDynamicObjectQueryManager_Enabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSDynamicObjectQueryManager_Enabled; }

void BSDynamicObjectQueryManager_SetEnabled(char v)
{
    BSDynamicObjectQueryManager_Enabled = v;
}
}   // namespace f4m_14286e550

// @f4 0x14286e550
// BSDynamicObjectQueryManager::QEnabled   bsdynamicobjectquerymanager.cpp:224
namespace f4m_14286e560 {
extern uint8_t BSDynamicObjectQueryManager_Enabled;

uint32_t BSDynamicObjectQueryManager_QEnabled()
{
    return BSDynamicObjectQueryManager_Enabled;
}
}   // namespace f4m_14286e560

// @f4 0x14286e560
// BSDynamicObjectQueryManager::QActive   bsdynamicobjectquerymanager.cpp:242
namespace f4m_14286e570 {
extern uint8_t BSDynamicObjectQueryManager_Active;

uint32_t BSDynamicObjectQueryManager_QActive()
{
    return BSDynamicObjectQueryManager_Active;
}
}   // namespace f4m_14286e570

// @f4 0x14286e770
// BSDynamicObjectQueryManager::KillSDM   bsdynamicobjectquerymanager.cpp:361
namespace f4m_14286e780 {
extern char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Sets the thread's memory context for a scope; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSJobs {
    class JobList {
    public:
        ~JobList();

        void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }
    };
}

template <class T>
class BSTArray {
public:
    // Frees the block; the items need no destruction.
    void ClearAndFree()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

namespace BSDynamicObjectQueryManager {
    class DeferredTasks {
    public:
        void Kill();

        char pad00[0x70];
    };

    // One query set: its deferred tasks and two work arrays.
    struct QuerySet {
        void Kill()
        {
            kTasks.Kill();
            kArrayA.ClearAndFree();
            kArrayB.ClearAndFree();
        }

        DeferredTasks kTasks;      // 00
        BSTArray<void*> kArrayA;   // 70
        BSTArray<void*> kArrayB;   // 88
    };

    void KillSDM();
}

extern BSJobs::JobList* BSDynamicObjectQueryManager_pJobList;                     // the query job list
extern BSDynamicObjectQueryManager::QuerySet BSDynamicObjectQueryManager_Data;   // the main query set
extern BSDynamicObjectQueryManager::QuerySet BSDynamicObjectQueryManager_JobDataA[3];  // the per-stage query sets

// src: PC_PDB_2019 0x14286e780
void BSDynamicObjectQueryManager::KillSDM()
{
    MemoryContextScope kContext(0x1e);
    delete BSDynamicObjectQueryManager_pJobList;
    BSDynamicObjectQueryManager_pJobList = 0;
    BSDynamicObjectQueryManager_Data.Kill();
    for (unsigned int i = 0; i < 3; ++i)
        BSDynamicObjectQueryManager_JobDataA[i].Kill();
    kContext.Restore();
}
}   // namespace f4m_14286e780

// @f4 0x14286e8b0
// BSDynamicObjectQueryManager::ExecuteQuery_OcclusionBuffer   bsdynamicobjectquerymanager.cpp:546
namespace f4m_14286e8c0 {
uint64_t BSDynamicObjectQueryManager_ExecuteQuery(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSDynamicObjectQueryManager_pUmbraOcclusionBuffer;

uint64_t BSDynamicObjectQueryManager_ExecuteQuery_OcclusionBuffer(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 == value2) {
        return static_cast<uint64_t>(value1);
    }
    BSDynamicObjectQueryManager_pUmbraOcclusionBuffer = arg3;
    const uint64_t callResult1 = BSDynamicObjectQueryManager_ExecuteQuery(arg1, arg2, arg3, arg4, arg5, arg6);
    BSDynamicObjectQueryManager_pUmbraOcclusionBuffer = 0;
    return callResult1;
}
}   // namespace f4m_14286e8c0

// @f4 0x14286e900
// BSDynamicObjectQueryManager::ExecuteQuery_ShadowCullerExt   bsdynamicobjectquerymanager.cpp:566
namespace f4m_14286e910 {
uint64_t BSDynamicObjectQueryManager_ExecuteQuery_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSDynamicObjectQueryManager_pUmbraShadowCullerExt;

uint64_t BSDynamicObjectQueryManager_ExecuteQuery_ShadowCullerExt(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 == value2) {
        return static_cast<uint64_t>(value1);
    }
    BSDynamicObjectQueryManager_pUmbraShadowCullerExt = arg3;
    const uint64_t callResult1 = BSDynamicObjectQueryManager_ExecuteQuery_2(arg1, arg2, arg3, arg4, arg5, arg6);
    BSDynamicObjectQueryManager_pUmbraShadowCullerExt = 0;
    return callResult1;
}
}   // namespace f4m_14286e910

// @f4 0x14286e950
// BSDynamicObjectQueryManager::AddFadeNodeToLight   bsdynamicobjectquerymanager.cpp:582
namespace f4m_14286e960 {
uint64_t BSTObjectArena_Reserve(uint64_t);

extern __declspec(thread) uint64_t BSDynamicObjectQueryManager_pJobDataTLS;

uint64_t BSDynamicObjectQueryManager_AddFadeNodeToLight(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value411 = BSDynamicObjectQueryManager_pJobDataTLS;
    const uint64_t callResult451 = BSTObjectArena_Reserve(value411);
    if (!(callResult451 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult451) = arg1;
        *reinterpret_cast<uint64_t*>(callResult451 + 0x8) = arg2;
    }
    return callResult451;
}
}   // namespace f4m_14286e960

// @f4 0x14286e9a0
// BSDynamicObjectQueryManager::RemoveFencedLights   bsdynamicobjectquerymanager.cpp:591
namespace f4m_14286e9b0 {
// Inside the thread's memory context 0x1e: asks the thread's current context object (thread-local at +0x1558) for
// a slot in its part at +0x38 (BSTObjectArena_Reserve_2) and, if it gets one, records this object there. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope14286e9b0
{
    MemoryContextScope14286e9b0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope14286e9b0() { etMemContextS = saved; }

    uint32_t saved;
};

struct ContextPart14286e9b0
{
    void** BSTObjectArena_Reserve_2() throw();
};

struct ThreadContext14286e9b0
{
    char unk00[0x38];
    ContextPart14286e9b0 part;   // 38
};

// The thread's current context object (a field of the thread-local block).
extern __declspec(thread) ThreadContext14286e9b0* BSDynamicObjectQueryManager_pJobDataTLS;

struct Owner14286e9b0
{
    void Register();
};

void Owner14286e9b0::Register()
{
    MemoryContextScope14286e9b0 scope(0x1e);
    if (void** slot = BSDynamicObjectQueryManager_pJobDataTLS->part.BSTObjectArena_Reserve_2())
        *slot = this;
}
}   // namespace f4m_14286e9b0

// @f4 0x14286ea70
// BSDynamicObjectQueryManager::QueueQueries   bsdynamicobjectquerymanager.cpp:273
namespace f4m_14286ea80 {
extern BSScrapArrayAllocator BSDynamicObjectQueryManager_QueriesA;
extern int BSDynamicObjectQueryManager_QueryIndex;
extern uint32_t DAT_146732720;
extern BSTArrayBase DAT_146732728;

struct Range_14286ea80
{
    char pad00[4];
    uint32_t end;               // 0x04
    uint32_t begin;             // 0x08
};

struct Result_14286ea80
{
    bool found;
};

struct Visitor_14286ea80
{
    Result_14286ea80* result;
};
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
void BSTScatterTableBase_ForEachImpl(Range_14286ea80* range, Visitor_14286ea80* visitor);

struct Owner_14286ea80
{
    void BSDynamicObjectQueryManager_QueueQueries();

    char pad00[8];
    Range_14286ea80 range;      // 0x08
};

void Owner_14286ea80::BSDynamicObjectQueryManager_QueueQueries()
{
    Range_14286ea80* r = &range;
    BSDynamicObjectQueryManager_QueryIndex = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&BSDynamicObjectQueryManager_QueriesA);
    BSTArrayBase_SetAllocSize(&DAT_146732728, functor, DAT_146732720, r->end - r->begin, 0x28);
    Result_14286ea80 result = {};
    Visitor_14286ea80 visitor;
    visitor.result = &result;
    BSTScatterTableBase_ForEachImpl(r, &visitor);
}
}   // namespace f4m_14286ea80

// @f4 0x14286eaf0
// <lambda_d6a3a9f10b3f7a5e9d68734dd078b390>::operator()   bsdynamicobjectquerymanager.cpp:280
namespace f4m_14286eb00 {
// The lambda's call operator, written out as the closure the compiler generates (an empty closure), because the lambda's operator() is itself the target.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class NiAVObject;

namespace BSDynamicObjectQueryManager
{
class JobData;

// src: PDB 1.10.155 (members and the constructor with its parameter)
struct QueryData
{
    QueryData(NiAVObject* ap3dArg)
        : p3d(ap3dArg), AnyVisible(false), pOwner(0), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0),
          DynamicBoundsCount(0)
    {
    }

    NiAVObject* p3d;
    bool AnyVisible;
    const JobData* pOwner;
    unsigned int DynamicObjectIndex;
    unsigned int DynamicObjectCount;
    unsigned int DynamicBoundsIndex;
    unsigned int DynamicBoundsCount;
};
}

// src: PDB 1.10.155 (the array over the shared BSScrapArray.h and BSTArray.h base types: QAllocSize and Add with its
// parameter); the inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        ConstructItems<T&&>(index, 1, static_cast<T&&>(aValue));
        return index;
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(static_cast<T&&>(aP0));
            ++item;
        }
    }
};
// src: PDB 1.10.155 (the scrap array)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// the array of queries QueueQueries fills, a global the shared map does not name
extern BSScrapArray<BSDynamicObjectQueryManager::QueryData> BSDynamicObjectQueryManager_QueriesA;

// src: PDB 1.10.155 (the closure of QueueQueries's lambda: no members; the name is ours)
struct QueueQueriesLambda
{
    BSContainer::ForEachResult operator()(NiAVObject* const ap3d) const;
};

BSContainer::ForEachResult QueueQueriesLambda::operator()(NiAVObject* const ap3d) const
{
    BSDynamicObjectQueryManager_QueriesA.Add(BSDynamicObjectQueryManager::QueryData(ap3d));
    return BSContainer::Continue;
}
}   // namespace f4m_14286eb00

// @f4 0x14286ebb0
// BSDynamicObjectQueryManager::JobFunc   bsdynamicobjectquerymanager.cpp:316
namespace f4m_14286ebc0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern __declspec(thread) void* BSDynamicObjectQueryManager_pJobDataTLS;
extern void* BSDynamicObjectQueryManager_pUmbraOcclusionBuffer;
extern void* BSDynamicObjectQueryManager_pUmbraShadowCullerExt;
void BSDynamicObjectQueryManager_ExecuteQueries(void*, void*);
void BSDynamicObjectQueryManager_ExecuteQueries_2(void*, void*);

void BSDynamicObjectQueryManager_JobFunc(void* apArg1)
{
    BSDynamicObjectQueryManager_pJobDataTLS = apArg1;
    if (BSDynamicObjectQueryManager_pUmbraOcclusionBuffer != 0)
    {
        BSDynamicObjectQueryManager_ExecuteQueries(apArg1, BSDynamicObjectQueryManager_pUmbraOcclusionBuffer);
        return;
    }
    BSDynamicObjectQueryManager_ExecuteQueries_2(apArg1, BSDynamicObjectQueryManager_pUmbraShadowCullerExt);
}
}   // namespace f4m_14286ebc0

// @f4 0x14286ebf0
// BSDynamicObjectQueryManager::SubmitJobs   bsdynamicobjectquerymanager.cpp:380
namespace f4m_14286ec00 {
// Queues the job routine once for each of the three work slots on the job list, then starts the list.

struct WorkSlot
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
};

struct JobList
{
	void BSJobs_JobList_AddJob(void (*a_job)(void*), void* a_data, uint32_t a_flags);
	void BSJobs_JobList_Submit(void* a_unk1, void* a_unk2);
};

void BSDynamicObjectQueryManager_JobFunc(void* a_data);

extern JobList* BSDynamicObjectQueryManager_pJobList;
extern WorkSlot BSDynamicObjectQueryManager_JobDataA[3];

void BSDynamicObjectQueryManager_SubmitJobs()
{
	WorkSlot* slot = BSDynamicObjectQueryManager_JobDataA;
	for (int64_t i = 3; i != 0; --i) {
		BSDynamicObjectQueryManager_pJobList->BSJobs_JobList_AddJob(BSDynamicObjectQueryManager_JobFunc, slot, 0);
		++slot;
	}
	BSDynamicObjectQueryManager_pJobList->BSJobs_JobList_Submit(0, 0);
}
}   // namespace f4m_14286ec00

// @f4 0x14286ec60
// BSDynamicObjectQueryManager::WaitForJobs   bsdynamicobjectquerymanager.cpp:393
namespace f4m_14286ec70 {
extern "C" void* BSGraphics_gRenderer;
extern "C" void* BSDynamicObjectQueryManager_FinishedEvent;
extern "C" void* BSDynamicObjectQueryManager_pJobList;
extern "C" bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* self);
extern "C" void BSGraphics_Renderer_LockForDebugGeometry(void* self);
extern "C" void BSJobs_JobList_Wait(void* self);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern "C" void BSDynamicObjectQueryManager_WaitForJobs()
{
    bool locked = BSGraphics_Renderer_TryUnlockForDebugGeometry(&BSGraphics_gRenderer);
    WaitForSingleObjectEx(BSDynamicObjectQueryManager_FinishedEvent, 0xFFFFFFFFU, 0);
    BSJobs_JobList_Wait(BSDynamicObjectQueryManager_pJobList);
    if (locked) {
        BSGraphics_Renderer_LockForDebugGeometry(&BSGraphics_gRenderer);
    }
}
}   // namespace f4m_14286ec70

// @f4 0x14286ecc0
// BSDynamicObjectQueryManager::ProcessDeferredAddFadeNodeToLightTasks   bsdynamicobjectquerymanager.cpp:409
namespace f4m_14286ecd0 {
class BSFadeNode
{
};

struct BSLight
{
    void AddFadeNode(BSFadeNode* node);
};

struct DeferredTask
{
    BSLight* light;
    BSFadeNode* node;
};

struct TaskBlock
{
    DeferredTask tasks[512];
    TaskBlock* next;
};

class BSDynamicObjectQueryManager
{
public:
    void ProcessDeferredAddFadeNodeToLightTasks();

private:
    TaskBlock* m_blocks;
    void* m_objectList;
    void* m_actorList;
    void* m_lightList;
    void* m_nodeList;
    DeferredTask* m_current;
    unsigned int m_count;
};

// src: PDB 1.10.155
void BSDynamicObjectQueryManager::ProcessDeferredAddFadeNodeToLightTasks()
{
    TaskBlock* block = m_blocks;
    unsigned int count = m_count;
    DeferredTask* task = m_current;
    DeferredTask* end = block->tasks + 512;

    while (count != 0)
    {
        BSFadeNode* node = task->node;
        BSLight* light = task->light;
        --count;
        light->AddFadeNode(node);
        ++task;

        if (task >= end)
        {
            block = block->next;
            if (block != 0)
            {
                task = block->tasks;
                end = block->tasks + 512;
            }
        }
    }
}
}   // namespace f4m_14286ecd0

// @f4 0x14286ed40
// <lambda_2672f6ee8c566771e7d107b6c48433b4>::operator()   bsdynamicobjectquerymanager.cpp:411
namespace f4m_14286ed50 {
struct Pair_14286ed50 {
    void* first;   // 00
    void* second;  // 08
};
void BSLight_AddFadeNode(void* first, void* second);

// Calls BSLight_AddFadeNode with the pair and answers 1.
uint32_t lambda_2672f6ee_op_call(void* unused, Pair_14286ed50* pair)
{
    BSLight_AddFadeNode(pair->first, pair->second);
    return 1;
}
}   // namespace f4m_14286ed50

// @f4 0x14286ed60
// <lambda_2672f6ee8c566771e7d107b6c48433b4>::<helper_func_cdecl>   bsdynamicobjectquerymanager.cpp:414
namespace f4m_14286ed70 {
// lambda_2672f6ee
struct Pair_14286ed70 {
    void* first;
    void* second;
};

void BSLight_AddFadeNode(void* a, void* b);

int lambda_2672f6ee(Pair_14286ed70* p)
{
    BSLight_AddFadeNode(p->first, p->second);
    return 1;
}
}   // namespace f4m_14286ed70

// @f4 0x14286ed90
// BSDynamicObjectQueryManager::ProcessRemoveFencedLightsTasks   bsdynamicobjectquerymanager.cpp:422
namespace f4m_14286eda0 {
struct Element;

struct ElementPart
{
	void BSShaderPropertyLightData_RemoveFencedLights(Element* a_owner);
};

struct Element
{
	uint8_t     unk000[0x140];
	ElementPart part;  // 140
};

struct ElementBlock
{
	Element*      items[0x200];  // 0000
	ElementBlock* next;          // 1000
};

class ElementList
{
public:
	void BSDynamicObjectQueryManager_ProcessRemoveFencedLightsTasks();

	uint8_t       unk00[0x38];
	ElementBlock* firstBlock;  // 38
	uint8_t       unk40[0x20];
	Element**     first;       // 60
	uint32_t      count;       // 68
};

void ElementList::BSDynamicObjectQueryManager_ProcessRemoveFencedLightsTasks()
{
	ElementBlock* block = firstBlock;
	uint32_t remaining = count;
	Element** it = first;
	Element** end = block->items + 0x200;
	while (remaining) {
		Element* element = *it;
		--remaining;
		element->part.BSShaderPropertyLightData_RemoveFencedLights(element);
		++it;
		if (it >= end) {
			block = block->next;
			if (block) {
				it = block->items;
				end = block->items + 0x200;
			}
		}
	}
}
}   // namespace f4m_14286eda0

// @f4 0x14286ee10
// <lambda_3f31a65d3607f28751428505d70fd796>::operator()   bsdynamicobjectquerymanager.cpp:424
namespace f4m_14286ee20 {
struct Inner_14286ee20 {
    char pad00[0x140];
    char member[1];  // 140
};
void BSShaderPropertyLightData_RemoveFencedLights(void* member, Inner_14286ee20* inner);

// Calls BSShaderPropertyLightData_RemoveFencedLights for the object the second argument points to; answers 1.
uint32_t lambda_3f31a65d_op_call(void* unused, Inner_14286ee20** holder)
{
    Inner_14286ee20* inner = *holder;
    BSShaderPropertyLightData_RemoveFencedLights(inner->member, inner);
    return 1;
}
}   // namespace f4m_14286ee20

// @f4 0x14286ee40
// <lambda_3f31a65d3607f28751428505d70fd796>::<helper_func_cdecl>   bsdynamicobjectquerymanager.cpp:427
namespace f4m_14286ee50 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Member140_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	char pad00[0x140];
	Member140_Type1_0 k140;
};

void BSShaderPropertyLightData_RemoveFencedLights(void*, Type1_0*);

unsigned int lambda_3f31a65d(Object* apThis)
{
	BSShaderPropertyLightData_RemoveFencedLights(&apThis->p0->k140, apThis->p0);
	return 1;
}
}   // namespace f4m_14286ee50

// @f4 0x14286ee80
// BSDynamicObjectQueryManager::ProcessDeferredTasks   bsdynamicobjectquerymanager.cpp:434
namespace f4m_14286ee90 {
class BSFadeNode;

class BSLight {
public:
    void AddFadeNode(BSFadeNode* fadeNode);
};

class BSShaderPropertyLightData {
public:
    void RemoveFencedLights(BSFadeNode* fadeNode);
};

class BSFadeNode {
public:
    char m_pad[0x140];
    BSShaderPropertyLightData m_lightData;
};

struct AddFadeNodeEntry {
    BSLight* m_light;
    BSFadeNode* m_fadeNode;
};

template <class T, int PageBytes>
struct DeferredPageQueue {
    struct Page {
        T m_items[PageBytes / sizeof(T)];
        Page* m_next;
    };
    Page* m_head;
    char m_pad[0x20];
    T* m_cursor;
    int m_count;
};

struct DeferredQueues {
    DeferredPageQueue<AddFadeNodeEntry, 0x2000> m_add;
    DeferredPageQueue<BSFadeNode*, 0x1000> m_remove;
    char m_pad1[0x30];
};

extern DeferredQueues BSDynamicObjectQueryManager_JobDataA[3];
extern DeferredPageQueue<AddFadeNodeEntry, 0x2000> BSDynamicObjectQueryManager_Data;
extern DeferredPageQueue<BSFadeNode*, 0x1000> DAT_1438c9a38;

static __forceinline void ProcessAdds(DeferredPageQueue<AddFadeNodeEntry, 0x2000>& q)
{
    DeferredPageQueue<AddFadeNodeEntry, 0x2000>::Page* page = q.m_head;
    AddFadeNodeEntry* entry = q.m_cursor;
    AddFadeNodeEntry* end = page->m_items + 0x2000 / sizeof(AddFadeNodeEntry);
    int remaining = q.m_count;
    while (remaining) {
        remaining--;
        entry->m_light->AddFadeNode(entry->m_fadeNode);
        entry++;
        if (entry >= end) {
            page = page->m_next;
            if (page) {
                entry = page->m_items;
                end = page->m_items + 0x2000 / sizeof(AddFadeNodeEntry);
            }
        }
    }
}

static __forceinline void ProcessRemoves(DeferredPageQueue<BSFadeNode*, 0x1000>& q)
{
    DeferredPageQueue<BSFadeNode*, 0x1000>::Page* page = q.m_head;
    BSFadeNode** entry = q.m_cursor;
    BSFadeNode** end = page->m_items + 0x1000 / sizeof(BSFadeNode*);
    int remaining = q.m_count;
    while (remaining) {
        BSFadeNode* node = *entry;
        remaining--;
        node->m_lightData.RemoveFencedLights(node);
        entry++;
        if (entry >= end) {
            page = page->m_next;
            if (page) {
                entry = page->m_items;
                end = page->m_items + 0x1000 / sizeof(BSFadeNode*);
            }
        }
    }
}

class BSDynamicObjectQueryManager {
public:
    static void ProcessDeferredTasks();
};

// src: PC_PDB_2019 0x14286ee90
void BSDynamicObjectQueryManager::ProcessDeferredTasks()
{
    DeferredQueues* queues = BSDynamicObjectQueryManager_JobDataA;
    for (size_t remaining = 3; remaining; remaining--, queues++)
        ProcessAdds(queues->m_add);
    ProcessAdds(BSDynamicObjectQueryManager_Data);
    queues = BSDynamicObjectQueryManager_JobDataA;
    for (size_t remaining = 3; remaining; remaining--, queues++)
        ProcessRemoves(queues->m_remove);
    ProcessRemoves(DAT_1438c9a38);
}
}   // namespace f4m_14286ee90

// @f4 0x14286f050
// BSDynamicObjectQueryManager::UpdateTrackVisibility   bsdynamicobjectquerymanager.cpp:459
namespace f4m_14286f060 {
struct Entry_14286f060
{
    void* object;       // 0x00
    uint8_t active;     // 0x08
    char pad09[0x1f];
};

extern Entry_14286f060* DAT_146732718;
extern uint32_t DAT_146732728;

void BSPreCulledObjects_TrackVisibility(void* object);

void BSDynamicObjectQueryManager_UpdateTrackVisibility()
{
    for (uint32_t i = 0; i < DAT_146732728; ++i) {
        Entry_14286f060* e = &DAT_146732718[i];
        if (e->active)
            BSPreCulledObjects_TrackVisibility(e->object);
    }
}
}   // namespace f4m_14286f060

// @f4 0x14286f0b0
// BSDynamicObjectQueryManager::ApplyQueryOutput   bsdynamicobjectquerymanager.cpp:477
namespace f4m_14286f0c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A 16-byte entry gathered into the block list.
struct Unknown14286f0c0Pair {
    uint64_t unk00;
    uint64_t unk08;
};

// A 12-byte entry gathered into the scrap array.
struct Unknown14286f0c0Triple {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

static const uint32_t kUnknown14286f0c0BlockCount = 512;

// One block of the block list.
struct Unknown14286f0c0Block {
    Unknown14286f0c0Pair items[kUnknown14286f0c0BlockCount];
    Unknown14286f0c0Block* next;
};

// A list of entries kept in fixed-size blocks.
struct Unknown14286f0c0List {
    Unknown14286f0c0Block* BSTObjectArenaScrapAlloc_Allocate(uint64_t size);

    Unknown14286f0c0Pair* Allocate()
    {
        if (!current || cursor == current->items + kUnknown14286f0c0BlockCount) {
            Unknown14286f0c0Block* block = freeBlocks;
            if (block) {
                freeBlocks = block->next;
            } else {
                block = BSTObjectArenaScrapAlloc_Allocate(sizeof(Unknown14286f0c0Block));
            }
            if (block) {
                block->next = nullptr;
                *tail = block;
                tail = &block->next;
            }
            current = block;
            cursor = block->items;
            if (!first) {
                first = block;
            }
        }
        Unknown14286f0c0Pair* slot = cursor;
        ++count;
        cursor = slot + 1;
        return slot;
    }

    void Push(const Unknown14286f0c0Pair& item)
    {
        Unknown14286f0c0Pair* slot = Allocate();
        if (slot) {
            *slot = item;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    Unknown14286f0c0Block** tail;
    Unknown14286f0c0Block* current;
    Unknown14286f0c0Block* freeBlocks;
    Unknown14286f0c0Pair* cursor;
    Unknown14286f0c0Block* first;
    uint32_t count;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14286f0c0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14286f0c0Functor {
    const void* const* vtable;
    Unknown14286f0c0ScrapAllocator* allocator;
};

// A BSScrapArray of triples.
struct Unknown14286f0c0Array {
    Unknown14286f0c0Triple* Data() const { return static_cast<Unknown14286f0c0Triple*>(allocator.data); }

    void Push(const Unknown14286f0c0Triple& item)
    {
        Unknown14286f0c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown14286f0c0Triple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown14286f0c0Triple(item);
        }
    }

    Unknown14286f0c0ScrapAllocator allocator;
    BSTArrayBase base;
};

// The owner of the pair and triple tables.
struct Unknown14286f0c0Source {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Unknown14286f0c0Pair* pairs;
    uint64_t unk78;
    uint64_t unk80;
    Unknown14286f0c0Triple* triples;
};

// A range of pairs and a range of triples of one source.
struct Unknown14286f0c0Record {
    uint64_t unk00;
    uint64_t unk08;
    Unknown14286f0c0Source* source;
    uint32_t pairStart;
    uint32_t pairCount;
    uint32_t tripleStart;
    uint32_t tripleCount;
};

extern Unknown14286f0c0Record* DAT_146732718;
extern uint32_t DAT_146732728;

// Gathers the pairs of every record into the list and, when an array is given, their triples into the array.
void BSDynamicObjectQueryManager_ApplyQueryOutput(Unknown14286f0c0List* list, Unknown14286f0c0Array* array)
{
    for (uint32_t i = 0; i < DAT_146732728; ++i) {
        Unknown14286f0c0Record* record = &DAT_146732718[i];
        Unknown14286f0c0Source* source = record->source;
        for (uint32_t j = 0; j < record->pairCount; ++j) {
            list->Push(source->pairs[record->pairStart + j]);
        }
        if (array) {
            for (uint32_t j = 0; j < record->tripleCount; ++j) {
                array->Push(source->triples[record->tripleStart + j]);
            }
        }
    }
}
}   // namespace f4m_14286f0c0

// @f4 0x14286f2b0
// BSDynamicObjectQueryManager::Reset   bsdynamicobjectquerymanager.cpp:501
namespace f4m_14286f2c0 {
class ScrapHeap;

// src: reasoned layout from the allocator and element count.
struct QueryScratchArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

namespace BSDynamicObjectQueryManager
{
class DeferredTasks
{
public:
    void Reset();

private:
    // The members of the deferred task state are not accessed by the manager's reset.
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
};

// src: PC_PDB_2019 JobData, with array fields inferred from the reset.
struct JobArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    void Clear()
    {
        if (allocator.data)
            elements.size = 0;
    }
};

class JobData
{
public:
    void Reset()
    {
        deferredTasks.Reset();
        for (size_t index = 0; index < 2; ++index)
            arrays[index].Clear();
    }

    DeferredTasks deferredTasks;
    JobArray arrays[2];
};

void Reset();
}

extern QueryScratchArray BSDynamicObjectQueryManager_QueriesA;
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_Data;
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_JobDataA[3];

// src: PC_PDB_2019 0x14286f2c0
void BSDynamicObjectQueryManager::Reset()
{
    if (BSDynamicObjectQueryManager_QueriesA.allocator.data) {
        BSDynamicObjectQueryManager_QueriesA.allocator.Deallocate();
        BSDynamicObjectQueryManager_QueriesA.elements.size = 0;
    }

    BSDynamicObjectQueryManager_Data.Reset();

    for (size_t index = 0; index < 3; ++index)
        BSDynamicObjectQueryManager_JobDataA[index].Reset();
}
}   // namespace f4m_14286f2c0

// @f4 0x14286f360
// BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>::Add<BSFadeNode *>   bstobjectarena.h:195
namespace f4m_14286f370 {
struct Object_14286f370 {
    char pad00[0x30];
    int32_t count;  // 30
};
void** BSTObjectArena_Reserve_2(Object_14286f370* object);

// Adds a slot (BSTObjectArena_Reserve_2), stores the value in it and returns its index.
int32_t BSTObjectArena_Add(Object_14286f370* object, void* value)
{
    void** slot = BSTObjectArena_Reserve_2(object);
    if (slot) {
        *slot = value;
    }
    return object->count - 1;
}
}   // namespace f4m_14286f370

// @f4 0x14286f390
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::Add<BSLight *,BSFadeNode *>   bstobjectarena.h:207
namespace f4m_14286f3a0 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct Cls_14286f3a0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_2(Cls_14286f3a0* self, void* a, void* b)
{
    void* p = BSTObjectArena_Reserve(self);
    if (p != nullptr) {
        *reinterpret_cast<void**>(p) = a;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(p) + 8) = b;
    }
    return self->count - 1;
}
}   // namespace f4m_14286f3a0

// @f4 0x14286f650
// BSDynamicObjectQueryManager::ExecuteQuery<Umbra::OcclusionBuffer>   bsdynamicobjectquerymanager.cpp:522
namespace f4m_14286f660 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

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
void TrackVisibility(NiAVObject* apObject);
}

struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Policy> class BSTSet;
template <class T, class Alloc, unsigned int N> class BSTObjectArena;
template <class T> class BSScrapArray;

namespace BSJobs
{
// src: PC_PDB_2019 (BSJobs::JobList)
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitFor, bool abFlag);
    void BSJobs_JobList_Wait();   // Reset
};
}

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    bool BSGraphics_Renderer_TryUnlockForDebugGeometry();
    void BSGraphics_Renderer_LockForDebugGeometry();   // LockForDebugGeometry
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer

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
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibleObjectArena;

void QueueQueries(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA);
void ApplyQueryOutput(VisibleObjectArena& arVisibleObjects, BSScrapArray<Umbra::Vector3>* apDynamicObjectBoundsA);
void ProcessDeferredTasks();
void Reset();
}

void BSDynamicObjectQueryManager_JobFunc(void* apData);                                         // the worker job: runs queued queries
extern bool BSDynamicObjectQueryManager_Active;                                                // a query is in progress
extern BSJobs::JobList* BSDynamicObjectQueryManager_pJobList;                                    // the job list for the workers
extern void* BSDynamicObjectQueryManager_FinishedEvent;                                               // signalled when the workers are done
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_JobDataA[3];             // per-worker job data
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_Data;                // this thread's job data

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f660
template <class T>
void ExecuteQuery(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA, const NiCamera* apCamera,
                  const T* apUmbraObject, bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA)
{
    BSDynamicObjectQueryManager_Active = true;
    BSDynamicObjectQueryManager_pCamera = apCamera;
    BSDynamicObjectQueryManager_UpdateFadeNodes = aUpdateFadeNodes;
    BSDynamicObjectQueryManager_WantDynamicBounds = apOUTDynamicObjectBoundsA != 0;
    QueueQueries(aDynamicObjectsA);

    for (uint32_t i = 0; i < 3; ++i)
    {
        BSDynamicObjectQueryManager_pJobList->AddJob(BSDynamicObjectQueryManager_JobFunc, &BSDynamicObjectQueryManager_JobDataA[i], 0);
    }
    BSDynamicObjectQueryManager_pJobList->Submit(0, false);

    ExecuteQueries(BSDynamicObjectQueryManager_Data, apUmbraObject);

    bool bWasLocked = BSGraphics_gRenderer.BSGraphics_Renderer_TryUnlockForDebugGeometry();
    WaitForSingleObjectEx(BSDynamicObjectQueryManager_FinishedEvent, 0xFFFFFFFF, 0);
    BSDynamicObjectQueryManager_pJobList->BSJobs_JobList_Wait();
    if (bWasLocked)
    {
        BSGraphics_gRenderer.BSGraphics_Renderer_LockForDebugGeometry();
    }

    ApplyQueryOutput(*apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    ProcessDeferredTasks();

    for (uint32_t i = 0; i < DAT_146732718.size; ++i)
    {
        if (DAT_146732718.pData[i].bVisible)
        {
            BSPreCulledObjects::TrackVisibility(DAT_146732718.pData[i].pObject);
        }
    }

    Reset();
    BSDynamicObjectQueryManager_Active = false;
}

template void ExecuteQuery<Umbra::OcclusionBuffer>(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                                   const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                                   bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                                                   BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}
}   // namespace f4m_14286f660

// @f4 0x14286f7a0
// BSDynamicObjectQueryManager::ExecuteQuery<Umbra::ShadowCullerExt>   bsdynamicobjectquerymanager.cpp:522
namespace f4m_14286f7b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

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
void TrackVisibility(NiAVObject* apObject);
}

struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Policy> class BSTSet;
template <class T, class Alloc, unsigned int N> class BSTObjectArena;
template <class T> class BSScrapArray;

namespace BSJobs
{
// src: PC_PDB_2019 (BSJobs::JobList)
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitFor, bool abFlag);
    void BSJobs_JobList_Wait();   // Reset
};
}

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    bool BSGraphics_Renderer_TryUnlockForDebugGeometry();
    void BSGraphics_Renderer_LockForDebugGeometry();   // LockForDebugGeometry
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer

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
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibleObjectArena;

void QueueQueries(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA);
void ApplyQueryOutput(VisibleObjectArena& arVisibleObjects, BSScrapArray<Umbra::Vector3>* apDynamicObjectBoundsA);
void ProcessDeferredTasks();
void Reset();
}

void BSDynamicObjectQueryManager_JobFunc(void* apData);                                         // the worker job: runs queued queries
extern bool BSDynamicObjectQueryManager_Active;                                                // a query is in progress
extern BSJobs::JobList* BSDynamicObjectQueryManager_pJobList;                                    // the job list for the workers
extern void* BSDynamicObjectQueryManager_FinishedEvent;                                               // signalled when the workers are done
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_JobDataA[3];             // per-worker job data
extern BSDynamicObjectQueryManager::JobData BSDynamicObjectQueryManager_Data;                // this thread's job data

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f7b0
template <class T>
void ExecuteQuery(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA, const NiCamera* apCamera,
                  const T* apUmbraObject, bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA)
{
    BSDynamicObjectQueryManager_Active = true;
    BSDynamicObjectQueryManager_pCamera = apCamera;
    BSDynamicObjectQueryManager_UpdateFadeNodes = aUpdateFadeNodes;
    BSDynamicObjectQueryManager_WantDynamicBounds = apOUTDynamicObjectBoundsA != 0;
    QueueQueries(aDynamicObjectsA);

    for (uint32_t i = 0; i < 3; ++i)
    {
        BSDynamicObjectQueryManager_pJobList->AddJob(BSDynamicObjectQueryManager_JobFunc, &BSDynamicObjectQueryManager_JobDataA[i], 0);
    }
    BSDynamicObjectQueryManager_pJobList->Submit(0, false);

    ExecuteQueries(BSDynamicObjectQueryManager_Data, apUmbraObject);

    bool bWasLocked = BSGraphics_gRenderer.BSGraphics_Renderer_TryUnlockForDebugGeometry();
    WaitForSingleObjectEx(BSDynamicObjectQueryManager_FinishedEvent, 0xFFFFFFFF, 0);
    BSDynamicObjectQueryManager_pJobList->BSJobs_JobList_Wait();
    if (bWasLocked)
    {
        BSGraphics_gRenderer.BSGraphics_Renderer_LockForDebugGeometry();
    }

    ApplyQueryOutput(*apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    ProcessDeferredTasks();

    for (uint32_t i = 0; i < DAT_146732718.size; ++i)
    {
        if (DAT_146732718.pData[i].bVisible)
        {
            BSPreCulledObjects::TrackVisibility(DAT_146732718.pData[i].pObject);
        }
    }

    Reset();
    BSDynamicObjectQueryManager_Active = false;
}

template void ExecuteQuery<Umbra::ShadowCullerExt>(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                                   const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                                   bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                                                   BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}
}   // namespace f4m_14286f7b0

// @f4 0x14286f8f0
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::ForEach<<lambda_2672f6ee8c566771e7d107b6c48433b4> >   bstobjectarena.h:401
namespace f4m_14286f900 {
struct ChunkedQueueEntry_14286f900
{
    void* item;
    uint64_t arg;
};

struct ChunkedQueue_14286f900
{
    uint8_t* chunk;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ChunkedQueueEntry_14286f900* cursor;
    uint32_t remaining;
};

void BSLight_AddFadeNode(void* item, uint64_t arg);

int BSTObjectArena_ForEach(ChunkedQueue_14286f900* queue)
{
    uint8_t* chunk = queue->chunk;
    ChunkedQueueEntry_14286f900* cursor = queue->cursor;
    uint32_t remaining = queue->remaining;
    uint8_t* chunkEnd = chunk + 0x2000;

    while (remaining != 0)
    {
        --remaining;
        BSLight_AddFadeNode(cursor->item, cursor->arg);
        ++cursor;
        if ((uint8_t*)cursor >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x2000);
            if (chunk != 0)
            {
                cursor = (ChunkedQueueEntry_14286f900*)chunk;
                chunkEnd = chunk + 0x2000;
            }
        }
    }

    return 1;
}
}   // namespace f4m_14286f900

// @f4 0x14286f9f0
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_d6a3a9f10b3f7a5e9d68734dd078b390> >   bstset.h:102
namespace f4m_14286fa00 {
void BSTScatterTableBase_ForEachImpl(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14286fa00

// @f4 0x14286fa10
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1505
namespace f4m_14286fa20 {
class NiAVObject;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14286fa20Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

struct Unknown14286fa20JobData;

// One object to query.  src: PC_PDB_2019 (BSDynamicObjectQueryManager::QueryData)
struct Unknown14286fa20QueryData {
    explicit Unknown14286fa20QueryData(NiAVObject* ap3d)
        : p3d(ap3d), AnyVisible(false), pOwner(nullptr), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0), DynamicBoundsCount(0)
    {
    }

    NiAVObject* p3d;
    bool AnyVisible;
    const Unknown14286fa20JobData* pOwner;
    uint32_t DynamicObjectIndex;
    uint32_t DynamicObjectCount;
    uint32_t DynamicBoundsIndex;
    uint32_t DynamicBoundsCount;
};

// A BSScrapArray<BSDynamicObjectQueryManager::QueryData>.
class Unknown14286fa20QueryArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown14286fa20QueryData& item)
    {
        Unknown14286fa20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14286fa20QueryData));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown14286fa20QueryData*>(data) + index) Unknown14286fa20QueryData(item);
    }
};

// The objects of the frame's queries.
extern Unknown14286fa20QueryArray BSDynamicObjectQueryManager_QueriesA;

// One entry of a BSTSet<NiAVObject*>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown14286fa20Entry {
    NiAVObject* key;
    Unknown14286fa20Entry* next;
};

// A position in the set: the entry and the end of the table.
struct Unknown14286fa20Iterator {
    Unknown14286fa20Iterator(Unknown14286fa20Entry* entry, Unknown14286fa20Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown14286fa20Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown14286fa20Entry* other) const { return entry != other; }

    Unknown14286fa20Entry* entry;
    Unknown14286fa20Entry* last;
};

// The lambda: queues a query for the object.
struct Unknown14286fa20Func {
};

// A BSTSet<NiAVObject*>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown14286fa20 {
public:
    Unknown14286fa20Iterator begin()
    {
        Unknown14286fa20Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown14286fa20Entry* end()
    {
        Unknown14286fa20Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void BSTScatterTableBase_ForEachImpl(Unknown14286fa20Func& aFunctor);

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown14286fa20Entry* sentinel;
    uint64_t allocator;
    Unknown14286fa20Entry* table;
};

// Calls the functor on every object of the set: each one gets a query.  src: PC_PDB_2019 0x14286fa20
void Unknown14286fa20::BSTScatterTableBase_ForEachImpl(Unknown14286fa20Func& aFunctor)
{
    Unknown14286fa20Iterator it = begin();
    Unknown14286fa20Entry* last = end();
    for (; it != last; ++it) {
        BSDynamicObjectQueryManager_QueriesA.Add(Unknown14286fa20QueryData(it.entry->key));
    }
}
}   // namespace f4m_14286fa20

// @f4 0x14286fb60
// BSScrapArray<BSDynamicObjectQueryManager::QueryData>::BSScrapArray<BSDynamicObjectQueryManager::QueryData>   bsscraparray.inl:23
namespace f4m_14286fb70 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_14286fb70

// @f4 0x14286fb90
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14286fba0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14286fba0

// @f4 0x14286fbb0
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14286fbc0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14286fbc0

// @f4 0x14286fbe0
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14286fbf0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14286fbf0

// @f4 0x14286fca0
// BSDynamicObjectQueryManager::JobData::JobData   bsdynamicobjectquerymanager.cpp:115
namespace f4m_14286fcb0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);

// BSTObjectArena<AddFadeNodeToLightTask> / <RemoveFencedLightsTask>. src: PDB 1.10.155
struct ObjectArena
{
    void Init()
    {
        pHead = nullptr;
        pAvail = nullptr;
        pCurrAddPos = nullptr;
        pCurrHeadPos = nullptr;
        pCurr = nullptr;
        Size = 0;
        ppTail = &pHead;
    }

    void* pHead;
    void** ppTail;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    void* pCurr;
    unsigned int Size;
};

// Deferred task storage of JobData. src: PDB 1.10.155
struct DeferredTasks
{
    DeferredTasks()
    {
        addFadeNodeArena.Init();
        removeFencedLightsArena.Init();
    }

    ObjectArena addFadeNodeArena;
    ObjectArena removeFencedLightsArena;
};

// A BSTArray with the heap allocator. src: PDB 1.10.155
struct DynamicArray
{
    DynamicArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~DynamicArray();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSDynamicObjectQueryManager::JobData. src: PDB 1.10.155
struct JobData
{
    DeferredTasks Deferred;
    DynamicArray DynamicObjectA;
    DynamicArray DynamicBoundsA;

    JobData* BSDynamicObjectQueryManager_JobData_ctor();
};

// BSDynamicObjectQueryManager::JobData::JobData  // src: PDB 1.10.155
JobData* JobData::BSDynamicObjectQueryManager_JobData_ctor()
{
    Deferred.DeferredTasks::DeferredTasks();
    DynamicObjectA.DynamicArray::DynamicArray();
    DynamicBoundsA.DynamicArray::DynamicArray();
    return this;
}
}   // namespace f4m_14286fcb0

// @f4 0x14286fda0
// BSScrapArray<BSDynamicObjectQueryManager::QueryData>::~BSScrapArray<BSDynamicObjectQueryManager::QueryData>
namespace f4m_14286fdb0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14286fdb0

// @f4 0x14286fdd0
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::~BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14286fde0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPreCulledObjects_ObjectRecordArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14286fde0

// @f4 0x14286fe10
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::~BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14286fe20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14286fe20

// @f4 0x14286fe40
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::~BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14286fe50 {
struct Umbra_Vector3;  // Umbra::Vector3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Umbra_Vector3Array::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14286fe50

// @f4 0x14286fe80
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>   bstobjectarena.h:149
namespace f4m_14286fe90 {
struct Slot_14286fe90 {
    uint64_t f0, f1;
};

struct Block_14286fe90 {
    Slot_14286fe90 slots[512];
    Block_14286fe90* next;
};

struct BlockQueue_14286fe90 {
    Block_14286fe90* head;
    Block_14286fe90** tailPtr;
    Block_14286fe90* tail;
    Block_14286fe90* freeList;
    Slot_14286fe90* writeCur;
    Slot_14286fe90* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_14286fe90* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_14286fe90::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_14286fe90* end = reinterpret_cast<Slot_14286fe90*>(&head->next);
        if (readCur >= end) {
            Block_14286fe90* next = *reinterpret_cast<Block_14286fe90**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_14286fe90* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_14286fe90* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_14286fe90

// @f4 0x14286ff80
// BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>   bstobjectarena.h:149
namespace f4m_14286ff90 {
struct Slot_14286ff90 {
    uint64_t f0;
};

struct Block_14286ff90 {
    Slot_14286ff90 slots[512];
    Block_14286ff90* next;
};

struct BlockQueue_14286ff90 {
    Block_14286ff90* head;
    Block_14286ff90** tailPtr;
    Block_14286ff90* tail;
    Block_14286ff90* freeList;
    Slot_14286ff90* writeCur;
    Slot_14286ff90* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_14286ff90* blk);
    void BSTObjectArena_dtor_2();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_14286ff90::BSTObjectArena_dtor_2() {
    while (count != 0) {
        ++readCur;
        Slot_14286ff90* end = reinterpret_cast<Slot_14286ff90*>(&head->next);
        if (readCur >= end) {
            Block_14286ff90* next = *reinterpret_cast<Block_14286ff90**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_14286ff90* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_14286ff90* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_14286ff90

// @f4 0x142870080
// BSDynamicObjectQueryManager::DeferredTasks::~DeferredTasks
namespace f4m_142870090 {
// BSDynamicObjectQueryManager_DeferredTasks_dtor: runs BSTObjectArena_dtor_2 on its part at +0x38, then BSTObjectArena_dtor on itself.
// src: reasoned (name unknown)
struct Inner_142870090 {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_2();
};

struct Object_142870090 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_142870090 part;  // 38

    void BSTObjectArena_dtor();
    void BSDynamicObjectQueryManager_DeferredTasks_dtor();
};

void Object_142870090::BSDynamicObjectQueryManager_DeferredTasks_dtor()
{
    part.BSTObjectArena_dtor_2();
    BSTObjectArena_dtor();
}
}   // namespace f4m_142870090

// @f4 0x1428700a0
// BSDynamicObjectQueryManager::JobData::~JobData
namespace f4m_1428700b0 {
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void BSTObjectArena_dtor_2(void* member);
void BSTObjectArena_dtor(void* self);

static inline void ReleaseArray(PtrArray* array)
{
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(array));
    BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(array));
}

// Teardown of an object holding two pointer arrays and a sub-object, then its base part.
void BSDynamicObjectQueryManager_JobData_dtor(uint8_t* self)
{
    ReleaseArray((PtrArray*)(self + 0x88));
    ReleaseArray((PtrArray*)(self + 0x70));
    BSTObjectArena_dtor_2(self + 0x38);
    BSTObjectArena_dtor(self);
}
}   // namespace f4m_1428700b0

// @f4 0x142870170
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_142870180 {
struct ScrapEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ScrapEntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add(const ScrapEntry& item);
};

uint32_t ScrapEntryArray::BSTArray_Add(const ScrapEntry& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(ScrapEntry));
    new (static_cast<ScrapEntry*>(data) + index) ScrapEntry(item);
    return index;
}
}   // namespace f4m_142870180

// @f4 0x142870200
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142870210 {
struct BSDynamicObjectQueryManager_QueryData;  // BSDynamicObjectQueryManager::QueryData
class ScrapHeap;

// BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>
struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDynamicObjectQueryManager_QueryDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSDynamicObjectQueryManager::QueryData) */);
}
}   // namespace f4m_142870210

// @f4 0x142870240
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_142870250 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPreCulledObjects_ObjectRecordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142870250

// @f4 0x142870270
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_142870280 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void SetCurrentCamera(bool enable);
};

void NiCamera::SetCurrentCamera(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142870280

// @f4 0x1428702a0
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1428702b0 {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Umbra_Vector3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428702b0

// @f4 0x1428702d0
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_1428702e0 {
struct _1428702e0_Item {
    uint8_t data[0x10];
};

struct _1428702e0_Page {
    _1428702e0_Item items[512];
    _1428702e0_Page* next;
};


struct _1428702e0_ChunkQueue {
    _1428702e0_Page* head;
    _1428702e0_Page** tailNext;
    _1428702e0_Page* tail;
    _1428702e0_Page* freeList;
    _1428702e0_Item* headPtr;
    _1428702e0_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(_1428702e0_ChunkQueue* q, _1428702e0_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _1428702e0_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _1428702e0_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_1428702e0_Item*)nxt;
            }
            if (freeChunks) {
                BSTObjectArenaHeapAlloc_Deallocate(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _1428702e0_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_1428702e0_Item*)nxt;
        }
        if (freeChunks) {
            BSTObjectArenaHeapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _1428702e0_Page* nxt = freeList->next;
            BSTObjectArenaHeapAlloc_Deallocate(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_1428702e0

// @f4 0x142870400
// BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_142870410 {
struct _142870410_Item {
    uint8_t data[0x8];
};

struct _142870410_Page {
    _142870410_Item items[512];
    _142870410_Page* next;
};


struct _142870410_ChunkQueue {
    _142870410_Page* head;
    _142870410_Page** tailNext;
    _142870410_Page* tail;
    _142870410_Page* freeList;
    _142870410_Item* headPtr;
    _142870410_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(_142870410_ChunkQueue* q, _142870410_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _142870410_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            _142870410_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_142870410_Item*)nxt;
            }
            if (freeChunks) {
                BSTObjectArenaHeapAlloc_Deallocate(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _142870410_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_142870410_Item*)nxt;
        }
        if (freeChunks) {
            BSTObjectArenaHeapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _142870410_Page* nxt = freeList->next;
            BSTObjectArenaHeapAlloc_Deallocate(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_142870410

// @f4 0x142870530
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_142870540 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item_142870540 {
    char data[16];
};

struct Page_142870540 {
    Item_142870540 items[512];
    Page_142870540* next;
};

struct ChunkQueue_142870540 {
    Page_142870540* head;
    Page_142870540** tailNext;
    Page_142870540* tail;
    Page_142870540* freeList;
    Item_142870540* headPtr;
    Item_142870540* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_142870540(ChunkQueue_142870540* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_142870540* cur = q->head;
    Item_142870540* pageEnd = cur->items + 512;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_142870540* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_142870540* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_142870540

// @f4 0x1428705c0
// BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_1428705d0 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_1428705d0 {
    uint64_t items[512];
    Page_1428705d0* next;
};

struct ChunkQueue_1428705d0 {
    Page_1428705d0* head;
    Page_1428705d0** tailNext;
    Page_1428705d0* tail;
    Page_1428705d0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1428705d0(ChunkQueue_1428705d0* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_1428705d0* cur = q->head;
    uint64_t* pageEnd = cur->items + 512;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_1428705d0* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_1428705d0* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_1428705d0

// @f4 0x142870650
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142870660 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_142870660

// @f4 0x142870660
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142870670 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_142870670

// @f4 0x142870670
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142870680 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_142870680

// @f4 0x142870680
// BSDynamicObjectQueryManager::AddFadeNodeToLightTask::Execute   bsdynamicobjectquerymanager.cpp:46
namespace f4m_142870690 {
struct Object_142870690 {
    void* first;   // 00
    void* second;  // 08
};
void BSLight_AddFadeNode(void* first, void* second);

// Calls BSLight_AddFadeNode with the object's two pointers.
void BSDynamicObjectQueryManager_AddFadeNodeToLightTask_Execute(Object_142870690* object)
{
    BSLight_AddFadeNode(object->first, object->second);
}
}   // namespace f4m_142870690

// @f4 0x142870690
// BSDynamicObjectQueryManager::RemoveFencedLightsTask::Execute   bsdynamicobjectquerymanager.cpp:70
namespace f4m_1428706a0 {
struct Inner_1428706a0 {
    char pad00[0x140];
    char member[1];  // 140
};
void BSShaderPropertyLightData_RemoveFencedLights(void* member, Inner_1428706a0* inner);

// Calls BSShaderPropertyLightData_RemoveFencedLights with the member at +0x140 of the inner object and the inner object.
void BSDynamicObjectQueryManager_RemoveFencedLightsTask_Execute(Inner_1428706a0** holder)
{
    Inner_1428706a0* inner = *holder;
    BSShaderPropertyLightData_RemoveFencedLights(inner->member, inner);
}
}   // namespace f4m_1428706a0

// @f4 0x1428706a0
// BSDynamicObjectQueryManager::JobData::Init   bsdynamicobjectquerymanager.cpp:121
namespace f4m_1428706b0 {
struct ObjectRecord_1428706b0 { char pad[0x10]; };
struct Vector3_1428706b0 { float x, y, z; };

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

template <class T>
struct HeapArray_1428706b0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;

    void SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, newCapacity, sizeof(T));
    }
};


struct JobData_1428706b0
{
    char Deferred[0x70];
    HeapArray_1428706b0<ObjectRecord_1428706b0> DynamicObjectA;     // 0x70
    HeapArray_1428706b0<Vector3_1428706b0> DynamicBoundsA;          // 0x88

    void Init();
};

// src: PC_PDB_2019 0x1428706b0
void JobData_1428706b0::Init()
{
    DynamicObjectA.SetAllocSize(0x1000);
    DynamicBoundsA.SetAllocSize(0x1000);
}
}   // namespace f4m_1428706b0

// @f4 0x142870720
// BSDynamicObjectQueryManager::DeferredTasks::Kill   bsdynamicobjectquerymanager.cpp:88
namespace f4m_142870730 {
class BSTObjectArenaHeapAlloc {
public:
  void Deallocate(void *apBlock) const;
};

template <class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * N];
    Page *pNext;
    char *begin() { return buffer; }
    char *end() { return buffer + sizeof(buffer); }
  };

  __forceinline void FreeHeadPage() {
    Page *pNextPage = pHead->pNext;
    if (pHead == pTail) {
      pEnd = 0;
      pBegin = 0;
      ppNext = &pHead;
      pTail = 0;
    } else {
      pBegin = pNextPage->begin();
    }
    this->Deallocate(pHead);
    pHead = pNextPage;
  }

  __forceinline void Kill() {
    for (; uiSize; --uiSize) {
      pBegin += sizeof(T);
      if (pBegin >= pHead->end())
        FreeHeadPage();
    }
    while (pHead)
      FreeHeadPage();
    ppNext = &pHead;
    pTail = 0;
    pEnd = 0;
    pBegin = 0;
    while (pFree) {
      Page *pNextPage = pFree->pNext;
      this->Deallocate(pFree);
      pFree = pNextPage;
    }
  }

  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  char *pEnd;
  char *pBegin;
  unsigned int uiSize;
};

class BSDynamicObjectQueryManager {
public:
  struct AddFadeNodeToLightTask {
    void *pFadeNode;
    void *pLight;
  };
  struct RemoveFencedLightsTask {
    void *pLight;
  };
  class DeferredTasks {
  public:
    void Kill();
    BSTObjectArena<AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;
    BSTObjectArena<RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;
  };
};

// src: PC_PDB_2019 0x142870730
void BSDynamicObjectQueryManager::DeferredTasks::Kill() {
  AddFadeNodeToLightTaskArena.Kill();
  RemoveFencedLightsTaskArena.Kill();
}
}   // namespace f4m_142870730

// @f4 0x1428708e0
// BSDynamicObjectQueryManager::JobData::Kill   bsdynamicobjectquerymanager.cpp:130
namespace f4m_1428708f0 {
// A heap-backed array of the owner's records.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

// The object that owns two record arrays.  src: reasoned name
struct CleanupObject {
    char pad00[0x70];
    HeapArray primary;    // +0x70
    HeapArray secondary;  // +0x88
};

extern "C" void BSDynamicObjectQueryManager_DeferredTasks_Kill(void* self);

// Frees the owner's record arrays.  src: reasoned name
void BSDynamicObjectQueryManager_JobData_Kill(CleanupObject* self)
{
    HeapArray* primary = &self->primary;
    BSDynamicObjectQueryManager_DeferredTasks_Kill(self);

    if (primary->allocator.data != NULL) {
        primary->allocator.Deallocate();
        primary->base.size = 0;
    }

    HeapArray* secondary = &self->secondary;
    if (secondary->allocator.data != NULL) {
        secondary->allocator.Deallocate();
        secondary->base.size = 0;
    }
}
}   // namespace f4m_1428708f0

// @f4 0x1428709c0
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1428709d0 {
struct PageNode
{
    uint8_t payload[0x2000];
    PageNode* next;
};

struct PagePool;

struct PageList
{
    PageNode* current;
    PageList* sentinel;
    PageNode* first;
    PageNode* recycled;
    uint64_t unk20;
    PageNode* readPage;

    void BSTObjectArena_RemoveHeadPage(bool releasePage);
};

void BSTObjectArenaHeapAlloc_Deallocate(PageList* list, PageNode* page);

// Advances past the current page; the page is freed or kept on the recycled list.
void PageList::BSTObjectArena_RemoveHeadPage(bool releasePage)
{
    PageNode* page = current;
    PageNode* next = page->next;

    if (page == first)
    {
        sentinel = this;
        unk20 = 0;
        readPage = 0;
        first = 0;
    }
    else
    {
        readPage = next;
    }

    if (releasePage)
    {
        BSTObjectArenaHeapAlloc_Deallocate(this, page);
        current = next;
    }
    else
    {
        page->next = recycled;
        PageNode* removed = next;
        std::swap(current, removed);
        recycled = removed;
    }
}
}   // namespace f4m_1428709d0

// @f4 0x142870a40
// BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_142870a50 {
struct Page_142870a50
{
    char data[0x1000];
    Page_142870a50* next;       // 0x1000
};

struct PageList_142870a50
{
    void BSTObjectArena_RemoveHeadPage_2(bool release);

    Page_142870a50* head;       // 0x00
    PageList_142870a50* self;   // 0x08
    Page_142870a50* tail;       // 0x10
    Page_142870a50* freeList;   // 0x18
    void* field20;              // 0x20
    Page_142870a50* cursor;     // 0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(PageList_142870a50* list, Page_142870a50* page);

void PageList_142870a50::BSTObjectArena_RemoveHeadPage_2(bool release)
{
    Page_142870a50* page = head;
    Page_142870a50* next = page->next;
    if (page == tail)
    {
        self = this;
        field20 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (release)
    {
        BSTObjectArenaHeapAlloc_Deallocate(this, page);
        head = next;
    }
    else
    {
        page->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace f4m_142870a50

// @f4 0x142870ac0
// BSTObjectArena<BSDynamicObjectQueryManager::AddFadeNodeToLightTask,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_142870ad0 {
struct Pool_142870ad0;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool_142870ad0* pool, unsigned int size);

struct Block_142870ad0
{
    unsigned char data[0x2000];
    Block_142870ad0* next;
};

struct Pool_142870ad0
{
    unsigned char pad_0[0x8];
    Block_142870ad0** tail;
    Block_142870ad0* current;
    Block_142870ad0* recycled;
    unsigned char* cursor;
    Block_142870ad0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142870ad0(Pool_142870ad0* pool)
{
    Block_142870ad0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x2000)
    {
        Block_142870ad0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142870ad0*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x2008);
        }
        if (fresh != 0)
        {
            Block_142870ad0** link = &fresh->next;
            *link = 0;
            Block_142870ad0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x10;
    return result;
}
}   // namespace f4m_142870ad0

// @f4 0x142870b50
// BSTObjectArena<BSDynamicObjectQueryManager::RemoveFencedLightsTask,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_142870b60 {
struct Pool_142870b60;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool_142870b60* pool, unsigned int size);

struct Block_142870b60
{
    unsigned char data[0x1000];
    Block_142870b60* next;
};

struct Pool_142870b60
{
    unsigned char pad_0[0x8];
    Block_142870b60** tail;
    Block_142870b60* current;
    Block_142870b60* recycled;
    unsigned char* cursor;
    Block_142870b60* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142870b60(Pool_142870b60* pool)
{
    Block_142870b60* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1000)
    {
        Block_142870b60* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142870b60*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x1008);
        }
        if (fresh != 0)
        {
            Block_142870b60** link = &fresh->next;
            *link = 0;
            Block_142870b60** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace f4m_142870b60

// @f4 0x142870be0
// BSDynamicObjectQueryManager::DeferredTasks::Reset   bsdynamicobjectquerymanager.cpp:97
namespace f4m_142870bf0 {
struct BSTObjectArenaHeapAlloc {};

template <class T, class Alloc, unsigned N> struct BSTObjectArena : private Alloc {
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page *pNext;
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    unsigned Size;

    __forceinline void ReleaseHeadPage() {
        Page *pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else
            pCurrHeadPos = pNext->cBuffer;
        pHead->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }
    __forceinline void removeFront() {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= pHead->cBuffer + sizeof(pHead->cBuffer))
            ReleaseHeadPage();
        --Size;
    }
    __forceinline void Reset() {
        while (Size)
            removeFront();
        while (pHead)
            ReleaseHeadPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }
};

class BSDynamicObjectQueryManager {
public:
    struct AddFadeNodeToLightTask {
        void *pFadeNode;
        void *pLight;
    };
    struct RemoveFencedLightsTask {
        void *pFence;
    };
    class DeferredTasks {
    public:
        BSTObjectArena<AddFadeNodeToLightTask, BSTObjectArenaHeapAlloc, 512> AddFadeNodeToLightTaskArena;
        BSTObjectArena<RemoveFencedLightsTask, BSTObjectArenaHeapAlloc, 512> RemoveFencedLightsTaskArena;
        void Reset();
    };
};

// src: PC_PDB_2019 0x142870bf0
void BSDynamicObjectQueryManager::DeferredTasks::Reset()
{
    AddFadeNodeToLightTaskArena.Reset();
    RemoveFencedLightsTaskArena.Reset();
}
}   // namespace f4m_142870bf0

// @f4 0x142870d50
// BSDynamicObjectQueryManager::JobData::Reset   bsdynamicobjectquerymanager.cpp:140
namespace f4m_142870d60 {
struct Object_142870d60 {
    char pad00[0x70];
    void* first;          // 70
    char pad78[8];
    uint32_t firstCount;  // 80
    char pad84[4];
    void* second;         // 88
    char pad90[8];
    uint32_t secondCount; // 98
};
void BSDynamicObjectQueryManager_DeferredTasks_Reset(Object_142870d60* object);

// Runs BSDynamicObjectQueryManager_DeferredTasks_Reset, then zeroes the counts of the arrays that exist.
void BSDynamicObjectQueryManager_JobData_Reset(Object_142870d60* object)
{
    BSDynamicObjectQueryManager_DeferredTasks_Reset(object);
    if (object->first) {
        object->firstCount = 0;
    }
    if (object->second) {
        object->secondCount = 0;
    }
}
}   // namespace f4m_142870d60

// @f4 0x142870d90
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142870da0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPreCulledObjects_ObjectRecordArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace f4m_142870da0

// @f4 0x142870dd0
// BSTArray<BSDynamicObjectQueryManager::QueryData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142870de0 {
struct BSDynamicObjectQueryManager_QueryData;  // BSDynamicObjectQueryManager::QueryData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSDynamicObjectQueryManager::QueryData, BSScrapArrayAllocator>
struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSDynamicObjectQueryManager_QueryDataArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 40  /* sizeof(BSDynamicObjectQueryManager::QueryData) */);
}
}   // namespace f4m_142870de0

// @f4 0x142870e10
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_142870e20 {
struct Umbra_Vector3;  // Umbra::Vector3
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void Umbra_Vector3Array::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_142870e20

// @f4 0x142b4d240
// BSDynamicObjectQueryManager::`dynamic initializer for 'Data''   bsdynamicobjectquerymanager.cpp:204
namespace f4m_142b4d250 {
// BSDynamicObjectQueryManager_init_Data: static initialiser for a global pair of arrays: sets up both arrays' allocator
// and count parts and schedules the pair's destruction at exit.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSDynamicObjectQueryManager_destroy_Data();
int atexit_f(void (*a_function)());

struct GlobalArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct GlobalArrayPair
{
    GlobalArray first;
    GlobalArray second;
};

extern GlobalArrayPair DAT_1438c9a70;

int BSDynamicObjectQueryManager_init_Data()
{
    BSTArrayHeapAllocator_ctor(&DAT_1438c9a70.first.allocator);
    BSTArrayBase_ctor(&DAT_1438c9a70.first.base);
    BSTArrayHeapAllocator_ctor(&DAT_1438c9a70.second.allocator);
    BSTArrayBase_ctor(&DAT_1438c9a70.second.base);
    return atexit_f(BSDynamicObjectQueryManager_destroy_Data);
}
}   // namespace f4m_142b4d250

// @f4 0x142b4d290
// BSDynamicObjectQueryManager::`dynamic initializer for 'FinishedEvent''   bsdynamicobjectquerymanager.cpp:187
namespace f4m_142b4d2a0 {
extern "C" __declspec(dllimport) void* CreateEventA(void* security, int manualReset,
                                                   int initialState, const char* name);

extern void* BSDynamicObjectQueryManager_FinishedEvent;
void BSDynamicObjectQueryManager_destroy_FinishedEvent();
int atexit_f(void (*cleanup)());

int BSDynamicObjectQueryManager_init_FinishedEvent()
{
    BSDynamicObjectQueryManager_FinishedEvent = CreateEventA(0, 0, 0, 0);
    return atexit_f(BSDynamicObjectQueryManager_destroy_FinishedEvent);
}
}   // namespace f4m_142b4d2a0

// @f4 0x142b4d2c0
// BSDynamicObjectQueryManager::`dynamic initializer for 'JobDataA''   bsdynamicobjectquerymanager.cpp:205
namespace f4m_142b4d2d0 {
// src: PC_PDB_2019 0x142b4d2d0

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAlloc);
extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern void BSDynamicObjectQueryManager_destroy_JobDataA();
extern int atexit_f(void (*apFunc)());

struct JobArena
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t uiSize;

    void Init()
    {
        pHead = 0;
        ppTail = &pHead;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        uiSize = 0;
    }
};

struct JobArray
{
    BSTArrayHeapAllocator Allocator;
    BSTArrayBase Base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
};

struct JobData
{
    JobArena RecordArena;
    JobArena ObjectArena;
    JobArray RecordA;
    JobArray PointA;

    void Init()
    {
        RecordArena.Init();
        ObjectArena.Init();
        RecordA.Init();
        PointA.Init();
    }
};

extern JobData BSDynamicObjectQueryManager_JobDataA[3];

int BSDynamicObjectQueryManager_init_JobDataA()
{
    JobData* pJob = BSDynamicObjectQueryManager_JobDataA;
    for (int i = 2; i >= 0; --i)
    {
        pJob->Init();
        ++pJob;
    }
    return atexit_f(&BSDynamicObjectQueryManager_destroy_JobDataA);
}
}   // namespace f4m_142b4d2d0

// @f4 0x142b4d370
// BSDynamicObjectQueryManager::`dynamic initializer for 'JobListNameC''   bsdynamicobjectquerymanager.cpp:22
namespace f4m_142b4d380 {
class BSFixedString;

extern BSFixedString JobListNameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSDynamicObjectQueryManager_destroy_JobListNameC();

// src: The initializer's string literal supplies the name.
void InitializeBSDynamicObjectQueryManagerFixedString()
{
    BSFixedString_ctor(&JobListNameC_f, "BSDynamicObjectQueryManager");
    atexit_f(BSDynamicObjectQueryManager_destroy_JobListNameC);
}
}   // namespace f4m_142b4d380

// @f4 0x142b4d3a0
// BSDynamicObjectQueryManager::`dynamic initializer for 'QueriesA''   bsdynamicobjectquerymanager.cpp:201
namespace f4m_142b4d3b0 {
struct GlobalObject;
extern GlobalObject DAT_146732728;
void BSTArrayBase_ctor(GlobalObject* object);
void BSDynamicObjectQueryManager_destroy_QueriesA();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int BSDynamicObjectQueryManager_init_QueriesA()
{
    BSTArrayBase_ctor(&DAT_146732728);
    return atexit_f(BSDynamicObjectQueryManager_destroy_QueriesA);
}
}   // namespace f4m_142b4d3b0

// @f4 0x142c0a450
// BSDynamicObjectQueryManager::`dynamic atexit destructor for 'Data''
namespace f4m_142c0a460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDynamicObjectQueryManager_Data;
void BSDynamicObjectQueryManager_JobData_dtor(void *object);

void BSDynamicObjectQueryManager_destroy_Data() { BSDynamicObjectQueryManager_JobData_dtor(&BSDynamicObjectQueryManager_Data); }
}   // namespace f4m_142c0a460

// @f4 0x142c0a460
// BSDynamicObjectQueryManager::`dynamic atexit destructor for 'FinishedEvent''
namespace f4m_142c0a470 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* BSDynamicObjectQueryManager_FinishedEvent;

void BSDynamicObjectQueryManager_destroy_FinishedEvent_2()
{
    CloseHandle(BSDynamicObjectQueryManager_FinishedEvent);
}
}   // namespace f4m_142c0a470

// @f4 0x142c0a470
// BSDynamicObjectQueryManager::`dynamic atexit destructor for 'JobDataA''
namespace f4m_142c0a480 {
struct QueuePage;
struct QueuePagePool;

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** nextLink;
    QueuePage* lastPage;
    QueuePagePool* pagePool;
    void* writeCursor;
    void* readCursor;
    uint32_t count;
};

struct ArrayStorage
{
    void* entries;
    size_t capacity;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    template<void (*Erase)(Array*, uint32_t, uint32_t)>
    void Dispose()
    {
        if (storage.entries)
        {
            Erase(this, 0, count);
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

void BSTArray_DestructItems(Array* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_3(Array* array, uint32_t first, uint32_t count);
void BSTObjectArena_dtor(PagedQueue* queue);
void BSTObjectArena_dtor_2(PagedQueue* queue);

struct QueueGroup
{
    PagedQueue wideRecords;
    PagedQueue narrowRecords;
    Array pending;
    Array completed;
};

static const int32_t queueGroupCount = 3;
extern QueueGroup BSDynamicObjectQueryManager_JobDataA[queueGroupCount];

void BSDynamicObjectQueryManager_destroy_JobDataA()
{
    int32_t remaining = queueGroupCount - 1;
    QueueGroup* group = BSDynamicObjectQueryManager_JobDataA + queueGroupCount;
    do
    {
        --group;
        group->completed.Dispose<BSTArray_DestructItems_3>();
        group->pending.Dispose<BSTArray_DestructItems>();
        BSTObjectArena_dtor_2(&group->narrowRecords);
        BSTObjectArena_dtor(&group->wideRecords);
    } while (--remaining >= 0);
}
}   // namespace f4m_142c0a480

// @f4 0x142c0a530
// BSDynamicObjectQueryManager::`dynamic atexit destructor for 'JobListNameC''
namespace f4m_142c0a540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JobListNameC_f;
void BSFixedString_dtor(void *object);

void BSDynamicObjectQueryManager_destroy_JobListNameC() { BSFixedString_dtor(&JobListNameC_f); }
}   // namespace f4m_142c0a540

// @f4 0x142c0a540
// BSDynamicObjectQueryManager::`dynamic atexit destructor for 'QueriesA''
namespace f4m_142c0a550 {
extern int DAT_146732728;
extern unsigned char BSDynamicObjectQueryManager_QueriesA[];
extern void* DAT_146732718;
void BSTArrayBase_dtor(void*);
void BSScrapArrayAllocator_Deallocate(void*);
void BSTArray_DestructItems_2(void*, int, int);

void BSDynamicObjectQueryManager_destroy_QueriesA()
{
    if (DAT_146732718 != 0)
    {
        BSTArray_DestructItems_2(BSDynamicObjectQueryManager_QueriesA, 0, DAT_146732728);
        BSScrapArrayAllocator_Deallocate(BSDynamicObjectQueryManager_QueriesA);
        DAT_146732728 = 0;
    }
    BSTArrayBase_dtor(&DAT_146732728);
}
}   // namespace f4m_142c0a550
