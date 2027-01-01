#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1402410f0
// BSTScrapSet<unsigned int>::Clear   bstscrapset.h:74
namespace f4m_140241100 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTScrapSet_Clear(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140241100

// @f4 0x140241340
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140241350 {
struct Page_140241350 {
    uint64_t items[32];
    Page_140241350* next;
};

struct ChunkQueue_140241350 {
    uint64_t unk00;
    Page_140241350* head;
    Page_140241350** tailNext;
    Page_140241350* tail;
    Page_140241350* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_140241350(ChunkQueue_140241350* q, bool freePages)
{
    q->curItem += 1;
    Page_140241350* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(cur) + 0x100)) {
        Page_140241350* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_140241350

// @f4 0x1402413d0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1402413e0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1402413e0

// @f4 0x140241460
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140241470 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for PowerUtils::GridSaveLoadData (12 bytes, read from the page size).  src: reasoned
struct PowerUtils_GridSaveLoadDataItem {
    uint8_t bytes[0xC];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<PowerUtils_GridSaveLoadDataItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<PowerUtils_GridSaveLoadDataItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_140241470

// @f4 0x1402414f0
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140241500 {
struct Page_140241500 {
    uint32_t items[32];
    Page_140241500* next;
};

struct ChunkQueue_140241500 {
    uint64_t unk00;
    Page_140241500* head;
    Page_140241500** tailNext;
    Page_140241500* tail;
    Page_140241500* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_140241500(ChunkQueue_140241500* q, bool freePages)
{
    q->curItem += 1;
    Page_140241500* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_140241500* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_140241500

// @f4 0x1402415a0
// PowerUtils::PowerGrid::ClearLogicGateOuput   workshop.cpp:3191
namespace f4m_1402415b0 {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils
{
// The scatter table.  src: reasoned
struct ScatterTable
{
    char m_data[0x28];
};

// The adjacency map.  src: PC_PDB_2019
struct ReferenceMap
{
    char pad000[8];
    ScatterTable m_table;   // 0x08
};

// The workshop power grid.  src: PC_PDB_2019
class PowerGrid
{
public:
    ReferenceMap AdjacencyMap;   // 0x00
    char pad030[0x40];

    void ClearLogicGateOuput();
};
}

extern "C" void BSTScatterTableBase_ForEachImpl(void* a1, void* a2);

// The std::function callable's vtable.  src: PC_PDB_2019
extern "C" char DAT_142c66848[];

// The std::function storage.  src: reasoned
struct FuncClass
{
    void* m_pVtable;   // 0x00
    char pad008[0x10];
    void* m_pPtr;      // 0x18
};

// src: PC_PDB_2019 0x1402415b0
void PowerUtils::PowerGrid::ClearLogicGateOuput()
{
    FuncClass func;
    func.m_pVtable = DAT_142c66848;
    func.m_pPtr = &func;

    void* wrapper = &func;
    BSTScatterTableBase_ForEachImpl(&AdjacencyMap.m_table, &wrapper);

    void* ptr = func.m_pPtr;
    if (ptr != NULL)
    {
        void** vtbl = *(void***)ptr;
        bool del = (ptr != &func);
        ((void (*)(void*, bool))vtbl[4])(ptr, del);
    }
}
}   // namespace f4m_1402415b0

// @f4 0x140241600
// PowerUtils::PowerGrid::CollectGridSaveArray   workshop.cpp:3242
namespace f4m_140241610 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    Object2* m18; // +0x18
};

extern unsigned char DAT_142c668c8[];
void* BSTScatterTableBase_ForEachImpl(void*, void*);

void PowerUtils_PowerGrid_CollectGridSaveArray(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    tmp.m8 = apArg2;
    tmp.m0 = DAT_142c668c8;
    tmp.m18 = (Object2*)&tmp;
    tmp2 = &tmp;
    BSTScatterTableBase_ForEachImpl(&apArg1->m8, &tmp2);
    if (tmp.m18 != 0)
    {
        tmp.m18->vf4(((void*)tmp.m18 != (void*)&tmp));
    }
}
}   // namespace f4m_140241610

// @f4 0x140241660
// PowerUtils::PowerGrid::CollectNodesExcludingEdge   workshop.cpp:3623
namespace f4m_140241670 {
// PowerUtils::PowerGrid::CollectNodesExcludingEdge (0x140241670): walks the power grid from a node, depth first,
// collecting every node it reaches without crossing the excluded edge; reports whether the target was reached.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// A BSScrapArray with the inline members this function uses.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
        {
            if (uiIndex != (uint32_t)-1)
                break;
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &static_cast<T*>(data)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    bool GetValue(Key kKey, Value& rValue) const
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound ? true : false;
        if (bFound)
            rValue = pFound->kValue;
        return bFound;
    }

    unsigned __int64 uiPad00;           // 00
    unsigned int uiSize;                // 08
    unsigned int uiCapacity;            // 0c
    unsigned int uiFree;                // 10
    unsigned int uiGood;                // 14
    entry_type* pSentinel;              // 18
    unsigned __int64 uiAllocatorPad;    // 20
    entry_type* pEntries;               // 28
};

namespace PowerUtils
{
    // One wire of a grid node: the node at its other end.
    struct GridConnection
    {
        unsigned int uiNodeID;
        unsigned int uiWireID;
    };

    class PowerGrid;

    // The visitor a connection set hands each connection to.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        explicit SetForEachConstShimFunctor(F& arFunctor) : pFunctor(&arFunctor) {}
        F* pFunctor;
    };

    // The lambda CollectNodesExcludingEdge hands each connection to (it recurses into the connected node).
    struct lambda_a291ff69af9456237ce90707701e0c9d
    {
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) const;

        TESObjectREFR*& rpNode;
        TESObjectREFR*& rpExcludedFrom;
        TESObjectREFR*& rpTarget;
        bool& rbFound;
        const PowerGrid* pGrid;
        BSScrapArray<TESObjectREFR*>& rNodes;
        bool& rbStopAtTarget;
    };

    // The scatter table of a connection set (BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>).
    class GridConnectionTable
    {
    public:
        void BSTScatterTableBase_ForEachImpl_2(SetForEachConstShimFunctor<lambda_a291ff69af9456237ce90707701e0c9d>& arShim) const;   // ForEach

        BSTScatterTableBase<GridConnection, GridConnection> kTable;
    };

    // BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>  src: PC_PDB_2019 (the AdjacencyMap value type)
    struct GridConnectionSet
    {
        char cPad00[0x08];
        GridConnectionTable kConnections;   // 08
    };

    class PowerGrid
    {
    public:
        BSTScatterTableBase<unsigned int, GridConnectionSet*> AdjacencyMap;   // 00  src: PC_PDB_2019

    private:
        bool CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arCollectedNodeA, TESObjectREFR* apEdgeNode0,
                                       TESObjectREFR* apEdgeNode1, bool abStopOnNode1Add) const;

        friend struct lambda_a291ff69af9456237ce90707701e0c9d;
    };
}

using namespace PowerUtils;

// src: PC_PDB_2019 0x140241670
bool PowerGrid::CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arCollectedNodeA, TESObjectREFR* apEdgeNode0,
                                          TESObjectREFR* apEdgeNode1, bool abStopOnNode1Add) const
{
    bool bfoundNode1 = false;
    if (apNode && arCollectedNodeA.Find(apNode) == (uint32_t)-1)
    {
        arCollectedNodeA.push_back(apNode);
        bfoundNode1 = apNode == apEdgeNode1;
        if (!bfoundNode1 || !abStopOnNode1Add)
        {
            GridConnectionSet* pConnections;
            if (AdjacencyMap.GetValue(apNode->iFormID, pConnections) && pConnections)
            {
                lambda_a291ff69af9456237ce90707701e0c9d kCollect = { apNode, apEdgeNode0, apEdgeNode1, bfoundNode1, this, arCollectedNodeA, abStopOnNode1Add };
                SetForEachConstShimFunctor<lambda_a291ff69af9456237ce90707701e0c9d> kShim(kCollect);
                pConnections->kConnections.BSTScatterTableBase_ForEachImpl_2(kShim);
            }
        }
    }
    return bfoundNode1 && abStopOnNode1Add;
}
}   // namespace f4m_140241670

// @f4 0x1402418e0
// BGSListForm::ContainsItem   bgslistform.h:48
namespace f4m_1402418f0 {
extern "C" int BGSListForm_GetItemIndex();
bool BGSListForm_ContainsItem() { return BGSListForm_GetItemIndex() >= 0; }
}   // namespace f4m_1402418f0

// @f4 0x140241900
// PowerUtils::PowerGrid::ContainsNode   workshop.cpp:2447
namespace f4m_140241910 {
extern __int64 pSaveLoadGame;
void PowerUtils_PowerGrid_InitLoadGameData(__int64, __int64, int);
unsigned char BSCRC32_GenerateCRC(__int64, int, int);
struct Entry { int key; int pad; Entry* value; Entry* next; };
struct HashMap {
    char pad0[0xc];
    unsigned int capacity;      // +0x0c
    char pad1[0x8];
    Entry* sentinel;            // +0x18
    char pad2[0x8];
    Entry* buckets;             // +0x28
};
struct Key { char pad[0x14]; int id; };

unsigned char PowerUtils_PowerGrid_ContainsNode(HashMap* map, Key* k)
{
    unsigned int flags = (unsigned int)*(int*)((char*)pSaveLoadGame + 0x360) >> 1;
    if ((flags & 1) != 0) {
        PowerUtils_PowerGrid_InitLoadGameData((__int64)map, (__int64)k, flags);
    }
    int key = k->id;
    int hash;
    BSCRC32_GenerateCRC((__int64)&hash, key, 0);
    Entry* found = 0;
    if (map->buckets) {
        Entry* p = &map->buckets[(map->capacity - 1) & (unsigned int)hash];
        if (p && p->next != found) {
            do {
                if (p->key == key) { found = p; break; }
                p = p->next;
            } while (p && p != map->sentinel);
        }
    }
    return found != 0;
}
}   // namespace f4m_140241910

// @f4 0x140241a30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140241a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140241a40

// @f4 0x140241a70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140241a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140241a80

// @f4 0x140241ab0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140241ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140241ac0

// @f4 0x140241c20
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c30 {
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140241c30

// @f4 0x140241c30
// BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c40 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140241c40

// @f4 0x140241c40
// BSTArray<hknpShape *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c50 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140241c50

// @f4 0x140241c50
// BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c60 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140241c60

// @f4 0x140241c60
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_140241c70

// @f4 0x140241c70
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c80 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_140241c80

// @f4 0x140241c80
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241c90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_7()
{
}
}   // namespace f4m_140241c90

// @f4 0x140241c90
// BSTArray<PowerUtils::GridConnection,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241ca0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_8()
{
}
}   // namespace f4m_140241ca0

// @f4 0x140241ca0
// BSTArray<PowerUtils::GridSaveLoadData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241cb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_9()
{
}
}   // namespace f4m_140241cb0

// @f4 0x140241cb0
// BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241cc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_10()
{
}
}   // namespace f4m_140241cc0

// @f4 0x140241cc0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241cd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_11()
{
}
}   // namespace f4m_140241cd0

// @f4 0x140241cd0
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241ce0 {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_DestructItems_12(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_DestructItems_12(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace f4m_140241ce0

// @f4 0x140241dc0
// BSInputEnableLayer::EnableUserEvent   bsinputenablemanager.h:338
namespace f4m_140241dd0 {
extern uint64_t DAT_1458d0780;

void BSInputEnableManager_EnableUserEvent(uint64_t manager, uint32_t first, uint32_t second, uint8_t flag, uint32_t fourth);

void BSInputEnableLayer_EnableUserEvent(const uint32_t& source, uint32_t second, uint8_t flag, uint32_t fourth)
{
    BSInputEnableManager_EnableUserEvent(DAT_1458d0780, source, second, flag, fourth);
}
}   // namespace f4m_140241dd0

// @f4 0x140241fd0
// BGSTypedKeywordValueArray<9>::FindKeyword   bgskeyword.h:397
namespace f4m_140241fe0 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

// A list of 16-bit ids.
struct IdList
{
    uint16_t* ids;
    uint32_t count;  // 0x08
};

// Returns the index of the id that resolves to object, or 0xffffffff.
uint32_t BGSTypedKeywordValueArray_FindKeyword(IdList* list, void* object)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(9, list->ids[i]) == object) {
            found = i;
            i = list->count;
        }
    }
    return found;
}
}   // namespace f4m_140241fe0
