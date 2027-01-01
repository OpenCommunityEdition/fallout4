#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>

// @f4 0x140785800
// NavMeshSearchFitSphere::NavMeshSearchFitSphere   navmeshsearchfitsphere.cpp:32
namespace f4m_140785810 {
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator { BSTArrayHeapAllocator_FUN_141b10fd0() throw(); };
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };

struct BSFastNavmeshTriLocation;
class BSPathingAvoidNodeArray;

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
struct NavmeshPtrArray : BSTArrayHeapAllocator_FUN_141b10fd0, BSTArrayBase_FUN_141b10d00
{
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    char pad08[0x168 - 8];
};

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3>
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();

    NiPoint3 SearchCenter;                      // 0x168
    float fSearchRadius;                        // 0x174
    float fSphereRadius;                        // 0x178
    NavmeshPtrArray keepMeshesAround;           // 0x180
    BSPathingAvoidNodeArray* pAvoidNodeArray;   // 0x198
    bool bAllowWaterTriangles;                  // 0x1a0
    unsigned char ucActorTraversalFlags;        // 0x1a1
};

// src: PC_PDB_2019 0x140785810
NavMeshSearchFitSphere::NavMeshSearchFitSphere()
    : SearchCenter(NiPoint3_ZERO), fSearchRadius(0.0f), fSphereRadius(0.0f), pAvoidNodeArray(0), bAllowWaterTriangles(true), ucActorTraversalFlags(3)
{
}
}   // namespace f4m_140785810

// @f4 0x1407858a0
// NavMeshSearchFitSphere::~NavMeshSearchFitSphere   navmeshsearchfitsphere.cpp:37
namespace f4m_1407858b0 {
struct Member180
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x178];
	Member180 k180;
};
extern void* DAT_142d00208[];
void BSTArray_dtor(void* apThis);
void AStarSearch_dtor(Object* apThis);

void NavMeshSearchFitSphere_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d00208;
	BSTArray_dtor(&apThis->k180);
	AStarSearch_dtor(apThis);
}
}   // namespace f4m_1407858b0

// @f4 0x1407861d0
// `anonymous namespace'::MakeUniqueID   navmeshsearchfitsphere.cpp:47
namespace f4m_1407861e0 {
// Reasoned: a 32-bit key: virtual 0x08 in the high half, the given 16 bits in the low half.
class FUN_1407861e0_Object
{
public:
    virtual void     Unk00();
    virtual uint32_t GetHigh(); // 0x08

    uint32_t MakeUniqueID_f(uint16_t low);
};

uint32_t FUN_1407861e0_Object::MakeUniqueID_f(uint16_t low)
{
    return (GetHigh() << 16) | low;
}
}   // namespace f4m_1407861e0

// @f4 0x140786680
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::GetOrCreateAStarNode<CopyConstructNodeHelper<BSFastNavmeshTriLocation,void *> >   astarsearch.h:610
namespace f4m_140786690 {
struct TimedNode {
    float time;
    char pad[0x2c];
    uint64_t key;
    char pad2[8];
    TimedNode** slot;
    TimedNode* link;
};

struct TimedMap {
    char pad[0x50];
    char table[1];
};

struct Pool;

bool BSTBTreePolicy_GetAtImpl(void* table, uint64_t* key, TimedNode** out);
TimedNode* CopyConstructNodeHelper_Create(Pool* pool);
void BSTBTreePolicy_SetAtImpl(void* table, uint64_t* key, TimedNode** out);

// Records a timestamp for a key; returns 0 if new, 1 if updated, 2 if not newer.
int AStarSearch_GetOrCreateAStarNode(TimedMap* self, uint64_t key, float time, Pool* pool, TimedNode** out)
{
    void* table = self->table;
    int result;
    if (BSTBTreePolicy_GetAtImpl(table, &key, out)) {
        TimedNode* node = *out;
        if (time >= node->time) {
            result = 2;
        } else {
            if (node->slot) {
                *node->slot = node->link;
            }
            if (node->link) {
                node->link->slot = node->slot;
            }
            node->slot = 0;
            node->link = 0;
            (*out)->time = time;
            result = 1;
        }
    } else {
        *out = CopyConstructNodeHelper_Create(pool);
        (*out)->key = key;
        (*out)->time = time;
        BSTBTreePolicy_SetAtImpl(table, &key, out);
        result = 0;
    }
    return result;
}
}   // namespace f4m_140786690

// @f4 0x140786750
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSFastNavmeshTriLocation,void *> >   astarsearch.h:610
#pragma push_macro("AStarNode_140786760")
#pragma push_macro("AStarSearch_140786760")
#pragma push_macro("BSFastNavmeshTriLocation_140786760")
#pragma push_macro("BSTBTreePolicy_140786760")
#pragma push_macro("BSTObjectArenaHeapAlloc_140786760")
#pragma push_macro("BSTObjectArena_140786760")
namespace f4m_140786760 {
// addr: 0x140786760
// src: Fallout AStarSearch::GetOrCreateAStarNode (PC_PDB_2019 0x140786760)
// AStarSearch<BSFastNavmeshTriLocation,void*,3>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSFastNavmeshTriLocation,void*> >
// Shared/Pathfinding/Searches/NavMeshSearchFitSphere.cpp
// Looks up the node for a key; lowers the cost of an existing node and unlinks it
// from its open list, or creates a fresh node and inserts it into the map.

#define BSFastNavmeshTriLocation_140786760 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation_140786760
{
    char pad00[0x28];
};

#define AStarNode_140786760 AStarNode
template <class T, class Edge>
class AStarNode_140786760
{
public:
    float fCost;                             // +0x00
    float fHeuristic;                        // +0x04
    T NodeData;                              // +0x08
    unsigned __int64 iKey;                   // +0x30
    AStarNode_140786760* pParentAStarNode;   // +0x38
    AStarNode_140786760** ppPrevNode;        // +0x40
    AStarNode_140786760* pNextNode;          // +0x48

    AStarNode_140786760()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) // unlinked
    { }

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

typedef AStarNode_140786760<BSFastNavmeshTriLocation_140786760, void*> NavNode_140786760;

#define BSTObjectArenaHeapAlloc_140786760 BSTObjectArenaHeapAlloc
struct BSTObjectArenaHeapAlloc_140786760
{
};

enum CREATE_ASTARNODE_RESULT_140786760
{
    CAR_NEW_140786760 = 0,
    CAR_UPDATED_140786760 = 1,
    CAR_EXISTING_140786760 = 2
};

#define AStarSearch_140786760 AStarSearch
template <class T, class Data, int N>
class AStarSearch_140786760;

struct DefaultConstructNodeHelper_140786760;

#define BSTObjectArena_140786760 BSTObjectArena
template <class T, class Alloc, int Size>
class BSTObjectArena_140786760
{
    friend CREATE_ASTARNODE_RESULT_140786760 AStarSearch_GetOrCreateAStarNode_2(AStarSearch_140786760<BSFastNavmeshTriLocation_140786760, void*, 3>* apThis, unsigned __int64 aiKey, float afCost,
        const DefaultConstructNodeHelper_140786760& arHelper, NavNode_140786760*& arpRetNode);

private:
    void* Reserve();
};

struct DefaultConstructNodeHelper_140786760
{
    BSTObjectArena_140786760<NavNode_140786760, BSTObjectArenaHeapAlloc_140786760, 512>& rHeap;  // +0x00

};

#define BSTBTreePolicy_140786760 BSTBTreePolicy
template <class K, class V, class Entry, class Alloc, int Order, int Flags>
class BSTBTreePolicy_140786760
{
public:
    bool GetAtImpl(const K& arKey, V& arValue) const;
    bool SetAtImpl(const K& arKey, const V& arValue);
};

#define AStarSearch_140786760 AStarSearch
template <class T, class Data, int N>
class AStarSearch_140786760
{
public:
    struct MapEntry;
    char pad00[0x50];
    BSTBTreePolicy_140786760<unsigned __int64, NavNode_140786760*, MapEntry, BSTObjectArenaHeapAlloc_140786760, 2048, 0> NodeMap;  // +0x50
};

typedef AStarSearch_140786760<BSFastNavmeshTriLocation_140786760, void*, 3> NavSearch_140786760;


CREATE_ASTARNODE_RESULT_140786760 AStarSearch_GetOrCreateAStarNode_2(NavSearch_140786760* apThis, unsigned __int64 aiKey, float afCost,
    const DefaultConstructNodeHelper_140786760& arHelper, NavNode_140786760*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT_140786760 eResult;
    if (apThis->NodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = CAR_EXISTING_140786760;
        }
        else
        {
            NavNode_140786760* pNode = arpRetNode;
            if (pNode->ppPrevNode)
                *pNode->ppPrevNode = pNode->pNextNode;
            if (pNode->pNextNode)
                pNode->pNextNode->ppPrevNode = pNode->ppPrevNode;
            pNode->ppPrevNode = nullptr;
            pNode->pNextNode = nullptr;
            arpRetNode->fCost = afCost;
            eResult = CAR_UPDATED_140786760;
        }
    }
    else
    {
        arpRetNode = new (arHelper.rHeap.Reserve()) NavNode_140786760();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        apThis->NodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = CAR_NEW_140786760;
    }
    return eResult;
}
}   // namespace f4m_140786760
#pragma pop_macro("AStarNode_140786760")
#pragma pop_macro("AStarSearch_140786760")
#pragma pop_macro("BSFastNavmeshTriLocation_140786760")
#pragma pop_macro("BSTBTreePolicy_140786760")
#pragma pop_macro("BSTObjectArenaHeapAlloc_140786760")
#pragma pop_macro("BSTObjectArena_140786760")

// @f4 0x140786a20
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEntry<BSTBTreePolicy<unsign   bstbtree.h:531
namespace f4m_140786a30 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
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
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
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
    page->putEntry(last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 41);
      BSTBTreePolicy_ShiftRight(page, last, 41);
      page->putEntry(last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 42);
        BSTBTreePolicy_MoveToNode(right, 0, page, 43, distance - 1);
        right->putEntry(distance - 1, next);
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
}   // namespace f4m_140786a30

// @f4 0x140787ae0
// NavMeshSearchFitSphere::`scalar deleting destructor'
namespace f4m_140787af0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d00208[];
void BSTArray_dtor(void* ptr);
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

void* NavMeshSearchFitSphere_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142d00208;
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 384);
    AStarSearch_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140787af0

// @f4 0x140787d40
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::AddNode   astarsearch.h:338
namespace f4m_140787d50 {

class BSNavmesh;
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        Location = other.Location;
    }
};

template<class Data, class Link>
class AStarNode
{
public:
    float fCost, fHeuristic;
    Data NodeData;
    Link ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    explicit AStarNode(const Data& data)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(data), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}


};

struct BSTObjectArenaHeapAlloc {};
template<class Item, class Alloc, int Capacity>
class BSTObjectArena : public Alloc
{
    template<class, class, int> friend class AStarNodeHeap;
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
};

template<class Data, class Link, int Capacity>
class AStarNodeHeap
{
    typedef AStarNode<Data, Link> Node;
    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, Capacity> Arena;
public:
    Node* AllocateNode(const Data& data)
    {
        return new (Arena.Reserve()) Node(data);
    }
};

template<class Data, class Link>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<Data, Link, 512>& rHeap;
    const Data& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<Data, Link, 512>& arHeap, const Data& arNodeData)
        : rHeap(arHeap), rNodeData(arNodeData) {}

    AStarNode<Data, Link>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

enum CREATE_ASTARNODE_RESULT
{
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class Key, class Value, class Entry, class Alloc, int PageSize, int Flags>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor
    {
        Value& rValueStore;
        void operator()(const Value& value) { rValueStore = value; }
    };

    template<class Functor>
    static bool Search(const Node* branch, const Key& key, Functor& extract)
    {
        do
        {
            unsigned count = branch->uiUsedEntries;
            unsigned low = 0, high = count;
            while (low < high)
            {
                unsigned middle = (low + high) / 2;
                if (key <= branch->Entries[middle].key)
                    high = middle;
                else
                    low = middle + 1;
            }

            if (high < count && branch->Entries[high].key == key)
            {
                extract(branch->Entries[high].value);
                return true;
            }
            branch = branch->pNodes[high];
        } while (branch);
        return false;
    }
    template<class Functor>
    bool SearchAtRoot(const Key& key, Functor& extract) const
    {
        return pRoot && Search(pRoot, key, extract);
    }
    bool GetAtImpl(const Key& key, Value& out) const
    {
        ExtractValueFunctor extract = { out };
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const Key&, const Value&);
};

template<class Key, class Value, class Policy>
struct BSTHashMapTraits {};

template<class Traits, class Policy>
class BSTHashMapBase : public Traits, public Policy {};

template<class Data, class Link>
class AStarQueue
{
public:
    void RemoveNode(AStarNode<Data, Link>* node)
    {
        if (node->ppPrevNode)
            *node->ppPrevNode = node->pNextNode;
        if (node->pNextNode)
            node->pNextNode->ppPrevNode = node->ppPrevNode;
        node->ppPrevNode = nullptr;
        node->pNextNode = nullptr;
    }
    void AddNode(AStarNode<Data, Link>*);
};

class AStarSearchBase
{
    unsigned refCount;
};

template<class Data, class Link, int N>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    typedef AStarNode<Data, Link> Node;
    struct MapEntry
    {
        uint64_t key;
        Node* value;
    };
    typedef BSTBTreePolicy<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> Policy;
    AStarNodeHeap<Data, Link, 512> NodeHeap;
    BSTHashMapBase<BSTHashMapTraits<uint64_t, Node*, Policy>, Policy> AStarNodeMap;
    AStarQueue<Data, Link> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t aiKey, float afCost,
                                                 const Helper& arHelper, Node*& arpRetNode)
    {
        if (AStarNodeMap.GetAtImpl(aiKey, arpRetNode))
        {
            if (afCost >= arpRetNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(arpRetNode);
            arpRetNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }

        arpRetNode = arHelper.Create();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        AStarNodeMap.SetAtImpl(aiKey, arpRetNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    Node* AddNode(uint64_t, const Data&, float, float);
};

// src: PC_PDB_2019 0x140787d50
template<>
AStarNode<BSFastNavmeshTriLocation, void*>*
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddNode(
    uint64_t aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    Node* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost,
        CopyConstructNodeHelper<BSFastNavmeshTriLocation, void*>(NodeHeap, aNodeData), pastarNode))
    {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace f4m_140787d50

// @f4 0x1407881d0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart   astarsearch.h:502
namespace f4m_1407881e0 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x40];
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
}   // namespace f4m_1407881e0

// @f4 0x140788e90
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::SetAtImpl   bstbtree.h:259
namespace f4m_140788ea0 {
struct Tree_1407854d0;

struct TreeKey_140788ea0 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_140788ea0 {
    TreeKey_140788ea0 keys[84];
    TreeNode_140788ea0* children[85];
    uint32_t keyCount;
};

struct TreeSplit_140788ea0 {
    TreeKey_140788ea0 key;
    TreeNode_140788ea0* right;
    TreeSplit_140788ea0() : right(0) {}
};

struct TreePosition_140788ea0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_140788ea0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_140788ea0;
void* BSTObjectArenaHeapAlloc_Allocate(Tree_1407854d0*,uint32_t);
bool BSTBTreePolicy_InsertEntry(Tree_140788ea0* tree, TreeNode_140788ea0* node, uint32_t& splitNeeded,
                   TreeSplit_140788ea0& split, const TreeKey_140788ea0& key, const uint64_t& value,
                   TreePosition_140788ea0& position, bool replace);

struct Tree_140788ea0 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_140788ea0* root;
    TreeNode_140788ea0* freeList;

    TreeNode_140788ea0* AllocNode() {
        TreeNode_140788ea0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_140788ea0*)BSTObjectArenaHeapAlloc_Allocate((Tree_1407854d0*)this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl(Tree_140788ea0* tree, const TreeKey_140788ea0& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_140788ea0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_140788ea0* oldRoot = tree->root;
    TreeSplit_140788ea0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_140788ea0 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_140788ea0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_140788ea0

// @f4 0x140789160
// TraversalFlagsAreCompatible   bspathingactorattributes.h:212
namespace f4m_140789170 {
// src: reasoned name; flag predicate over two one-byte flag sets.
bool TraversalFlagsAreCompatible(uint8_t c, uint8_t d)
{
    bool notC4 = !((c >> 4) & 1);
    bool c3 = ((c >> 3) & 1) != 0;
    bool c1 = ((c >> 1) & 1) != 0;
    bool d0 = (d & 1) != 0;
    bool d2 = ((d >> 2) & 1) != 0;
    bool d4 = (d & 0x10) != 0;

    return (!d4 || c3) && (!d0 || notC4) && (!d2 || c1 || c3);
}
}   // namespace f4m_140789170
