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
