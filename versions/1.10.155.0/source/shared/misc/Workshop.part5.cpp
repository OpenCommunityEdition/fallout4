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

// @f4 0x14024b2b0
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14024b2c0 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_4(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14024b2c0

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

// @f4 0x14024b580
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14024b590 {
// One 32-entry block of a ChunkedQueue14024b590.
struct ChunkedQueueBlock14024b590 {
    uint32_t items[32];
    ChunkedQueueBlock14024b590* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator14024b590 {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue14024b590 {
    ChunkedQueueAllocator14024b590 allocator;
    ChunkedQueueBlock14024b590** tailLink;
    ChunkedQueueBlock14024b590* writeBlock;
    ChunkedQueueBlock14024b590* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock14024b590* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue14024b590::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock14024b590* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock14024b590*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock14024b590)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_14024b590

// @f4 0x1429bc120
// Workshop::`dynamic initializer for 'fWorkshopSupportedItemBoundsMult''   workshop.cpp:10982
namespace f4m_1429bc130 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Workshop_fWorkshopSupportedItemBoundsMult;
void DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop();
int atexit_f(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemBoundsMult:Workshop"
void InitINISetting_fWorkshopSupportedItemBoundsMult_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSupportedItemBoundsMult, 0.9f);
    atexit_f(DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop);
}
}   // namespace f4m_1429bc130

// @f4 0x1429bc190
// Workshop::`dynamic initializer for 'fWorkshopSupportedItemRayCastLength''   workshop.cpp:10981
namespace f4m_1429bc1a0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Workshop_fWorkshopSupportedItemRayCastLength;
void DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop();
int atexit_f(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemRayCastLength:Workshop"
void InitINISetting_fWorkshopSupportedItemRayCastLength_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSupportedItemRayCastLength, 64.0f);
    atexit_f(DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop);
}
}   // namespace f4m_1429bc1a0

// @f4 0x1429bc200
// Workshop::`dynamic initializer for 'fWorkshopSupportedItemRayCastStart''   workshop.cpp:10980
namespace f4m_1429bc210 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Workshop_fWorkshopSupportedItemRayCastStart;
void DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop();
int atexit_f(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemRayCastStart:Workshop"
void InitINISetting_fWorkshopSupportedItemRayCastStart_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSupportedItemRayCastStart, 16.0f);
    atexit_f(DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop);
}
}   // namespace f4m_1429bc210

// @f4 0x1429bc270
// Workshop::`dynamic initializer for 'fWorkshopThinItemCeilingCheckHeight''   workshop.cpp:11006
namespace f4m_1429bc280 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Workshop_fWorkshopThinItemCeilingCheckHeight;
void DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop();
int atexit_f(void (*apFunc)());

// src: STRING "fWorkshopThinItemCeilingCheckHeight:Workshop"
void InitINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopThinItemCeilingCheckHeight, 16.0f);
    atexit_f(DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop);
}
}   // namespace f4m_1429bc280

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

// @f4 0x1429bc6a0
// Workshop::`dynamic initializer for 'sWorkshopCannotRepairItemPrompt''   workshop.cpp:8586
namespace f4m_1429bc6b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopCannotRepairItemPrompt[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopCannotRepairItemPrompt();
int atexit_f(void (*callback)());

// src: string sWorkshopCannotRepairItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopCannotRepairItemPrompt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopCannotRepairItemPrompt);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopCannotRepairItemPrompt);
}
}   // namespace f4m_1429bc6b0

// @f4 0x1429bc700
// Workshop::`dynamic initializer for 'sWorkshopContainerContentsTransferred''   workshop.cpp:5049
namespace f4m_1429bc710 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopContainerContentsTransferred[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopContainerContentsTransferred();
int atexit_f(void (*callback)());

// src: string sWorkshopContainerContentsTransferred; registers the game setting and its exit handler.
int RegisterSWorkshopContainerContentsTransferred() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopContainerContentsTransferred);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopContainerContentsTransferred);
}
}   // namespace f4m_1429bc710

// @f4 0x1429bc760
// Workshop::`dynamic initializer for 'sWorkshopItemStored''   workshop.cpp:5050
namespace f4m_1429bc770 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopItemStored[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopItemStored();
int atexit_f(void (*callback)());

// src: string sWorkshopItemStored; registers the game setting and its exit handler.
int RegisterSWorkshopItemStored() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopItemStored);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopItemStored);
}
}   // namespace f4m_1429bc770

// @f4 0x1429bc7c0
// Workshop::`dynamic initializer for 'sWorkshopItemsUsed''   workshop.cpp:5052
namespace f4m_1429bc7d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopItemsUsed[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopItemsUsed();
int atexit_f(void (*callback)());

// src: string sWorkshopItemsUsed; registers the game setting and its exit handler.
int RegisterSWorkshopItemsUsed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopItemsUsed);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopItemsUsed);
}
}   // namespace f4m_1429bc7d0

// @f4 0x1429bc9a0
// `dynamic initializer for 'sWorkshopMenuScrapText''   workshop.cpp:142
namespace f4m_1429bc9b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char sWorkshopMenuScrapText_f[];
void SettingT_InitCollection_2();
void destroy_sWorkshopMenuScrapText();
int atexit_f(void (*callback)());

// src: string sWorkshopMenuScrapText; registers the game setting and its exit handler.
int RegisterSWorkshopMenuScrapText() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(sWorkshopMenuScrapText_f);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sWorkshopMenuScrapText);
}
}   // namespace f4m_1429bc9b0

// @f4 0x1429bca00
// Workshop::`dynamic initializer for 'sWorkshopRatingBeds''   workshop.cpp:5046
namespace f4m_1429bca10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingBeds[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingBeds();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingBeds; registers the game setting and its exit handler.
int RegisterSWorkshopRatingBeds() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingBeds);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingBeds);
}
}   // namespace f4m_1429bca10

// @f4 0x1429bca60
// Workshop::`dynamic initializer for 'sWorkshopRatingFood''   workshop.cpp:5034
namespace f4m_1429bca70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingFood[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingFood();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingFood; registers the game setting and its exit handler.
int RegisterSWorkshopRatingFood() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingFood);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingFood);
}
}   // namespace f4m_1429bca70

// @f4 0x1429bcac0
// Workshop::`dynamic initializer for 'sWorkshopRatingHappiness''   workshop.cpp:5036
namespace f4m_1429bcad0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingHappiness[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingHappiness();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingHappiness; registers the game setting and its exit handler.
int RegisterSWorkshopRatingHappiness() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingHappiness);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingHappiness);
}
}   // namespace f4m_1429bcad0

// @f4 0x1429bcb20
// Workshop::`dynamic initializer for 'sWorkshopRatingPopulation''   workshop.cpp:5038
namespace f4m_1429bcb30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingPopulation[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingPopulation();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingPopulation; registers the game setting and its exit handler.
int RegisterSWorkshopRatingPopulation() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingPopulation);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingPopulation);
}
}   // namespace f4m_1429bcb30

// @f4 0x1429bcb80
// Workshop::`dynamic initializer for 'sWorkshopRatingPower''   workshop.cpp:5044
namespace f4m_1429bcb90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingPower[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingPower();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingPower; registers the game setting and its exit handler.
int RegisterSWorkshopRatingPower() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingPower);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingPower);
}
}   // namespace f4m_1429bcb90

// @f4 0x1429bcbe0
// Workshop::`dynamic initializer for 'sWorkshopRatingSafety''   workshop.cpp:5040
namespace f4m_1429bcbf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingSafety[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingSafety();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingSafety; registers the game setting and its exit handler.
int RegisterSWorkshopRatingSafety() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingSafety);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingSafety);
}
}   // namespace f4m_1429bcbf0

// @f4 0x1429bcc40
// Workshop::`dynamic initializer for 'sWorkshopRatingWater''   workshop.cpp:5042
namespace f4m_1429bcc50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRatingWater[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRatingWater();
int atexit_f(void (*callback)());

// src: string sWorkshopRatingWater; registers the game setting and its exit handler.
int RegisterSWorkshopRatingWater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRatingWater);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRatingWater);
}
}   // namespace f4m_1429bcc50

// @f4 0x1429bcca0
// Workshop::`dynamic initializer for 'sWorkshopRedundantWiresRemoved''   workshop.cpp:5053
namespace f4m_1429bccb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRedundantWiresRemoved[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRedundantWiresRemoved();
int atexit_f(void (*callback)());

// src: string sWorkshopRedundantWiresRemoved; registers the game setting and its exit handler.
int RegisterSWorkshopRedundantWiresRemoved() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRedundantWiresRemoved);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRedundantWiresRemoved);
}
}   // namespace f4m_1429bccb0

// @f4 0x1429bcd00
// Workshop::`dynamic initializer for 'sWorkshopRepairItemPrompt''   workshop.cpp:8585
namespace f4m_1429bcd10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopRepairItemPrompt[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopRepairItemPrompt();
int atexit_f(void (*callback)());

// src: string sWorkshopRepairItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopRepairItemPrompt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopRepairItemPrompt);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopRepairItemPrompt);
}
}   // namespace f4m_1429bcd10

// @f4 0x1429bcd60
// Workshop::`dynamic initializer for 'sWorkshopScrapItemPrompt''   workshop.cpp:8280
namespace f4m_1429bcd70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopScrapItemPrompt[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopScrapItemPrompt();
int atexit_f(void (*callback)());

// src: string sWorkshopScrapItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopScrapItemPrompt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopScrapItemPrompt);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopScrapItemPrompt);
}
}   // namespace f4m_1429bcd70

// @f4 0x1429bcdc0
// Workshop::`dynamic initializer for 'sWorkshopScrapPrompt''   workshop.cpp:8281
namespace f4m_1429bcdd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopScrapPrompt[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopScrapPrompt();
int atexit_f(void (*callback)());

// src: string sWorkshopScrapPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopScrapPrompt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopScrapPrompt);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopScrapPrompt);
}
}   // namespace f4m_1429bcdd0

// @f4 0x1429bce20
// Workshop::`dynamic initializer for 'sWorkshopStoreItemPrompt''   workshop.cpp:8445
namespace f4m_1429bce30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopStoreItemPrompt[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopStoreItemPrompt();
int atexit_f(void (*callback)());

// src: string sWorkshopStoreItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopStoreItemPrompt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopStoreItemPrompt);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopStoreItemPrompt);
}
}   // namespace f4m_1429bce30

// @f4 0x1429bce80
// Workshop::`dynamic initializer for 'sWorkshopWallItemsStored''   workshop.cpp:5051
namespace f4m_1429bce90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopWallItemsStored[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopWallItemsStored();
int atexit_f(void (*callback)());

// src: string sWorkshopWallItemsStored; registers the game setting and its exit handler.
int RegisterSWorkshopWallItemsStored() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopWallItemsStored);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopWallItemsStored);
}
}   // namespace f4m_1429bce90

// @f4 0x1429bcee0
// Workshop::`dynamic initializer for 'sWorkshopWire''   workshop.cpp:8446
namespace f4m_1429bcef0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection_2;
extern unsigned char Workshop_sWorkshopWire[];
void SettingT_InitCollection_2();
void Workshop_destroy_sWorkshopWire();
int atexit_f(void (*callback)());

// src: string sWorkshopWire; registers the game setting and its exit handler.
int RegisterSWorkshopWire() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Register(Workshop_sWorkshopWire);
    etMemContextS = previousCategory;
    return atexit_f(Workshop_destroy_sWorkshopWire);
}
}   // namespace f4m_1429bcef0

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

// @f4 0x1429bcf60
// Workshop::`dynamic initializer for 'uWorkshopBudgetDrawCount''   workshop.cpp:5082
namespace f4m_1429bcf70 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_uWorkshopBudgetDrawCount;   // INISetting "uWorkshopBudgetDrawCount:Workshop"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void Workshop_destroy_uWorkshopBudgetDrawCount();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWorkshopBudgetDrawCount:Workshop": registers it with the INISettingCollection.
// src: STRING "uWorkshopBudgetDrawCount:Workshop" (the key of the setting at Workshop_uWorkshopBudgetDrawCount)
void InitINISetting_uWorkshopBudgetDrawCount_Workshop()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&Workshop_uWorkshopBudgetDrawCount);
    etMemContextS = uiSaved;
    atexit_f(Workshop_destroy_uWorkshopBudgetDrawCount);
}
}   // namespace f4m_1429bcf70

// @f4 0x1429bcfc0
// Workshop::`dynamic initializer for 'uWorkshopBudgetTriangleCount''   workshop.cpp:5081
namespace f4m_1429bcfd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_uWorkshopBudgetTriangleCount;   // INISetting "uWorkshopBudgetTriangleCount:Workshop"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void Workshop_destroy_uWorkshopBudgetTriangleCount();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWorkshopBudgetTriangleCount:Workshop": registers it with the INISettingCollection.
// src: STRING "uWorkshopBudgetTriangleCount:Workshop" (the key of the setting at Workshop_uWorkshopBudgetTriangleCount)
void InitINISetting_uWorkshopBudgetTriangleCount_Workshop()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&Workshop_uWorkshopBudgetTriangleCount);
    etMemContextS = uiSaved;
    atexit_f(Workshop_destroy_uWorkshopBudgetTriangleCount);
}
}   // namespace f4m_1429bcfd0
