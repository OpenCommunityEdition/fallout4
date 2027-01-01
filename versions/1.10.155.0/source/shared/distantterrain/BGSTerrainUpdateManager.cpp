#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <type_traits>

// @f4 0x1407c8520
// BGSQueuedTerrainUpgrade::BGSQueuedTerrainUpgrade   bgsterrainupdatemanager.cpp:429
namespace f4m_1407c8530 {
// addr: 0x1407c8530
// src: reasoned name, PC_PDB_2019 0x1407c8530, terrain upgrade request constructor

struct TerrainNode_1407c8530
{
    uint8_t pad00[0x30];
    TerrainNode_1407c8530* pChildren;
    uint8_t pad38[8];
    uint32_t uiNodeState;
    uint8_t pad44[4];
    int16_t sBaseCellX;
    int16_t sBaseCellY;
    uint8_t pad4c[4];
};

struct ChunkHandle_1407c8530
{
    void* pEntry;
};

extern void* DAT_142d01e20[];

int BGSBtrDB_Request(ChunkHandle_1407c8530* apHandle, TerrainNode_1407c8530* apNode, int aiFlags, int16_t asX, int16_t asY);

struct QueuedTerrainUpgrade_1407c8530
{
    void** pVTable;
    TerrainNode_1407c8530* pNode;
    uint32_t uiState;
    uint8_t ucFlag;
    ChunkHandle_1407c8530 aChunks[4];

    QueuedTerrainUpgrade_1407c8530(TerrainNode_1407c8530* apNode);
};

QueuedTerrainUpgrade_1407c8530::QueuedTerrainUpgrade_1407c8530(TerrainNode_1407c8530* apNode)
{
    ChunkHandle_1407c8530* pHandle = aChunks;
    ucFlag = 0;
    pVTable = DAT_142d01e20;
    pHandle[0].pEntry = 0;
    pHandle[1].pEntry = 0;
    pHandle[2].pEntry = 0;
    pHandle[3].pEntry = 0;
    uiState = 1;
    pNode = apNode;
    for (int i = 0; i < 4; i++)
    {
        TerrainNode_1407c8530* pChild = apNode->pChildren ? &apNode->pChildren[i] : 0;
        BGSBtrDB_Request(&aChunks[i], pChild, (pChild->uiNodeState >> 21) & 0x3fc, pChild->sBaseCellX, pChild->sBaseCellY);
    }
}
}   // namespace f4m_1407c8530

// @f4 0x1407c85f0
// BGSQueuedTerrainUpgrade::QReady   bgsterrainupdatemanager.cpp:446
namespace f4m_1407c8600 {
// src: PC_PDB_2019 0x1407c8600

struct TESForm
{
    char cPad0[0xC];
    unsigned int uiFormFlags;    // 0xC
};

static bool IsReferenceForm(const TESForm* pForm)
{
    if (!pForm)
        return false;

    unsigned int uiType = pForm->uiFormFlags & 0x70000000;

    if (uiType != 0x30000000 && uiType != 0x40000000)
        return false;

    return true;
}

class FormList
{
public:
    char cPad0[0x18];
    TESForm* pForm18;    // 0x18
    TESForm* pForm20;    // 0x20
    TESForm* pForm28;    // 0x28
    TESForm* pForm30;    // 0x30

    bool AreAllReferences() const;
};

bool FormList::AreAllReferences() const
{
    if (!IsReferenceForm(this->pForm18))
        return false;

    if (!IsReferenceForm(this->pForm20))
        return false;

    if (!IsReferenceForm(this->pForm28))
        return false;

    if (!IsReferenceForm(this->pForm30))
        return false;

    return true;
}
}   // namespace f4m_1407c8600

// @f4 0x1407c8670
// BGSQueuedTerrainUpgrade::Perform   bgsterrainupdatemanager.cpp:455
namespace f4m_1407c8680 {
class BGSTerrainChunk {
public:
    void Attach();
};

namespace BGSBtrDB {
struct DBTraits;
}

namespace BSResource {
struct EntryBase {
    char opaque[0x20];
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase*);
};

template <class Traits> class EntryDB;
template <class Traits, class Database> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {
public:
    T data;
};
template <class T> class EntryQueue {
public:
    void Push(T*);
    uint32_t lock;
    T* head;
    T** tail;
};
}

typedef BSResource::EntryDB<BGSBtrDB::DBTraits> TerrainDB;
typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, TerrainDB>::CArgs> TerrainEntry;

namespace BSResource {
template <> class EntryDB<BGSBtrDB::DBTraits> {
public:
    char prefix[0x13700];
    EntryQueue<TerrainEntry> releaseQueues[128];
    volatile unsigned int releaseIndex;

    EntryQueue<TerrainEntry>& GetQueue(unsigned int index)
    {
        return releaseQueues[index & 127];
    }

    void Release(TerrainEntry* entry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            GetQueue(releaseIndex + 127).Push(entry);
    }
};
}

extern TerrainDB* DAT_145a40070;

namespace BSResource {
template <class T, class Database> class RHandleType {
public:
    T* entry;

    void Take(RHandleType& other)
    {
        T* incoming = other.entry;
        T* old = entry;
        if (incoming != old) {
            other.entry = 0;
            entry = incoming;
            if (old)
                DAT_145a40070->Release(old);
        }
    }
};
}

typedef BSResource::RHandleType<TerrainEntry, TerrainDB> TerrainHandle;

class BGSTerrainNode {
public:
    enum CONTENT_TYPE { kTerrain = 1 };
    void UnloadData(CONTENT_TYPE);
    char prefix[8];
    TerrainHandle chunk;
    char middle[0x20];
    BGSTerrainNode* children;
    char beforeFlags[8];
    unsigned int flags;
    char suffix[12];
};

class BGSQueuedTerrainUpdate {
public:
    virtual void Perform() = 0;
    BGSTerrainNode* node;
    char tail[8];
};

class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
public:
    virtual void Perform();
    TerrainHandle NewChunks[4];
};

// src: PC_PDB_2019 0x1407c8680
void BGSQueuedTerrainUpgrade::Perform()
{
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->children ? &node->children[i] : 0;
        NewChunks[i].entry->data->Attach();
        child->chunk.Take(NewChunks[i]);
        child->flags &= ~0x1Au;
        child->flags |= 4;
    }
    node->UnloadData(BGSTerrainNode::kTerrain);
    BGSTerrainNode* parent = node;
    parent->flags &= ~0x16u;
    parent->flags |= 8;
}
}   // namespace f4m_1407c8680

// @f4 0x1407c8770
// BGSQueuedTerrainUpgrade::Cancel   bgsterrainupdatemanager.cpp:500
namespace f4m_1407c8780 {
struct DeferredResource;
struct RetirementList
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct RetirementBuckets
{
    RetirementList buckets[128];
    volatile uint32_t currentBucket;
};

struct ResourceRetirementManager
{
    uint8_t managerState[0x13700];
    RetirementBuckets retirement;

    RetirementBuckets& Releases() { return retirement; }
};

extern ResourceRetirementManager* DAT_145a40070;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(DeferredResource* resource);
void BSResource_EntryQueue_Push(RetirementList* bucket, DeferredResource* resource);

struct ResourceSet
{
    void* dispatch;
    void* owner;
    uint32_t state;
    bool released;
    DeferredResource* resources[4];

    void BGSQueuedTerrainUpgrade_Cancel();
};

void ResourceSet::BGSQueuedTerrainUpgrade_Cancel()
{
    DeferredResource** slot = resources;
    size_t remaining = 4;
    do
    {
        DeferredResource* resource = *slot;
        if (resource)
        {
            *slot = 0;
            ResourceRetirementManager* manager = DAT_145a40070;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
            {
                RetirementBuckets& releases = manager->Releases();
                uint32_t previous = releases.currentBucket + 127;
                previous &= 127;
                BSResource_EntryQueue_Push(&releases.buckets[previous], resource);
            }
        }
        ++slot;
    } while (--remaining);
    released = true;
}
}   // namespace f4m_1407c8780

// @f4 0x1407c8860
// BGSQueuedTerrainDowngrade::BGSQueuedTerrainDowngrade   bgsterrainupdatemanager.cpp:371
namespace f4m_1407c8870 {
extern "C" uint8_t DAT_142d01e58[];
void BGSBtrDB_Request(uint64_t, uint64_t, uint32_t, uint64_t, uint16_t);

uint64_t * BGSQueuedTerrainDowngrade_ctor(uint64_t *arg1, int64_t arg2)
{
  *(uint8_t *)((int64_t)arg1 + 0x14) = 0;
  *arg1 = (uint64_t)DAT_142d01e58;
  arg1[3] = 0;
  *(uint32_t *)(arg1 + 2) = 1;
  arg1[1] = arg2;
  BGSBtrDB_Request((uint64_t)(arg1 + 3), (uint64_t)(arg2), (uint32_t)(*(uint32_t *)(arg2 + 0x40) >> 0x15 & 0x3fc), (uint64_t)(*(uint16_t *)(arg2 + 0x48)), (uint64_t)(*(uint16_t *)(arg2 + 0x4a)));
  return arg1;
}
}   // namespace f4m_1407c8870

// @f4 0x1407c88c0
// BGSQueuedTerrainDowngrade::QReady   bgsterrainupdatemanager.cpp:383
namespace f4m_1407c88d0 {
// Tests whether the queued task is in either of its two downgrade states (bits 28-30 of its state word).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; field names are our own words.
struct QueuedTask
{
    uint8_t unknown000[0xC];
    uint32_t state;
};

// src: RTTI (BGSQueuedTerrainDowngrade)
class BGSQueuedTerrainDowngrade
{
public:
    bool BGSQueuedTerrainDowngrade_QReady() const;

    uint8_t unknown000[0x18];
    QueuedTask* task;
};

bool BGSQueuedTerrainDowngrade::BGSQueuedTerrainDowngrade_QReady() const
{
    bool result = false;
    if (task) {
        const uint32_t step = task->state & 0x70000000;
        result = step == 0x30000000 || step == 0x40000000;
    }
    return result;
}
}   // namespace f4m_1407c88d0

// @f4 0x1407c88f0
// BGSQueuedTerrainDowngrade::Perform   bgsterrainupdatemanager.cpp:389
namespace f4m_1407c8900 {
struct Cell
{
    uint8_t data[0x50];
};

struct Terrain
{
    uint8_t pad[8];
    uint8_t part[0x38];     // 0x8
    uint32_t flags;         // 0x40
    uint8_t pad2[0xc];
    Cell* cells;            // 0x30 overlaps? see below
};

struct Inner
{
    uint8_t pad[0x30];
    Cell* cells;            // 0x30
    uint8_t pad2[8];
    uint32_t flags;         // 0x40
};

struct Owner
{
    uint8_t pad[0x20];
    void* handle;           // 0x20
};

struct Downgrade
{
    uint8_t pad[8];
    Inner* inner;           // 0x8
    uint8_t pad2[8];
    Owner* owner;           // 0x18
};

void BGSTerrainChunk_Attach(void* handle);
void BSResource_RHandleType_op_assign(void* inner, void* owner);
void BGSTerrainNode_UnloadDataRecurse(Cell* cell, int arg);

void BGSQueuedTerrainDowngrade_Perform(Downgrade* self)
{
    BGSTerrainChunk_Attach(self->owner->handle);
    BSResource_RHandleType_op_assign((uint8_t*)self->inner + 8, &self->owner);
    Inner* inner = self->inner;
    inner->flags &= 0xffffffe5;
    inner->flags |= 4;
    for (uint32_t i = 0; i < 4; ++i)
    {
        Cell* cells = self->inner->cells;
        BGSTerrainNode_UnloadDataRecurse(cells ? &cells[i] : 0, 1);
    }
}
}   // namespace f4m_1407c8900

// @f4 0x1407c8970
// BGSQueuedTerrainDowngrade::Cancel   bgsterrainupdatemanager.cpp:422
namespace f4m_1407c8980 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x14];
	unsigned char u14;
	char pad15[0x3];
	Member18_Object k18;
};

unsigned __int64 BSResource_RHandleType_op_assign_2(void*, unsigned int);

void BGSQueuedTerrainDowngrade_Cancel(Object* apThis)
{
	unsigned __int64 r0 = BSResource_RHandleType_op_assign_2(&apThis->k18, 0);
	unsigned __int64 v0 = r0;
	apThis->u14 = 1;
}
}   // namespace f4m_1407c8980

// @f4 0x1407c89f0
// BGSQueuedTerrainInitialLoad::QReady   bgsterrainupdatemanager.cpp:331
namespace f4m_1407c8a00 {
// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};

// The load task holding the object.  src: RTTI (BGSQueuedTerrainInitialLoad)
struct QueuedTerrainInitialLoad {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedTerrainInitialLoad, virtual function slot 1)
char BGSQueuedTerrainInitialLoad_QReady(QueuedTerrainInitialLoad* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}
}   // namespace f4m_1407c8a00

// @f4 0x1407c8a20
// BGSQueuedTerrainInitialLoad::Perform   bgsterrainupdatemanager.cpp:355
namespace f4m_1407c8a30 {
uint64_t BGSTerrainChunk_Attach(uint64_t);
uint64_t BSResource_RHandleType_op_assign(uint64_t, uint64_t);

void BGSQueuedTerrainInitialLoad_Perform(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value131 + 0x20);
    BGSTerrainChunk_Attach(value171);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BSResource_RHandleType_op_assign((value261 + 8), arg1 + 0x18);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value431 + 0x40) = (*reinterpret_cast<const uint32_t*>(value431 + 0x40) & 0xffffffe5u);
    *reinterpret_cast<uint32_t*>(value431 + 0x40) = (*reinterpret_cast<const uint32_t*>(value431 + 0x40) | 4);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value551 + 0x38);
    if (value591 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value591;
        for (;;) {
            const uint32_t value681 = *reinterpret_cast<const uint32_t*>(loopValue1 + 0x40);
            if ((static_cast<uint8_t>((value681 >> 1)) & 1) == 0) {
                return;
            } else {
                *reinterpret_cast<uint32_t*>(loopValue1 + 0x40) = ((value681 & 0xffffffe9u) | 8);
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x38);
                loopValue1 = value891;
                if (loopValue1 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1407c8a30

// @f4 0x1407c8af0
// BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade   bgsterrainupdatemanager.cpp:624
namespace f4m_1407c8b00 {
// src: PC_PDB_2019 0x1407c8b00
// Stand-ins for the resource handles and node types used by the upgrade queue.

class BGSDistantObjectBlock;
class BGSTerrainNode;

namespace BSResource {
    enum ErrorCode {
        kError_Success = 1
    };

    template<class Traits> class EntryDB {};
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
    template<class T, class Args> class Entry {};

    template<class E, class DB> class RHandleType {
    public:
        RHandleType() : handle(nullptr) {}
        void* handle;
    };
}

namespace BGSBtoDB {
    struct DBTraits {};
}

typedef BSResource::RHandleType<
    BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BGSBtoDB::DBTraits> > ObjectBlockHandle;

namespace BGSBtoDB {
    BSResource::ErrorCode Request(ObjectBlockHandle& aResult, BGSTerrainNode* apNode, int aCell, short aX, short aY);
}

class BGSTerrainNode {
public:
    union NodeState {
        uint32_t uiValue;
        struct {
            uint32_t uiUnused0 : 5;
            uint32_t uiContent : 3;
            uint32_t bObjectRequested : 1;
            uint32_t uiUnused9 : 23;
        };
    };

    void* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    NodeState uiNodeState;
    uint32_t uiNodeNumber;
    uint16_t sBaseCellX;
    uint16_t sBaseCellY;
    float fFade;
};

class BGSQueuedObjectUpgrade {
public:
    BGSQueuedObjectUpgrade(BGSTerrainNode* apNode);
    virtual bool CheckValid() = 0;
    virtual void Perform() = 0;
    virtual void Cancel() = 0;

protected:
    BGSTerrainNode* pNode;
    uint32_t uiType;
    bool bInvalid;
    ObjectBlockHandle NewBlocks[4];
    bool bBlockExists[4];
};

// src: PC_PDB_2019 0x1407c8b00
BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade(BGSTerrainNode* apNode) : bInvalid(false), NewBlocks()
{
    uiType = 2;
    pNode = apNode;

    for (uint32_t i = 0; i < 4; ++i) {
        BGSTerrainNode* child = apNode->pChildren ? apNode->pChildren + i : nullptr;
        uint32_t state = child->uiNodeState.uiValue;
        bool requested = child->uiNodeState.bObjectRequested != 0;
        if (requested)
            continue;
        uint16_t cellX = child->sBaseCellX;
        uint16_t cellY = child->sBaseCellY;
        BSResource::ErrorCode result = BGSBtoDB::Request(NewBlocks[i], child,
                                                         static_cast<int>((state >> 21) & 0x3fc),
                                                         static_cast<short>(cellX),
                                                         static_cast<short>(cellY));
        bool failed = result != BSResource::kError_Success;
        bBlockExists[i] = failed;
        if (failed)
            continue;
        child->uiNodeState.uiContent = 0;
        child->uiNodeState.bObjectRequested = 1;
    }

    if (!bBlockExists[0] && !bBlockExists[1] && !bBlockExists[2] && !bBlockExists[3])
        bInvalid = true;
}
}   // namespace f4m_1407c8b00

// @f4 0x1407c8c00
// BGSQueuedObjectUpgrade::QReady   bgsterrainupdatemanager.cpp:647
namespace f4m_1407c8c10 {
struct Entry {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;

    bool IsReady() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

struct Stand {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry* entries[4];
    bool used[4];

    bool IsSlotReady(int slot) const { return !used[slot] || (entries[slot] && entries[slot]->IsReady()); }
    bool BGSQueuedObjectUpgrade_QReady() const;
};

// True when every used slot holds an entry in a ready state.
bool Stand::BGSQueuedObjectUpgrade_QReady() const
{
    return IsSlotReady(0) && IsSlotReady(1) && IsSlotReady(2) && IsSlotReady(3);
}
}   // namespace f4m_1407c8c10

// @f4 0x1407c8ca0
// BGSQueuedObjectUpgrade::Perform   bgsterrainupdatemanager.cpp:656
namespace f4m_1407c8cb0 {
// src: PC_PDB_2019 0x1407c8cb0
// BGSQueuedObjectUpgrade::Perform (Shared/DistantTerrain/BGSTerrainUpdateManager.cpp)
//
// For each of the four new object blocks that has finished loading: attach the
// block, hand its handle over to the matching child terrain node, update that
// child's flags and start its fade. Then start the fade of the node itself.

class BGSDistantObjectBlock
{
public:
    void Attach();
};

namespace BSResource
{
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a
        // volatile; with a plain member the handle is not read again after the
        // state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// BSResource::Entry<BGSDistantObjectBlock*, ...>: a database entry and its block.
struct BtoEntry : BSResource::EntryBase
{
    unsigned char          pad_10[0x10];
    BGSDistantObjectBlock* pData;      // 0x20
};

// One of the queues the object block database parks released entries in.
struct BtoEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_2(BtoEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct BtoEntryQueueRing
{
    enum { QUEUE_COUNT = 128 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_2(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    BtoEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int  uiCurrentQueue;         // 0xc00
};

// BSResource::EntryDB<BGSBtoDB::DBTraits>, as far as this function uses it.
struct BtoEntryDB
{
    unsigned char     pad_00000[0x14700];
    BtoEntryQueueRing kReleaseQueues;     // 0x14700
};

extern BtoEntryDB* DAT_145a077c8;   // BSResource::EntryDB<BGSBtoDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<BGSDistantObjectBlock*>, EntryDB<BGSBtoDB::DBTraits>>:
// a counted reference to an object block database entry.
class BtoHandle
{
public:
    static void Release(BSResource::EntryBase* apEntry)
    {
        BtoEntryDB* pDB = DAT_145a077c8;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    // Hands this handle's entry over to arTarget and leaves this one empty.
    void MoveTo(BtoHandle& arTarget)
    {
        BtoEntry* pNew = pEntry;
        BtoEntry* pOld = arTarget.pEntry;
        if (pNew != pOld)
        {
            pEntry = 0;
            arTarget.pEntry = pNew;
            if (pOld)
                Release(pOld);
        }
    }

    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    BtoEntry* QEntry() const { return pEntry; }

    BtoEntry* pEntry;   // 0x0
};

class BGSTerrainNode
{
public:
    enum NodeState
    {
        NODE_STATE_8000  = 0x8000,
        NODE_STATE_20000 = 0x20000
    };

    void StartFade(NodeState aeState);

    BGSTerrainNode* GetChild(unsigned int auiIndex) { return pChildren ? &pChildren[auiIndex] : 0; }

    unsigned char   pad_00[0x10];
    BtoHandle       hObjects;      // 0x10
    unsigned char   pad_18[0x18];
    BGSTerrainNode* pChildren;     // 0x30
    unsigned char   pad_38[0x8];
    unsigned int    uiFlags;       // 0x40
    unsigned char   pad_44[0xc];
};

class BGSQueuedTerrainUpdate
{
public:
    virtual void Perform() = 0;

    BGSTerrainNode* pNode;        // 0x08
    void*           pUnknown10;   // 0x10
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate
{
public:
    virtual void Perform();

    BtoHandle NewBlocks[4];      // 0x18
    bool      bBlockExists[4];   // 0x38
};

void BGSQueuedObjectUpgrade::Perform()
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (NewBlocks[i].IsLoaded())
        {
            BGSTerrainNode* pChild = pNode->GetChild(i);
            NewBlocks[i].QEntry()->pData->Attach();
            NewBlocks[i].MoveTo(pChild->hObjects);
            pChild->uiFlags &= ~0x160;
            pChild->uiFlags |= 0x80;
            pChild->StartFade(BGSTerrainNode::NODE_STATE_8000);
        }
    }
    pNode->StartFade(BGSTerrainNode::NODE_STATE_20000);
}
}   // namespace f4m_1407c8cb0

// @f4 0x1407c8dd0
// BGSQueuedObjectUpgrade::Cancel   bgsterrainupdatemanager.cpp:704
namespace f4m_1407c8de0 {
class BGSDistantObjectBlock;

namespace BGSBtoDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BGSBtoDB::DBTraits> BtoDB;
typedef BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BtoDB>::CArgs> BtoEntry;

namespace BSResource {
    template <> class EntryDB<BGSBtoDB::DBTraits> {
    public:
        uint8_t unk000[0x14700];
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    };
}

extern "C" BtoDB* DAT_145a077c8;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;

        void Release() {
            T* pOld = pEntry;
            if (pOld) {
                pEntry = 0;
                DB* pDB = DAT_145a077c8;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pOld))
                    pDB->ReleaseQueue.Push(pOld);
            }
        }
    };
}

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual void Cancel();
    uint64_t unk8;
    uint32_t unk10;
    bool unk14;
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate {
public:
    BSResource::RHandleType<BtoEntry, BtoDB> NewBlocks[4];
    bool bBlockExists[4];

    virtual void Cancel();
};

// src: PC_PDB_2019 0x1407c8de0
void BGSQueuedObjectUpgrade::Cancel() {
    for (int i = 0; i < 4; ++i)
        NewBlocks[i].Release();
    unk14 = true;
}
}   // namespace f4m_1407c8de0

// @f4 0x1407c8f30
// BGSQueuedObjectDowngrade::QReady   bgsterrainupdatemanager.cpp:576
namespace f4m_1407c8f40 {
// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};

// The downgrade task holding the object.  src: RTTI (BGSQueuedObjectDowngrade)
struct QueuedObjectDowngrade {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedObjectDowngrade, virtual function slot 1)
char BGSQueuedObjectDowngrade_QReady(QueuedObjectDowngrade* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}
}   // namespace f4m_1407c8f40

// @f4 0x1407c8f60
// BGSQueuedObjectDowngrade::Perform   bgsterrainupdatemanager.cpp:582
namespace f4m_1407c8f70 {
struct Elem_1407c8f70 { char pad[0x50]; };

struct Target_1407c8f70
{
    char pad00[0x10];
    char sub10[0x20];
    Elem_1407c8f70* elems;   // 0x30
    char pad38[8];
    uint32_t flags;          // 0x40
};

struct Holder_1407c8f70
{
    char pad00[0x20];
    void* handle;            // 0x20
};

void BGSDistantObjectBlock_Attach(void* p);
void BSResource_RHandleType_op_assign_3(void* a, void* b);
void BGSTerrainNode_StartFade(void* a, uint32_t b);
void BGSTerrainNode_StartFadeRecurse(void* a, uint32_t b);

class BGSQueuedObjectDowngrade
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void BGSQueuedObjectDowngrade_Perform();

    Target_1407c8f70* target;    // 0x08
    char pad10[8];
    Holder_1407c8f70* holder;    // 0x18
};

void BGSQueuedObjectDowngrade::BGSQueuedObjectDowngrade_Perform()
{
    BGSDistantObjectBlock_Attach(holder->handle);
    BSResource_RHandleType_op_assign_3(&target->sub10, &holder);
    Target_1407c8f70* t = target;
    t->flags &= 0xfffffe9f;
    t->flags |= 0x80;
    BGSTerrainNode_StartFade(target, 0x8000);
    for (uint32_t i = 0; i < 4; ++i) {
        Elem_1407c8f70* e = target->elems;
        BGSTerrainNode_StartFadeRecurse(e ? &e[i] : 0, 0x10000);
    }
}
}   // namespace f4m_1407c8f70

// @f4 0x1407c8ff0
// BGSQueuedObjectDowngrade::Cancel   bgsterrainupdatemanager.cpp:617
namespace f4m_1407c9000 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x14];
	unsigned char u14;
	char pad15[0x3];
	Member18_Object k18;
};

unsigned __int64 BSResource_RHandleType_op_assign_4(void*, unsigned int);

void BGSQueuedObjectDowngrade_Cancel(Object* apThis)
{
	unsigned __int64 r0 = BSResource_RHandleType_op_assign_4(&apThis->k18, 0);
	unsigned __int64 v0 = r0;
	apThis->u14 = 1;
}
}   // namespace f4m_1407c9000

// @f4 0x1407c9070
// BGSQueuedObjectInitialLoad::QReady   bgsterrainupdatemanager.cpp:522
namespace f4m_1407c9080 {
// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};

// The initial-load task holding the object.  src: RTTI (BGSQueuedObjectInitialLoad)
struct QueuedObjectInitialLoad {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedObjectInitialLoad, virtual function slot 1)
char BGSQueuedObjectInitialLoad_QReady(QueuedObjectInitialLoad* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}
}   // namespace f4m_1407c9080

// @f4 0x1407c90a0
// BGSQueuedObjectInitialLoad::Perform   bgsterrainupdatemanager.cpp:546
namespace f4m_1407c90b0 {
uint64_t BSResource_RHandleType_op_assign_3(uint64_t, uint64_t);
uint64_t BGSDistantObjectBlock_Attach(uint64_t);
uint64_t BGSTerrainNode_StartFade(uint64_t, uint32_t);

void BGSQueuedObjectInitialLoad_Perform(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BSResource_RHandleType_op_assign_3((value131 + 16), arg1 + 0x18);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value261 + 0x40) = (*reinterpret_cast<const uint32_t*>(value261 + 0x40) & 0xfffffe9fu);
    *reinterpret_cast<uint32_t*>(value261 + 0x40) = (*reinterpret_cast<const uint32_t*>(value261 + 0x40) | 0x80);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value441 + 0x10);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value481 + 0x20);
    BGSDistantObjectBlock_Attach(value521);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSTerrainNode_StartFade(value611, 0x8000);
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value751 + 0x38);
    if (value791 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value791;
        for (;;) {
            const uint32_t value961 = *reinterpret_cast<const uint32_t*>(loopValue1 + 0x40);
            if ((static_cast<uint8_t>((value961 >> 5)) & 1) == 0) {
                return;
            } else {
                *reinterpret_cast<uint32_t*>(loopValue1 + 0x40) = ((value961 & 0xfffffe5fu) | 0x40);
                const uint64_t value1201 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x38);
                loopValue1 = value1201;
                if (loopValue1 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1407c90b0

// @f4 0x1407c9190
// BGSTerrainUpdateManager::RequestExistence   bgsterrainupdatemanager.cpp:23
namespace f4m_1407c91a0 {
bool BGSTerrainUpdateManager_RequestTerrainExistence(void* a, void* b, int* c);
bool BGSTerrainUpdateManager_RequestObjectExistence(void* a, void* b, int* c);

bool BGSTerrainUpdateManager_RequestExistence(void* a, void* b, int* c)
{
    int kind = *c;
    if (kind == 1)
    {
        return BGSTerrainUpdateManager_RequestTerrainExistence(a, b, c);
    }
    if (kind == 2)
    {
        return BGSTerrainUpdateManager_RequestObjectExistence(a, b, c);
    }
    return false;
}
}   // namespace f4m_1407c91a0

// @f4 0x1407c91b0
// BGSTerrainUpdateManager::ProcessUpdates   bgsterrainupdatemanager.cpp:232
namespace f4m_1407c91c0 {
struct Item_1407c91c0
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20() = 0;
};

struct Container_1407c91c0
{
    Item_1407c91c0** items;
    uint8_t unk08[8];
    BSTArrayBase base;
};

extern void* tes_f;

void TES_InitDistantTextureBlending(void* target);

void BGSTerrainUpdateManager_ProcessUpdates(Container_1407c91c0* container)
{
    bool changed = false;
    uint32_t i = 0;
    while (i < container->base.size)
    {
        Item_1407c91c0* item = container->items[i];
        if (!item->unk18())
        {
            item->unk20();
        }
        else if (item->unk08())
        {
            item->unk10();
            changed = true;
        }
        else
        {
            ++i;
            continue;
        }

        Item_1407c91c0* current = container->items[i];
        if (current != 0)
            current->unk00(1);

        uint32_t size = container->base.size;
        if (size == 1)
        {
            if (container->items != 0)
                container->base.size = 0;
        }
        else
        {
            container->base.MoveItems(container->items, i, i + 1, size - i - 1, 8);
            --container->base.size;
        }
    }

    if (changed)
        TES_InitDistantTextureBlending(tes_f);
}
}   // namespace f4m_1407c91c0

// @f4 0x1407c92c0
// BGSTerrainUpdateManager::CancelAllUpdates   bgsterrainupdatemanager.cpp:286
namespace f4m_1407c92d0 {
// An array element with a virtual release entry point.  src: reasoned name
struct Element {
    virtual void DeleteThis(int32_t freeMemory);
};

// The heap-backed array of element pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Releases every element and frees the array's block.  src: reasoned name
void ReleaseAll(ElementArray* self)
{
    for (uint32_t i = 0; i < self->base.size; ++i) {
        Element* element = ((Element**)self->allocator.data)[i];
        if (element != NULL)
            element->DeleteThis(1);
    }

    if (self->allocator.data != NULL) {
        self->allocator.Deallocate();
        self->base.size = 0;
    }
}
}   // namespace f4m_1407c92d0

// @f4 0x1407c9320
// BGSTerrainUpdateManager::RequestTerrainExistence   bgsterrainupdatemanager.cpp:36
namespace f4m_1407c9330 {
class BGSTerrainChunk;
class BGSTerrainNode;
namespace BGSBtrDB {
struct DBTraits;
}
namespace BSResource {
struct EntryBase {
  unsigned long long key;
  unsigned flags, state;
};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {};
template <class T> class EntryQueue {
  unsigned lock;
  T *head;
  T **tail;

public:
  void Push(T *apEntry) throw();
};
template <class T, unsigned Count> struct EntryBucketQueue {
  EntryQueue<T> Buckets[Count];
  volatile unsigned uiStep;
  void PushAbsolute(T *apEntry, unsigned step) {
    Buckets[step % Count].Push(apEntry);
  }
  void Push(T *apEntry, unsigned auiStepDelay) {
    PushAbsolute(apEntry, uiStep + auiStepDelay);
  }
};
typedef EntryDB<BGSBtrDB::DBTraits> BtrDB;
typedef Entry<BGSTerrainChunk *,
              EntryDBTraits<BGSBtrDB::DBTraits, BtrDB>::CArgs>
    BtrEntry;
template <> class EntryDB<BGSBtrDB::DBTraits> {
public:
  char dbHeader[0x100];
  struct Cache {
    char table[0x13600];
    EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
    void Flush();
  } cache;
  static EntryDB *Instance();
};
} // namespace BSResource
extern BSResource::BtrDB *DAT_145a40070;
inline BSResource::BtrDB *BSResource::BtrDB::Instance() {
  return DAT_145a40070;
}
namespace BSResource {
template <class T, class DB> class RHandleType {
public:
  T *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType() throw() { Release(pEntry); }
  void Take(RHandleType &other) {
    T *old = pEntry;
    if (other.pEntry != old) {
      T *incoming = other.pEntry;
      other.pEntry = 0;
      pEntry = incoming;
      Release(old);
    }
  }
  static void Release(T *entry) {
    if (entry) {
      DB *db = DB::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->cache.ReleaseQueue.Push(entry, 127);
    }
  }
};
} // namespace BSResource

typedef BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB>
    TerrainHandle;
class BGSTerrainManager {
public:
  bool bMapMode;
  class TESWorldSpace *pWorld;
  BGSTerrainNode *pRootNode;
  short sMinCellX, sMinCellY;
  unsigned iMaxLevel;
};
class BGSTerrainNode {
public:
  enum CONTENT_TYPE { Terrain = 1 };
  BGSTerrainManager *pManager;
  TerrainHandle ChunkHandle;
  void *BlockHandle, *TreeHandle, *MapChunkHandle, *MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  bool stateBit(unsigned bit) const { return ((uiNodeState >> bit) & 1) != 0; }
  unsigned level() const { return (uiNodeState >> 21) & 0x3fc; }
  void UnloadDataRecurse(CONTENT_TYPE);
  void UnloadData(CONTENT_TYPE);
};
class BGSQueuedTerrainUpdate {
public:
  virtual ~BGSQueuedTerrainUpdate();
  virtual bool QReady();
  virtual void Perform();
  virtual bool CheckValid();
  virtual void Cancel();
  virtual unsigned QUpdateType();
  BGSTerrainNode *pNode;
  unsigned contentType;
  bool canceled;
  BGSQueuedTerrainUpdate() : canceled(false) {}
};
class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
  TerrainHandle NewChunks[4];

public:
  BGSQueuedTerrainUpgrade(BGSTerrainNode *);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BGSQueuedTerrainDowngrade : public BGSQueuedTerrainUpdate {
  TerrainHandle NewChunk;

public:
  BGSQueuedTerrainDowngrade(BGSTerrainNode *);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
  TerrainHandle NewChunk;
  BGSQueuedTerrainInitialLoad(BGSTerrainNode *node) {
    contentType = 1;
    pNode = node;
  }
  virtual ~BGSQueuedTerrainInitialLoad();
  virtual bool QReady();
  virtual void Perform();
  virtual bool CheckValid();
  virtual void Cancel();
  virtual unsigned QUpdateType();
};
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
  T operator[](unsigned i) const {
    return static_cast<const T *>(this->data)[i];
  }
  template <class U> unsigned Add(U item);
};
extern bool BGSTerrainManager_bLoadScreen;
extern void
BSResource_EntryBucketQueue_Process(BSResource::EntryBucketQueue<BSResource::BtrEntry, 128> *,
              BSResource::BtrDB::Cache **);
inline void BSResource::BtrDB::Cache::Flush() {
  Cache *context = this;
  for (unsigned i = 0; i < 128; ++i)
    BSResource_EntryBucketQueue_Process(&ReleaseQueue, &context);
}
extern int BGSBtrDB_Request(TerrainHandle &, BGSTerrainNode *, int, short, short);
class BGSTerrainUpdateManager {
  BSTArray<BGSQueuedTerrainUpdate *> PendingUpdates;
  bool RequestTerrainExistence(BGSTerrainNode *) throw();
};
// src: PC_PDB_2019 0x1407c9330
bool BGSTerrainUpdateManager::RequestTerrainExistence(
    BGSTerrainNode *apNode) throw() {
  bool result = true;
  for (unsigned i = 0; i < PendingUpdates.size; ++i) {
    BGSQueuedTerrainUpdate *update = PendingUpdates[i];
    if (update->contentType == 1) {
      if (update->QUpdateType() == 0 || update->QUpdateType() == 3) {
        if (update->pNode == apNode->pParent || update->pNode == apNode)
          return true;
      } else if (update->pNode == apNode)
        return true;
    }
  }
  if (BGSTerrainManager_bLoadScreen) {
    apNode->UnloadDataRecurse(BGSTerrainNode::Terrain);
    for (BGSTerrainNode *node = apNode->pParent;
         node && node->level() <= apNode->pManager->iMaxLevel;
         node = node->pParent)
      node->UnloadData(BGSTerrainNode::Terrain);
    DAT_145a40070->cache.Flush();
  }
  BGSTerrainNode *parent = apNode->pParent;
  if (parent && !parent->stateBit(2)) {
    while (parent) {
      if (parent->ChunkHandle.pEntry) {
        unsigned state = parent->ChunkHandle.pEntry->state & 0x70000000;
        if (state == 0x30000000 || state == 0x40000000)
          break;
      }
      parent = parent->pParent;
    }
  }
  if (apNode->stateBit(1)) {
    if (parent) {
      PendingUpdates.Add(new BGSQueuedTerrainUpgrade(parent));
    } else {
      TerrainHandle newChunk;
      if (BGSBtrDB_Request(newChunk, apNode, apNode->level(), apNode->sBaseCellX,
                        apNode->sBaseCellY) != 1) {
        BGSQueuedTerrainInitialLoad *update =
            new BGSQueuedTerrainInitialLoad(apNode);
        if (update->CheckValid()) {
          update->NewChunk.Take(newChunk);
          PendingUpdates.Add(update);
        } else {
          delete update;
          result = false;
        }
      } else
        result = false;
    }
  }
  if (apNode->stateBit(3))
    PendingUpdates.Add(new BGSQueuedTerrainDowngrade(apNode));
  return result;
}
}   // namespace f4m_1407c9330

// @f4 0x1407c99c0
// BGSTerrainUpdateManager::CheckForRedundantUpdates   bgsterrainupdatemanager.cpp:296
namespace f4m_1407c99d0 {
struct Entry_1407c99d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();
    uint64_t field08;
    uint32_t field10;
};

struct List_1407c99d0 {
    Entry_1407c99d0** items;
    uint64_t field08;
    uint32_t count;
};

struct Target_1407c99d0 {
    uint8_t field00[0x38];
    void* unk38;
};

bool BGSTerrainUpdateManager_CheckForRedundantUpdates(List_1407c99d0* list, Target_1407c99d0* target, uint32_t* type)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        Entry_1407c99d0* entry = list->items[i];
        if (entry->field10 != *type)
            continue;
        if (entry->unk28() != 0 && entry->unk28() != 3) {
            if (entry->field08 == (uint64_t)target)
                return true;
        } else {
            uint64_t v = entry->field08;
            if (v == (uint64_t)target->unk38 || v == (uint64_t)target)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1407c99d0

// @f4 0x1407c9ac0
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Add<BGSQueuedObjectDowngrade *>   bstarray.inl:629
namespace f4m_1407c9ad0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9ad0

// @f4 0x1407c9b20
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Add<BGSQueuedObjectInitialLoad *>   bstarray.inl:629
namespace f4m_1407c9b30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9b30 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(PointerArray_1407c9b30* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9b30

// @f4 0x1407c9b80
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Add<BGSQueuedObjectUpgrade *>   bstarray.inl:629
namespace f4m_1407c9b90 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9b90 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray_1407c9b90* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9b90

// @f4 0x1407c9be0
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Add<BGSQueuedTerrainDowngrade *>   bstarray.inl:629
namespace f4m_1407c9bf0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9bf0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_4(PointerArray_1407c9bf0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9bf0

// @f4 0x1407c9c40
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Add<BGSQueuedTerrainInitialLoad *>   bstarray.inl:629
namespace f4m_1407c9c50 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9c50 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_5(PointerArray_1407c9c50* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9c50

// @f4 0x1407c9ca0
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Add<BGSQueuedTerrainUpgrade *>   bstarray.inl:629
namespace f4m_1407c9cb0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9cb0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_6(PointerArray_1407c9cb0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9cb0

// @f4 0x1407c9e20
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,128>::Process<<lambda_54adc901c76d3bdc99   bsresourceentryqueue.h:275
namespace f4m_1407c9e30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->context, node, index);
    }
}
}   // namespace f4m_1407c9e30

// @f4 0x1407c9f30
// BGSQueuedObjectDowngrade::~BGSQueuedObjectDowngrade
namespace f4m_1407c9f40 {
// src: PC_PDB_2019 0x1407c9f40
//
// Destructor for the geometry entry database: if a live entry is attached and the release
// action accepts it, push it onto the tail of the release queue. The queue buckets are 24
// bytes each and the live count follows the 128-bucket array; the bucket is chosen from the
// count, so releases cycle through the ring.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void *apBucket, Entry *apEntry);

extern "C" void *DAT_145a077c8;
extern "C" char  DAT_142d01de8;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14700];
    EntryBucketQueue ReleaseQueue;      // +0x14700
};

struct EntryDB
{
    void  *m_pVTable;                   // +0x00
    char   m_pad08[0x10];
    Entry *m_pEntry;                    // +0x18

    ~EntryDB();
};

EntryDB::~EntryDB()
{
    Entry *entry = m_pEntry;

    if (entry)
    {
        EntryDBBase *db = (EntryDBBase *)DAT_145a077c8;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 127;

            Bucket *bucket = &queue.m_Buckets[a[0] & 127];
            BSResource_EntryQueue_Push_2(bucket, entry);
        }
    }

    m_pVTable = &DAT_142d01de8;
}
}   // namespace f4m_1407c9f40

// @f4 0x1407c9fb0
// BGSQueuedObjectInitialLoad::~BGSQueuedObjectInitialLoad
namespace f4m_1407c9fc0 {
// src: PC_PDB_2019 0x1407c9fc0
//
// Destructor for a geometry entry database instance: if a live entry is attached and the
// release action accepts it, push it onto the tail of the release queue. Buckets are 24
// bytes each and the live count follows the 128-bucket array, so the bucket is chosen from
// the count and releases cycle through the ring.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void *apBucket, Entry *apEntry);

extern "C" void *DAT_145a077c8;
extern "C" char  DAT_142d01de8;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14700];
    EntryBucketQueue ReleaseQueue;      // +0x14700
};

struct EntryDB_A
{
    void  *m_pVTable;                   // +0x00
    char   m_pad08[0x10];
    Entry *m_pEntry;                    // +0x18

    ~EntryDB_A();
};

EntryDB_A::~EntryDB_A()
{
    Entry *entry = m_pEntry;

    if (entry)
    {
        EntryDBBase *db = (EntryDBBase *)DAT_145a077c8;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 127;

            Bucket *bucket = &queue.m_Buckets[a[0] & 127];
            BSResource_EntryQueue_Push_2(bucket, entry);
        }
    }

    m_pVTable = &DAT_142d01de8;
}
}   // namespace f4m_1407c9fc0

// @f4 0x1407ca030
// BGSQueuedObjectUpgrade::~BGSQueuedObjectUpgrade
namespace f4m_1407ca040 {
struct TerrainResource;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TerrainResource* resource);

struct ReleaseQueue
{
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;

    void BSResource_EntryQueue_Push_2(TerrainResource* resource);
};

struct ReleaseQueues
{
    ReleaseQueue queues[128];
    uint32_t frame;
};

struct TerrainManager
{
    ReleaseQueues& GetReleaseQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x14700); }
};

extern TerrainManager* DAT_145a077c8;
extern const void* DAT_142d01de8[];

struct QueuedTerrainUpdate
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    TerrainResource* resources[4];

    void BGSQueuedObjectUpgrade_dtor();
};

// Releases the four held resources (last first), then restores the base vtable.
void QueuedTerrainUpdate::BGSQueuedObjectUpgrade_dtor()
{
    TerrainResource** slot = resources + 4;
    int remaining = 3;
    do
    {
        --slot;
        TerrainResource* resource = *slot;
        if (resource)
        {
            TerrainManager* manager = DAT_145a077c8;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
            {
                // Defer the release to the previous frame's queue.
                ReleaseQueues& release = manager->GetReleaseQueues();
                uint32_t previous = release.frame + 127;
                const uint32_t* index = &previous;
                release.queues[*index & 127].BSResource_EntryQueue_Push_2(resource);
            }
        }
    } while (--remaining >= 0);
    vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca040

// @f4 0x1407ca0d0
// BGSQueuedTerrainDowngrade::~BGSQueuedTerrainDowngrade
namespace f4m_1407ca0e0 {
// src: PC_PDB_2019 0x1407ca0e0
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void* DAT_145a40070;
extern "C" uint8_t DAT_142d01de8[];
struct Mgr {
    uint8_t pad[0x14300];
    volatile uint32_t count;
};
struct Obj { void* vtable; uint8_t pad[0x10]; void* entry; };
void BGSQueuedTerrainDowngrade_dtor(Obj* self)
{
    void* e = self->entry;
    if (e) {
        Mgr* m = (Mgr*)DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(e)) {
            uint32_t idx = m->count + 0x7f;
            idx &= 0x7f;
            uint64_t k = (uint64_t)idx;
            void* queue = (uint8_t*)m + (k + 0x26e0 + k * 2) * 8;
            BSResource_EntryQueue_Push(queue, e);
        }
    }
    self->vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca0e0

// @f4 0x1407ca150
// BGSQueuedTerrainInitialLoad::~BGSQueuedTerrainInitialLoad
namespace f4m_1407ca160 {
// src: PC_PDB_2019 0x1407ca160
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void* DAT_145a40070;
extern "C" uint8_t DAT_142d01de8[];
struct Mgr {
    uint8_t pad[0x14300];
    volatile uint32_t count;
};
struct Obj { void* vtable; uint8_t pad[0x10]; void* entry; };
void BGSQueuedTerrainInitialLoad_dtor(Obj* self)
{
    void* e = self->entry;
    if (e) {
        Mgr* m = (Mgr*)DAT_145a40070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(e)) {
            uint32_t idx = m->count + 0x7f;
            idx &= 0x7f;
            uint64_t k = (uint64_t)idx;
            void* queue = (uint8_t*)m + (k + 0x26e0 + k * 2) * 8;
            BSResource_EntryQueue_Push(queue, e);
        }
    }
    self->vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca160

// @f4 0x1407ca1e0
// BGSQueuedTerrainUpgrade::~BGSQueuedTerrainUpgrade
namespace f4m_1407ca1f0 {
class BGSTerrainChunk;
class BGSTerrainNode;

namespace BGSBtrDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* unk00;
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        void* unk00;
        void* unk08;
        void* unk10;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        // Entries released this frame are queued for deferred cleanup in a 128-slot ring.
        struct ReleaseQueues
        {
            EntryQueue<EntryType> queues[128];
            uint32_t frame;
        };

        ReleaseQueues& GetReleaseQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x13700); }
    };

}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource
{
    template <class E, class DB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            E* entry = pEntry;
            if (entry)
            {
                DB* db = DAT_145a40070;
                if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                {
                    typename DB::ReleaseQueues& release = db->GetReleaseQueues();
                    uint32_t previous = release.frame + 127;
                    const uint32_t* index = &previous;
                    release.queues[*index & 127].Push(entry);
                }
            }
        }

        E* pEntry;
    };
}

typedef BSResource::EntryDB<BGSBtrDB::DBTraits> BtrEntryDB;

extern const void* DAT_142d01de8[];

class BGSQueuedTerrainUpgrade
{
public:
    void BGSQueuedTerrainUpgrade_dtor();

    const void* const* vtable;
    BGSTerrainNode* pNode;
    uint32_t uiState;
    bool bDone;
    BSResource::RHandleType<BtrEntryDB::EntryType, BtrEntryDB> NewChunks[4];
};

// Destroys the chunk handles in reverse order, then falls back to the base class vtable.
void BGSQueuedTerrainUpgrade::BGSQueuedTerrainUpgrade_dtor()
{
    BSResource::RHandleType<BtrEntryDB::EntryType, BtrEntryDB>* handle = NewChunks + 4;
    int remaining = 3;
    do
    {
        --handle;
        handle->~RHandleType();
    } while (--remaining >= 0);
    vtable = DAT_142d01de8;
}
}   // namespace f4m_1407ca1f0

// @f4 0x1407ca280
// BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtoDB::DBTraits>   bsresourceentrydb.h:363
namespace f4m_1407ca290 {
// addr: 0x1407ca290
// src: PC_PDB_2019 0x1407ca290
// src: public symbol name, PC_PDB_2019 0x1407ca290

// BSResource::EntryBase
struct EntryBase_1407ca290;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1407ca290* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1407ca290
{
    EntryBase_1407ca290* pHead;
    EntryBase_1407ca290* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_2(EntryBase_1407ca290* apEntry) throw();
};

// BSResource::EntryDB for distant object blocks
struct EntryDB_1407ca290
{
    uint8_t pad00000[0x14700];
    EntryQueue_1407ca290 queues[128];
    uint32_t uiQueueIndex;
};

extern EntryDB_1407ca290* DAT_145a077c8;

// BSResource::RHandleType
struct RHandle_1407ca290
{
    EntryBase_1407ca290* pEntry;

    // operator=
    RHandle_1407ca290* BSResource_RHandleType_op_assign_3(RHandle_1407ca290* apRhs);
};

RHandle_1407ca290* RHandle_1407ca290::BSResource_RHandleType_op_assign_3(RHandle_1407ca290* apRhs)
{
    EntryBase_1407ca290* pNew = apRhs->pEntry;
    EntryBase_1407ca290* pOld = pEntry;
    if (pNew != pOld)
    {
        apRhs->pEntry = 0;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB_1407ca290* pDB = DAT_145a077c8;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 127;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~127u);
                ((EntryQueue_1407ca290*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_2(pOld);
            }
        }
    }
    return this;
}
}   // namespace f4m_1407ca290

// @f4 0x1407ca310
// BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,BSResource::EntryDB<BGSBtrDB::DBTraits> >::op   bsresourceentrydb.h:363
namespace f4m_1407ca320 {
// src: PC_PDB_2019 0x1407ca320

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4960];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>::operator=(const RHandleType& arRhs) {
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> EntryT;
    EntryT* rhs = arRhs.pEntry;
    EntryT* old = pEntry;
    if (rhs != old) {
        arRhs.pEntry = nullptr;
        pEntry = rhs;
        if (old) {
            EntryDB<BGSBtrDB::DBTraits>* db = DAT_145a40070;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_1407ca320

// @f4 0x1407ca3b0
// BGSQueuedObjectDowngrade::`scalar deleting destructor'
namespace f4m_1407ca3c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSQueuedObjectDowngrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedObjectDowngrade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSQueuedObjectDowngrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca3c0

// @f4 0x1407ca410
// BGSQueuedObjectInitialLoad::`scalar deleting destructor'
namespace f4m_1407ca420 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSQueuedObjectInitialLoad_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedObjectInitialLoad_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSQueuedObjectInitialLoad_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca420

// @f4 0x1407ca470
// BGSQueuedObjectUpgrade::`scalar deleting destructor'
namespace f4m_1407ca480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSQueuedObjectUpgrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedObjectUpgrade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSQueuedObjectUpgrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca480

// @f4 0x1407ca4d0
// BGSQueuedTerrainDowngrade::`scalar deleting destructor'
namespace f4m_1407ca4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSQueuedTerrainDowngrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedTerrainDowngrade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSQueuedTerrainDowngrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca4e0

// @f4 0x1407ca530
// BGSQueuedTerrainInitialLoad::`scalar deleting destructor'
namespace f4m_1407ca540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSQueuedTerrainInitialLoad_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedTerrainInitialLoad_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSQueuedTerrainInitialLoad_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca540

// @f4 0x1407ca590
// BGSQueuedTerrainUpdate::`scalar deleting destructor'
namespace f4m_1407ca5a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d01de8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSQueuedTerrainUpdate_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d01de8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407ca5a0

// @f4 0x1407ca5e0
// BGSQueuedTerrainUpgrade::`scalar deleting destructor'
namespace f4m_1407ca5f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSQueuedTerrainUpgrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedTerrainUpgrade_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSQueuedTerrainUpgrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407ca5f0

// @f4 0x1407ca640
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407ca650 {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQueuedTerrainUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSQueuedTerrainUpdate*));
}
}   // namespace f4m_1407ca650

// @f4 0x1407ca680
// BGSQueuedObjectInitialLoad::Cancel   bgsterrainupdatemanager.h:148
namespace f4m_1407ca690 {
void BSResource_RHandleType_op_assign_4(unsigned __int64, unsigned int);

void BGSQueuedObjectInitialLoad_Cancel(unsigned __int64 auiArg0)
{
	BSResource_RHandleType_op_assign_4(auiArg0 + 0x18, 0);
}
}   // namespace f4m_1407ca690

// @f4 0x1407ca690
// BGSQueuedTerrainInitialLoad::Cancel   bgsterrainupdatemanager.h:101
namespace f4m_1407ca6a0 {
void BSResource_RHandleType_op_assign_2(unsigned __int64, unsigned int);

void BGSQueuedTerrainInitialLoad_Cancel(unsigned __int64 auiArg0)
{
	BSResource_RHandleType_op_assign_2(auiArg0 + 0x18, 0);
}
}   // namespace f4m_1407ca6a0

// @f4 0x1407ca6a0
// BGSQueuedObjectDowngrade::CheckValid   bgsterrainupdatemanager.h:131
namespace f4m_1407ca6b0 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x4];
	unsigned char u14;
};

struct Type1_8
{
	char pad00[0x40];
	unsigned int u40;
};



unsigned char BGSQueuedObjectDowngrade_CheckValid(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (((unsigned char)(apThis->p8->u40 >> 6) & 1))
	{
	if (!apThis->u14)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1407ca6b0

// @f4 0x1407ca6c0
// BGSQueuedObjectInitialLoad::CheckValid   bgsterrainupdatemanager.h:147
namespace f4m_1407ca6d0 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
protected:
    BGSTerrainNode* node;
    unsigned int contentType;
    bool cancelled;
};

class BGSQueuedObjectInitialLoad : public BGSQueuedTerrainUpdate {
public:
    virtual bool CheckValid();
private:
    ObjectHandle request;
};

// src: PC_PDB_2019 0x1407ca6d0
bool BGSQueuedObjectInitialLoad::CheckValid() {
    if (node->parent && node->parent->HasState(BGSTerrainNode::ObjectsAttached))
        return false;
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->GetChild(i);
        if (child && !child->HasState(BGSTerrainNode::ObjectsUnloaded) && !child->HasState(BGSTerrainNode::ObjectsMapOnly))
            return false;
    }
    return true;
}
}   // namespace f4m_1407ca6d0

// @f4 0x1407ca720
// BGSQueuedObjectUpgrade::CheckValid   bgsterrainupdatemanager.h:115
namespace f4m_1407ca730 {
// Stand-in for the per-block record held by the update manager.
struct QueuedBlock {
    uint8_t reserved[0x40];
    unsigned int unused0_4 : 5;
    unsigned int bNear : 1;
    unsigned int unused6_7 : 2;
    unsigned int bFar : 1;
    unsigned int unused9_31 : 23;
    uint8_t reserved2[0xc];
};

// Stand-in for the manager reached through the queued upgrade.
struct TerrainUpdateManager {
    uint8_t reserved0[0x30];
    QueuedBlock* blocks;
    uint8_t reserved1[8];
    unsigned int unused0_6 : 7;
    unsigned int bReady : 1;
    unsigned int unused8_31 : 24;
};

class BGSQueuedObjectUpgrade {
public:
    virtual bool CheckValid();

private:
    TerrainUpdateManager* manager;
    uint8_t reserved[4];
    bool bInvalid;
};

// src: PC_PDB_2019 0x1407ca730
bool BGSQueuedObjectUpgrade::CheckValid() {
    TerrainUpdateManager* mgr = manager;
    bool ready = mgr->bReady;
    if (ready) {
        QueuedBlock* blocks = mgr->blocks;
        for (uint32_t i = 0; i < 4; ++i) {
            QueuedBlock* block = blocks ? (blocks + i) : nullptr;
            bool near = block->bNear;
            bool far = block->bFar;
            if (!(near || far)) {
                return false;
            }
        }

        if (!bInvalid) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1407ca730

// @f4 0x1407ca780
// BGSQueuedTerrainDowngrade::CheckValid   bgsterrainupdatemanager.h:84
namespace f4m_1407ca790 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x4];
	unsigned char u14;
};

struct Type1_8
{
	char pad00[0x40];
	unsigned int u40;
};



unsigned char BGSQueuedTerrainDowngrade_CheckValid(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (((unsigned char)(apThis->p8->u40 >> 3) & 1))
	{
	if (!apThis->u14)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1407ca790

// @f4 0x1407ca7a0
// BGSQueuedTerrainInitialLoad::CheckValid   bgsterrainupdatemanager.h:100
namespace f4m_1407ca7b0 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
protected:
    BGSTerrainNode* node;
    unsigned int contentType;
    bool cancelled;
};

class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
    virtual bool CheckValid();
private:
    TerrainHandle request;
};

// src: PC_PDB_2019 0x1407ca7b0
bool BGSQueuedTerrainInitialLoad::CheckValid() {
    if (node->parent->HasState(BGSTerrainNode::TerrainAttached))
        return false;
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->GetChild(i);
        if (child && !child->HasState(BGSTerrainNode::TerrainUnloaded))
            return false;
    }
    return true;
}
}   // namespace f4m_1407ca7b0

// @f4 0x1407ca7f0
// BGSQueuedTerrainUpgrade::CheckValid   bgsterrainupdatemanager.h:69
namespace f4m_1407ca800 {
struct CellNode
{
    std::aligned_storage<0x30, 8>::type nodeData;
    CellNode* children;
    CellNode* parent;
    uint32_t flags;
    uint32_t childCount;
    void* payload;

    bool HasChildren() const { return (flags >> 2) & 1; }
    bool IsReady() const { return (flags >> 1) & 1; }
};

struct CellQuery
{
    void* context;
    const CellNode* node;
    uint32_t queryId;
    bool cancelled;
};

bool BGSQueuedTerrainUpgrade_CheckValid(const CellQuery* query)
{
    const CellNode* node = query->node;
    const CellNode* children;
    if (!node->HasChildren())
    {
        goto notReady;
    }

    children = node->children;
    for (uint32_t index = 0; index < 4; ++index)
    {
        const CellNode* child = children ? children + index : 0;
        if (!child->IsReady())
        {
            goto notReady;
        }
    }

    if (!query->cancelled)
    {
        return true;
    }

notReady:
    return false;
}
}   // namespace f4m_1407ca800

// @f4 0x1407ca840
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407ca850 {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSQueuedTerrainUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSQueuedTerrainUpdate*));
}
}   // namespace f4m_1407ca850

// @f4 0x1407ca8c0
// BGSQueuedObjectDowngrade::QUpdateType   bgsterrainupdatemanager.h:133
namespace f4m_1407ca8d0 {
// src: RTTI .?AVBGSQueuedObjectDowngrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectDowngrade {
public:
    virtual uint32_t BGSQueuedObjectDowngrade_QUpdateType();  // vtable slot 5
};

// Returns the constant 4 for this class.
uint32_t BGSQueuedObjectDowngrade::BGSQueuedObjectDowngrade_QUpdateType()
{
    return 4;
}
}   // namespace f4m_1407ca8d0

// @f4 0x1407ca8d0
// BGSQueuedObjectInitialLoad::QUpdateType   bgsterrainupdatemanager.h:149
namespace f4m_1407ca8e0 {
// src: RTTI .?AVBGSQueuedObjectInitialLoad@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectInitialLoad {
public:
    virtual uint32_t BGSQueuedObjectInitialLoad_QUpdateType();  // vtable slot 5
};

// Returns the constant 5 for this class.
uint32_t BGSQueuedObjectInitialLoad::BGSQueuedObjectInitialLoad_QUpdateType()
{
    return 5;
}
}   // namespace f4m_1407ca8e0

// @f4 0x1407ca8e0
// BGSQueuedObjectUpgrade::QUpdateType   bgsterrainupdatemanager.h:117
namespace f4m_1407ca8f0 {
// src: RTTI .?AVBGSQueuedObjectUpgrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectUpgrade {
public:
    virtual uint32_t BGSQueuedObjectUpgrade_QUpdateType();  // vtable slot 5
};

// Returns the constant 3 for this class.
uint32_t BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade_QUpdateType()
{
    return 3;
}
}   // namespace f4m_1407ca8f0

// @f4 0x1407ca8f0
// BGSQueuedTerrainDowngrade::QUpdateType   bgsterrainupdatemanager.h:86
namespace f4m_1407ca900 {
// src: RTTI .?AVBGSQueuedTerrainDowngrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedTerrainDowngrade {
public:
    virtual uint32_t BGSQueuedTerrainDowngrade_QUpdateType();  // vtable slot 5
};

// Returns the constant 1 for this class.
uint32_t BGSQueuedTerrainDowngrade::BGSQueuedTerrainDowngrade_QUpdateType()
{
    return 1;
}
}   // namespace f4m_1407ca900

// @f4 0x1407ca900
// BGSQueuedTerrainInitialLoad::QUpdateType   bgsterrainupdatemanager.h:102
namespace f4m_1407ca910 {
// src: RTTI .?AVBGSQueuedTerrainInitialLoad@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedTerrainInitialLoad {
public:
    virtual uint32_t BGSQueuedTerrainInitialLoad_QUpdateType();  // vtable slot 5
};

// Returns the constant 2 for this class.
uint32_t BGSQueuedTerrainInitialLoad::BGSQueuedTerrainInitialLoad_QUpdateType()
{
    return 2;
}
}   // namespace f4m_1407ca910

// @f4 0x1407ca910
// BGSQueuedTerrainUpgrade::QUpdateType   bgsterrainupdatemanager.h:71
namespace f4m_1407ca920 {
class BGSQueuedTerrainUpgrade;

int BGSQueuedTerrainUpgrade_QUpdateType(const BGSQueuedTerrainUpgrade*)
{
    return 0;
}
}   // namespace f4m_1407ca920

// @f4 0x1407ca920
// BSTArray<BGSQueuedTerrainUpdate *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1407ca930 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407ca930
