#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14023f020
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_14023f030 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_14023f030

// @f4 0x14023f050
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_14023f060 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_14023f060

// @f4 0x14023f080
// PowerUtils::PowerGrid::AddEdge   workshop.cpp:2273
namespace f4m_14023f090 {
struct LinkTable;

void PowerUtils_PowerGrid_AddEdgeToNode(LinkTable* table, uint32_t first, uint32_t second, uint32_t flags);

// Applies the link operation in both directions between two distinct entries.
void PowerUtils_PowerGrid_AddEdge(LinkTable* table, uint32_t first, uint32_t second, uint32_t flags)
{
    if (first != second)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(table, first, second, flags);
        PowerUtils_PowerGrid_AddEdgeToNode(table, second, first, flags);
    }
}
}   // namespace f4m_14023f090

// @f4 0x14023f0d0
// PowerUtils::PowerGrid::AddEdge   workshop.cpp:2262
namespace f4m_14023f0e0 {
struct Arg3;
struct Arg2;
struct Arg1;

struct Arg3
{
	char pad00[0x14];
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

void PowerUtils_PowerGrid_AddEdgeToNode(unsigned __int64, unsigned int, unsigned int, unsigned int);

void PowerUtils_PowerGrid_AddEdge_2(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	unsigned int v0;
	if (apArg3)
	{
	v0 = apArg3->u14;
	}
	else
	{
	v0 = 0;
	}
	unsigned int v1 = apArg2->u14;
	unsigned int v2 = apArg1->u14;
	if (v2 != v1)
	{
	PowerUtils_PowerGrid_AddEdgeToNode(auiArg0, v2, v1, v0);
	PowerUtils_PowerGrid_AddEdgeToNode(auiArg0, v1, v2, v0);
	}
}
}   // namespace f4m_14023f0e0

// @f4 0x14023f440
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::AddUninitialized   bstarray.inl:731
namespace f4m_14023f450 {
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
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace f4m_14023f450

// @f4 0x14023f480
// BSTArray<Workshop::DeletedItemInfo *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f490 {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_DeletedItemInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_DeletedItemInfo*));
}
}   // namespace f4m_14023f490

// @f4 0x14023f4c0
// BSTArray<Workshop::MatchingConnectPoint *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f4d0 {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_MatchingConnectPointPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_MatchingConnectPoint*));
}
}   // namespace f4m_14023f4d0

// @f4 0x14023f500
// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f510 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_BuildableAreaEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
}
}   // namespace f4m_14023f510

// @f4 0x14023f540
// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f550 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
}
}   // namespace f4m_14023f550

// @f4 0x14023f580
// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f590 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
}
}   // namespace f4m_14023f590

// @f4 0x14023f5c0
// BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f5d0 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemMovedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
}
}   // namespace f4m_14023f5d0

// @f4 0x14023f600
// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f610 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemPlacedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
}
}   // namespace f4m_14023f610

// @f4 0x14023f640
// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f650 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemRepairedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
}
}   // namespace f4m_14023f650

// @f4 0x14023f680
// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f690 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemScrappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
}
}   // namespace f4m_14023f690

// @f4 0x14023f6c0
// BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f6d0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
}
}   // namespace f4m_14023f6d0

// @f4 0x14023f700
// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f710 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PlacementStatusEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
}
}   // namespace f4m_14023f710

// @f4 0x14023f740
// BSTArray<BSTEventSink<Workshop::PowerOffEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f750 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PowerOffEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
}
}   // namespace f4m_14023f750

// @f4 0x14023f780
// BSTArray<BSTEventSink<Workshop::PowerOnEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f790 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PowerOnEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
}
}   // namespace f4m_14023f790

// @f4 0x14023f7c0
// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f7d0 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_WorkshopModeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
}
}   // namespace f4m_14023f7d0

// @f4 0x14023f800
// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f810 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PowerUtils_PowerGridPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PowerUtils_PowerGrid*));
}
}   // namespace f4m_14023f810

// @f4 0x14023f840
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f850 {
struct TESObjectREFR;  // TESObjectREFR
class ScrapHeap;

// BSTArray<TESObjectREFR*, BSScrapArrayAllocator>
struct TESObjectREFRPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectREFRPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectREFR*));
}
}   // namespace f4m_14023f850

// @f4 0x14023f880
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f890 {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_WorkshopMenuNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_WorkshopMenuNode*));
}
}   // namespace f4m_14023f890

// @f4 0x14023f8c0
// BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f8d0 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkNPCollisionObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_14023f8d0

// @f4 0x14023f900
// BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f910 {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTuple3TESObjectREFRFloatUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTTuple3<TESObjectREFR*,float,uint>) */);
}
}   // namespace f4m_14023f910

// @f4 0x14023f940
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f950 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESBoundObjectUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
}
}   // namespace f4m_14023f950

// @f4 0x14023f980
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f990 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESBoundObjectUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
}
}   // namespace f4m_14023f990

// @f4 0x14023f9c0
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023f9d0 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<TESForm*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESFormUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFormUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESForm*,uint>) */);
}
}   // namespace f4m_14023f9d0

// @f4 0x14023fa00
// BSTArray<PowerUtils::GridConnection,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023fa10 {
struct PowerUtils_GridConnection;  // PowerUtils::GridConnection
class ScrapHeap;

// BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>
struct PowerUtils_GridConnectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PowerUtils_GridConnectionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(PowerUtils::GridConnection) */);
}
}   // namespace f4m_14023fa10

// @f4 0x14023fa40
// BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023fa50 {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_MovingStackedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(Workshop::MovingStackedItem) */);
}
}   // namespace f4m_14023fa50

// @f4 0x14023fa80
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023fa90 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_14023fa90

// @f4 0x14023fac0
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14023fad0 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceTESObjectREFRHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>>
class ScrapHeap;

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>>, BSScrapArrayAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceTESObjectREFRHandleManagerArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceTESObjectREFRHandleManagerArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>>) */);
}
}   // namespace f4m_14023fad0

// @f4 0x14023fb00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14023fb10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>>
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry), 0, false);
}
}   // namespace f4m_14023fb10

// @f4 0x14023fb50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14023fb60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>>
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_14023fb60

// @f4 0x14023fba0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_14023fbb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_14023fbb0

// @f4 0x14023fe30
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14023fe40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14023fe40

// @f4 0x14023fea0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14023feb0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_2(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14023feb0

// @f4 0x14023ff10
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14023ff20 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary180(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x180) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x180);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14023ff20

// @f4 0x14023ff80
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14023ff90 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_14023ff90
