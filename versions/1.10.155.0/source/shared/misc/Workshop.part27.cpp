#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140229330
// IsInArray<BSTEventSink<Workshop::WorkshopModeEvent> *,BSTArrayHeapAllocator,BSTEventSink<Workshop::WorkshopModeEvent> *>   bstarrayalg.h:310
namespace f4m_140229340 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_9(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140229340

// @f4 0x140229390
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_06d9d0e   bstbtree.h:1018
namespace f4m_1402293a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

namespace Workshop
{
    struct ExtraData
    {
        void RemoveConnection(TESObjectREFR& arA, TESObjectREFR& arB, TESObjectREFR* apC, bool abD);
    };
}

struct DisconnectLambda_1402293a0
{
    Workshop::ExtraData* workshop;
    TESObjectREFR* refr;
};

struct DisconnectShim_1402293a0
{
    const DisconnectLambda_1402293a0* lambda;
};

struct ScrapSetNode_1402293a0
{
    TESObjectREFR* entries[6];
    ScrapSetNode_1402293a0* children[7];
    uint32_t count;
};

// src: PC_PDB_2019 0x1402293a0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode(const ScrapSetNode_1402293a0* apNode, const DisconnectShim_1402293a0& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapSetNode_1402293a0* const* child = apNode->children;
        TESObjectREFR* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const DisconnectLambda_1402293a0& lam = *arFunctor.lambda;
            TESObjectREFR* e = *entry;
            if (e)
                lam.workshop->RemoveConnection(*lam.refr, *e, 0, true);
            ++child;
            ++entry;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402293a0

// @f4 0x140229440
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_0dd64cb   bstbtree.h:1018
namespace f4m_140229450 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TargetRef_140229450;

class ScrapValue_140229450
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual TargetRef_140229450* GetTarget();
};

struct ScrapLambda_140229450
{
    void* captured;
};

struct ScrapShim_140229450
{
    const ScrapLambda_140229450* lambda;
};

struct ScrapNode_140229450
{
    ScrapValue_140229450* entries[6];
    ScrapNode_140229450* children[7];
    uint32_t count;
};

void BSVisit_TraverseScenegraphNPCollision(TargetRef_140229450* apTarget, void** apCaptured);

// src: PC_PDB_2019 0x140229450
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_2(const ScrapNode_140229450* apNode, const ScrapShim_140229450& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapNode_140229450* const* child = apNode->children;
        ScrapValue_140229450* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_2(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            ScrapValue_140229450* e = *entry;
            if (e)
            {
                void* captured = arFunctor.lambda->captured;
                BSVisit_TraverseScenegraphNPCollision(e->GetTarget(), &captured);
            }
            ++child;
            ++entry;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_2(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140229450

// @f4 0x1402296c0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_9fa5191   bstbtree.h:1018
namespace f4m_1402296d0 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

// BSTScrapSet<TESObjectREFR *>::Entry  // src: PDB 1.10.155
struct ScrapSetEntry {
    TESObjectREFR* Elem;
};

// BSTBTreePolicy<...>::Node  // src: PDB 1.10.155
struct BTreeNode {
    ScrapSetEntry Entries[6];
    BTreeNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    unsigned int uiConnection;
    unsigned int uiConnector;
};

// BSScrapArray<PowerUtils::GridConnection>: allocator, then BSTArrayBase::size.  // src: PDB 1.10.155
struct GridConnections {
    void* pScrapHeap;
    GridConnection* pBuffer;
    unsigned int uiAllocSize;
    unsigned int pad14;
    unsigned int size;
    unsigned int pad1c;
};

// PowerUtils::UpdateMovingWirelessItem::<lambda_9fa51917c5786ba2fef4daa9f2738f3e>  // src: PDB 1.10.155
struct UpdateMovingWirelessItemLambda {
    GridConnections* myGridConnectionsA;
    void* deferredAdditionSet;  // BSTScrapSet<TESObjectREFR *>
};

// BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<lambda>  // src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const UpdateMovingWirelessItemLambda* rFunctor;
};

// BSTBTreePolicy<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTBTreePolicy_SetAtImpl(void* apSet, const void* apKey, const void* apValue);

// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<...>  // src: PC_PDB_2019 0x1402296d0
ForEachResult BSTBTreePolicy_IterateNode_5(const BTreeNode* apNode, const SetForEachConstShimFunctor& arFunctor)
{
    unsigned int uiUsedEntries = apNode->uiUsedEntries;
    if (uiUsedEntries != 0)
    {
        BTreeNode* const* pNode = apNode->pNodes;
        const ScrapSetEntry* pEntry = apNode->Entries;
        unsigned int remaining = uiUsedEntries;
        while (true)
        {
            BTreeNode* pChild = *pNode;
            if (pChild != nullptr)
            {
                ForEachResult result = BSTBTreePolicy_IterateNode_5(pChild, arFunctor);
                if (result != kContinue)
                    return result;
            }
            TESObjectREFR* pKey = pEntry->Elem;
            const UpdateMovingWirelessItemLambda* pLambda = arFunctor.rFunctor;
            if (pKey != nullptr)
            {
                GridConnections* pConnections = pLambda->myGridConnectionsA;
                unsigned int uiFormID = pKey->iFormID;
                unsigned int index = 0xFFFFFFFF;
                unsigned int uiSize = pConnections->size;
                for (unsigned int j = 0; j < uiSize && index == 0xFFFFFFFF; ++j)
                {
                    const GridConnection* pConn = pConnections->pBuffer + j;
                    if (pConn->uiConnection == uiFormID && pConn->uiConnector == 0)
                        index = j;
                }
                if (index == -1)
                    BSTBTreePolicy_SetAtImpl(pLambda->deferredAdditionSet, &pKey, &pKey);
            }
            ++pNode;
            ++pEntry;
            if (--remaining == 0)
            {
                BTreeNode* pLast = *pNode;
                if (pLast != nullptr)
                    return BSTBTreePolicy_IterateNode_5(pLast, arFunctor);
                return kContinue;
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_1402296d0

// @f4 0x1402298e0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<<lambda_e48c2df   bstbtree.h:1018
namespace f4m_1402298f0 {
int lambda_e48c2df3_op_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_7(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_7(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_e48c2df3_op_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_7(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_1402298f0

// @f4 0x140229ba0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140229bb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140229bb0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140229e30
// Workshop::QSource<Workshop::BuildableAreaEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140229e40 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0dc0;
extern uint32_t DAT_1458e0e18;
extern void QSource_2_destroy_eventSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0e18 & initialized) == 0) {
        DAT_1458e0e18 |= initialized;
        DAT_1458e0dc0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource);
    }
    return &DAT_1458e0dc0;
}
}   // namespace f4m_140229e40
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140229ed0
// Workshop::QSource<Workshop::ItemDestroyedEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140229ee0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0c80;
extern uint32_t DAT_1458e0cd8;
extern void QSource_2_destroy_eventSource_2();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_2()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0cd8 & initialized) == 0) {
        DAT_1458e0cd8 |= initialized;
        DAT_1458e0c80.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_2);
    }
    return &DAT_1458e0c80;
}
}   // namespace f4m_140229ee0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140229f70
// Workshop::QSource<Workshop::ItemGrabbedEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140229f80 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0ee0;
extern uint32_t DAT_1458e0f38;
extern void QSource_2_destroy_eventSource_3();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_3()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0f38 & initialized) == 0) {
        DAT_1458e0f38 |= initialized;
        DAT_1458e0ee0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_3);
    }
    return &DAT_1458e0ee0;
}
}   // namespace f4m_140229f80
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")
