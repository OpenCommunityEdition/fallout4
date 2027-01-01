#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <cstdint>

// @f4 0x1424fba80
// BSNavmeshInfoSearch::BSNavmeshInfoSearch   bsnavmeshinfosearch.cpp:52
namespace f4m_1424fba90 {
extern "C" void AStarSearch_ctor(void* self);

// The navmesh search's own virtual table.  src: RTTI (class key)
extern "C" uint8_t DAT_14302fcd8[];

// The navmesh search object: vtable first, then the zero-initialized tail members.  src: reasoned name
struct NavmeshInfoSearch {
    void* vtable;        // 0x00
    char pad08[0x208];
    void* field210;      // 0x210
    char pad218[0x10];
    void* field228;      // 0x228
    void* field230;      // 0x230
    char pad238[4];
    uint16_t field23c;   // 0x23c
    uint8_t field23e;    // 0x23e
};

// Initializes the base class, installs the vtable and clears the tail members.  src: reasoned name
NavmeshInfoSearch* NavmeshInfoSearch_Init(NavmeshInfoSearch* self)
{
    AStarSearch_ctor(self);
    self->vtable = DAT_14302fcd8;
    self->field210 = NULL;
    self->field228 = NULL;
    self->field230 = NULL;
    self->field23c = 0;
    self->field23e = 0;
    return self;
}
}   // namespace f4m_1424fba90

// @f4 0x1424fbad0
// BSNavmeshInfoSearch::~BSNavmeshInfoSearch   bsnavmeshinfosearch.cpp:57
namespace f4m_1424fbae0 {
struct DispatchObject1424fbae0 { const void* dispatch; };
extern const char DAT_14302fcd8[];
void AStarSearch_dtor(DispatchObject1424fbae0* self);

void BSNavmeshInfoSearch_dtor(DispatchObject1424fbae0* self)
{
    self->dispatch = DAT_14302fcd8;
    AStarSearch_dtor(self);
}
}   // namespace f4m_1424fbae0

// @f4 0x1424fc450
// BSNavmeshInfoSearch::IsGoalNode   bsnavmeshinfosearch.cpp:264
namespace f4m_1424fc460 {
class BSNavmeshInfoSearch;

// src: RTTI (slot 2 of BSNavmeshInfoSearch's vtable); the function's name is not known. Answers whether the entry's
// pointer at +0x8 is the navmesh info the search holds at +0x228.
bool BSNavmeshInfoSearch_IsGoalNode(BSNavmeshInfoSearch* object, void** entry)
{
    return entry[1] == *reinterpret_cast<void**>(reinterpret_cast<char*>(object) + 0x228);
}
}   // namespace f4m_1424fc460

// @f4 0x1424fc630
// BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch   bsnavmeshinfosearch.cpp:376
namespace f4m_1424fc640 {
// BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch  // src: PDB 1.10.155

extern void* DAT_14302fcf8[];   // BSPrecomputedNavmeshInfoSearch vftable  // src: PDB 1.10.155
void* AStarSearch_ctor(void* self); // AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::AStarSearch  // src: PDB 1.10.155

struct BSNavmeshInfo;
struct BSPathingLockData;

namespace BSPathing
{
enum DOOR_LOCK_DISPOSITION // src: PDB 1.10.155
{
    DOOR_LOCK_DISPOSITION_NORMAL = 0,
    DOOR_LOCK_DISPOSITION_IGNORELOCKS = 1,
    DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE = 2,
    DOOR_LOCK_DISPOSITION_RADIO = 3,
};
}

// BSPrecomputedNavmeshInfoSearch : BSNavmeshInfoSearch (no added members)  // src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoSearch
{
    void** vftable;                                        // +0x00
    char pad_08[0x1fc];                                     // +0x08 AStarSearchBase / AStarSearch members
    NiPoint3 StartLocation;                                // +0x204
    const BSNavmeshInfo* pStartMesh;                       // +0x210
    NiPoint3 GoalLocation;                                 // +0x218
    const BSNavmeshInfo* pGoalMesh;                        // +0x228
    BSPathingLockData* pActorLockData;                     // +0x230
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;  // +0x238
    bool bSameSpace;                                       // +0x23c
    bool bReverseDoorLockCheck;                            // +0x23d
    bool bRestrictToLoadedArea;                            // +0x23e
};

BSPrecomputedNavmeshInfoSearch* BSPrecomputedNavmeshInfoSearch_ctor(BSPrecomputedNavmeshInfoSearch* self) // BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch  // src: PDB 1.10.155
{
    AStarSearch_ctor(self);
    self->pStartMesh = nullptr;
    self->pGoalMesh = nullptr;
    self->pActorLockData = nullptr;
    self->bSameSpace = false;
    self->bReverseDoorLockCheck = false;
    self->bRestrictToLoadedArea = false;
    self->vftable = DAT_14302fcf8;
    return self;
}
}   // namespace f4m_1424fc640

// @f4 0x1424fc680
// BSPrecomputedNavmeshInfoSearch::~BSPrecomputedNavmeshInfoSearch   bsnavmeshinfosearch.cpp:382
namespace f4m_1424fc690 {
struct DispatchObject1424fc690 { const void* dispatch; };
extern const char DAT_14302fcd8[];
void AStarSearch_dtor(DispatchObject1424fc690* self);

void BSPrecomputedNavmeshInfoSearch_dtor(DispatchObject1424fc690* self)
{
    self->dispatch = DAT_14302fcd8;
    AStarSearch_dtor(self);
}
}   // namespace f4m_1424fc690

// @f4 0x1424fc6a0
// BSPrecomputedNavmeshInfoSearch::IsGoalNode   bsnavmeshinfosearch.cpp:390
namespace f4m_1424fc6b0 {
class BSPrecomputedNavmeshInfoSearch;

// src: RTTI (slot 2 of BSPrecomputedNavmeshInfoSearch's vtable); the function's name is not known. Accepts an entry
// whose navmesh info (+0x8) is the one the search holds at +0x228, or whose info has flag 0x40 set in its byte at +0x5A.
bool BSPrecomputedNavmeshInfoSearch_IsGoalNode(BSPrecomputedNavmeshInfoSearch* object, void** entry)
{
    char* info = static_cast<char*>(entry[1]);
    if (info == *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x228) || (info[0x5A] & 0x40)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424fc6b0

// @f4 0x1424fc910
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDo   astarsearch.h:610
namespace f4m_1424fc920 {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;
struct BSTObjectArenaHeapAlloc;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

enum CREATE_ASTARNODE_RESULT
{
    ASTARNODE_CREATED,
    ASTARNODE_UPDATED,
    ASTARNODE_EXISTING_CHEAPER
};

template <class Data, class Edge>
class AStarNode
{
public:
    AStarNode() : fCost(0.0f), fEstimate(0.0f), pParent(0), iKey(0), ppPrevNext(0), pNext(0) {}

    // Takes the node out of the open list it is linked into.
    void Unlink()
    {
        if (ppPrevNext)
            *ppPrevNext = pNext;
        if (pNext)
            pNext->ppPrevNext = ppPrevNext;
        ppPrevNext = 0;
        pNext = 0;
    }

    float fCost;
    float fEstimate;
    Data pData;
    AStarNode* pParent;
    unsigned __int64 iKey;
    Edge spEdge;
    AStarNode** ppPrevNext;
    AStarNode* pNext;
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    T* New() { return new (Reserve()) T(); }

private:
    void* Reserve();
};

template <class Data, class Edge>
struct DefaultConstructNodeHelper
{
    AStarNode<Data, Edge>* CreateNode() const { return pArena->New(); }

    BSTObjectArena<AStarNode<Data, Edge>, BSTObjectArenaHeapAlloc, 512>* pArena;
};

template <class Key, class Value, class Entry, class Alloc, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
    bool GetAtImpl(const Key& arKey, Value& arValue) const;
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

template <class Data, class Edge, unsigned int N>
class AStarSearch
{
public:
    typedef AStarNode<Data, Edge> Node;

    struct MapEntry
    {
        unsigned __int64 key;
        Node* pNode;
    };

private:
    template <class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const Helper& arHelper, Node*& arpRetNode);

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
    BSTBTreePolicy<unsigned __int64, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> kNodeMap;
};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> BSPathingDoorPtr;

// src: PC_PDB_2019 0x1424fc920
template <>
template <>
CREATE_ASTARNODE_RESULT AStarSearch<const BSNavmeshInfo*, BSPathingDoorPtr, 22>::GetOrCreateAStarNode<DefaultConstructNodeHelper<const BSNavmeshInfo*, BSPathingDoorPtr> >(unsigned __int64 aiKey, float afCost, const DefaultConstructNodeHelper<const BSNavmeshInfo*, BSPathingDoorPtr>& arHelper, Node*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT eResult;
    if (kNodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = ASTARNODE_EXISTING_CHEAPER;
        }
        else
        {
            arpRetNode->Unlink();
            arpRetNode->fCost = afCost;
            eResult = ASTARNODE_UPDATED;
        }
    }
    else
    {
        arpRetNode = arHelper.CreateNode();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        kNodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = ASTARNODE_CREATED;
    }
    return eResult;
}
}   // namespace f4m_1424fc920

// @f4 0x1424fcc90
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:531
namespace f4m_1424fcca0 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 41);
      BSTBTreePolicy_ShiftRight(page, last, 41);
      putEntry(page, last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 42);
        BSTBTreePolicy_MoveToNode(right, 0, page, 43, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        BSTBTreePolicy_MoveToNode(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1424fcca0

// @f4 0x1424fdc10
// BSNavmeshInfoSearch::`scalar deleting destructor'
namespace f4m_1424fdc20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void AStarSearch_dtor(void* object);

// src: RTTI (BSNavmeshInfoSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshInfoSearch
{
public:
	virtual ~BSNavmeshInfoSearch() { AStarSearch_dtor(this); }

	void* BSNavmeshInfoSearch_scalar_deleting_destructor(unsigned int flags);
};

void* BSNavmeshInfoSearch::BSNavmeshInfoSearch_scalar_deleting_destructor(unsigned int flags)
{
	this->BSNavmeshInfoSearch::~BSNavmeshInfoSearch();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424fdc20

// @f4 0x1424fdc70
// BSPrecomputedNavmeshInfoSearch::`scalar deleting destructor'
namespace f4m_1424fdc80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void AStarSearch_dtor(void* object);

// src: RTTI (BSNavmeshInfoSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshInfoSearch
{
public:
	virtual ~BSNavmeshInfoSearch() { AStarSearch_dtor(this); }

	void* BSPrecomputedNavmeshInfoSearch_scalar_deleting_destructor(unsigned int flags);
};

void* BSNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch_scalar_deleting_destructor(unsigned int flags)
{
	this->BSNavmeshInfoSearch::~BSNavmeshInfoSearch();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424fdc80

// @f4 0x1424fe0c0
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::BuildPathStart   astarsearch.h:502
namespace f4m_1424fe0d0 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x28];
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
}   // namespace f4m_1424fe0d0

// @f4 0x1424fe750
// BSNavmeshInfo::IsAttached   bsnavmeshinfo.h:109
namespace f4m_1424fe760 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Part* part;

    bool BSNavmeshInfo_IsAttached() const;
};

// True when there is a part and it says yes.
bool Owner::BSNavmeshInfo_IsAttached() const
{
    return part && part->Check();
}
}   // namespace f4m_1424fe760

// @f4 0x1424fe780
// BSPathingLocation::IsAttached   bspathinglocation.h:138
namespace f4m_1424fe790 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool BSPathingLocation_IsAttached() const;
};

// True when there is a part and it says yes.
bool Owner::BSPathingLocation_IsAttached() const
{
    return part && part->Check();
}
}   // namespace f4m_1424fe790

// @f4 0x1424feb30
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:259
namespace f4m_1424feb40 {
struct TreeKey_1424feb40 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_1424feb40 {
    TreeKey_1424feb40 keys[84];
    TreeNode_1424feb40* children[85];
    uint32_t keyCount;
};

struct TreeSplit_1424feb40 {
    TreeKey_1424feb40 key;
    TreeNode_1424feb40* right;
    TreeSplit_1424feb40() : right(0) {}
};

struct TreePosition_1424feb40 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1424feb40(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1424feb40;
void* BSTObjectArenaHeapAlloc_Allocate(Tree_1424feb40* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_1424feb40* tree, TreeNode_1424feb40* node, uint32_t& splitNeeded,
                   TreeSplit_1424feb40& split, const TreeKey_1424feb40& key, const uint64_t& value,
                   TreePosition_1424feb40& position, bool replace);

struct Tree_1424feb40 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_1424feb40* root;
    TreeNode_1424feb40* freeList;

    TreeNode_1424feb40* AllocNode() {
        TreeNode_1424feb40* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1424feb40*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_2(Tree_1424feb40* tree, const TreeKey_1424feb40& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1424feb40* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1424feb40* oldRoot = tree->root;
    TreeSplit_1424feb40 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1424feb40 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_1424feb40* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1424feb40

// @f4 0x142b3a740
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3a750 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3a750

// @f4 0x142b3a7d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3a7e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3a7e0

// @f4 0x142b3a7f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3a800 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3a800
