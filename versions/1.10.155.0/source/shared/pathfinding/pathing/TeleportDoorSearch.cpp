#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <cstdint>

// @f4 0x14077c890
// TeleportDoorSearch::TeleportDoorSearch   teleportdoorsearch.cpp:32
namespace f4m_14077c8a0 {
struct Member170
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x168];
	Member170 k170;
};
void AStarSearch_ctor(Object* apThis);
extern void* DAT_142d00050[];
void BSPathingLocation_ctor(void* apThis);

Object* TeleportDoorSearch_ctor(Object* apThis)
{
	AStarSearch_ctor(apThis);
	apThis->pVtable = DAT_142d00050;
	BSPathingLocation_ctor(&apThis->k170);
	return apThis;
}
}   // namespace f4m_14077c8a0

// @f4 0x14077c8d0
// TeleportDoorSearch::~TeleportDoorSearch   teleportdoorsearch.cpp:37
namespace f4m_14077c8e0 {
struct Member170
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x168];
	Member170 k170;
};
extern void* DAT_142d00050[];
void BSPathingLocation_dtor(void* apThis);
void AStarSearch_dtor(Object* apThis);

void TeleportDoorSearch_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d00050;
	BSPathingLocation_dtor(&apThis->k170);
	AStarSearch_dtor(apThis);
}
}   // namespace f4m_14077c8e0

// @f4 0x14077c910
// TeleportDoorSearch::BuildNodePath   teleportdoorsearch.cpp:56
namespace f4m_14077c920 {
// src: PC_PDB_2019 0x14077c920
// bool TeleportDoorSearch::BuildNodePath(const BSPathingLocation& arStartLocation,
//     const BSPathingLocation& arGoalLocation, TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions,
//     float afMaxDist, BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition)
// Seeds the A* search with the parent space (worldspace or interior cell) of the start location and runs it.

class TESWorldSpace;
class TESObjectCELL;

class PathingCell {
public:
    TESWorldSpace* PathingCell_GetWorldSpace() const;  // GetWorldSpace
    TESObjectCELL* PathingCell_GetCell() const;  // GetCell
};

class BSPathingLocation {
public:
    PathingCell* const& BSPathingLocation_GetCell() const;                       // GetCell
    BSPathingLocation& BSPathingLocation_op_assign(const BSPathingLocation& other);  // operator=

    NiPoint3 Location;          // 00
    uint8_t unknown0c[0x24];    // 0c
};

struct ParentSpaceNode {
    bool bIsWorld;              // 00
    TESWorldSpace* pWorld;      // 08
    TESObjectCELL* pCell;       // 10
};

struct ParentSpaceArray {
    uint8_t unknown00[0x18];
};

class TeleportPath {
public:
    ParentSpaceArray Spaces;    // 00
    ParentSpaceArray Doors;     // 18
    NiPoint3 Start;             // 30
    NiPoint3 End;               // 3c
    bool bWorldMapOnly;         // 48
};

class BSPathingLockData;

enum TELEPORT_DOOR_PATH_RESTRICTION {
    kRestrictionNone = 0,
    kRestrictionInteriorOnly = 2,
    kRestrictionStartOnly = 3
};

enum DOOR_LOCK_DISPOSITION {
    kDispositionDefault = 0
};

class TeleportDoorSearch {
public:
    void AStarSearch_AddStartNode(uint64_t key, ParentSpaceNode* node, float costSoFar, float heuristic);  // AddStartNode
    bool AStarSearch_Search(TeleportPath* path, ParentSpaceArray* doors, bool simplify);            // Search
    bool TeleportDoorSearch_BuildNodePath(const BSPathingLocation& arStartLocation, const BSPathingLocation& arGoalLocation,
        TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
        BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition);

    uint8_t searchBase[0x158];                        // 000: AStarSearch<ParentSpaceNode, TeleportLink, 1>
    ParentSpaceNode StartNode;                        // 158
    BSPathingLocation StartLocation;                  // 170
    ParentSpaceNode GoalNode;                         // 1a0
    TELEPORT_DOOR_PATH_RESTRICTION Restrictions;      // 1b8
    float fMaxDist;                                   // 1bc
    BSPathingLockData* pLockData;                     // 1c0
    DOOR_LOCK_DISPOSITION DoorLockDisposition;        // 1c8
};

bool TeleportDoorSearch::TeleportDoorSearch_BuildNodePath(const BSPathingLocation& arStartLocation, const BSPathingLocation& arGoalLocation,
    TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
    BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition) {
    if (!arStartLocation.BSPathingLocation_GetCell() || !arGoalLocation.BSPathingLocation_GetCell()) {
        return false;
    }
    StartLocation.BSPathingLocation_op_assign(arStartLocation);

    uint32_t startKey;
    if (arStartLocation.BSPathingLocation_GetCell()->PathingCell_GetWorldSpace()) {
        StartNode.pWorld = arStartLocation.BSPathingLocation_GetCell()->PathingCell_GetWorldSpace();
        StartNode.bIsWorld = true;
        StartNode.pCell = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pWorld));
    } else if (arStartLocation.BSPathingLocation_GetCell()->PathingCell_GetCell()) {
        StartNode.pCell = arStartLocation.BSPathingLocation_GetCell()->PathingCell_GetCell();
        StartNode.bIsWorld = false;
        StartNode.pWorld = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pCell));
    } else {
        return false;
    }
    if (startKey == 0xffffffff) {
        return false;
    }

    Restrictions = aRestrictions;
    if (!StartNode.pCell && aRestrictions == kRestrictionInteriorOnly) {
        return false;
    }
    fMaxDist = afMaxDist;
    DoorLockDisposition = aDisposition;
    if (Restrictions != kRestrictionStartOnly) {
        if (arGoalLocation.BSPathingLocation_GetCell()->PathingCell_GetWorldSpace()) {
            GoalNode.pWorld = arGoalLocation.BSPathingLocation_GetCell()->PathingCell_GetWorldSpace();
            GoalNode.bIsWorld = true;
            GoalNode.pCell = 0;
        } else if (arGoalLocation.BSPathingLocation_GetCell()->PathingCell_GetCell()) {
            GoalNode.pCell = arGoalLocation.BSPathingLocation_GetCell()->PathingCell_GetCell();
            GoalNode.bIsWorld = false;
            GoalNode.pWorld = 0;
        }
    }

    pLockData = apLockData;
    apRetPath->Start = arStartLocation.Location;
    apRetPath->End = arGoalLocation.Location;
    AStarSearch_AddStartNode(startKey, &StartNode, 0.0f, 1.0f);
    return AStarSearch_Search(apRetPath, &apRetPath->Doors, true);
}
}   // namespace f4m_14077c920

// @f4 0x14077d080
// TeleportDoorSearch::IsGoalNode   teleportdoorsearch.cpp:281
namespace f4m_14077d090 {
// addr: 0x14077d090
// src: PC_PDB_2019 0x14077d090
// src: reasoned

struct WORLD_MAP_DATA_14077d090 {
    int iUsableWidth;
    int iUsableHeight;
};

// TESWorldSpace::GetWorldMapData
extern "C" WORLD_MAP_DATA_14077d090* TESWorldSpace_GetWorldMapData(void* apWorldSpace);

struct ParentSpaceNode_14077d090 {
    bool bInterior;
    void* pSpace;
    void* pCell;
};

struct SearchNode_14077d090 {
    void* pVtbl;
    ParentSpaceNode_14077d090 Space;
};

struct TeleportDoorSearch_14077d090 {
    char pad0[0x1a0];
    ParentSpaceNode_14077d090 GoalNode;
    int eRestriction;
};

bool TeleportDoorSearch_IsGoalNode(TeleportDoorSearch_14077d090* self, const SearchNode_14077d090* apNode) {
    if (self->eRestriction == 3) {
        WORLD_MAP_DATA_14077d090* pMap = apNode->Space.pSpace ? TESWorldSpace_GetWorldMapData(apNode->Space.pSpace) : 0;
        if (!apNode->Space.bInterior || !pMap || !pMap->iUsableWidth || !pMap->iUsableHeight) {
            return false;
        }
    } else if (apNode->Space.bInterior != self->GoalNode.bInterior || apNode->Space.pCell != self->GoalNode.pCell || apNode->Space.pSpace != self->GoalNode.pSpace) {
        return false;
    }
    return true;
}
}   // namespace f4m_14077d090

// @f4 0x14077d1f0
// <lambda_befa13b228b52136bdc7fce816ae045c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14077d200 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_befa13b2_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077d200

// @f4 0x14077d270
// <lambda_00050e13cf1300e552f963983b3f35af>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14077d280 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_00050e13_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077d280

// @f4 0x14077d300
// <lambda_dcfaddf6d7f9ba09c982f83f4b074bfe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14077d310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dcfaddf6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14077d310

// @f4 0x14077d320
// <lambda_dcfaddf6d7f9ba09c982f83f4b074bfe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14077d330 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_dcfaddf6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14077d330

// @f4 0x14077d3b0
// <lambda_2db1b179d2c6ca931ba56d443eb9334c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14077d3c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2db1b179_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077d3c0

// @f4 0x14077d400
// <lambda_2db1b179d2c6ca931ba56d443eb9334c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14077d410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2db1b179(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077d410

// @f4 0x14077d480
// BSPathfindingTemporary<PathingDoor>::BSPathfindingTemporary<PathingDoor><unsigned int>   bspathfind.h:88
namespace f4m_14077d490 {
extern "C" void PathingDoor_ctor(void* self, uint32_t val);
extern "C" void* DAT_142d00078;

struct BSPathfindingTemporary_14077d490 {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary_14077d490* BSPathfindingTemporary_ctor(BSPathfindingTemporary_14077d490* self, uint32_t* val_ptr)
{
    PathingDoor_ctor(self, *val_ptr);
    self->vtable = &DAT_142d00078;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace f4m_14077d490

// @f4 0x14077d4d0
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::Allocate<ParentSpaceNode>   bstobjectarena.h:169
namespace f4m_14077d4e0 {
// Fixed-size block pool handing out 0x58-byte list nodes.
struct NodeBlockPool;
void* BSTObjectArena_Reserve(NodeBlockPool* pool);

struct NodeKey
{
    void* first;
    void* second;
    void* third;
};

struct NodeLinks
{
    NodeLinks() {}
    void* parent;
    void* sibling;
    void* child;
};

struct PooledListNode
{
    PooledListNode(const NodeKey& k) : next(0), key(k), cost(0), estimate(0), owner(0), data(0) {}

    PooledListNode* next;   // 00
    NodeKey key;            // 08
    NodeLinks links;        // 20
    void* cost;             // 38
    void* estimate;         // 40
    void* owner;            // 48
    void* data;             // 50
};


// src: reasoned name; takes a node from the block pool and constructs it in place around the key.
PooledListNode* AllocatePooledListNode(NodeBlockPool* pool, const NodeKey& key)
{
    return new (BSTObjectArena_Reserve(pool)) PooledListNode(key);
}
}   // namespace f4m_14077d4e0

// @f4 0x14077d520
// AllocateSufficient<ParentSpaceNode,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_14077d530 {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

void AllocateSufficient_f(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if ((value1 + static_cast<uint32_t>(arg2)) <= value2) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 0x18);
    return;
}
}   // namespace f4m_14077d530

// @f4 0x14077d560
// AllocateSufficient<TeleportLink,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_14077d570 {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void AllocateSufficient_2(UnkEntryArray* array, uint32_t extra)
{
    if (array->size + extra > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(array);
        BSTArrayBase_SetAllocSize(array, allocatorFunctor, array->capacity, array->size + extra, 0x18);
    }
}
}   // namespace f4m_14077d570

// @f4 0x14077d5a0
// ArrayReverse<ParentSpaceNode,BSTArrayHeapAllocator>   bstarrayalg.inl:404
namespace f4m_14077d5b0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct ParentSpaceNode
{
    char pad00[0x18];
};

namespace BSTArrayInternal
{
void SwapElements(void* first, void* second, void* temp, uint32_t itemSize);
}

// src: PC_PDB_2019 0x14077d5b0
template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator>& array, uint32_t start, uint32_t end)
{
    for (uint32_t front = start, back = end; front < back; ++front, --back)
    {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&array[front], &array[back], temp, sizeof(T));
    }
}

template void ArrayReverse<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& array, uint32_t start, uint32_t end);
}   // namespace f4m_14077d5b0

// @f4 0x14077d600
// ArrayReverse<TeleportLink,BSTArrayHeapAllocator>   bstarrayalg.inl:404
namespace f4m_14077d610 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct TeleportLink
{
    char data[0x18];
};

extern "C" void BSTArrayInternal_SwapElements(void* element1, void* element2, void* temp, unsigned int elemSize);

// ArrayReverse<TeleportLink,BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x14077d610
void ArrayReverse_f(BSTArray<TeleportLink, BSTArrayHeapAllocator>* arArray, unsigned int auiStart, unsigned int auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    unsigned int v4 = auiStart;
    unsigned int v3 = auiEnd;

    do
    {
        char temp[0x18];
        BSTArrayInternal_SwapElements(
            (TeleportLink*)arArray->data + v4++,
            (TeleportLink*)arArray->data + v3--,
            temp,
            0x18u);
    } while (v4 < v3);
}
}   // namespace f4m_14077d610

// @f4 0x14077d660
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearEachImpl<BSTBTreePolicy<unsigned _   bstbtree.h:359
namespace f4m_14077d670 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x8, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_14077d670

// @f4 0x14077d6c0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearNode<BSTBTreePolicy<unsigned __int   bstbtree.h:1145
namespace f4m_14077d6d0 {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode(TreePool* pool, TreeNode** nodePtr, void* context, bool release)
{
	TreeNode* node = *nodePtr;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				BSTBTreePolicy_ClearNode(pool, child, context, release);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode(pool, child, context, release);
		}
		if (release)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*nodePtr = 0;
}
}   // namespace f4m_14077d6d0

// @f4 0x14077d900
// AStarSearch<ParentSpaceNode,TeleportLink,1>::GetOrCreateAStarNode<DefaultConstructNodeHelper<ParentSpaceNode,TeleportLink> >   astarsearch.h:610
namespace f4m_14077d910 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x44];
    Object4* m48;
    Object5* m50;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x48];
    void* m48;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    void* m0;
    uint8_t pad8[0x30];
    void* m38;
    void* m40;
    void* m48;
    void* m50;
};

extern "C" unsigned char BSTBTreePolicy_GetAtImpl(void*, void*, void*, void*);
extern "C" Object7* BSTObjectArena_Reserve(void*);
extern "C" void* BSTBTreePolicy_SetAtImpl(void*, void*, void*);

int AStarSearch_GetOrCreateAStarNode(Object* aiKey, void* afCost, float arHelper, Object6* arpRetNode, Object2* apArg5)
{
    int result = 0;
    if (BSTBTreePolicy_GetAtImpl(&aiKey->m50, &afCost, apArg5, arpRetNode) != 0)
    {
        Object3* node = apArg5->m0;
        if (arHelper >= node->m0)
        {
            result = 2;
        }
        else
        {
            if (node->m48 != 0)
            {
                node->m48->m0 = node->m50;
            }
            if (node->m50 != 0)
            {
                node->m50->m48 = node->m48;
            }
            node->m48 = 0;
            node->m50 = 0;
            apArg5->m0->m0 = arHelper;
            result = result + 1;
        }
    }
    else
    {
        Object7* newNode = BSTObjectArena_Reserve(arpRetNode->m0);
        result = 0;
        if (newNode != 0)
        {
            newNode->m0 = 0;
            newNode->m38 = 0;
            newNode->m40 = 0;
            newNode->m48 = 0;
            newNode->m50 = 0;
        }
        else
        {
            newNode = 0;
        }
        apArg5->m0 = (Object3*)newNode;
        newNode->m38 = afCost;
        apArg5->m0->m0 = arHelper;
        BSTBTreePolicy_SetAtImpl(&aiKey->m50, &afCost, apArg5);
    }
    return result;
}
}   // namespace f4m_14077d910

// @f4 0x14077d9f0
// AStarSearch<ParentSpaceNode,TeleportLink,1>::GetPathToNode<BSTArrayHeapAllocator>   astarsearch.h:450
namespace f4m_14077da00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14077da00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14077da00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A worldspace or an interior cell the search passes through.  src: PC_PDB_2019 ParentSpaceNode
struct ParentSpaceNode {
    bool bWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pInteriorCell;
};

// The door that leads from one parent space to the next.  src: PC_PDB_2019 TeleportLink
struct TeleportLink {
    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

// A node of the search.  src: PC_PDB_2019 AStarNode<ParentSpaceNode,TeleportLink>
struct Unknown14077da00Node {
    float fCost;
    float fHeuristic;
    ParentSpaceNode NodeData;
    TeleportLink ParentLink;
    uint64_t iKey;
    Unknown14077da00Node* pParentAStarNode;
    Unknown14077da00Node** ppPrevNode;
    Unknown14077da00Node* pNextNode;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown14077da00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t newCapacity = size + count;
        if (newCapacity > capacity) {
            Unknown14077da00Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, capacity, newCapacity, sizeof(T));
        }
    }

    void Push(const T& item)
    {
        Unknown14077da00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

typedef Unknown14077da00Array<ParentSpaceNode> Unknown14077da00NodeArray;
typedef Unknown14077da00Array<TeleportLink> Unknown14077da00LinkArray;

// The out-of-line add and the reversals of the two arrays.  src: f4decomp_symbols.json
uint32_t BSTArray_Add(Unknown14077da00NodeArray* array, const ParentSpaceNode& item);
void Reverse_f(Unknown14077da00NodeArray& array);
void Reverse_2(Unknown14077da00LinkArray& array);

// The A* search over parent spaces.  src: PC_PDB_2019 AStarSearch<ParentSpaceNode,TeleportLink,1>
class Unknown14077da00Search {
public:
    void AStarSearch_GetPathToNode(const Unknown14077da00Node* apFinalNode, Unknown14077da00NodeArray& arReturnArray, Unknown14077da00LinkArray& arReturnLinkArray);
};

// Walks back from the final node to the start and returns the parent spaces passed through and the doors taken, in
// order from the start.
// src: PC_PDB_2019 0x14077da00
void Unknown14077da00Search::AStarSearch_GetPathToNode(const Unknown14077da00Node* apFinalNode, Unknown14077da00NodeArray& arReturnArray, Unknown14077da00LinkArray& arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray.Clear();
        arReturnLinkArray.Clear();
        arReturnArray.Reserve(32);
        arReturnLinkArray.Reserve(32);
        const Unknown14077da00Node* node = apFinalNode;
        while (node->pParentAStarNode) {
            arReturnArray.Push(node->NodeData);
            arReturnLinkArray.Push(node->ParentLink);
            node = node->pParentAStarNode;
        }
        BSTArray_Add(&arReturnArray, node->NodeData);
        Reverse_f(arReturnArray);
        Reverse_2(arReturnLinkArray);
    }
}
}   // namespace f4m_14077da00

// @f4 0x14077dbd0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEntry<BSTBTreePolicy<unsigned __i   bstbtree.h:531
namespace f4m_14077dbe0 {
// src: reasoned names from the tree layout and insertion behavior.
struct BTreeEntry
{
    uintptr_t key;
    uintptr_t value;
};

struct BTreeNode
{
    BTreeEntry entries[84];
    BTreeNode* children[85];
    unsigned int count;

    void BSTBTreePolicy_ShiftRight(unsigned int index, unsigned int count);
    void BSTBTreePolicy_MoveToNode(unsigned int destination, BTreeNode* source, unsigned int start,
                       unsigned int count);
};

struct BTreeSplit
{
    BTreeEntry entry;
    BTreeNode* right;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(BTreeNode* node, unsigned int index);
};

struct BTreePosition
{
    BTreeNode* node;
    unsigned int index;
};

struct BTree
{
    BTreeNode* BSTBTreePolicy_NewNode();

    bool InsertIntoNode(BTreeNode* node, unsigned int& splitPending, BTreeSplit& split,
                        const uintptr_t& key, const uintptr_t& value, BTreePosition& position,
                        bool insertOnly);
};

// src: reasoned name from the recursive insert and node split.
bool BTree::InsertIntoNode(BTreeNode* node, unsigned int& splitPending, BTreeSplit& split,
                           const uintptr_t& key, const uintptr_t& value, BTreePosition& position,
                           bool insertOnly)
{
    unsigned int copied = 0;
    const unsigned int count = node->count;
    unsigned int first = 0;
    unsigned int index = count;
    while (first < index)
    {
        const unsigned int middle = (index + first) / 2;
        if (key <= node->entries[middle].key)
            index = middle;
        else
            first = middle + 1;
    }

    if (index < count && node->entries[index].key == key)
    {
        position.index = 0;
        if (!insertOnly)
        {
            node->entries[index].value = value;
            return true;
        }
        return false;
    }

    BTreeSplit promoted;
    promoted.right = 0;
    BTreeNode* child = node->children[index];
    if (child)
    {
        const bool inserted = InsertIntoNode(child, splitPending, promoted, key, value, position,
                                             insertOnly);
        if (splitPending == 0)
            return inserted;
    }
    else
    {
        promoted.entry.key = key;
        promoted.entry.value = value;
        splitPending = 1;
    }

    if (count < 84)
    {
        node->BSTBTreePolicy_ShiftRight(index, count);
        new (&node->entries[index]) BTreeEntry(promoted.entry);
        node->children[index + 1] = promoted.right;
        node->count = count + 1;
        splitPending = 0;
        return true;
    }

    BTreeNode* right = BSTBTreePolicy_NewNode();
    if (index < 42)
    {
        split.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 41);
        node->BSTBTreePolicy_ShiftRight(index, 41);
        new (&node->entries[index]) BTreeEntry(promoted.entry);
        node->children[index + 1] = promoted.right;
        memcpy_s(right->entries, 42 * sizeof(BTreeEntry), &node->entries[42],
                 42 * sizeof(BTreeEntry));
        memcpy_s(&right->children[1], 42 * sizeof(BTreeNode*), &node->children[43],
                 42 * sizeof(BTreeNode*));
    }
    else
    {
        index -= 42;
        if (index != 0)
        {
            split.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 42);
            const unsigned int destination = index - 1;
            right->BSTBTreePolicy_MoveToNode(0, node, 43, destination);
            new (&right->entries[destination]) BTreeEntry(promoted.entry);
            right->children[destination + 1] = promoted.right;
            copied = index;
        }
        else
        {
            split = promoted;
        }

        if (copied < 42)
            right->BSTBTreePolicy_MoveToNode(copied, node, copied + 42, 42 - copied);
    }

    node->count = 42;
    right->count = 42;
    right->children[0] = split.right;
    split.right = right;
    return true;
}
}   // namespace f4m_14077dbe0

// @f4 0x14077df00
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEntry<BSTBTreePolicy<unsigned __i   bstbtree.h:461
namespace f4m_14077df10 {
// A 0x800-byte pool block: the link to the previous block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct PoolBlock {
    void* first;              // 0x000
    void* second;             // 0x008
    uint8_t pad010[0x530];    // 0x010
    PoolBlock* previous;      // 0x540
    void* third;              // 0x548
    uint8_t pad550[0x298];    // 0x550
    uint32_t state;           // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct Pool {
    uint32_t field00;   // 0x00
    uint32_t field04;   // 0x04
    PoolBlock* block;   // 0x08
    PoolBlock* free;    // 0x10
};

// The three words a stored entry contributes.  src: reasoned name
struct Entry {
    void* first;   // 0x00
    void* second;  // 0x08
    void* third;   // 0x10
};

// The value handed to the block walker together with the number of entries it
// actually inserted.  src: reasoned name
struct AddParams {
    void* value;      // 0x00
    uint32_t count;   // 0x08
};

// Builds the next pool block on demand.  src: reasoned name
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* self, uint32_t size);

// Walks the current block, inserting the entry when it fits.  src: reasoned name
extern "C" bool BSTBTreePolicy_InsertEntry(Pool* self, PoolBlock* block, int32_t* inserted,
                              Entry* entry, void* a3, void* a4, AddParams* params,
                              bool a6);

// Adds an entry to the pool's current block, starting a new block when the walk
// fills the old one.  src: reasoned name
bool Pool_AddEntry(Pool* self, PoolBlock** apBlock, void* a3, void* a4,
                   void* a5, bool a6)
{
    PoolBlock* current = *apBlock;

    Entry entry;
    entry.third = NULL;
    int32_t inserted = 0;

    AddParams params;
    params.value = a5;
    params.count = 1;

    bool ok = BSTBTreePolicy_InsertEntry(self, current, &inserted, &entry, a3, a4, &params, a6);

    if (inserted != 0) {
        PoolBlock* block;
        if (self->free != NULL) {
            block = self->free;
            self->free = block->previous;
        } else {
            block = (PoolBlock*)BSTObjectArenaHeapAlloc_Allocate(self, 0x800);
            self->field04 += 0x54;
        }

        block->state = 1;
        block->previous = current;
        block->first = entry.first;
        block->second = entry.second;
        block->third = entry.third;
        *apBlock = block;
    }

    self->field00 += params.count;
    return ok;
}
}   // namespace f4m_14077df10

// @f4 0x14077dff0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEntryAtRoot<BSTBTreePolicy<unsign   bstbtree.h:507
namespace f4m_14077e000 {
// A 0x800-byte pool block: the link to the next free block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct PoolBlock
{
    uint8_t m_auGap000[0x540];  // 0x000
    PoolBlock* m_pNext;         // 0x540
    uint8_t m_auGap548[0x2a0];  // 0x548
    uint32_t m_uiState;         // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct Pool
{
    uint32_t m_uiField00;  // 0x00
    uint32_t m_uiField04;  // 0x04
    PoolBlock* m_pBlock;   // 0x08
    PoolBlock* m_pFree;    // 0x10
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* self, uint32_t aSize);
extern "C" bool BSTBTreePolicy_InsertEntry_2(Pool* self, PoolBlock** apBlock, void* a2, void* a3, void* a4, bool a5);

// Makes sure the pool has a current block (taking one from the free list or
// allocating a fresh one), then runs the block operation.  src: reasoned name
bool Pool_Begin(Pool* self, void* a2, void* a3, void* a4, bool a5)
{
    if (!self->m_pBlock)
    {
        PoolBlock* block = self->m_pFree;
        if (block)
        {
            self->m_pFree = block->m_pNext;
        }
        else
        {
            block = (PoolBlock*)BSTObjectArenaHeapAlloc_Allocate(self, 0x800);
            self->m_uiField04 += 0x54;
        }
        block->m_uiState = 0;
        self->m_pBlock = block;
        block->m_pNext = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(self, &self->m_pBlock, a2, a3, a4, a5);
}
}   // namespace f4m_14077e000

// @f4 0x14077e0a0
// Reverse<ParentSpaceNode,BSTArrayHeapAllocator>   bstarrayalg.inl:415
namespace f4m_14077e0b0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_f(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        BSTArrayInternal_SwapElements(&object->elements[low], &object->elements[high], &result, sizeof(Element));
    }
}
}   // namespace f4m_14077e0b0

// @f4 0x14077e100
// Reverse<TeleportLink,BSTArrayHeapAllocator>   bstarrayalg.inl:415
namespace f4m_14077e110 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_2(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        BSTArrayInternal_SwapElements(&object->elements[low], &object->elements[high], &result, sizeof(Element));
    }
}
}   // namespace f4m_14077e110

// @f4 0x14077e160
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::Search<BSTBTreePolicy<unsigned __int64,   bstbtree.h:966
namespace f4m_14077e170 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_14077e170
{
    BTreeEntry Entries[84];
    BTreeNode_14077e170* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x14077e170
bool BTreeNode_14077e170::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_14077e170* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace f4m_14077e170

// @f4 0x14077e200
// AStarSearch<ParentSpaceNode,TeleportLink,1>::Search<BSTArrayHeapAllocator>   astarsearch.h:404
namespace f4m_14077e210 {
extern "C" {
bool BSPathManagerUtils_QIsTaskletThread();
__int64 BSPrecisionTimer_GetTimer();
bool AStarSearch_BuildPathStart(void* aThis);
bool AStarSearch_BuildPathStep(void* aThis);
void AStarSearch_GetPathToNode(void* aThis, void* aNode, void* aReturnArray, void* aReturnLinkArray);
}

// Layout from the 1.10.155 type definitions of AStarSearch<ParentSpaceNode,TeleportLink,1>.
// src: PDB 1.10.155
struct AStarSearchTeleport {
    char pad0[0x110];
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    char pad120[8];
    __int64 iStartTime;
    __int64 iTargetTime;
    char pad138[0x18];
    bool bIsRunningInTasklet;
};

// Searches the teleport-link graph, returning the best path found when the search ends before reaching the goal.
bool AStarSearch_Search(AStarSearchTeleport* aThis, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    aThis->bIsRunningInTasklet = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_BuildPathStart(aThis);

    bool bResult = abReturnBestPathIfFailed;
    void* pBestNodeSoFar;

    while (aThis->pLastSearchedNode != nullptr
        && (aThis->iTargetTime == 0
            || (__int64)(BSPrecisionTimer_GetTimer() - aThis->iStartTime) <= aThis->iTargetTime))
    {
        if (!AStarSearch_BuildPathStep(aThis))
            continue;
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        if (pBestNodeSoFar != nullptr)
        {
            bResult = true;
            goto checkPath;
        }
        break;
    }

    if (bResult)
    {
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        bResult = false;
        goto checkPath;
    }
    goto returnFalse;

checkPath:
    if (pBestNodeSoFar != nullptr && aThis->pLastSearchedNode == nullptr)
        AStarSearch_GetPathToNode(aThis, pBestNodeSoFar, aReturnArray, aReturnLinkArray);
    return bResult;

returnFalse:
    return false;
}
}   // namespace f4m_14077e210

// @f4 0x14077e2e0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::SetAtImpl<BSTBTreePolicy<unsigned __int   bstbtree.h:251
namespace f4m_14077e2f0 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_14077e2f0

// @f4 0x14077e380
// AStarQueue<ParentSpaceNode,TeleportLink>::AStarQueue<ParentSpaceNode,TeleportLink>   astarqueue.h:77
namespace f4m_14077e390 {
extern "C" {
    void memset_f(void* dest, void* src, size_t count);
}









void* AStarQueue_ctor(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;
    
    memset_f((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}
}   // namespace f4m_14077e390

// @f4 0x14077e3b0
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AStarSearch<ParentSpaceNode,TeleportLink,1>   astarsearch.h:281
namespace f4m_14077e3c0 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct ParentSpaceNode;
struct TeleportLink;

class BSTObjectArenaHeapAlloc
{
public:
    void* Allocate(uint32_t size) const;
};

// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[4];
    void* storage;
    BSTArrayBase_FUN_141b10d00 arr;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* timer0;                           // 0x128
    void* timer1;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x150
};

// src: PC_PDB_2019 0x14077e3c0
template <>
AStarSearch<ParentSpaceNode, TeleportLink, 1>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace f4m_14077e3c0

// @f4 0x14077e490
// BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >::BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:43
namespace f4m_14077e4a0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14077e4a0

// @f4 0x14077e4c0
// BSTBTree<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTree<unsigned __int64,AStarNode<ParentSpa   bstbtree.h:1212
namespace f4m_14077e4d0 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTBTree_ctor(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_14077e4d0

// @f4 0x14077e520
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTreePolicy<unsigned __int64,AStarNo   bstbtree.h:212
namespace f4m_14077e530 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* BSTObjectArenaHeapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace f4m_14077e530

// @f4 0x14077e570
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,Telepor   bsthashmap.h:151
namespace f4m_14077e580 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_14077e580
{
    void* entries[168];
    PoolBlock_14077e580* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_14077e580* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_14077e580* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_14077e580* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_14077e580
{
    void* header;
    BlockPool pool;
};

PoolOwner_14077e580* BSTHashMapBase_ctor(PoolOwner_14077e580* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_14077e580

// @f4 0x14077e5f0
// BSTSmallArray<AStarNode<ParentSpaceNode,TeleportLink> *,1>::BSTSmallArray<AStarNode<ParentSpaceNode,TeleportLink> *,1>   bstsmallarray.inl:129
namespace f4m_14077e600 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14077e600

// @f4 0x14077e730
// AStarSearch<ParentSpaceNode,TeleportLink,1>::~AStarSearch<ParentSpaceNode,TeleportLink,1>   astarsearch.h:290
namespace f4m_14077e740 {
struct Object_14077e740
{
    void* vtable;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint32_t flags;
    uint32_t unk134;
    void* data;
    uint32_t count;
    uint32_t unk13c;
};

extern uint8_t DAT_142d00030;

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
void BSTArrayBase_dtor(void* array);
void BSTBTreePolicy_dtor(void* object);
void BSTObjectArena_dtor(void* object);

void AStarSearch_dtor(Object_14077e740* search)
{
    search->vtable = &DAT_142d00030;

    char* inner = (char*)search + 0x138;
    uint32_t flags = *(uint32_t*)inner;

    void* data;
    if ((flags & 0x80000000) != 0)
    {
        data = inner + 8;
    }
    else
    {
        data = *(void**)(inner + 8);
    }

    if (data != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        *(uint32_t*)(inner + 0x10) = 0;
    }

    BSTArrayBase_dtor(inner + 0x10);
    BSTBTreePolicy_dtor((char*)search + 0x50);
    BSTObjectArena_dtor((char*)search + 0x10);
}
}   // namespace f4m_14077e740

// @f4 0x14077e7c0
// BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >::~BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:155
namespace f4m_14077e7d0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14077e7d0

// @f4 0x14077e810
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::~BSTBTreePolicy<unsigned __int64,AStarN   bstbtree.h:237
namespace f4m_14077e820 {
struct Item14077e820
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block14077e820
{
    Item14077e820 items[84];
    Block14077e820* links[85];
    uint32_t count;
};

struct Pool14077e820
{
    uint32_t used;
    uint32_t capacity;
    Block14077e820* current;
    Block14077e820* freeBlocks;
};

void BSTBTreePolicy_ClearNode(Pool14077e820* pool, Block14077e820** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(Pool14077e820* pool, Block14077e820* block);

void BSTBTreePolicy_dtor(Pool14077e820* pool)
{
    Block14077e820* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block14077e820** link = block->links;
            uint32_t i = count;
            do
            {
                BSTBTreePolicy_ClearNode(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode(pool, link, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block14077e820** head = &pool->freeBlocks;
    Block14077e820* next = *head;
    while (next)
    {
        Block14077e820* doomed = next;
        next = next->links[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace f4m_14077e820

// @f4 0x14077e8d0
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>   bstobjectarena.h:149
namespace f4m_14077e8e0 {
struct Slot_14077e8e0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

struct Block_14077e8e0 {
    Slot_14077e8e0 slots[512];
    Block_14077e8e0* next;
};

struct BlockQueue_14077e8e0 {
    Block_14077e8e0* head;
    Block_14077e8e0** tailPtr;
    Block_14077e8e0* tail;
    Block_14077e8e0* freeList;
    Slot_14077e8e0* writeCur;
    Slot_14077e8e0* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_14077e8e0* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_14077e8e0::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_14077e8e0* end = reinterpret_cast<Slot_14077e8e0*>(&head->next);
        if (readCur >= end) {
            Block_14077e8e0* next = *reinterpret_cast<Block_14077e8e0**>(end);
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
        Block_14077e8e0* next = head->next;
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
        Block_14077e8e0* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_14077e8e0

// @f4 0x14077e9d0
// BSTSmallArray<AStarNode<ParentSpaceNode,TeleportLink> *,1>::~BSTSmallArray<AStarNode<ParentSpaceNode,TeleportLink> *,1>
namespace f4m_14077e9e0 {
// Small-array teardown: when it has storage (inline or on the heap) it releases the heap storage and zeroes the size,
// then runs the array base cleanup on the size field.

struct SmallArrayBase
{
	static void BSTArrayBase_dtor(SmallArrayBase* a_base);

	uint32_t size;  // 00
};

struct SmallArray
{
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTSmallArray_dtor();

	uint32_t capacity;    // 00 (top bit: data is stored inline)
	uint32_t unk04;       // 04
	void* heapData;       // 08
	SmallArrayBase base;  // 10
};

void SmallArray::BSTSmallArray_dtor()
{
	void* data = (capacity & 0x80000000) ? (void*)&heapData : heapData;
	if (data) {
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		base.size = 0;
	}
	SmallArrayBase::BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14077e9e0

// @f4 0x14077ead0
// AStarNode<ParentSpaceNode,TeleportLink>::`scalar deleting destructor'
namespace f4m_14077eae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_14077eae0

// @f4 0x14077eb20
// AStarSearch<ParentSpaceNode,TeleportLink,1>::`scalar deleting destructor'
namespace f4m_14077eb30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AStarSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarSearch_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AStarSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_14077eb30

// @f4 0x14077eb80
// BSPathfindingTemporary<PathingDoor>::`scalar deleting destructor'
namespace f4m_14077eb90 {
extern "C" void* DAT_142d00078;
extern "C" void PathingDoor_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct BSPathfindingTemporary_14077eb90 {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary_14077eb90* BSPathfindingTemporary_scalar_deleting_destructor(BSPathfindingTemporary_14077eb90* self, uint32_t flags)
{
    self->vtable = &DAT_142d00078;
    _InterlockedDecrement(&self->refCount);
    PathingDoor_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14077eb90

// @f4 0x14077ebf0
// TeleportDoorSearch::`scalar deleting destructor'
namespace f4m_14077ec00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d00050[];
void BSPathingLocation_dtor(void* ptr);
void AStarSearch_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* TeleportDoorSearch_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142d00050;
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 368);
    AStarSearch_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14077ec00

// @f4 0x14077ec80
// BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >::Add   bstarray.inl:584
namespace f4m_14077ec90 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage_14077ec90;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_14077ec90> SmallPointerAllocator_14077ec90;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_14077ec90 : public SmallPointerStorage_14077ec90
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_2(SmallPointerArray_14077ec90* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_14077ec90 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_14077ec90

// @f4 0x14077ed00
// AStarQueue<ParentSpaceNode,TeleportLink>::AddNode   astarqueue.h:101
namespace f4m_14077ed10 {
// src: reasoned (a queued item: start plus duration gives its due time)
struct Item_14077ed10
{
    float            start;    // 0x00
    float            duration; // 0x04
    uint8_t          unk08[0x40];
    Item_14077ed10** prevLink; // 0x48, the link that points at this item
    Item_14077ed10*  next;     // 0x50
};

// src: reasoned (a time-bucketed queue)
struct Queue_14077ed10
{
    void AStarQueue_AddNode(Item_14077ed10* item);

    float           span;        // 0x00
    uint32_t        unk04;
    Item_14077ed10* buckets[20]; // 0x08
};

// Inserts the item into its time bucket, keeping each bucket sorted by due time.
void Queue_14077ed10::AStarQueue_AddNode(Item_14077ed10* item)
{
    float due = item->duration + item->start;
    uint32_t index;
    if (due >= span)
        index = 19;
    else
        index = (uint32_t)(due * 19.0f / span);
    Item_14077ed10** link = &buckets[index];
    while (*link)
    {
        Item_14077ed10* current = *link;
        if (current->duration + current->start >= due)
            break;
        link = &current->next;
    }
    if (*link)
        (*link)->prevLink = &item->next;
    item->next = *link;
    item->prevLink = link;
    *link = item;
}
}   // namespace f4m_14077ed10

// @f4 0x14077ed80
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddNode   astarsearch.h:338
namespace f4m_14077ed90 {
struct Slot_14077ed90 {
	uint32_t pad0;
	float value;
};

struct Key_14077ed90 {
	void* table;
	void* key;
};

struct Index_14077ed90 {
	void AStarQueue_AddNode(Slot_14077ed90* slot);
};

struct Table_14077ed90 {
	char pad0[0x10];
	char entries[0x58];
	Index_14077ed90 index;

	int AStarSearch_GetOrCreateAStarNode_2(void* a, float f, Key_14077ed90* k, Slot_14077ed90** out);
	Slot_14077ed90* AStarSearch_AddNode(void* a, void* b, float c, float d);
};

Slot_14077ed90* Table_14077ed90::AStarSearch_AddNode(void* a, void* b, float c, float d)
{
	Slot_14077ed90* slot = 0;
	Key_14077ed90 k;
	k.table = entries;
	k.key = b;
	switch (AStarSearch_GetOrCreateAStarNode_2(a, c, &k, &slot)) {
	case 0:
		slot->value = d;
		index.AStarQueue_AddNode(slot);
		return slot;
	case 1:
		return slot;
	case 2:
		return 0;
	}
	return 0;
}
}   // namespace f4m_14077ed90

// @f4 0x14077ee00
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddStartNode   astarsearch.h:312
namespace f4m_14077ee10 {
void AStarSearch_AddStartNode(void* a, void* b, void* c, float start, float end);

// Reasoned: AStarSearch_AddStartNode starting from 0.
void AStarSearch_AddStartNode_2(void* a, void* b, void* c, float end)
{
    AStarSearch_AddStartNode(a, b, c, 0.0f, end);
}
}   // namespace f4m_14077ee10

// @f4 0x14077ee20
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddStartNode   astarsearch.h:323
namespace f4m_14077ee30 {
// addr: 0x14077ee30
// src: PC_PDB_2019 0x14077ee30
// src: reasoned layout
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddStartNode

struct AStarNode_14077ee30 {
    float fCost;
    float fHeuristic;
};

struct CopyConstructNodeHelper_14077ee30 {
    void* pHeap;
    const void* pNodeData;
};

struct AStarSearch_14077ee30 {
    char pad0[0x10];
    char kNodeHeap[0x58];
    char kQueue[0xb8];
    AStarNode_14077ee30* pStartNode;
};

enum CREATE_ASTARNODE_RESULT_14077ee30 { CAR_CREATED = 0, CAR_EXISTING = 1, CAR_FAILED = 2 };

extern "C" CREATE_ASTARNODE_RESULT_14077ee30 AStarSearch_GetOrCreateAStarNode_2(AStarSearch_14077ee30*, unsigned long long, float, const CopyConstructNodeHelper_14077ee30&, AStarNode_14077ee30*&);
extern "C" void AStarQueue_AddNode(void*, AStarNode_14077ee30*);

AStarNode_14077ee30* AStarSearch_AddStartNode(AStarSearch_14077ee30* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode_14077ee30* pNode = 0;
    CopyConstructNodeHelper_14077ee30 kHelper;
    kHelper.pHeap = self->kNodeHeap;
    kHelper.pNodeData = aNodeData;
    AStarNode_14077ee30* pResult;
    switch (AStarSearch_GetOrCreateAStarNode_2(self, aiKey, afCost, kHelper, pNode)) {
    case CAR_CREATED:
        pNode->fHeuristic = afHeuristic;
        AStarQueue_AddNode(self->kQueue, pNode);
        pResult = pNode;
        break;
    case CAR_EXISTING:
        pResult = pNode;
        break;
    case CAR_FAILED:
        pResult = 0;
        break;
    default:
        pResult = 0;
        break;
    }
    if (!self->pStartNode) {
        self->pStartNode = pResult;
    }
    return pResult;
}
}   // namespace f4m_14077ee30

// @f4 0x14077eeb0
// BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >::AddUninitialized   bstarray.inl:731
namespace f4m_14077eec0 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace f4m_14077eec0

// @f4 0x14077eef0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_14077ef00 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace f4m_14077ef00

// @f4 0x14077ef40
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::Allocate   bstobjectarena.h:160
namespace f4m_14077ef50 {
// src: PC_PDB_2019 0x14077ef50

struct ParentSpaceNode
{
    char m_kUnknown[24];
};

struct TeleportLink
{
    char m_kUnknown[24];
};

template <class Data, class Link>
class AStarNode
{
public:
    AStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }

    float fCost;                  // +0x00
    float fHeuristic;             // +0x04
    Data NodeData;                // +0x08
    Link ParentLink;              // +0x20
    unsigned __int64 iKey;        // +0x38
    AStarNode* pParentAStarNode;  // +0x40
    AStarNode** ppPrevNode;       // +0x48
    AStarNode* pNextNode;         // +0x50
};

struct BSTObjectArenaHeapAlloc
{
};

// Fixed-size arena of preallocated nodes.
template <class Item, class Alloc, unsigned int BlockSize>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    Item* Allocate();

    Page* pHead;           // +0x00
    Page** ppTail;         // +0x08
    Page* pCurr;           // +0x10
    Page* pAvail;          // +0x18
    char* pCurrAddPos;     // +0x20
    char* pCurrHeadPos;    // +0x28
    unsigned int Size;     // +0x30

private:
    void* Reserve();
};

template <class Item, class Alloc, unsigned int BlockSize>
Item* BSTObjectArena<Item, Alloc, BlockSize>::Allocate()
{
    Item* pNew = (Item*)Reserve();
    if (pNew)
    {
        new (pNew) Item;
        return pNew;
    }
    return 0;
}

// The shipped translation unit allocates its A* nodes through this arena.
AStarNode<ParentSpaceNode, TeleportLink>* AllocAStarNode(
    BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>& rArena)
{
    return rArena.Allocate();
}
}   // namespace f4m_14077ef50

// @f4 0x14077ef80
// AStarNodeHeap<ParentSpaceNode,TeleportLink,512>::AllocateNode   astarnodeheap.h:110
namespace f4m_14077ef90 {
struct SourcePointerTriple {
  void *first;
  void *second;
  void *third;
};
struct AllocatedTripleNode {
  void *next;
  void *first;
  void *second;
  void *third;
  uintptr_t unknown20;
  uintptr_t unknown28;
  uintptr_t unknown30;
  void *state38;
  void *state40;
  void *state48;
  void *state50;
  AllocatedTripleNode(const SourcePointerTriple &source)
      : next(0), first(source.first), second(source.second),
        third(source.third), state38(0), state40(0), state48(0), state50(0) {}
};
extern AllocatedTripleNode *BSTObjectArena_Reserve(void *owner);
// src: reasoned — initializes a newly allocated node from three source
// pointers.
AllocatedTripleNode *
CreateNodeFromPointerTriple(void *owner, const SourcePointerTriple *source) {
  AllocatedTripleNode *node = BSTObjectArena_Reserve(owner);
  return new (node) AllocatedTripleNode(*source);
}
}   // namespace f4m_14077ef90

// @f4 0x14077efd0
// AStarNodeHeap<ParentSpaceNode,TeleportLink,512>::AllocateNode   astarnodeheap.h:93
namespace f4m_14077efe0 {
// src: PC_PDB_2019 0x14077efe0

struct ParentSpaceNode
{
    char m_kUnknown[24];
};

struct TeleportLink
{
    char m_kUnknown[24];
};

template <class Data, class Link>
class AStarNode
{
public:
    AStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }

    float fCost;                  // +0x00
    float fHeuristic;             // +0x04
    Data NodeData;                // +0x08
    Link ParentLink;              // +0x20
    unsigned __int64 iKey;        // +0x38
    AStarNode* pParentAStarNode;  // +0x40
    AStarNode** ppPrevNode;       // +0x48
    AStarNode* pNextNode;         // +0x50
};

struct BSTObjectArenaHeapAlloc
{
};

template <class Item, class Alloc, unsigned int BlockSize>
class AStarNodeHeap;

// Fixed-size arena of preallocated objects.
template <class Item, class Alloc, unsigned int BlockSize>
class BSTObjectArena : public Alloc
{
    template <class, class, unsigned int> friend class AStarNodeHeap;

public:
    struct Page;

    Item* Allocate();

    Page* pHead;           // +0x00
    Page** ppTail;         // +0x08
    Page* pCurr;           // +0x10
    Page* pAvail;          // +0x18
    char* pCurrAddPos;     // +0x20
    char* pCurrHeadPos;    // +0x28
    unsigned int Size;     // +0x30

private:
    void* Reserve();
};

template <class Item, class Alloc, unsigned int BlockSize>
Item* BSTObjectArena<Item, Alloc, BlockSize>::Allocate()
{
    Item* pNew = (Item*)Reserve();
    if (pNew)
        return new (pNew) Item;
    return 0;
}

// The A* search's node pool.
template <class Data, class Link, unsigned int BlockSize>
class AStarNodeHeap
{
public:
    AStarNode<Data, Link>* AllocateNode();

    BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, BlockSize> Arena;   // +0x00
};

template <class Data, class Link, unsigned int BlockSize>
AStarNode<Data, Link>* AStarNodeHeap<Data, Link, BlockSize>::AllocateNode()
{
    AStarNode<Data, Link>* pNew = (AStarNode<Data, Link>*)Arena.Reserve();
    if (pNew)
        return new (pNew) AStarNode<Data, Link>;
    return 0;
}

// The engine reaches both entry points; keeping them used emits their bodies.
AStarNode<ParentSpaceNode, TeleportLink>* AllocFromHeap(AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>& rHeap)
{
    return rHeap.AllocateNode();
}
}   // namespace f4m_14077efe0

// @f4 0x14077f010
// AStarSearch<ParentSpaceNode,TeleportLink,1>::BuildNodePath   astarsearch.h:489
namespace f4m_14077f020 {
extern "C" void AStarSearch_BuildPathStart(void* self);
extern "C" bool AStarSearch_BuildPathStep(void* self);
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct FUN_14077f020_Struct
{
    uint8_t unk000[0x110];
    void* unk110;
    void* unk118;
    uint8_t unk120[0x8];
    void* unk128;
    void* unk130;
};

extern "C" void* AStarSearch_BuildNodePath(FUN_14077f020_Struct* self)
{
    AStarSearch_BuildPathStart(self);
    for (;;)
    {
        if (self->unk118 == nullptr)
            break;
        if (self->unk130 != nullptr)
        {
            int64_t diff = BSPrecisionTimer_GetTimer() - (int64_t)self->unk128;
            if (diff > (int64_t)self->unk130)
                break;
        }
        if (!AStarSearch_BuildPathStep(self))
            continue;
        return self->unk110;
    }
    return nullptr;
}
}   // namespace f4m_14077f020

// @f4 0x14077f070
// AStarSearch<ParentSpaceNode,TeleportLink,1>::BuildPathStart   astarsearch.h:502
namespace f4m_14077f080 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x48];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void AStarSearch_BuildPathStart(AStarSearch_1407881e0* self) {
    if (self->start) return;
    AStarNode_1407881e0* e = 0;
    AStarNode_1407881e0** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace f4m_14077f080

// @f4 0x14077f2b0
// AStarSearch<ParentSpaceNode,TeleportLink,1>::CheckSearchTimer   astarsearch.h:237
namespace f4m_14077f2c0 {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct FUN_14077f2c0_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool AStarSearch_CheckSearchTimer(FUN_14077f2c0_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14077f2c0

// @f4 0x14077f2f0
// BSTArray<AStarNode<ParentSpaceNode,TeleportLink> *,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_14077f300 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14077f300 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_14077f300 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_14077f300 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_14077f300::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14077f300

// @f4 0x14077f330
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14077f340 {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ParentSpaceNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14077f340

// @f4 0x14077f360
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14077f370 {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TeleportLinkArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14077f370

// @f4 0x14077f390
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_14077f3a0 {
struct QueueElem_14077f3a0 {
    uint64_t payload[11];
};

struct QueuePage_14077f3a0 {
    QueueElem_14077f3a0 items[512];
    QueuePage_14077f3a0* next;
};

struct PagedQueue_14077f3a0 {
    QueuePage_14077f3a0* headPage;
    QueuePage_14077f3a0** tailNextPtr;
    QueuePage_14077f3a0* tailPage;
    QueuePage_14077f3a0* freePages;
    QueueElem_14077f3a0* writePtr;
    QueueElem_14077f3a0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_14077f3a0* queue, QueuePage_14077f3a0* page);

inline void PagedQueue_14077f3a0::ReleaseHeadPage(bool freeMem) {
    QueuePage_14077f3a0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_14077f3a0(PagedQueue_14077f3a0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_14077f3a0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_14077f3a0

// @f4 0x14077f4c0
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_14077f4d0 {
extern "C" void BSTObjectArena_RemoveHeadPage(void* self);

struct FUN_14077f4d0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront(FUN_14077f4d0_Struct* self)
{
    uint64_t limit = self->unk00 + 0xB000;
    self->unk28 += 0x58;
    if (self->unk28 >= limit) {
        BSTObjectArena_RemoveHeadPage(self);
    }
    --self->unk30;
}
}   // namespace f4m_14077f4d0

// @f4 0x14077f500
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearImpl   bstbtree.h:401
namespace f4m_14077f510 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x8, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_14077f510

// @f4 0x14077f560
// CopyConstructNodeHelper<ParentSpaceNode,TeleportLink>::Create   astarsearch.h:695
namespace f4m_14077f570 {
struct F4Pair570
{
    void *first;
    void *second;
};

struct F4Triple570
{
    void *a00;
    void *a08;
    void *a10;
};

struct F4Node570
{
    void *n00;
    void *n08;
    void *n10;
    void *n18;
    void *n20;
    void *n28;
    void *n30;
    void *n38;
    void *n40;
    void *n48;
    void *n50;
};

void *BSTObjectArena_Reserve(void *p);

F4Node570 *CopyConstructNodeHelper_Create(F4Pair570 *self)
{
    F4Triple570 *src = (F4Triple570 *)self->second;
    F4Node570 *node = (F4Node570 *)BSTObjectArena_Reserve(self->first);
    void *zero = 0;
    if (node != 0)
    {
        node->n00 = zero;
        node->n08 = src->a00;
        node->n10 = src->a08;
        void *t = src->a10;
        node->n38 = zero;
        node->n40 = zero;
        node->n48 = zero;
        node->n50 = zero;
        node->n18 = t;
    }
    else
    {
        node = (F4Node570 *)zero;
    }
    return node;
}
}   // namespace f4m_14077f570

// @f4 0x14077f5c0
// DefaultConstructNodeHelper<ParentSpaceNode,TeleportLink>::Create   astarsearch.h:666
namespace f4m_14077f5d0 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TeleportNode {
    TeleportNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x30];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TeleportNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TeleportNodeHelper {
public:
    TeleportNode* Create();

    TeleportNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TeleportNode* TeleportNodeHelper::Create()
{
    void* memory = arena->BSTObjectArena_Reserve();
    return memory ? new (memory) TeleportNode : 0;
}
}   // namespace f4m_14077f5d0

// @f4 0x14077f600
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::DeleteNode   bstbtree.h:1122
namespace f4m_14077f610 {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_14077f610

// @f4 0x14077f680
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::GetAtImpl   bstbtree.h:338
namespace f4m_14077f690 {
// Look up a key in the teleport-door B-tree and return its associated search node.
// src: PDB 1.10.155 - BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode,TeleportLink>*, AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl

struct TeleportSearchNode;

struct TeleportBTreeNode
{
    struct Entry
    {
        unsigned __int64 First;
        TeleportSearchNode* Second;
    };

    Entry Entries[84];
    TeleportBTreeNode* pNodes[85];
    unsigned int uiUsedEntries;
};

struct TeleportBTree
{
    void* reserved0;
    TeleportBTreeNode* pRoot;
};

char BSTBTreePolicy_GetAtImpl(TeleportBTree* pTree, unsigned __int64* arKey, TeleportSearchNode** arValue)
{
    TeleportBTreeNode* pRoot = pTree->pRoot;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (nullptr != pRoot)
    {
        bool found = false;
        for (; 1; ) {
            unsigned long uiUsedEntries = pRoot->uiUsedEntries;
            unsigned long low = 0;
            unsigned int high = uiUsedEntries;
            if (uiUsedEntries != 0)
            {
                unsigned __int64 key = *arKey;
                do
                {
                    unsigned int mid = (high + low) >> 1;
                    if (key <= pRoot->Entries[mid].First)
                        high = mid;
                    else
                        low = mid + 1;
                } while (low < high);

                if (high < uiUsedEntries)
                {
                    if (pRoot->Entries[high].First == key)
                    {
                        *arValue = pRoot->Entries[high].Second;
                        found = true;
                        break;
                    }
                }
            }
            pRoot = pRoot->pNodes[high];
            if (pRoot == nullptr)
                break;
        }
        return found;
    }
    return 0;
}
}   // namespace f4m_14077f690

// @f4 0x14077f780
// AStarSearch<ParentSpaceNode,TeleportLink,1>::GetOrCreateAStarNode   astarsearch.h:719
namespace f4m_14077f790 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_GetOrCreateAStarNode_3(Entry* object, void* source, void* count, void* context)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode(object, source, count, results, context);
}
}   // namespace f4m_14077f790

// @f4 0x14077f7b0
// AStarSearch<ParentSpaceNode,TeleportLink,1>::GetOrCreateAStarNode   astarsearch.h:733
namespace f4m_14077f7c0 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_2(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_GetOrCreateAStarNode_4(Entry* object, void* source, void* count, void* context, void* result)
{
    void* results[2];
    results[0] = &object->unknown010;
    results[1] = context;
    AStarSearch_GetOrCreateAStarNode_2(object, source, count, results, result);
}
}   // namespace f4m_14077f7c0

// @f4 0x14077f7f0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::MoveToNode   bstbtree.h:952
namespace f4m_14077f800 {
// BSTBTreePolicy_MoveToNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}
}   // namespace f4m_14077f800

// @f4 0x14077f890
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::NewNode   bstbtree.h:1100
namespace f4m_14077f8a0 {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace f4m_14077f8a0

// @f4 0x14077fa60
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14077fa70 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xb000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_14077fa70

// @f4 0x14077fb10
// BSTObjectArena<AStarNode<ParentSpaceNode,TeleportLink>,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_14077fb20 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xb000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xb000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0xb008);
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
    q->cur += 0x58;
    return slot;
}
}   // namespace f4m_14077fb20

// @f4 0x14077fbd0
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::SetAtImpl   bstbtree.h:259
namespace f4m_14077fbe0 {
struct TreeKey_14077fbe0 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_14077fbe0 {
    TreeKey_14077fbe0 keys[84];
    TreeNode_14077fbe0* children[85];
    uint32_t keyCount;
};

struct TreeSplit_14077fbe0 {
    TreeKey_14077fbe0 key;
    TreeNode_14077fbe0* right;
    TreeSplit_14077fbe0() : right(0) {}
};

struct TreePosition_14077fbe0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_14077fbe0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_14077fbe0;
void* BSTObjectArenaHeapAlloc_Allocate(Tree_14077fbe0* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_14077fbe0* tree, TreeNode_14077fbe0* node, uint32_t& splitNeeded,
                   TreeSplit_14077fbe0& split, const TreeKey_14077fbe0& key, const uint64_t& value,
                   TreePosition_14077fbe0& position, bool replace);

struct Tree_14077fbe0 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_14077fbe0* root;
    TreeNode_14077fbe0* freeList;

    TreeNode_14077fbe0* AllocNode() {
        TreeNode_14077fbe0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_14077fbe0*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl(Tree_14077fbe0* tree, const TreeKey_14077fbe0& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_14077fbe0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_14077fbe0* oldRoot = tree->root;
    TreeSplit_14077fbe0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_14077fbe0 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_14077fbe0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_14077fbe0

// @f4 0x14077fd90
// BSTBTreePolicy<unsigned __int64,AStarNode<ParentSpaceNode,TeleportLink> *,AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ShiftRight   bstbtree.h:883
namespace f4m_14077fda0 {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace f4m_14077fda0

// @f4 0x14077fe10
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_14077fe20 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14077fe20

// @f4 0x14077fe50
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_14077fe60 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap_2(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14077fe60

// @f4 0x14077fe90
// BSTArrayInternal::SwapItems<ParentSpaceNode,24>::Swap   bstarray.inl:1231
namespace f4m_14077fea0 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace f4m_14077fea0

// @f4 0x14077feb0
// BSTArrayInternal::SwapItems<TeleportLink,24>::Swap   bstarray.inl:1231
namespace f4m_14077fec0 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap_2(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace f4m_14077fec0

// @f4 0x142a65b80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a65b90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a65b90

// @f4 0x142bbe260
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe270 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbe270() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbe270
