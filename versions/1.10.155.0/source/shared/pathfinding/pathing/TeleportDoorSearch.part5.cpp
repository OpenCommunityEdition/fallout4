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
