#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14078c1a0
// NavMeshSearchMaxCost::NavMeshSearchMaxCost   navmeshsearchmaxcost.cpp:104
namespace f4m_14078c1b0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1b0];
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
	unsigned int u1d0;
	unsigned char u1d4;
};

extern void* DAT_142d00380[];
void BSNavmeshSearch_ctor();

Object* NavMeshSearchMaxCost_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSNavmeshSearch_ctor();
	apThis->u1b8 = auiArg1;
	apThis->u1c0 = auiArg3;
	apThis->pVtable = DAT_142d00380;
	apThis->u1c8 = auiArg2;
	apThis->u1d0 = 0;
	apThis->u1d4 = 0;
	return apThis;
}
}   // namespace f4m_14078c1b0

// @f4 0x14078c220
// NavMeshSearchMaxCost::~NavMeshSearchMaxCost   navmeshsearchmaxcost.cpp:110
namespace f4m_14078c230 {
struct DispatchObject14078c230 { const void* dispatch; };
extern const char DAT_142d00380[];
void BSNavmeshSearch_dtor(DispatchObject14078c230* self);

void NavMeshSearchMaxCost_dtor(DispatchObject14078c230* self)
{
    self->dispatch = DAT_142d00380;
    BSNavmeshSearch_dtor(self);
}
}   // namespace f4m_14078c230

// @f4 0x14078ca00
// NavMeshSearchMaxCost::IsGoalNode   navmeshsearchmaxcost.cpp:214
namespace f4m_14078ca10 {
// Reasoned: the check runs only when enabled (0x1d4).
struct FUN_14078ca10_Object
{
    bool BSNavmeshSearch_IsGoalNode();
    bool NavMeshSearchMaxCost_IsGoalNode();

    uint8_t unk000[0x1d4];
    bool    enabled; // 0x1d4
};

bool FUN_14078ca10_Object::NavMeshSearchMaxCost_IsGoalNode()
{
    if (!enabled)
        return false;
    return BSNavmeshSearch_IsGoalNode();
}
}   // namespace f4m_14078ca10

// @f4 0x14078ca20
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14078ca30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14078ca30

// @f4 0x14078ca40
// BSNavmeshSearchMaxCostFilters::BSNavmeshSearchMaxCostFilters   navmeshsearchmaxcost.cpp:69
namespace f4m_14078ca50 {
extern const void *DAT_142d003a0[];
struct BSNavmeshSearchMaxCostFilters {
  const void *vtable;
  uint8_t baseState[0x1B8];
  float maximumCost;
};
extern void *BSNavmeshSearchFilters_ctor(void *storage, const void *settings,
                          void *context, void *policy);
// src: RTTI BSNavmeshSearchMaxCostFilters; reasoned maximum-cost initialization.
BSNavmeshSearchMaxCostFilters *InitializeNavmeshMaximumCost(
    BSNavmeshSearchMaxCostFilters *filters, const void *settings,
    void *context, void *policy, float maximumCost) {
  float* tail = &filters->maximumCost;
  BSNavmeshSearchFilters_ctor(filters, settings, context, policy);
  filters->vtable = DAT_142d003a0;
  *tail = maximumCost;
  return filters;
}
}   // namespace f4m_14078ca50

// @f4 0x14078ca80
// BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>::~BSTArray<BSFastNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14078ca90 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshEdgeHandleArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14078ca90

// @f4 0x14078cad0
// BSNavmeshSearchMaxCostFilters::`scalar deleting destructor'
namespace f4m_14078cae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchMaxCostFilters_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSNavmeshSearchFilters_dtor(apArg1, apArg2);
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
}   // namespace f4m_14078cae0

// @f4 0x14078cb30
// NavMeshSearchMaxCost::`scalar deleting destructor'
namespace f4m_14078cb40 {
struct NavMeshSearchMaxCost
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142d00380[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSNavmeshSearch_dtor(NavMeshSearchMaxCost* search);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

NavMeshSearchMaxCost* NavMeshSearchMaxCost_scalar_deleting_destructor(NavMeshSearchMaxCost* search, uint32_t deleteFlags)
{
    search->vtable = DAT_142d00380;
    BSNavmeshSearch_dtor(search);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, search, false);
    }
    return search;
}
}   // namespace f4m_14078cb40

// @f4 0x14078cc30
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> *,BSTBTreePolicy<unsigned __int64,AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandl   bsthashmap.h:283
namespace f4m_14078cc40 {
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void BSTBTreePolicy_ClearNode(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void BSTObjectArenaHeapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

void BSTHashMapBase_Clear(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    BSTBTreePolicy_ClearNode(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                BSTObjectArenaHeapAlloc_Deallocate(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_14078cc40

// @f4 0x14078cc90
// AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>::ClearSearchData   astarsearch.h:297
namespace f4m_14078cca0 {
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;

template <class L, class E>
class AStarNode;

struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMem) const;
};

template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x140781c30; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x14078cca0
template <>
void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
}   // namespace f4m_14078cca0
