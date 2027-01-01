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

// @f4 0x1407861f0
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::Allocate<BSFastNavmeshTriLocation>   bstobjectarena.h:169
namespace f4m_140786200 {
// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : id(other.id), kind(other.kind) {}

    uint64_t id;
    uint16_t kind;
};

// What a new entry is made from.
struct EntryData {
    EntryKey key;
    NiPoint3 position;
};

// One entry of the pool.
struct Entry {
    Entry(const EntryData& data) : next(0), key(data.key), position(data.position)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    Entry* next;
    EntryKey key;
    NiPoint3 position;
    uint32_t unknown24;
    uint64_t unknown28;
    void* links[4];
};

struct EntryPool {
    Entry* BSTObjectArena_Allocate(const EntryData& data);
};

Entry* BSTObjectArena_Reserve(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
Entry* EntryPool::BSTObjectArena_Allocate(const EntryData& data)
{
    Entry* entry = BSTObjectArena_Reserve(this);
    return entry ? new (entry) Entry(data) : 0;
}
}   // namespace f4m_140786200

// @f4 0x140786260
// AllocateSufficient<void *,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_140786270 {
struct Void;  // void
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(VoidPtrArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        BSTArrayBase_SetAllocSize(array, allocator, array.capacity, needed, sizeof(Void*));
    }
}
}   // namespace f4m_140786270

// @f4 0x1407862a0
// AllocateSufficient<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1407862b0 {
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
    BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 0x20);
    return;
}
}   // namespace f4m_1407862b0

// @f4 0x1407862e0
// ArrayReverse<void *,BSTArrayHeapAllocator>   bstarrayalg.inl:404
namespace f4m_1407862f0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator>& array, unsigned first, unsigned last);

// src: PC_PDB_2019 0x1407862f0
template <>
void ArrayReverse(BSTArray<void*, BSTArrayHeapAllocator>& array, unsigned first, unsigned last)
{
    for (unsigned leftIndex = first, rightIndex = last; leftIndex < rightIndex; ++leftIndex, --rightIndex) {
        void*& left = array[leftIndex];
        void*& right = array[rightIndex];
        void* value = left;
        left = right;
        right = value;
    }
}
}   // namespace f4m_1407862f0

// @f4 0x140786320
// ArrayReverse<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>   bstarrayalg.inl:404
namespace f4m_140786330 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

struct Cls_140786330 {
    void* data;
};

extern "C" void ArrayReverse_f(Cls_140786330* self, uint32_t first, uint32_t last)
{
    if (first >= last) {
        return;
    }
    uint8_t tmp[0x20];
    uint32_t i = first;
    uint32_t j = last;
    do {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(j) << 5), tmp, 0x20);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace f4m_140786330

// @f4 0x140786380
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearEachImpl<BSTBTreePolicy<unsi   bstbtree.h:359
namespace f4m_140786390 {
struct TraversalNode
{
    uint8_t nodeData[0x540];
    TraversalNode* next;
};

struct TraversalState
{
    uint32_t status;
    TraversalNode* root;
    TraversalNode* allocatedNodes;
};

struct TraversalVisitor;

void BSTBTreePolicy_ClearNode(TraversalState* state, TraversalNode** root, TraversalVisitor* visitor, bool releaseNodes);
void BSTObjectArenaHeapAlloc_Deallocate(TraversalState* state, TraversalNode* node);

void BSTBTreePolicy_ClearEachImpl(TraversalState* state, TraversalVisitor* visitor, bool releaseNodes)
{
    BSTBTreePolicy_ClearNode(state, &state->root, visitor, releaseNodes);
    if (releaseNodes)
    {
        TraversalNode* pending = state->allocatedNodes;
        while (pending)
        {
            TraversalNode* node = pending;
            pending = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(state, node);
        }
    }
    state->status = 0;
}
}   // namespace f4m_140786390

// @f4 0x1407863e0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearNode<BSTBTreePolicy<unsigned   bstbtree.h:1145
namespace f4m_1407863f0 {
struct TreeEntry_1407863f0
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry_1407863f0 entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool_1407863f0
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool_1407863f0* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode(TreePool_1407863f0* pool, TreeNode** nodePtr, void* context, bool release)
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
}   // namespace f4m_1407863f0

// @f4 0x140786540
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::ConstructItems<BSFastNavmeshTriLocation const &>   bstarray.inl:1352
namespace f4m_140786550 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140786550
void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructItems<const BSFastNavmeshTriLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshTriLocation& aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace f4m_140786550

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

// @f4 0x140786840
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::GetPathToNode<BSTArrayHeapAllocator>   astarsearch.h:450
namespace f4m_140786850 {
extern const void *DAT_142c4a948[];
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
  T *data() { return static_cast<T *>(this->Allocator::data); }
  __forceinline void clear() {
    if (data())
      size = 0;
  }
  void reserveExtra(unsigned n) {
    unsigned requested = this->size + n, uiCapacity = this->capacity;
    if (requested > uiCapacity) {
      Functor f = {DAT_142c4a948, this};
      BSTArrayBase_SetAllocSize(this, reinterpret_cast<IAllocatorFunctor &>(f),
                    uiCapacity, requested, sizeof(T));
    }
  }
  void append(const T &item) {
    unsigned uiCapacity = this->capacity;
    Functor f = {DAT_142c4a948, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                  uiCapacity, sizeof(T));
    f.table = DAT_142c496c8;
    if (i != ~0u) {
      T *slot = data() + i;
      if (slot)
        new (slot) T(item);
    }
  }
  unsigned Add(const T &aValue);
};

template <class T> inline void Swap(T &a, T &b) {
  T tmp = a;
  a = b;
  b = tmp;
}
template <class T, class Allocator>
void Reverse(BSTArray<T, Allocator> &arArray) {
  if (arArray.size > 1) {
    for (unsigned i = 0, j = arArray.size - 1; i < j; ++i, --j) {
      Swap(arArray.data()[i], arArray.data()[j]);
    }
  }
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
};
class BSNavmeshInfo;
struct BSFastNavmeshTriLocation {
  struct Tri {
    const BSNavmeshInfo *pNavmeshInfo;
    unsigned short usTriangle;
    Tri(const Tri &r) : pNavmeshInfo(r.pNavmeshInfo), usTriangle(r.usTriangle) {}
  } Triangle;
  NiPoint3 Location;
};
template <>
void Reverse<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>(
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &arArray);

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
// src: PC_PDB_2019 0x140786850
template <>
template <>
void AStarSearch<BSFastNavmeshTriLocation, void *, 3>::GetPathToNode<
    BSTArrayHeapAllocator>(
    const AStarNode<BSFastNavmeshTriLocation, void *> *apFinalNode,
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &arReturnArray,
    BSTArray<void *, BSTArrayHeapAllocator> &arReturnLinkArray) {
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
  arReturnArray.Add(apFinalNode->NodeData);
  Reverse(arReturnArray);
  Reverse(arReturnLinkArray);
}
}   // namespace f4m_140786850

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

// @f4 0x140786d50
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEntry<BSTBTreePolicy<unsign   bstbtree.h:461
namespace f4m_140786d60 {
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
}   // namespace f4m_140786d60

// @f4 0x140786e40
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::InsertEntryAtRoot<BSTBTreePolicy<   bstbtree.h:507
namespace f4m_140786e50 {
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
}   // namespace f4m_140786e50

// @f4 0x140786f40
// Reverse<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>   bstarrayalg.inl:415
namespace f4m_140786f50 {
extern "C" void BSTArrayInternal_SwapElements(void* dst, void* src, void* tmp, uint32_t size);

struct Cls_140786f50 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" void Reverse_f(Cls_140786f50* self)
{
    uint32_t count = self->count;
    if (count <= 1) {
        return;
    }
    uint32_t i = 0;
    uint32_t n = count - 1;
    if (n == 0) {
        return;
    }
    uint8_t tmp[0x20];
    do {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(n) << 5), tmp, 0x20);
        ++i;
        --n;
    } while (i < n);
}
}   // namespace f4m_140786f50

// @f4 0x140786fa0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::Search<BSTBTreePolicy<unsigned __   bstbtree.h:966
namespace f4m_140786fb0 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode_140786fb0
{
    BTreeEntry Entries[84];
    BTreeNode_140786fb0* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x140786fb0
bool BTreeNode_140786fb0::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode_140786fb0* node = this;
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
}   // namespace f4m_140786fb0

// @f4 0x140787040
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::Search<BSTArrayHeapAllocator>   astarsearch.h:404
namespace f4m_140787050 {
bool BSPathManagerUtils_QIsTaskletThread();
int64_t BSPrecisionTimer_GetTimer();

struct Unk140787050
{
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
    void* unk110;
    int64_t unk118;
    int64_t unk120;
    int64_t unk128;
    int64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool unk160;
};

void AStarSearch_BuildPathStart(Unk140787050* self);
bool AStarSearch_BuildPathStep(Unk140787050* self);
void AStarSearch_GetPathToNode(Unk140787050* self, void* item, void* arg1, void* arg2);

bool AStarSearch_Search(Unk140787050* self, void* arg1, void* arg2, bool force)
{
    self->unk160 = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_BuildPathStart(self);
    bool result;
    void* item;
    do {
        if (!self->unk118 || (self->unk130 && BSPrecisionTimer_GetTimer() - self->unk128 > self->unk130))
            goto timeout;
    } while (!AStarSearch_BuildPathStep(self));
    item = self->unk110;
    if (item) {
        result = true;
        goto process;
    }
timeout:
    if (force) {
        item = self->unk110;
        result = false;
    } else {
        return false;
    }
process:
    if (item && !self->unk118)
        AStarSearch_GetPathToNode(self, item, arg1, arg2);
    return result;
}
}   // namespace f4m_140787050

// @f4 0x140787120
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::SetAtImpl<BSTBTreePolicy<unsigned   bstbtree.h:251
namespace f4m_140787130 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_140787130

// @f4 0x1407871c0
// AStarQueue<BSFastNavmeshTriLocation,void *>::AStarQueue<BSFastNavmeshTriLocation,void *>   astarqueue.h:77
namespace f4m_1407871d0 {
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
}   // namespace f4m_1407871d0

// @f4 0x1407871f0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::AStarSearch<BSFastNavmeshTriLocation,void *,3>   astarsearch.h:281
namespace f4m_140787200 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;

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
    char pad13c[0x1c];
    BSTArrayBase_FUN_141b10d00 arr;
    uint32_t pad15c;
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
    bool bIsRunningInTasklet;               // 0x160
};

// src: PC_PDB_2019 0x140787200
template <>
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace f4m_140787200

// @f4 0x1407872d0
// BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >::BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_1407872e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1407872e0

// @f4 0x140787300
// BSTArray<void *,BSTArrayHeapAllocator>::BSTArray<void *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140787310 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140787310

// @f4 0x140787320
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140787330 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140787330

// @f4 0x140787340
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140787350 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140787350

// @f4 0x140787360
// BSTBTree<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTree<unsigned __int64,AStarNode<BSF   bstbtree.h:1212
namespace f4m_140787370 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_140787370
{
    void* entries[168];
    PoolBlock_140787370* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_140787370* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_140787370* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_140787370* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_140787370
{
    void* header;
    BlockPool pool;
};

PoolOwner_140787370* BSTBTree_ctor(PoolOwner_140787370* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_140787370

// @f4 0x1407873c0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::BSTBTreePolicy<unsigned __int64,A   bstbtree.h:212
namespace f4m_1407873d0 {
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
}   // namespace f4m_1407873d0

// @f4 0x140787410
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriL   bsthashmap.h:151
namespace f4m_140787420 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_140787420
{
    void* entries[168];
    PoolBlock_140787420* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_140787420* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_140787420* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_140787420* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_140787420
{
    void* header;
    BlockPool pool;
};

PoolOwner_140787420* BSTHashMapBase_ctor(PoolOwner_140787420* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_140787420

// @f4 0x140787490
// BSTSmallArray<AStarNode<BSFastNavmeshTriLocation,void *> *,3>::BSTSmallArray<AStarNode<BSFastNavmeshTriLocation,void *> *,3>   bstsmallarray.inl:129
namespace f4m_1407874a0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1407874a0

// @f4 0x1407875c0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::~AStarSearch<BSFastNavmeshTriLocation,void *,3>   astarsearch.h:290
namespace f4m_1407875d0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTBTreePolicy_dtor(void* self);
extern "C" void BSTObjectArena_dtor(void* self);
extern "C" void* DAT_142d001e8;

struct Cls_1407875d0 {
    void* vtable;
    uint8_t unk08[0x08];
    uint8_t unk10[0x128];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0x10];
    uint32_t unk158;
};

extern "C" void AStarSearch_dtor(Cls_1407875d0* self)
{
    self->vtable = &DAT_142d001e8;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x20) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x20);
    BSTBTreePolicy_dtor(reinterpret_cast<uint8_t*>(self) + 0x50);
    BSTObjectArena_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace f4m_1407875d0

// @f4 0x140787630
// BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >::~BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_140787640 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140787640 {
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140787640 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_140787640 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140787640::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140787640

// @f4 0x140787670
// BSTArray<void *,BSTArrayHeapAllocator>::~BSTArray<void *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140787680 {
struct Void;  // void
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VoidPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140787680

// @f4 0x1407876b0
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::~BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407876c0 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshTriLocationArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407876c0

// @f4 0x1407876f0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140787700 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140787700 {
    virtual ~RefCountedItem_140787700();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140787700 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor(RefCountedItemArray_140787700* array)
{
    RefCountedItem_140787700** items = static_cast<RefCountedItem_140787700**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140787700* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140787700

// @f4 0x140787780
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::~BSTBTreePolicy<unsigned __int64,   bstbtree.h:237
namespace f4m_140787790 {
struct Item14077e820_140787790
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block14077e820_140787790
{
    Item14077e820_140787790 items[84];
    Block14077e820_140787790* links[85];
    uint32_t count;
};

struct Pool14077e820_140787790
{
    uint32_t used;
    uint32_t capacity;
    Block14077e820_140787790* current;
    Block14077e820_140787790* freeBlocks;
};

void BSTBTreePolicy_ClearNode(Pool14077e820_140787790* pool, Block14077e820_140787790** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(Pool14077e820_140787790* pool, Block14077e820_140787790* block);

void BSTBTreePolicy_dtor(Pool14077e820_140787790* pool)
{
    Block14077e820_140787790* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block14077e820_140787790** link = block->links;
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
    Block14077e820_140787790** head = &pool->freeBlocks;
    Block14077e820_140787790* next = *head;
    while (next)
    {
        Block14077e820_140787790* doomed = next;
        next = next->links[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace f4m_140787790

// @f4 0x140787840
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::~BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>   bstobjectarena.h:149
namespace f4m_140787850 {
struct Slot_140787850 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
};

struct Block_140787850 {
    Slot_140787850 slots[512];
    Block_140787850* next;
};

struct BlockQueue_140787850 {
    Block_140787850* head;
    Block_140787850** tailPtr;
    Block_140787850* tail;
    Block_140787850* freeList;
    Slot_140787850* writeCur;
    Slot_140787850* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_140787850* blk);
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140787850::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot_140787850* end = reinterpret_cast<Slot_140787850*>(&head->next);
        if (readCur >= end) {
            Block_140787850* next = *reinterpret_cast<Block_140787850**>(end);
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
        Block_140787850* next = head->next;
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
        Block_140787850* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140787850

// @f4 0x140787940
// BSTSmallArray<AStarNode<BSFastNavmeshTriLocation,void *> *,3>::~BSTSmallArray<AStarNode<BSFastNavmeshTriLocation,void *> *,3>
namespace f4m_140787950 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140787950 {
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140787950 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140787950 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140787950::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140787950

// @f4 0x140787a30
// AStarNode<BSFastNavmeshTriLocation,void *>::`scalar deleting destructor'
namespace f4m_140787a40 {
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
}   // namespace f4m_140787a40

// @f4 0x140787a80
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::`scalar deleting destructor'
namespace f4m_140787a90 {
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
}   // namespace f4m_140787a90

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

// @f4 0x140787b60
// BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >::Add   bstarray.inl:584
namespace f4m_140787b70 {
extern void* DAT_142c6ca70;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_140787b70 {
    void* vftable;
    void* allocator;
};

struct SmallArray_140787b70 {
    uint32_t m_o0;
    uint32_t m_pad;
    uint64_t* m_o8;
    uint8_t m_pad2[0x10];
    uint8_t m_o20;
};

uint32_t BSTArray_Add(SmallArray_140787b70* pThis, uint64_t* pVal) {
    Functor_140787b70 functor;
    functor.vftable = &DAT_142c6ca70;
    functor.allocator = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o20, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    if (idx != 0xFFFFFFFF) {
        uint64_t* pData = (pThis->m_o0 & 0x80000000) ? (uint64_t*)&pThis->m_o8 : pThis->m_o8;
        uint64_t* pElem = pData + idx;
        if (pElem) {
            *pElem = *pVal;
        }
    }
    return idx;
}
}   // namespace f4m_140787b70

// @f4 0x140787be0
// BSTArray<void *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140787bf0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140787bf0

// @f4 0x140787c40
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140787c50 {
struct Element_140787c50
{
    Element_140787c50(const Element_140787c50& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e) {}

    uint64_t a;     // 0
    uint16_t b;     // 8
    uint16_t padA; uint32_t padB;
    uint32_t c;     // 0x10
    uint32_t d;     // 0x14
    uint32_t e;     // 0x18
};

struct Array_140787c50 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_Add_3(Array_140787c50* array, const Element_140787c50* item)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_140787c50));
    if (index != 0xffffffff)
        new ((Element_140787c50*)array->data + index) Element_140787c50(*item);
    return index;
}
}   // namespace f4m_140787c50

// @f4 0x140787cc0
// AStarQueue<BSFastNavmeshTriLocation,void *>::AddNode   astarqueue.h:101
namespace f4m_140787cd0 {
// AStarQueue_AddNode: inserts a node into a 20-bucket time list. The node's end time (start plus
// duration) picks the bucket (the last one when it is past the list's span), and the node goes in
// before the first node of that bucket that ends no earlier.

struct TimedNode
{
    float start;
    float duration;
    unsigned char pad08[0x38];
    TimedNode** prevLink;
    TimedNode* next;
};

struct TimedBuckets
{
    void AStarQueue_AddNode(TimedNode* a_node);

    float span;
    unsigned int pad04;
    TimedNode* buckets[20];
};

void TimedBuckets::AStarQueue_AddNode(TimedNode* a_node)
{
    float end = a_node->start + a_node->duration;
    unsigned int bucket;
    if (end >= span) {
        bucket = 19;
    } else {
        bucket = static_cast<unsigned int>(static_cast<__int64>(end * 19.0f / span));
    }
    TimedNode** link = &buckets[bucket];
    if (*link) {
        do {
            TimedNode* node = *link;
            if (node->start + node->duration >= end) {
                break;
            }
            link = &node->next;
        } while (*link);
        if (*link) {
            (*link)->prevLink = &a_node->next;
        }
    }
    TimedNode* next = *link;
    a_node->prevLink = link;
    a_node->next = next;
    *link = a_node;
}
}   // namespace f4m_140787cd0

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

// @f4 0x140787f00
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::AddStartNode   astarsearch.h:312
namespace f4m_140787f10 {
// Creates the object from the position.  src: traced callee
extern "C" void* AStarSearch_AddNode(void* self, float f1, float f2, float f3,
                               float f4);

// The object holding the created instance.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x120];
    void* m_pField120;   // +0x120
};

// Creates the instance when it is not present yet.  src: reasoned name
//
// The third incoming float is passed as the callee's fifth (stack) argument
// while 0.0f fills the callee's fourth (xmm3) slot; that is what produces the
// incoming `movss [rsp+0x20], xmm3` followed by `xorps xmm3, xmm3`.
void AStarSearch_AddStartNode(Self* self, float f1, float f2, float f3)
{
    void* pObject = AStarSearch_AddNode(self, f1, f2, 0.0f, f3);
    if (self->m_pField120 == NULL)
        self->m_pField120 = pObject;
}
}   // namespace f4m_140787f10

// @f4 0x140787f30
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::AddStartNode   astarsearch.h:323
namespace f4m_140787f40 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* AStarSearch_AddNode(Object* object, void* second, void* third, void* fourth, float value);

void AStarSearch_AddStartNode_2(Object* object, void* second, void* third, void* fourth, float value)
{
    void* result = AStarSearch_AddNode(object, second, third, fourth, value);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace f4m_140787f40

// @f4 0x140787f70
// BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >::AddUninitialized   bstarray.inl:731
namespace f4m_140787f80 {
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
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140787f80

// @f4 0x140787fb0
// BSTArray<void *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140787fc0 {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VoidPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Void*));
}
}   // namespace f4m_140787fc0

// @f4 0x140787ff0
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140788000 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshTriLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFastNavmeshTriLocation) */);
}
}   // namespace f4m_140788000

// @f4 0x140788030
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140788040 {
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
}   // namespace f4m_140788040

// @f4 0x140788080
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::Allocate   bstobjectarena.h:160
namespace f4m_140788090 {
struct Node {
    void* head; char pad[0x28]; void* a; void* b; void* c; void* d;
    Node* Init() { head = 0; a = 0; b = 0; c = 0; d = 0; return this; }
};
Node* BSTObjectArena_Reserve(void*);
Node* BSTObjectArena_Allocate_2(void* owner) {
    Node* n = BSTObjectArena_Reserve(owner);
    return n ? n->Init() : 0;
}
}   // namespace f4m_140788090

// @f4 0x1407880c0
// AStarNodeHeap<BSFastNavmeshTriLocation,void *,512>::AllocateNode   astarnodeheap.h:110
namespace f4m_1407880d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : id(other.id), kind(other.kind) {}

    uint64_t id;
    uint16_t kind;
};

// What a new entry is made from.
struct EntryData {
    EntryKey key;
    NiPoint3 position;
};

// One entry of the pool.
struct Entry {
    Entry(const EntryData& data) : next(0), key(data.key), position(data.position)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    Entry* next;
    EntryKey key;
    NiPoint3 position;
    uint32_t unknown24;
    uint64_t unknown28;
    void* links[4];
};

struct EntryPool {
    Entry* AStarNodeHeap_AllocateNode(const EntryData& data);
};

Entry* BSTObjectArena_Reserve(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
// AStarNodeHeap<BSFastNavmeshTriLocation,void * __ptr64,512>::AllocateNode in the 2019 PC symbols; placeholder name kept (template: AStarNodeHeap<BSFastNavmeshTriLocation,void * __ptr64,512>::AllocateNode)
Entry* EntryPool::AStarNodeHeap_AllocateNode(const EntryData& data)
{
    Entry* entry = BSTObjectArena_Reserve(this);
    return entry ? new (entry) Entry(data) : 0;
}
}   // namespace f4m_1407880d0

// @f4 0x140788130
// AStarNodeHeap<BSFastNavmeshTriLocation,void *,512>::AllocateNode   astarnodeheap.h:93
namespace f4m_140788140 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriVoidNode {
    TriVoidNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x28];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeHeap : public TriVoidNodeArena {
public:
    TriVoidNode* AllocateNode();
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriVoidNode* TriVoidNodeHeap::AllocateNode()
{
    void* memory = BSTObjectArena_Reserve();
    return memory ? new (memory) TriVoidNode : 0;
}
}   // namespace f4m_140788140

// @f4 0x140788170
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildNodePath   astarsearch.h:489
namespace f4m_140788180 {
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
}   // namespace f4m_140788180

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

// @f4 0x140788410
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::CheckSearchTimer   astarsearch.h:237
namespace f4m_140788420 {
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
}   // namespace f4m_140788420

// @f4 0x140788450
// BSTArray<AStarNode<BSFastNavmeshTriLocation,void *> *,BSTSmallArrayHeapAllocator<24> >::Clear   bstarray.inl:1188
namespace f4m_140788460 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140788460 {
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
};

struct SmallArray_140788460 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140788460 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140788460::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140788460

// @f4 0x140788490
// BSTArray<void *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407884a0 {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VoidPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407884a0

// @f4 0x1407884c0
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407884d0 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFastNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407884d0

// @f4 0x1407884f0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140788500 {
struct ReferencedObject
{
    virtual ~ReferencedObject();
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            delete this;
    }
};

struct ObjectEntries
{
    ReferencedObject** entries;
    uint64_t allocationSize;
    uint32_t count;

    void BSTArray_Clear_2(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(ObjectEntries* entries);

void ObjectEntries::BSTArray_Clear_2(bool releaseStorage)
{
    ReferencedObject** entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                ReferencedObject* object = *entry;
                if (object)
                    object->Release();
                ++entry;
            } while (--remaining);
        }

        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace f4m_140788500

// @f4 0x140788570
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::Clear   bstobjectarena.h:367
namespace f4m_140788580 {
// src: reasoned name from the fixed-size entry storage and linked pages.
struct PagedQueue80 {
    struct Page {
        enum { entrySize = 80, entryCount = 512 };
        uint64_t entryStorage[entryCount][entrySize / sizeof(uint64_t)];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    unsigned char* writeCursor;
    unsigned char* readCursor;
    uint32_t size;
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue80* queue, PagedQueue80::Page* page);

// src: reasoned name from draining the queue and optionally releasing its pages.
void ClearPagedQueue80(PagedQueue80* queue, bool releasePages) {
    while (queue->size != 0) {
        PagedQueue80::Page* page = queue->head;
        queue->readCursor += PagedQueue80::Page::entrySize;
        PagedQueue80::Page** end = &page->next;
        if (queue->readCursor >= reinterpret_cast<unsigned char*>(end)) {
            PagedQueue80::Page* next = *end;
            if (page == queue->tail) {
                queue->writeCursor = nullptr;
                queue->readCursor = nullptr;
                queue->tailLink = &queue->head;
                queue->tail = nullptr;
            } else {
                queue->readCursor = reinterpret_cast<unsigned char*>(next);
            }

            if (releasePages) {
                BSTObjectArenaHeapAlloc_Deallocate(queue, page);
            } else {
                *end = queue->freePages;
                queue->freePages = queue->head;
            }
            queue->head = next;
        }
        --queue->size;
    }

    while (queue->head != nullptr) {
        PagedQueue80::Page* next = queue->head->next;
        if (queue->head == queue->tail) {
            queue->writeCursor = nullptr;
            queue->readCursor = nullptr;
            queue->tailLink = &queue->head;
            queue->tail = nullptr;
        } else {
            queue->readCursor = reinterpret_cast<unsigned char*>(next);
        }

        if (releasePages) {
            BSTObjectArenaHeapAlloc_Deallocate(queue, queue->head);
        } else {
            queue->head->next = queue->freePages;
            queue->freePages = queue->head;
        }
        queue->head = next;
    }

    queue->tail = nullptr;
    queue->writeCursor = nullptr;
    queue->readCursor = nullptr;
    queue->tailLink = &queue->head;

    if (releasePages) {
        while (queue->freePages != nullptr) {
            PagedQueue80::Page* next = queue->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(queue, queue->freePages);
            queue->freePages = next;
        }
    }
}
}   // namespace f4m_140788580

// @f4 0x1407886a0
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_1407886b0 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaHeapAlloc_Deallocate(void* block);
};

// A stand-in for AStarNode<BSFastNavmeshTriLocation,void*> (80 bytes, the front pointer's step).  src: reasoned
struct AStarNodeBSFastNavmeshTriLocationVoidItem {
    uint8_t bytes[0x50];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    // BSTObjectArena::RemoveHeadPage  // src: modding community (Buffout 4 PDB)
    void BSTObjectArena_RemoveHeadPage(bool freePage);

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page.
// src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSFastNavmeshTriLocationVoidItem, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool freePage)
{
    ++front;
    if (front >= head->items + 512) {
        BSTObjectArena_RemoveHeadPage(freePage);
    }
    --size;
}
}   // namespace f4m_1407886b0

// @f4 0x1407886e0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ClearImpl   bstbtree.h:401
namespace f4m_1407886f0 {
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
}   // namespace f4m_1407886f0

// @f4 0x1407887b0
// DefaultConstructNodeHelper<BSFastNavmeshTriLocation,void *>::Create   astarsearch.h:666
namespace f4m_1407887c0 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriVoidNode {
    TriVoidNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x28];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TriVoidNodeHelper {
public:
    TriVoidNode* Create();

    TriVoidNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriVoidNode* TriVoidNodeHelper::Create()
{
    void* memory = arena->BSTObjectArena_Reserve();
    return memory ? new (memory) TriVoidNode : 0;
}
}   // namespace f4m_1407887c0

// @f4 0x1407887f0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140788800 {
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
}   // namespace f4m_140788800

// @f4 0x140788860
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140788870 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140788870
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_140788870* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140788870

// @f4 0x1407888c0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::GetAtImpl   bstbtree.h:338
namespace f4m_1407888d0 {
struct BTreeEntry_1407888d0
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode_1407888d0
{
    BTreeEntry_1407888d0 entries[84];   // 000
    BTreeNode_1407888d0* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap_1407888d0
{
    uint64_t unk00;   // 00
    BTreeNode_1407888d0* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl(const BTreeMap_1407888d0* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode_1407888d0* node = map->root;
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
}   // namespace f4m_1407888d0

// @f4 0x1407889d0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::GetOrCreateAStarNode   astarsearch.h:719
namespace f4m_1407889e0 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_2(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_GetOrCreateAStarNode_3(Entry* object, void* source, void* count, void* context)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode_2(object, source, count, results, context);
}
}   // namespace f4m_1407889e0

// @f4 0x140788a00
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::GetOrCreateAStarNode   astarsearch.h:733
namespace f4m_140788a10 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_GetOrCreateAStarNode_4(Entry* object, void* source, void* count, void* context, void* result)
{
    void* results[2];
    results[0] = &object->unknown010;
    results[1] = context;
    AStarSearch_GetOrCreateAStarNode(object, source, count, results, result);
}
}   // namespace f4m_140788a10

// @f4 0x140788a30
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::MoveToNode   bstbtree.h:952
namespace f4m_140788a40 {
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
}   // namespace f4m_140788a40

// @f4 0x140788ad0
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::NewNode   bstbtree.h:1100
namespace f4m_140788ae0 {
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
}   // namespace f4m_140788ae0

// @f4 0x140788ca0
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140788cb0 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xa000];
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
}   // namespace f4m_140788cb0

// @f4 0x140788d50
// BSTObjectArena<AStarNode<BSFastNavmeshTriLocation,void *>,BSTObjectArenaHeapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_140788d60 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xa000];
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
    if (!t || q->cur == (char*)t + 0xa000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0xa008);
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
    q->cur += 0x50;
    return slot;
}
}   // namespace f4m_140788d60

// @f4 0x140788e00
// BSTArray<void *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140788e10 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140788e10

// @f4 0x140788e40
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140788e50 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_140788e50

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

// @f4 0x140789070
// BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,void *> *,AStarSearch<BSFastNavmeshTriLocation,void *,3>::MapEntry,BSTObjectArenaHeapAlloc,2048,0>::ShiftRight   bstbtree.h:883
namespace f4m_140789080 {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable_140789080
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable_140789080* table = static_cast<SlotTable_140789080*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace f4m_140789080

// @f4 0x140789110
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140789120 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t size);

extern "C" void BSTArray_Swap(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* dest = base + (static_cast<uint64_t>(destIndex) << 5);
    uint8_t* src = base + (static_cast<uint64_t>(srcIndex) << 5);
    uint8_t out[0x20];
    BSTArrayInternal_SwapElements(dest, src, out, 0x20);
}
}   // namespace f4m_140789120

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
