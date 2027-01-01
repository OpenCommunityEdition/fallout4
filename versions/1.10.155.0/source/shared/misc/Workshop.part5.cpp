#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14024b040
// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14024b050 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14024b050

// @f4 0x14024b0d0
// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14024b0e0 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void PowerUtils_PowerGridPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(PowerUtils_PowerGrid*));
    size -= count;
}
}   // namespace f4m_14024b0e0

// @f4 0x14024b130
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14024b140 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_14024b140

// @f4 0x14024b1b0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14024b1c0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_2(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_14024b1c0

// @f4 0x14024b230
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14024b240 {
struct Block_14024b240 {
    uint64_t raw[0x180 / 8];
    Block_14024b240* next;
};

struct BlockQueue_14024b240 {
    uint64_t unk00;
    Block_14024b240* head;
    Block_14024b240** tailPtr;
    Block_14024b240* tail;
    Block_14024b240* freeList;
    uint64_t unk28;
    Block_14024b240* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block_14024b240* blk);
    void BSTObjectArena_RemoveHeadPage_3(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_14024b240::BSTObjectArena_RemoveHeadPage_3(bool freeBlock) {
    Block_14024b240* blk = head;
    Block_14024b240* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_14024b240

// @f4 0x14024b330
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::RemoveImpl   bstbtree.h:326
namespace f4m_14024b340 {
class TESObjectREFR;

struct BSTObjectArenaScrapAlloc
{
    void* heap;  // 00
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeCount, unsigned int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry entries[6];     // 00
        Node* children[7];    // 30
        uint32_t count;       // 68
    };

    struct NoOpFunctor
    {
    };

    bool RemoveImpl(const Key& arKey);

private:
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiUnderflow, const Key& arKey, Functor& arFunctor);

public:
    Allocator allocator;    // 00
    uint32_t uiSize;        // 08
    Node* pRoot;            // 10
    Node* pFreeNodes;       // 18
};

// src: PC_PDB_2019 0x14024b340
template <>
bool BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveImpl(TESObjectREFR* const& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        unsigned int underflow = 0;
        bool removed = RemoveEntry(root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeNodes;
            root->count = 0;
            pFreeNodes = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace f4m_14024b340

// @f4 0x14024b3c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1159
namespace f4m_14024b3d0 {
struct UnkMap_14024b3d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_14024b3d0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_14024b3d0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14024b3d0

// @f4 0x14024b410
// BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapAll   bstscattertable.h:1159
namespace f4m_14024b420 {
// BSTScatterTableBase_RemoveImpl_2: reports whether the map holds an entry for *a_key (the lookup also returns a flag that is not used here).

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    bool BSTScatterTableBase_RemoveImpl_2(void** a_key);
    bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, void** a_key, bool* a_value);

    unsigned char pad00[0x20];
    void* entries;
};

bool PointerKeyMap::BSTScatterTableBase_RemoveImpl_2(void** a_key)
{
    bool value;
    HashCode hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(entries, hash.value, a_key, &value);
}
}   // namespace f4m_14024b420

// @f4 0x14024b460
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14024b470 {
struct PoolBlock_14024b470
{
    void* items[32];
    PoolBlock_14024b470* next;
};

struct BlockPool_14024b470
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14024b470** tailLink;
    PoolBlock_14024b470* current;
    PoolBlock_14024b470* freeList;
    void** cursor;
    PoolBlock_14024b470* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_14024b470* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_14024b470* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14024b470* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14024b470*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_14024b470));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_14024b470

// @f4 0x14024b4f0
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14024b500 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x180];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x180) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x188);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0xc;
    return slot;
}
}   // namespace f4m_14024b500

// @f4 0x1429bc350
// Workshop::`dynamic initializer for 'hCurrentPowerConnection''   workshop.cpp:4506
namespace f4m_1429bc360 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hCurrentPowerConnection;

void Workshop_init_hCurrentPowerConnection()
{
	Workshop_hCurrentPowerConnection = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc360

// @f4 0x1429bc360
// Workshop::`dynamic initializer for 'hCurrentSettledRef''   workshop.cpp:4488
namespace f4m_1429bc370 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hCurrentSettledRef;

void Workshop_init_hCurrentSettledRef()
{
	Workshop_hCurrentSettledRef = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc370

// @f4 0x1429bc370
// Workshop::`dynamic initializer for 'hCurrentWorkshop''   workshop.cpp:4514
namespace f4m_1429bc380 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hCurrentWorkshop;

void Workshop_init_hCurrentWorkshop()
{
	Workshop_hCurrentWorkshop = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc380

// @f4 0x1429bc380
// Workshop::`dynamic initializer for 'hEditSplineConnection''   workshop.cpp:4502
namespace f4m_1429bc390 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hEditSplineConnection;

void Workshop_init_hEditSplineConnection()
{
	Workshop_hEditSplineConnection = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc390

// @f4 0x1429bc390
// Workshop::`dynamic initializer for 'hFirstPowerConnection''   workshop.cpp:4510
namespace f4m_1429bc3a0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hFirstPowerConnection;

void Workshop_init_hFirstPowerConnection()
{
	Workshop_hFirstPowerConnection = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3a0

// @f4 0x1429bc3a0
// Workshop::`dynamic initializer for 'hLastPlacedSplineMarker''   workshop.cpp:4498
namespace f4m_1429bc3b0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hLastPlacedSplineMarker;

void Workshop_init_hLastPlacedSplineMarker()
{
	Workshop_hLastPlacedSplineMarker = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3b0

// @f4 0x1429bc3b0
// Workshop::`dynamic initializer for 'hLastWorkshop''   workshop.cpp:4515
namespace f4m_1429bc3c0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hLastWorkshop;

void Workshop_init_hLastWorkshop()
{
	Workshop_hLastWorkshop = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3c0

// @f4 0x1429bc3c0
// Workshop::`dynamic initializer for 'hPlacementItem''   workshop.cpp:4485
namespace f4m_1429bc3d0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hPlacementItem;

void Workshop_init_hPlacementItem()
{
	Workshop_hPlacementItem = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3d0

// @f4 0x1429bc3d0
// PowerUtils::`dynamic initializer for 'hSparksRefr''   workshop.cpp:1896
namespace f4m_1429bc3e0 {
extern int BSUntypedPointerHandle_hNull;
extern int PowerUtils_hSparksRefr;

void PowerUtils_init_hSparksRefr()
{
	PowerUtils_hSparksRefr = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3e0

// @f4 0x1429bc3e0
// Workshop::`dynamic initializer for 'kLastGroundInfo''   workshop.cpp:10978
namespace f4m_1429bc3f0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void Workshop_destroy_kLastGroundInfo();                                     // atexit destructor for kLastGroundInfo
int atexit_f(void (*apFunc)());                      // atexit

// Workshop's last ground info (layout from the initializer; member names are descriptive guesses).
struct WorkshopGroundInfo {
    BSTArrayHeapAllocator kHitsData;    // 0x00
    BSTArrayBase kHits;                 // 0x10
    uint32_t uiPad14;
    uint64_t uiReserved18;
    uint64_t uiReserved20;
    void* pGroundRef;                   // 0x28
    void* pGroundObject;                // 0x30
    float fMinX;                        // 0x38
    float fMinY;                        // 0x3c
    __declspec(align(16)) float fBoundMinX;   // 0x40
    float fBoundMinY;                   // 0x44
    float fBoundMinZ;                   // 0x48
    float fBoundMinW;                   // 0x4c
    uint32_t uiCellX;                   // 0x50
    uint32_t uiCellY;                   // 0x54
    uint32_t uiValid;                   // 0x58
};

extern WorkshopGroundInfo Workshop_kLastGroundInfo;   // Workshop::kLastGroundInfo

// src: PC_PDB_2019 0x1429bc3f0 (Workshop::`dynamic initializer for 'kLastGroundInfo'')
void Workshop_init_kLastGroundInfo()
{
    BSTArrayHeapAllocator_ctor(&Workshop_kLastGroundInfo.kHitsData);
    BSTArrayBase_ctor(&Workshop_kLastGroundInfo.kHits);
    Workshop_kLastGroundInfo.pGroundRef = 0;
    Workshop_kLastGroundInfo.pGroundObject = 0;
    Workshop_kLastGroundInfo.fMinX = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fMinY = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinX = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinY = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinZ = 0.0f;
    Workshop_kLastGroundInfo.fBoundMinW = 0.0f;
    Workshop_kLastGroundInfo.uiCellX = 0x7fffffff;
    Workshop_kLastGroundInfo.uiCellY = 0x7fffffff;
    Workshop_kLastGroundInfo.uiValid = 1;
    atexit_f(Workshop_destroy_kLastGroundInfo);
}
}   // namespace f4m_1429bc3f0

// @f4 0x1429bc460
// Workshop::`dynamic initializer for 'kReferenceEventSink''   workshop.cpp:12038
namespace f4m_1429bc470 {
void Workshop_destroy_kReferenceEventSink();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object kReferenceEventSink_f is statically initialised with the Workshop::WorkshopReferenceEventSink vtable)
// Registers the exit-time destructor of that Workshop::WorkshopReferenceEventSink object.
int RegisterExitDestructor_Workshop_WorkshopReferenceEventSink()
{
    return atexit_f(Workshop_destroy_kReferenceEventSink);
}
}   // namespace f4m_1429bc470

// @f4 0x1429bc470
// Workshop::`dynamic initializer for 'ppAssignmentCategoryActorValueFormsA''   workshop.cpp:11518
namespace f4m_1429bc480 {
struct Entry { char unknown000[0x38]; };
struct Globals { char unknown000[0x358]; void* first; char unknown360[8]; void* second; };
Globals* BSTSingletonImplicit_QInstance();
struct Table { void* first; void* second; Entry* entries[9]; };
extern Table DAT_1458e0a28;
extern Entry Workshop_WorkshopResourceProvisionerAVObject[8];

// src: PC_PDB_2019 0x1429bc480
void Workshop_init_ppAssignmentCategoryActorValueFormsA()
{
    DAT_1458e0a28.first = BSTSingletonImplicit_QInstance()->first;
    DAT_1458e0a28.second = BSTSingletonImplicit_QInstance()->second;
    for (int32_t i = 0; i < 8; ++i)
        DAT_1458e0a28.entries[i] = &Workshop_WorkshopResourceProvisionerAVObject[i];
    memset(&DAT_1458e0a28.entries[8], 0, sizeof(Entry*));
}
}   // namespace f4m_1429bc480

// @f4 0x1429bcf40
// Workshop::`dynamic initializer for 'spInputLayer''   workshop.cpp:176
namespace f4m_1429bcf50 {
void Workshop_destroy_spInputLayer();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Workshop_init_spInputLayer()
{
    atexit_f(Workshop_destroy_spInputLayer);
}
}   // namespace f4m_1429bcf50

// @f4 0x1429bcf50
// Workshop::`anonymous namespace'::`dynamic initializer for 'spSharedScrappableNPSystemData''   workshop.cpp:12042
namespace f4m_1429bcf60 {
void Workshop_destroy_spSharedScrappableNPSystemData();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Workshop_init_spSharedScrappableNPSystemData()
{
    atexit_f(Workshop_destroy_spSharedScrappableNPSystemData);
}
}   // namespace f4m_1429bcf60
