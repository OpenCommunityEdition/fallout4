#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>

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
