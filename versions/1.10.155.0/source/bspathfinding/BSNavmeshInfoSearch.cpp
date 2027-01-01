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

// @f4 0x1424fc6c0
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::Allocate<BSNavmeshInfo const *>   bstobjectarena.h:169
namespace f4m_1424fc6d0 {
struct BSTObjectArenaHeapAlloc {};

class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    void* Reserve() throw();
};

typedef AStarNode<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > Node_1424fc6d0;

// src: PC_PDB_2019 0x1424fc6d0
template <>
template <>
Node_1424fc6d0* BSTObjectArena<Node_1424fc6d0, BSTObjectArenaHeapAlloc, 512>::Allocate<const BSNavmeshInfo*>(const BSNavmeshInfo* const& arU0) throw()
{
    void* memory = Reserve();
    return memory ? new (memory) Node_1424fc6d0(arU0) : 0;
}
}   // namespace f4m_1424fc6d0

// @f4 0x1424fc710
// AllocateSufficient<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_1424fc720 {
struct Array_1424fc720 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 8-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_f(Array_1424fc720* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        BSTArrayBase_SetAllocSize(array, functor, capacity, needed, 8);
    }
}
}   // namespace f4m_1424fc720

// @f4 0x1424fc750
// ArrayReverse<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarrayalg.inl:404
namespace f4m_1424fc760 {
struct Owner
{
    char pad0[8];
    void **items;    // +8
};

// src: reasoned (reverses the elements between two indices in place)
void ArrayReverse_f(Owner *self, uint32_t first, uint32_t last)
{
    uint32_t i = first;
    uint32_t j = last;

    while (i < j)
    {
        void **items = self->items;
        void **lo = &items[i];
        void **hi = &items[j];
        void *tmp = *lo;
        *lo = *hi;
        *hi = tmp;
        i++;
        j--;
    }
}
}   // namespace f4m_1424fc760

// @f4 0x1424fc790
// ArrayReverse<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarrayalg.inl:404
namespace f4m_1424fc7a0 {
struct Owner
{
    char pad0[8];
    void **items;    // +8
};

// src: reasoned (reverses the elements between two indices in place)
void ArrayReverse_f(Owner *self, uint32_t first, uint32_t last)
{
    uint32_t i = first;
    uint32_t j = last;

    while (i < j)
    {
        void **items = self->items;
        void **lo = &items[i];
        void **hi = &items[j];
        void *tmp = *lo;
        *lo = *hi;
        *hi = tmp;
        i++;
        j--;
    }
}
}   // namespace f4m_1424fc7a0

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

// @f4 0x1424fca00
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::GetPathToNode<BSScrapArrayAllocator>   astarsearch.h:450
namespace f4m_1424fca10 {
class BSNavmeshInfo;
struct BSIntrusiveRefCounted {
  long uiRefCount;
};
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingDoor();
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *p;
  BSTSmartPointer(const BSTSmartPointer &other) : p(other.p) {
    if (other.p)
      other.p->IncRef();
  }
  ~BSTSmartPointer() {
    T *object = p;
    if (object && !_InterlockedDecrement(&object->uiRefCount))
      delete object;
  }
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
};
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned, unsigned);
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Functor {
    const void **table;
    Allocator *allocator;
  };

public:
  T *data() { return static_cast<T *>(this->pBuffer); }
  static __forceinline void destroy(T *items, unsigned n) {
    if (n) {
      size_t left = n;
      do {
        items->~T();
        ++items;
      } while (--left);
    }
  }
  __forceinline void clear() {
    if (data()) {
      destroy(data(), size);
      size = 0;
    }
  }
  void reserveExtra(unsigned n) {
    unsigned capacity = this->uiAllocSize, requested = this->size + n;
    if (requested > capacity) {
      Functor f = {DAT_142c49db8, this};
      BSTArrayBase_SetAllocSize(this, reinterpret_cast<IAllocatorFunctor &>(f), capacity,
                    requested, sizeof(T));
    }
  }
  void append(const T &item) {
    unsigned capacity = this->uiAllocSize;
    Functor f = {DAT_142c49db8, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                  capacity, sizeof(T));
    f.table = DAT_142c496c8;
    if (i != ~0u) {
      T *slot = data() + i;
      if (slot)
        new (slot) T(item);
    }
  }
  void reverse() {
    if (size > 1) {
      for (unsigned i = 0, j = size - 1; i < j; ++i, --j) {
        T &a = data()[i];
        T &b = data()[j];
        swap(a, b);
      }
    }
  }

private:
  static void swap(const BSNavmeshInfo *&a, const BSNavmeshInfo *&b) {
    const BSNavmeshInfo *tmp = a;
    a = b;
    b = tmp;
  }
  template <class U, class Policy>
  static void swap(BSTSmartPointer<U, Policy> &a,
                   BSTSmartPointer<U, Policy> &b) {
    U *tmp = a.p;
    a.p = b.p;
    b.p = tmp;
  }
};
template <class T, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  T NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  const AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
template <class T, class Link, int bits> class AStarSearch {
public:
  template <class Allocator>
  void GetPathToNode(const AStarNode<T, Link> *apFinalNode,
                     BSTArray<T, Allocator> &arReturnArray,
                     BSTArray<Link, Allocator> &arReturnLinkArray);
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
    DoorLink;
typedef const BSNavmeshInfo *NavLocation;
// src: PC_PDB_2019 0x1424fca10
template <>
template <>
void AStarSearch<NavLocation, DoorLink, 22>::GetPathToNode<
    BSScrapArrayAllocator>(
    const AStarNode<NavLocation, DoorLink> *apFinalNode,
    BSTArray<NavLocation, BSScrapArrayAllocator> &arReturnArray,
    BSTArray<DoorLink, BSScrapArrayAllocator> &arReturnLinkArray) {
  if (!apFinalNode)
    return;
  arReturnArray.clear();
  arReturnLinkArray.clear();
  arReturnArray.reserveExtra(32);
  arReturnLinkArray.reserveExtra(32);
  while (apFinalNode->pParentAStarNode) {
    arReturnArray.append(apFinalNode->NodeData);
    arReturnLinkArray.append(apFinalNode->ParentLink);
    apFinalNode = apFinalNode->pParentAStarNode;
  }
  arReturnArray.append(apFinalNode->NodeData);
  arReturnArray.reverse();
  arReturnLinkArray.reverse();
}
}   // namespace f4m_1424fca10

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

// @f4 0x1424fcfc0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:461
namespace f4m_1424fcfd0 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool BSTBTreePolicy_InsertEntry(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = BSTBTreePolicy_InsertEntry(pool, base, &count, &result, first, second, &item, flag);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = result.first;
        block->word8 = result.second;
        block->word548 = result.third;
        *slot = block;
    }
    pool->total += item.count;
    return found;
}
}   // namespace f4m_1424fcfd0

// @f4 0x1424fd0b0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:507
namespace f4m_1424fd0c0 {
// BSTBTreePolicy_InsertEntryAtRoot: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_2. The pool and its pages
// are private stand-ins in own words (the page layout as BSTBTreePolicy_MoveToNode_2 copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_2(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, bool flag)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    BSTBTreePolicy_InsertEntry_2(this, &current, first, second, third, flag);
}
}   // namespace f4m_1424fd0c0

// @f4 0x1424fd200
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:966
namespace f4m_1424fd210 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_1424fd210
{
    BTreeEntry Entries[84];
    BTreeNode_1424fd210* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x1424fd210
bool BTreeNode_1424fd210::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_1424fd210* node = this;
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
}   // namespace f4m_1424fd210

// @f4 0x1424fd2a0
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::Search<BSScrapArrayAllocator>   astarsearch.h:404
namespace f4m_1424fd2b0 {
// AStarSearch_Search: 195 bytes.
// Stand-in for the object waited on; field names record the offsets used here.
struct WaitContext
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    void*   pending;                // +0x110
    __int64 active;                 // +0x118
    __int64 field120;               // +0x120
    __int64 startTime;              // +0x128
    __int64 timeout;                // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    __int64 field148;               // +0x148
    __int64 field150;               // +0x150
    __int64 field158;               // +0x158
    __int64 field160;               // +0x160
    __int64 field168;               // +0x168
    __int64 field170;               // +0x170
    __int64 field178;               // +0x178
    __int64 field180;               // +0x180
    __int64 field188;               // +0x188
    __int64 field190;               // +0x190
    __int64 field198;               // +0x198
    __int64 field1a0;               // +0x1a0
    __int64 field1a8;               // +0x1a8
    __int64 field1b0;               // +0x1b0
    __int64 field1b8;               // +0x1b8
    __int64 field1c0;               // +0x1c0
    __int64 field1c8;               // +0x1c8
    __int64 field1d0;               // +0x1d0
    __int64 field1d8;               // +0x1d8
    __int64 field1e0;               // +0x1e0
    __int64 field1e8;               // +0x1e8
    __int64 field1f0;               // +0x1f0
    unsigned char state;            // +0x1f8
};

unsigned char BSPathManagerUtils_QIsTaskletThread(WaitContext* self);
void AStarSearch_BuildPathStart(WaitContext* self);
__int64 BSPrecisionTimer_GetTimer();
bool AStarSearch_BuildPathStep(WaitContext* self);
void AStarSearch_GetPathToNode(WaitContext* self, void* item, void* a2, void* a3);

bool AStarSearch_Search(WaitContext* self, void* a2, void* a3, bool a4)
{
    bool flag = a4;
    void* item = nullptr;
    self->state = BSPathManagerUtils_QIsTaskletThread(self);
    AStarSearch_BuildPathStart(self);
    for (;;)
    {
        if (self->active == 0)
            break;
        if (self->timeout != 0 && BSPrecisionTimer_GetTimer() - self->startTime > self->timeout)
            break;
        if (!AStarSearch_BuildPathStep(self))
            continue;
        item = self->pending;
        if (!item)
            break;
        flag = true;
        goto common;
    }
    if (flag)
    {
        item = self->pending;
        flag = false;
common:
        if (item != nullptr && self->active == 0)
            AStarSearch_GetPathToNode(self, item, a2, a3);
        return flag;
    }
    return false;
}
}   // namespace f4m_1424fd2b0

// @f4 0x1424fd380
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:251
namespace f4m_1424fd390 {
struct RequestQueue;
struct RequestKey;
struct RequestData;
struct CompletionContext;

bool BSTBTreePolicy_InsertEntryAtRoot(RequestQueue* queue, const RequestKey* key, const RequestData* data,
                   CompletionContext* completion, bool allowRetry);

bool BSTBTreePolicy_SetAtImpl(RequestQueue* queue, const RequestKey* key, const RequestData* data,
                   CompletionContext* completion)
{
    return BSTBTreePolicy_InsertEntryAtRoot(queue, key, data, completion, false);
}
}   // namespace f4m_1424fd390

// @f4 0x1424fd410
// AStarQueue<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::AStarQueue<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >   astarqueue.h:77
namespace f4m_1424fd420 {
extern "C" {
    void memset(void* dest, void* src, size_t count);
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
    
    memset((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}
}   // namespace f4m_1424fd420

// @f4 0x1424fd520
// BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTSmallArrayHeapAllocator<176> >::BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer   bstarray.inl:43
namespace f4m_1424fd530 {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTArray_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0xb8);
    return self;
}
}   // namespace f4m_1424fd530

// @f4 0x1424fd550
// BSTBTree<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPo   bstbtree.h:1212
namespace f4m_1424fd560 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_1424fd560
{
    void* entries[168];
    PoolBlock_1424fd560* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_1424fd560* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_1424fd560* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_1424fd560* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_1424fd560
{
    void* header;
    BlockPool pool;
};

PoolOwner_1424fd560* BSTBTree_ctor(PoolOwner_1424fd560* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_1424fd560

// @f4 0x1424fd5b0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:212
namespace f4m_1424fd5c0 {
// The allocation helper reserves a block of the given byte size for an owner.
void* BSTObjectArenaHeapAlloc_Allocate(void* owner, uint32_t size);

// Layout of the object being constructed.
struct ConstructedObject {
    int status;
    int kind;
    void* block;
    void* extension;
};

// The block returned by the allocation helper.
struct AllocatedBlock {
    uint8_t reservedBeforeLink[0x540];
    void* link;
    uint8_t reservedBeforeCount[0x7e8 - 0x540 - sizeof(void*)];
    int count;
};

// BSTBTreePolicy_ctor: constructs an object and allocates its 0x800-byte block.
ConstructedObject* BSTBTreePolicy_ctor(ConstructedObject* self)  // src: FUN_ placeholder (unknown real name)
{
    self->status = 0;
    self->block = nullptr;
    self->extension = nullptr;
    self->kind = 0x54;

    AllocatedBlock* block = static_cast<AllocatedBlock*>(BSTObjectArenaHeapAlloc_Allocate(self, 0x800));
    block->count = 0;
    block->link = nullptr;

    self->block = block;
    return self;
}
}   // namespace f4m_1424fd5c0

// @f4 0x1424fd600
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmesh   bsthashmap.h:151
namespace f4m_1424fd610 {
struct BlockAllocator
{
    uint32_t flags;
    uint32_t heapTag;
};

struct WorkBlock
{
    uint8_t primaryStorage[0x540];
    void* pendingWork;
    uint8_t secondaryStorage[0x2a0];
    uint32_t pendingCount;
    uint8_t trailingStorage[0x14];

    WorkBlock() throw()
    {
        pendingCount = 0;
        pendingWork = 0;
    }
};

void* BSTObjectArenaHeapAlloc_Allocate(BlockAllocator* allocator, uint32_t size);

struct WorkBuffer
{
    void* owner;
    struct Storage
    {
        BlockAllocator allocator;
        WorkBlock* block;
        void* overflow;

        Storage()
        {
            allocator.heapTag = 0x54;
            allocator.flags = 0;
            block = 0;
            overflow = 0;
            WorkBlock* memory = static_cast<WorkBlock*>(BSTObjectArenaHeapAlloc_Allocate(&allocator, sizeof(WorkBlock)));
            memory->WorkBlock::WorkBlock();
            block = memory;
        }
    } storage;

    WorkBuffer* BSTHashMapBase_ctor();
};

WorkBuffer* WorkBuffer::BSTHashMapBase_ctor()
{
    storage.Storage::Storage();
    return this;
}
}   // namespace f4m_1424fd610

// @f4 0x1424fd680
// BSTSmallArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,22>::BSTSmallArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSm   bstsmallarray.inl:129
namespace f4m_1424fd690 {
void BSTArrayBase_ctor(BSTArrayBase* base); // constructor

struct Object_1424fd690
{
    Object_1424fd690* BSTSmallArray_ctor();

    uint32_t     flags; // 0x00
    uint8_t      unk04[0xB4];
    BSTArrayBase base;  // 0xB8
};

// Constructor: sets the top flag bit and builds the array base.
Object_1424fd690* Object_1424fd690::BSTSmallArray_ctor()
{
    flags = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_1424fd690

// @f4 0x1424fd7c0
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::~AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount   astarsearch.h:290
namespace f4m_1424fd7d0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTBTreePolicy_dtor(void* self);
extern "C" void BSTObjectArena_dtor(void* self);
extern "C" void* DAT_14302fcb8;

struct Cls_1424fd7d0 {
    void* vtable;
    uint8_t unk08[0x130];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0xb0];
    uint32_t unk1f8;
};

extern "C" void AStarSearch_dtor(Cls_1424fd7d0* self)
{
    self->vtable = &DAT_14302fcb8;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0xb8) = 0;
    }
    BSTArrayBase_dtor(rbx + 0xb8);
    BSTBTreePolicy_dtor(reinterpret_cast<uint8_t*>(self) + 0x50);
    BSTObjectArena_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace f4m_1424fd7d0

// @f4 0x1424fd830
// BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTSmallArrayHeapAllocator<176> >::~BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointe   bstarray.inl:155
namespace f4m_1424fd840 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424fd840 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424fd840 {
    void BSTArray_dtor();

    SmallArrayAllocator_1424fd840 allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray_1424fd840::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1424fd840

// @f4 0x1424fd880
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:237
namespace f4m_1424fd890 {
struct Tag_1424fd890
{
};

struct Pool_1424fd890;

struct Block_1424fd890
{
    char pad[0x540];
    void* items[0x54];      // 0x540
    char pad2[0x7e8 - 0x540 - 0x54 * 8];
    uint32_t count;         // 0x7e8
};

struct Item_1424fd890;

struct Pool_1424fd890
{
    uint32_t state;         // 0x00
    int32_t total;          // 0x04
    Block_1424fd890* current;   // 0x08
    Block_1424fd890* freeList;  // 0x10

    void BSTBTreePolicy_ClearNode(void** item, Tag_1424fd890* tag, bool flag);
    void BSTObjectArenaHeapAlloc_Deallocate(Block_1424fd890* block);
    void BSTBTreePolicy_dtor();
};


void Pool_1424fd890::BSTBTreePolicy_dtor()
{
    Block_1424fd890*& cur = current;
    Block_1424fd890* block = cur;
    if (block)
    {
        Tag_1424fd890 tag;
        uint32_t n = block->count;
        if (n != 0)
        {
            void** item = block->items;
            do
            {
                BSTBTreePolicy_ClearNode(item, &tag, true);
                ++item;
                --n;
            } while (n != 0);
            BSTBTreePolicy_ClearNode(item, &tag, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(block);
        total -= 0x54;
    }
    cur = 0;
    Block_1424fd890* node = freeList;
    while (node)
    {
        Block_1424fd890* b = node;
        node = *(Block_1424fd890**)&node->items[0];
        BSTObjectArenaHeapAlloc_Deallocate(b);
    }
    state = 0;
}
}   // namespace f4m_1424fd890

// @f4 0x1424fd940
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartP   bstobjectarena.h:149
namespace f4m_1424fd950 {
struct RefObj_1424fd950 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_1424fd950 {
    uint64_t leadData[2];
    RefObj_1424fd950* ptr;
    uint64_t tailData[4];
    ~QueueElem_1424fd950() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1424fd950 {
    QueueElem_1424fd950 items[512];
    QueuePage_1424fd950* next;
};

struct PagedQueue_1424fd950 {
    QueuePage_1424fd950* headPage;
    QueuePage_1424fd950** tailNextPtr;
    QueuePage_1424fd950* tailPage;
    QueuePage_1424fd950* freePages;
    QueueElem_1424fd950* writePtr;
    QueueElem_1424fd950* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1424fd950* queue, QueuePage_1424fd950* page);

inline void PagedQueue_1424fd950::ReleaseHeadPage(bool freeMem) {
    QueuePage_1424fd950* next = headPage->next;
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_1424fd950(PagedQueue_1424fd950* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1424fd950();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_1424fd950* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_1424fd950

// @f4 0x1424fda60
// BSTSmallArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,22>::~BSTSmallArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS
namespace f4m_1424fda70 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424fda70 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424fda70 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_1424fda70 allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray_1424fda70::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1424fda70

// @f4 0x1424fdb40
// AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_1424fdb50 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* AStarNode_scalar_deleting_destructor(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1424fdb50

// @f4 0x1424fdbb0
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::`scalar deleting destructor'
namespace f4m_1424fdbc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void AStarSearch_dtor(void*, int);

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
}   // namespace f4m_1424fdbc0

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

// @f4 0x1424fdcd0
// BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTSmallArrayHeapAllocator<176> >::Add   bstarray.inl:584
namespace f4m_1424fdce0 {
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

typedef BSTSmallArrayHeapAllocator<176> SmallPointerStorage_1424fdce0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1424fdce0> SmallPointerAllocator_1424fdce0;

// An array of up to 22 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1424fdce0 : public SmallPointerStorage_1424fdce0
{
public:
    BSTArrayBase base;  // 0xb8
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(SmallPointerArray_1424fdce0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1424fdce0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1424fdce0

// @f4 0x1424fdd50
// AStarQueue<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::AddNode   astarqueue.h:101
namespace f4m_1424fdd60 {
struct SortedNode
{
	float        start;     // 00
	float        length;    // 04
	uint8_t      unk08[0x20];
	SortedNode** prevSlot;  // 28
	SortedNode*  next;      // 30
};

class BucketedList
{
public:
	void AStarQueue_AddNode(SortedNode* a_node);

	float       maxKey;       // 00
	uint32_t    pad04;        // 04
	SortedNode* buckets[20];  // 08
};

void BucketedList::AStarQueue_AddNode(SortedNode* a_node)
{
	float key = a_node->length + a_node->start;
	uint32_t index;
	if (key >= maxKey) {
		index = 19;
	} else {
		index = static_cast<uint32_t>(key * 19.0f / maxKey);
	}
	SortedNode** slot = &buckets[index];
	while (*slot && !((*slot)->length + (*slot)->start >= key))
		slot = &(*slot)->next;
	if (*slot)
		(*slot)->prevSlot = &a_node->next;
	SortedNode* first = *slot;
	a_node->prevSlot = slot;
	a_node->next = first;
	*slot = a_node;
}
}   // namespace f4m_1424fdd60

// @f4 0x1424fddd0
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::AddNode   astarsearch.h:338
namespace f4m_1424fdde0 {
class BSNavmeshInfo;
class BSPathingDoor;
template <class T, class P> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

enum CREATE_ASTARNODE_RESULT
{
    CREATE_ASTARNODE_CREATED = 0,
    CREATE_ASTARNODE_EXISTING = 1,
    CREATE_ASTARNODE_FAILED = 2
};

template <class L, class E>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
};

template <class L, class E>
struct CopyConstructNodeHelper
{
    void* pHeap;
    const L* pData;
};

template <class L, class E>
class AStarQueue
{
public:
    void AddNode(AStarNode<L, E>* apNode);
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarNode<L, E>* AddNode(unsigned __int64 aiKey, const L& aNodeData, float afCost, float afHeuristic);

    char pad[0x10];
    char NodeHeap[0x40];
    char AStarNodeMap[0x18];
    AStarQueue<L, E> SearchQueue;

private:
    template <class H>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const H& aHelper, AStarNode<L, E>*& aNode);

};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPtr;

// src: PC_PDB_2019 0x1424fdde0
template <>
AStarNode<const BSNavmeshInfo*, DoorPtr>* AStarSearch<const BSNavmeshInfo*, DoorPtr, 22>::AddNode(
    unsigned __int64 aiKey, const BSNavmeshInfo* const& aNodeData, float afCost, float afHeuristic)
{
    AStarNode<const BSNavmeshInfo*, DoorPtr>* pastarNode = 0;
    CopyConstructNodeHelper<const BSNavmeshInfo*, DoorPtr> helper = { NodeHeap, &aNodeData };
    switch (GetOrCreateAStarNode(aiKey, afCost, helper, pastarNode))
    {
    case CREATE_ASTARNODE_CREATED:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case CREATE_ASTARNODE_EXISTING:
        break;
    case CREATE_ASTARNODE_FAILED:
        return 0;
    default:
        return 0;
    }
    return pastarNode;
}
}   // namespace f4m_1424fdde0

// @f4 0x1424fde50
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::AddStartNode   astarsearch.h:312
namespace f4m_1424fde60 {
void AStarSearch_AddStartNode(void* object, void* first, void* second, float start, float value);

// Calls AStarSearch_AddStartNode with a start of 0 and the value it is given, the other arguments unchanged.
void AStarSearch_AddStartNode_2(void* object, void* first, void* second, float value)
{
    AStarSearch_AddStartNode(object, first, second, 0.0f, value);
}
}   // namespace f4m_1424fde60

// @f4 0x1424fde70
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::AddStartNode   astarsearch.h:323
namespace f4m_1424fde80 {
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

extern "C" CREATE_ASTARNODE_RESULT_14077ee30 AStarSearch_GetOrCreateAStarNode(AStarSearch_14077ee30*, unsigned long long, float, const CopyConstructNodeHelper_14077ee30&, AStarNode_14077ee30*&);
extern "C" void AStarQueue_AddNode(void*, AStarNode_14077ee30*);

AStarNode_14077ee30* AStarSearch_AddStartNode(AStarSearch_14077ee30* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode_14077ee30* pNode = 0;
    CopyConstructNodeHelper_14077ee30 kHelper;
    kHelper.pHeap = self->kNodeHeap;
    kHelper.pNodeData = aNodeData;
    AStarNode_14077ee30* pResult;
    switch (AStarSearch_GetOrCreateAStarNode(self, aiKey, afCost, kHelper, pNode)) {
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
}   // namespace f4m_1424fde80

// @f4 0x1424fdf00
// BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTSmallArrayHeapAllocator<176> >::AddUninitialized   bstarray.inl:731
namespace f4m_1424fdf10 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0xb0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0xb0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1424fdf10

// @f4 0x1424fdf40
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:151
namespace f4m_1424fdf50 {
struct EntryExtension;

struct EntryAttributes
{
    uint32_t words[4];
};

struct EntryTable
{
    EntryAttributes attributes[84];
    EntryExtension* extensions[85];
};

struct EntryView
{
    EntryAttributes attributes;
    EntryExtension* extension;
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(EntryView* output, const EntryTable* table, uint32_t index)
{
    memcpy_s(&output->attributes, sizeof(EntryAttributes), &table->attributes[index], sizeof(EntryAttributes));
    output->extension = table->extensions[index + 1];
}
}   // namespace f4m_1424fdf50

// @f4 0x1424fdf90
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::Allocate   bstobjectarena.h:160
namespace f4m_1424fdfa0 {
void* BSTObjectArena_Reserve(void* pool);

struct Block_1424fdfa0 {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block_1424fdfa0() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return BSTObjectArena_Reserve(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Takes a block from the pool (BSTObjectArena_Reserve) and clears its fields (all but the one at +0x8); returns the block or null.
Block_1424fdfa0* BSTObjectArena_Allocate(void* pool)
{
    return new (pool) Block_1424fdfa0;
}
}   // namespace f4m_1424fdfa0

// @f4 0x1424fdfd0
// AStarNodeHeap<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,512>::AllocateNode   astarnodeheap.h:110
namespace f4m_1424fdfe0 {
struct BSTObjectArenaHeapAlloc {};

class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    template <class N2, class E2, int S2> friend class AStarNodeHeap;
    void* Reserve() throw();
};

typedef AStarNode<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > Node_1424fdfe0;

template <class N, class E, int S>
class AStarNodeHeap
{
public:
    typedef AStarNode<N, E> Node;
    Node* AllocateNode(const N& arNodeData) throw();

    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, S> arena;
};

// src: PC_PDB_2019 0x1424fdfe0
template <>
Node_1424fdfe0* AStarNodeHeap<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 512>::AllocateNode(const BSNavmeshInfo* const& arNodeData) throw()
{
    void* memory = arena.Reserve();
    return memory ? new (memory) Node_1424fdfe0(arNodeData) : 0;
}
}   // namespace f4m_1424fdfe0

// @f4 0x1424fe020
// AStarNodeHeap<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,512>::AllocateNode   astarnodeheap.h:93
namespace f4m_1424fe030 {
void* BSTObjectArena_Reserve(void* pool);

struct Block_1424fe030 {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block_1424fe030() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return BSTObjectArena_Reserve(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Gets a block from the pool with BSTObjectArena_Reserve and resets its fields, leaving +0x8 alone; returns the block or null.
Block_1424fe030* AStarNodeHeap_AllocateNode(void* pool)
{
    return new (pool) Block_1424fe030;
}
}   // namespace f4m_1424fe030

// @f4 0x1424fe060
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::BuildNodePath   astarsearch.h:489
namespace f4m_1424fe070 {
struct Result;

// Polls a pending operation until it completes or times out.
struct PendingRequest
{
    uint8_t unk000[0x110];
    Result* result;       // 0x110
    void* connection;     // 0x118
    uint8_t unk120[0x8];
    int64_t startTime;    // 0x128
    int64_t timeout;      // 0x130, zero waits forever

    Result* AStarSearch_BuildNodePath();
};

int64_t BSPrecisionTimer_GetTimer();
void AStarSearch_BuildPathStart(PendingRequest* request);
bool AStarSearch_BuildPathStep(PendingRequest* request);

// Starts the request and polls it; returns the result, or null when the connection drops or the timeout passes.
Result* PendingRequest::AStarSearch_BuildNodePath()
{
    AStarSearch_BuildPathStart(this);
    do
    {
        if (!connection)
            return 0;
        if (timeout && BSPrecisionTimer_GetTimer() - startTime > timeout)
            return 0;
    } while (!AStarSearch_BuildPathStep(this));
    return result;
}
}   // namespace f4m_1424fe070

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

// @f4 0x1424fe300
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::CheckSearchTimer   astarsearch.h:237
namespace f4m_1424fe310 {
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
}   // namespace f4m_1424fe310

// @f4 0x1424fe340
// BSTArray<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,BSTSmallArrayHeapAllocator<176> >::Clear   bstarray.inl:1188
namespace f4m_1424fe350 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424fe350 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

struct SmallArray_1424fe350 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_1424fe350 allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray_1424fe350::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1424fe350

// @f4 0x1424fe380
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_1424fe390 {
struct RefObj_1424fe390 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_1424fe390 {
    uint64_t leadData[2];
    RefObj_1424fe390* ptr;
    uint64_t tailData[4];
    ~QueueElem_1424fe390() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1424fe390 {
    QueueElem_1424fe390 items[512];
    QueuePage_1424fe390* next;
};

struct PagedQueue_1424fe390 {
    QueuePage_1424fe390* headPage;
    QueuePage_1424fe390** tailNextPtr;
    QueuePage_1424fe390* tailPage;
    QueuePage_1424fe390* freePages;
    QueueElem_1424fe390* writePtr;
    QueueElem_1424fe390* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1424fe390* queue, QueuePage_1424fe390* page);

inline void PagedQueue_1424fe390::ReleaseHeadPage(bool freeMem) {
    QueuePage_1424fe390* next = headPage->next;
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1424fe390(PagedQueue_1424fe390* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1424fe390();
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
            QueuePage_1424fe390* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1424fe390

// @f4 0x1424fe4d0
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_1424fe4e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct StackEntry {
    uint8_t unk00[0x10];
    NiRefObject* object;
    uint8_t unk18[0x20];
};

struct EntryStack {
    void BSTObjectArena_RemoveHeadPage(bool flag);
    void BSTObjectArena_ClearFront(bool flag);

    StackEntry* base;
    uint8_t unk08[0x20];
    StackEntry* top;
    int32_t depth;
};

// Pops the top entry.
void EntryStack::BSTObjectArena_ClearFront(bool flag) {
    NiRefObject* object = top->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
    ++top;
    if (top >= base + 0x200) {
        BSTObjectArena_RemoveHeadPage(flag);
    }
    --depth;
}
}   // namespace f4m_1424fe4e0

// @f4 0x1424fe530
// CopyConstructNodeHelper<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::Create   astarsearch.h:695
namespace f4m_1424fe540 {
inline void* operator new(size_t, void* p) throw() { return p; }

struct Rest_1424fe540
{
    Rest_1424fe540() throw() : a(0), b(0), c(0), d(0), e(0) {}
    uint64_t a, b, c, d, e;
};

struct Node_1424fe540
{
    explicit Node_1424fe540(const uint64_t& v) throw() : next(0), value(v) {}
    void* next;
    uint64_t value;
    Rest_1424fe540 rest;
};

struct Pool_1424fe540;
Node_1424fe540* BSTObjectArena_Reserve(Pool_1424fe540* pool);

struct Builder_1424fe540
{
    Pool_1424fe540* pool;       // 0x00
    const uint64_t* source;     // 0x08

    Node_1424fe540* CopyConstructNodeHelper_Create();
};

Node_1424fe540* Builder_1424fe540::CopyConstructNodeHelper_Create()
{
    const uint64_t* src = source;
    Node_1424fe540* node = BSTObjectArena_Reserve(pool);
    return node ? new (node) Node_1424fe540(*src) : 0;
}
}   // namespace f4m_1424fe540

// @f4 0x1424fe580
// DefaultConstructNodeHelper<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::Create   astarsearch.h:666
namespace f4m_1424fe590 {
void* BSTObjectArena_Reserve(void* pool);

struct Block_1424fe590 {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block_1424fe590() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return BSTObjectArena_Reserve(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Takes a block from the owner's pool (its first field) and clears its fields except +0x8; returns the block or null.
Block_1424fe590* DefaultConstructNodeHelper_Create(void** owner)
{
    return new (*owner) Block_1424fe590;
}
}   // namespace f4m_1424fe590

// @f4 0x1424fe5e0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:338
namespace f4m_1424fe5f0 {
struct BTreeEntry_1424fe5f0
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode_1424fe5f0
{
    BTreeEntry_1424fe5f0 entries[84];   // 000
    BTreeNode_1424fe5f0* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap_1424fe5f0
{
    uint64_t unk00;   // 00
    BTreeNode_1424fe5f0* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl(const BTreeMap_1424fe5f0* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode_1424fe5f0* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == key)
            {
                value = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1424fe5f0

// @f4 0x1424fe6e0
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::GetOrCreateAStarNode   astarsearch.h:719
namespace f4m_1424fe6f0 {
void AStarSearch_GetOrCreateAStarNode_2(void* object, void* first, void* second, void** member, void* third);

// Calls AStarSearch_GetOrCreateAStarNode_2 with the address of a local holding the object's member at +0x10.
void AStarSearch_GetOrCreateAStarNode_3(char* object, void* first, void* second, void* third)
{
    void* member = object + 0x10;
    AStarSearch_GetOrCreateAStarNode_2(object, first, second, &member, third);
}
}   // namespace f4m_1424fe6f0

// @f4 0x1424fe710
// AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::GetOrCreateAStarNode   astarsearch.h:733
namespace f4m_1424fe720 {
// Identifies the path agent being handed to the tracking helper.
struct AgentContext {
    void* node;
    void* agent;
};

// Helper in another unit of the movement module.
extern "C" int AStarSearch_GetOrCreateAStarNode(void* owner, void* path, float radius, const AgentContext& context, void* request);

// src: reasoned name from the neighbouring MovementPathManagerArbiter::RemoveAgent (modding community)
struct MovementPathManagerArbiter {
    void* field0;
    void* field8;
    void* field10;

    int TrackAgent(void* path, float radius, void* agent, void* request);
};

int MovementPathManagerArbiter::TrackAgent(void* path, float radius, void* agent, void* request) {
    AgentContext context;
    context.node = &this->field10;
    context.agent = agent;
    return AStarSearch_GetOrCreateAStarNode(this, path, radius, context, request);
}
}   // namespace f4m_1424fe720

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

// @f4 0x1424fe7c0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:952
namespace f4m_1424fe7d0 {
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
}   // namespace f4m_1424fe7d0

// @f4 0x1424fe860
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:1100
namespace f4m_1424fe870 {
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
}   // namespace f4m_1424fe870

// @f4 0x1424fe9c0
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1424fe9d0 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x7000];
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
}   // namespace f4m_1424fe9d0

// @f4 0x1424fea70
// BSTObjectArena<AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_1424fea80 {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 28672) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 28672);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 28680);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 28672) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 28672;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 56;
    return res;
}
}   // namespace f4m_1424fea80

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

// @f4 0x1424fed30
// BSTBTreePolicy<unsigned __int64,AStarNode<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> > *,AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTS   bstbtree.h:883
namespace f4m_1424fed40 {
// One 16-byte entry.
struct SlotEntry
{
    uint64_t data[2];
};

// Two parallel tables: 16-byte entries and a word per entry.
struct ParallelTables
{
    SlotEntry entries[84];  // 0x000
    uint64_t header;        // 0x540
    uint64_t words[84];     // 0x548

    void BSTBTreePolicy_ShiftRight(uint32_t first, uint32_t last);
};

// Moves the entries in [first, last) up one place in both tables, freeing slot first.
void ParallelTables::BSTBTreePolicy_ShiftRight(uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count)
    {
        memmove_s(entries + first + 1, count * sizeof(SlotEntry), entries + first, count * sizeof(SlotEntry));
        memmove_s(words + first + 1, count * sizeof(uint64_t), words + first, count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1424fed40

// @f4 0x142b3a6a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3a6b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3a6b0

// @f4 0x142b3a6c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3a6d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3a6d0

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
