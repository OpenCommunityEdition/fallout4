#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <string.h>
#include <atomic>
#include <stddef.h>
#include <math.h>
#include <type_traits>

// @f4 0x1424d4520
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424d4530 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1424d4530

// @f4 0x1424d4580
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::Add   bstarray.inl:584
namespace f4m_1424d4590 {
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

typedef BSTSmallArrayHeapAllocator<96> SmallPointerStorage_1424d4590;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_1424d4590> SmallPointerAllocator_1424d4590;

// An array of up to 12 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_1424d4590 : public SmallPointerStorage_1424d4590
{
public:
    BSTArrayBase base;  // 0x68
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(SmallPointerArray_1424d4590* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_1424d4590 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_1424d4590

// @f4 0x1424d4600
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1424d4610 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_4(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1424d4610

// @f4 0x1424d4740
// AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::AddNode   astarqueue.h:101
namespace f4m_1424d4750 {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;

// src: PC_PDB_2019 (AStarNode<Node, Link>, reduced to the fields used here)
template <class Node, class Link>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    char NodeData[0x78 - 0x08];      // 08 NodeData, ParentLink
    unsigned __int64 iKey;           // 78
    AStarNode* pParentAStarNode;     // 80
    AStarNode** ppPrevNode;          // 88
    AStarNode* pNextNode;            // 90
};

// src: PC_PDB_2019 (AStarQueue<Node, Link>): open list bucketed by fitness (cost + heuristic), each bucket sorted.
template <class Node, class Link>
class AStarQueue
{
public:
    enum { kNumBuckets = 20 };

    void AddNode(AStarNode<Node, Link>* apNode);

    float fMaxFitness;                               // 00
    AStarNode<Node, Link>* Buckets[kNumBuckets];     // 08
};

// src: PC_PDB_2019 0x1424d4750
template <class Node, class Link>
void AStarQueue<Node, Link>::AddNode(AStarNode<Node, Link>* apNode)
{
    float fFitness = apNode->fHeuristic + apNode->fCost;
    unsigned int uiBucket;
    if (fFitness >= fMaxFitness)
        uiBucket = kNumBuckets - 1;
    else
        uiBucket = (unsigned int)(fFitness * (float)(kNumBuckets - 1) / fMaxFitness);

    AStarNode<Node, Link>** ppNode = &Buckets[uiBucket];
    while (*ppNode) {
        if ((*ppNode)->fHeuristic + (*ppNode)->fCost >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode);
}   // namespace f4m_1424d4750

// @f4 0x1424d4900
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4910 {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathSmootherPOVPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathSmootherPOV*));
}
}   // namespace f4m_1424d4910

// @f4 0x1424d4940
// BSTArray<AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> *,BSTSmallArrayHeapAllocator<96> >::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4950 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
};

struct Array_1424d4950 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to an array with a 0x60-byte inline buffer; returns its index.
uint32_t BSTArray_AddUninitialized(Array_1424d4950* array)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace f4m_1424d4950

// @f4 0x1424d4980
// BSTArray<BSNavmesh *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4990 {
struct BSNavmesh;  // BSNavmesh
class ScrapHeap;

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
struct BSNavmeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmesh*));
}
}   // namespace f4m_1424d4990

// @f4 0x1424d4a80
// BSTArray<PathEdgeVert,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1424d4a90 {
struct PathEdgeVert;  // PathEdgeVert
class ScrapHeap;

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
struct PathEdgeVertArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PathEdgeVertArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(PathEdgeVert) */);
}
}   // namespace f4m_1424d4a90

// @f4 0x1424d4b70
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::BuildNodePath   astarsearch.h:489
namespace f4m_1424d4b80 {
struct BSPathSmootherPOVNode
{
    char data[16];
};

struct BSPathSmootherPOVLink
{
    char data[96];
};

template <class N, class L>
class AStarNode
{
public:
    char data[152];
};

template <class N, class L>
class AStarQueue
{
public:
    AStarNode<N, L>* PopFront();
    __int64 data[0x15];
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 StartTime;      // 0x00
    __int64 TimeLimit;      // 0x08
};

class AStarSearchBase
{
public:
    unsigned int state;
};

template <class N, class L, int Size>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    AStarNode<N, L>* BuildNodePath();
    bool BuildPathStep();

    char pad10[0x68 - 0x10];
    AStarQueue<N, L> SearchQueue;           // 0x68
    AStarNode<N, L>* pBestNodeSoFar;        // 0x110
    AStarNode<N, L>* pLastSearchedNode;     // 0x118
    AStarNode<N, L>* pStartAStarNode;       // 0x120
    BSPrecisionTimer SearchTimer;           // 0x128
};

// src: PC_PDB_2019 0x1424d4b80
template <>
AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath()
{
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = SearchQueue.PopFront();
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* result = 0;
    bool done = false;
    while (!done)
    {
        if (!pLastSearchedNode)
            done = true;
        else if (SearchTimer.TimeLimit && BSPrecisionTimer::GetTimer() - SearchTimer.StartTime > SearchTimer.TimeLimit)
            done = true;
        else if (BuildPathStep())
        {
            result = pBestNodeSoFar;
            done = true;
        }
    }
    return result;
}
}   // namespace f4m_1424d4b80

// @f4 0x1424d4bf0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::BuildPathStart   astarsearch.h:502
namespace f4m_1424d4c00 {
void* AStarQueue_PopFront(void* member);

// Creates the object's cached entry from its member at +0x68 (AStarQueue_PopFront) unless it exists; stores it at +0x118
// and +0x110.
void AStarSearch_BuildPathStart(char* object)
{
    if (!*reinterpret_cast<void**>(object + 0x118)) {
        void* entry = AStarQueue_PopFront(object + 0x68);
        *reinterpret_cast<void**>(object + 0x118) = entry;
        *reinterpret_cast<void**>(object + 0x110) = entry;
    }
}
}   // namespace f4m_1424d4c00

// @f4 0x1424d4e10
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::CheckSearchTimer   astarsearch.h:237
namespace f4m_1424d4e20 {
int64_t BSPrecisionTimer_GetTimer();  // the current tick count

// Answers whether the timer's limit (+0x130) is set and more ticks than that have passed since its start (+0x128).
bool AStarSearch_CheckSearchTimer(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0x130);
    if (limit && BSPrecisionTimer_GetTimer() - *reinterpret_cast<int64_t*>(object + 0x128) > *reinterpret_cast<int64_t*>(object + 0x130)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1424d4e20

// @f4 0x1424d56a0
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::GetOrCreateAStarNode   astarsearch.h:733
namespace f4m_1424d56b0 {
struct Pair_1424d56b0 {
    void* member;
    void* extra;
};

void AStarSearch_GetOrCreateAStarNode(void* object, void* first, void* second, Pair_1424d56b0* pair, void* fourth);

// Calls AStarSearch_GetOrCreateAStarNode with a local pair of the object's member at +0x10 and the third argument.
void AStarSearch_GetOrCreateAStarNode_2(char* object, void* first, void* second, void* third, void* fourth)
{
    Pair_1424d56b0 pair;
    pair.member = object + 0x10;
    pair.extra = third;
    AStarSearch_GetOrCreateAStarNode(object, first, second, &pair, fourth);
}
}   // namespace f4m_1424d56b0

// @f4 0x1424d5850
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1424d5860 {
struct Array_1424d5860 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves `count` 0x14-byte items of the array at +0x8 from index `source` to index `target`.
void BSTArray_MoveItems(char* object, uint32_t target, uint32_t source, uint32_t count)
{
    Array_1424d5860* array = reinterpret_cast<Array_1424d5860*>(object + 8);
    array->MoveItems(array->data, target, source, count, 0x14);
}
}   // namespace f4m_1424d5860

// @f4 0x1424d5980
// AStarQueue<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::PopFront   astarqueue.h:131
namespace f4m_1424d5990 {
// src: PC_PDB_2019 0x1424d5990
struct BSPathSmootherPOVNode {
    char pad[16];
};

struct BSPathSmootherPOVLink {
    char pad[96];
};

template <class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
class AStarQueue {
public:
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    // src: PC_PDB_2019 0x1424d5990
    AStarNode<TNode, TEdge>* PopFront();
};

template <class TNode, class TEdge>
AStarNode<TNode, TEdge>* AStarQueue<TNode, TEdge>::PopFront()
{
    AStarNode<TNode, TEdge>* ret = 0;
    for (unsigned int i = 0; i < 20; ++i) {
        AStarNode<TNode, TEdge>** p = Buckets + i;
        if (*p) {
            ret = *p;
            if (ret->pNextNode) {
                ret->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            ret->ppPrevNode = 0;
            ret->pNextNode = 0;
            break;
        }
    }
    return ret;
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();
}   // namespace f4m_1424d5990

// @f4 0x1424d5a10
// BSPathSmootherPOV::QAvoidActor   bspathsmootherpovdata.h:66
namespace f4m_1424d5a20 {
bool BSPathSmootherPOV_QAvoidActor(const unsigned int* value)
{
    return *value == 0x5u;
}
}   // namespace f4m_1424d5a20

// @f4 0x1424d5a40
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QFitness   astarnode.h:221
namespace f4m_1424d5a50 {
// Returns the sum of the two floats at the start of the object (the second plus the first).
float AStarNode_QFitness(const float* pair)
{
    return pair[1] + pair[0];
}
}   // namespace f4m_1424d5a50

// @f4 0x1424d5a50
// BSPathSmootherPOV::QGoal   bspathsmootherpovdata.h:59
namespace f4m_1424d5a60 {
bool BSPathSmootherPOV_QGoal(const unsigned int* value)
{
    return *value == 0x3u;
}
}   // namespace f4m_1424d5a60

// @f4 0x1424d5a60
// BSPathSmootherPOV::QGoalAvoidHelper   bspathsmootherpovdata.h:69
namespace f4m_1424d5a70 {
bool BSPathSmootherPOV_QGoalAvoidHelper(const unsigned int* value)
{
    return *value == 0x9u;
}
}   // namespace f4m_1424d5a70

// @f4 0x1424d5a70
// BSPathSmootherPOV::QGoalEdgeHelper   bspathsmootherpovdata.h:65
namespace f4m_1424d5a80 {
bool BSPathSmootherPOV_QGoalEdgeHelper(const unsigned int* value)
{
    return *value == 0x7u;
}
}   // namespace f4m_1424d5a80

// @f4 0x1424d5a80
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QHeuristic   astarnode.h:206
namespace f4m_1424d5a90 {
struct S1424d5a90 { int f00; float value04; };
float AStarNode_QHeuristic(S1424d5a90* self) { return self->value04; }
}   // namespace f4m_1424d5a90

// @f4 0x1424d5a90
// BSTSingletonExplicit<IStaticAvoidNodeManager>::QInitialized   bstsingleton.h:341
namespace f4m_1424d5aa0 {
extern void* DAT_1459d75b8;

bool BSTSingletonExplicit_QInitialized()
{
    return DAT_1459d75b8 != 0;
}
}   // namespace f4m_1424d5aa0

// @f4 0x1424d5ac0
// BSPathSmootherPOV::QLeftVert   bspathsmootherpovdata.h:60
namespace f4m_1424d5ad0 {
struct Obj {
    int m_value;
};

bool BSPathSmootherPOV_QLeftVert(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1424d5ad0

// @f4 0x1424d5ae0
// AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink>::QParentLink   astarnode.h:179
namespace f4m_1424d5af0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* AStarNode_QParentLink(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1424d5af0

// @f4 0x1424d5b10
// BSPathSmootherPOV::QRightVert   bspathsmootherpovdata.h:61
namespace f4m_1424d5b20 {
bool BSPathSmootherPOV_QRightVert(const unsigned int* value)
{
    return *value == 0x1u;
}
}   // namespace f4m_1424d5b20

// @f4 0x1424d5b20
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::QSearchFinished   astarsearch.h:211
namespace f4m_1424d5b30 {
// Answers whether the object's pointer at offset 0x118 is null.
bool AStarSearch_QSearchFinished(void* object)
{
    return *reinterpret_cast<void**>(static_cast<char*>(object) + 0x118) == 0;
}
}   // namespace f4m_1424d5b30

// @f4 0x1424d5b30
// AStarSearch<BSPathSmootherPOVNode,BSPathSmootherPOVLink,12>::QSearchStarted   astarsearch.h:210
namespace f4m_1424d5b40 {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

bool AStarSearch_QSearchStarted(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1424d5b40

// @f4 0x1424d5b40
// BSPathSmootherPOV::QStart   bspathsmootherpovdata.h:58
namespace f4m_1424d5b50 {
bool BSPathSmootherPOV_QStart(const unsigned int* value)
{
    return *value == 0x2u;
}
}   // namespace f4m_1424d5b50

// @f4 0x1424d5b50
// BSPathSmootherPOV::QStartAvoidHelper   bspathsmootherpovdata.h:68
namespace f4m_1424d5b60 {
bool BSPathSmootherPOV_QStartAvoidHelper(const unsigned int* value)
{
    return *value == 0x8u;
}
}   // namespace f4m_1424d5b60

// @f4 0x1424d5b60
// BSPathSmootherPOV::QStartEdgeHelper   bspathsmootherpovdata.h:64
namespace f4m_1424d5b70 {
bool BSPathSmootherPOV_QStartEdgeHelper(const unsigned int* value)
{
    return *value == 0x6u;
}
}   // namespace f4m_1424d5b70

// @f4 0x1424d5b90
// BSTArray<AngleSinCosArc,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1424d5ba0 {
class Container_1424d5ba0
{
public:
	void BSTArray_RemoveFast(uint32_t index, uint32_t count);

	char pad00[0x8];
	void* data;                 // 0x08
	char pad10[0x18 - 0x10];
	BSTArrayBase base;          // 0x18
};

void Container_1424d5ba0::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
	uint32_t moved = count;
	uint32_t tail = base.size - index - count;
	if (tail < moved)
		moved = tail;
	uint32_t newEnd = base.size - moved;
	base.MoveItems(data, index, newEnd, moved, 0x14);
	base.size -= count;
}
}   // namespace f4m_1424d5ba0

// @f4 0x1424d5d70
// BSTArray<BSPathSmootherPOV *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1424d5d80 {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(BSPathSmootherPOV*));
}
}   // namespace f4m_1424d5d80
