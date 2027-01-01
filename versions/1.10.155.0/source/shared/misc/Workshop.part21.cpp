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

// @f4 0x1402418e0
// BGSListForm::ContainsItem   bgslistform.h:48
namespace f4m_1402418f0 {
extern "C" int BGSListForm_GetItemIndex();
bool BGSListForm_ContainsItem() { return BGSListForm_GetItemIndex() >= 0; }
}   // namespace f4m_1402418f0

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

// @f4 0x140241cb0
// BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140241cc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_10()
{
}
}   // namespace f4m_140241cc0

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
