#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1402380d0
// BSScrapArray<BGSLocation *>::~BSScrapArray<BGSLocation *>
namespace f4m_1402380e0 {
struct BGSLocation;  // BGSLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSLocation*, BSScrapArrayAllocator>
struct BGSLocationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSLocationPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402380e0

// @f4 0x140238100
// BSScrapArray<TESObjectREFR *>::~BSScrapArray<TESObjectREFR *>
namespace f4m_140238110 {
struct TESObjectREFR;  // TESObjectREFR
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectREFR*, BSScrapArrayAllocator>
struct TESObjectREFRPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectREFRPtrArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140238110

// @f4 0x140238130
// BSScrapArray<BSTTuple<TESBoundObject *,unsigned int> >::~BSScrapArray<BSTTuple<TESBoundObject *,unsigned int> >
namespace f4m_140238140 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESBoundObjectUintArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140238140

// @f4 0x140238160
// BSScrapArray<BSTTuple<TESForm *,unsigned int> >::~BSScrapArray<BSTTuple<TESForm *,unsigned int> >
namespace f4m_140238170 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESForm*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESFormUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_4();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESFormUintArrayScrap::BSScrapArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140238170

// @f4 0x140238190
// BSScrapArray<PowerUtils::GridConnection>::~BSScrapArray<PowerUtils::GridConnection>
namespace f4m_1402381a0 {
struct PowerUtils_GridConnection;  // PowerUtils::GridConnection
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>
struct PowerUtils_GridConnectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_5();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PowerUtils_GridConnectionArrayScrap::BSScrapArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402381a0

// @f4 0x1402381c0
// BSScrapArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::~BSScrapArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >
namespace f4m_1402381d0 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_6();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSScrapArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1402381d0

// @f4 0x140238200
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::~BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_140238210 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140238210 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140238210 {
    void BSTArray_dtor();

    SmallArrayAllocator_140238210 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140238210::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140238210

// @f4 0x140238240
// BSTArray<Workshop::MatchingConnectPoint *,BSTArrayHeapAllocator>::~BSTArray<Workshop::MatchingConnectPoint *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238250 {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_MatchingConnectPointPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238250

// @f4 0x140238280
// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::BuildableAreaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238290 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238290

// @f4 0x1402382c0
// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402382d0 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402382d0

// @f4 0x140238300
// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238310 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238310

// @f4 0x140238340
// BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::ItemMovedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238350 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238350

// @f4 0x140238380
// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::ItemPlacedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238390 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238390

// @f4 0x1402383c0
// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::ItemRepairedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402383d0 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402383d0

// @f4 0x140238400
// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::ItemScrappedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238410 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238410

// @f4 0x140238440
// BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238450 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238450

// @f4 0x140238480
// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::PlacementStatusEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238490 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238490

// @f4 0x1402384c0
// BSTArray<BSTEventSink<Workshop::PowerOffEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::PowerOffEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402384d0 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402384d0

// @f4 0x140238500
// BSTArray<BSTEventSink<Workshop::PowerOnEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::PowerOnEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238510 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_13();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::BSTArray_dtor_13()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238510

// @f4 0x140238540
// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<Workshop::WorkshopModeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238550 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_14();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::BSTArray_dtor_14()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238550

// @f4 0x140238580
// BSTArray<BGSLocation *,BSScrapArrayAllocator>::~BSTArray<BGSLocation *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140238590 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_15();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_15()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140238590

// @f4 0x1402385b0
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::~BSTArray<TESObjectREFR *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402385c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_16();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_16()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402385c0

// @f4 0x1402385e0
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::~BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402385f0 {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_17();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_WorkshopMenuNodePtrArray::BSTArray_dtor_17()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402385f0

// @f4 0x140238620
// BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>::~BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238630 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_18();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkNPCollisionObjectPtrArray::BSTArray_dtor_18()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238630

// @f4 0x140238660
// BSTArray<hknpShape *,BSTArrayHeapAllocator>::~BSTArray<hknpShape *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238670 {
struct HknpShape;  // hknpShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpShape*, BSTArrayHeapAllocator>
struct HknpShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_19();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpShapePtrArray::BSTArray_dtor_19()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238670

// @f4 0x1402386a0
// BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402386b0 {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTuple3TESObjectREFRFloatUintArray::BSTArray_dtor_20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402386b0

// @f4 0x1402386e0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402386f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_21();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_21()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402386f0

// @f4 0x140238710
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238720 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_22();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESBoundObjectUintArray::BSTArray_dtor_22()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238720

// @f4 0x140238750
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140238760 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_23();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_23()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140238760

// @f4 0x140238780
// BSTArray<PowerUtils::GridConnection,BSScrapArrayAllocator>::~BSTArray<PowerUtils::GridConnection,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140238790 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_24();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_24()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140238790

// @f4 0x1402387b0
// BSTArray<PowerUtils::GridSaveLoadData,BSTArrayHeapAllocator>::~BSTArray<PowerUtils::GridSaveLoadData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402387c0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

struct Array : ArrayStorage
{
    uint32_t count;

    void BSTArray_dtor_25();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void Array::BSTArray_dtor_25()
{
    if (entries)
    {
        BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }

    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402387c0

// @f4 0x1402387f0
// BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>::~BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238800 {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_26();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_MovingStackedItemArray::BSTArray_dtor_26()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238800

// @f4 0x140238830
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::~BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140238840 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_27();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_27()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140238840

// @f4 0x140238860
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::~BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObj   bstarray.inl:155
namespace f4m_140238870 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct ObjectReference
{
    uint8_t formState[0x20];
    HandleRefCount handle;
};

struct ReferenceArray
{
    const void* allocatorDispatch;
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void BSTArray_dtor_28();
};

void BSScrapArrayAllocator_Deallocate(ReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void ReferenceArray::BSTArray_dtor_28()
{
    ObjectReference** entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                ObjectReference* object = *entry;
                if (object)
                {
                    HandleRefCount& handle = object->handle;
                    if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
                        handle.DeleteThis();
                }
                ++entry;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140238870

// @f4 0x1402388e0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHea   bstarray.inl:155
namespace f4m_1402388f0 {
struct SharedEntry;
struct ArraySize
{
    uint32_t count;
};

struct EntryArray
{
    SharedEntry** entries;
    uint32_t capacity;
    uint32_t capacityFlags;
    ArraySize size;
};

void BSTArray_Clear(EntryArray* array, bool releaseStorage);
void BSTArrayBase_dtor(ArraySize* size);
void BSTArrayHeapAllocator_dtor(EntryArray* array);

void BSTArray_dtor_29(EntryArray* array)
{
    BSTArray_Clear(array, true);
    BSTArrayBase_dtor(&array->size);
    return BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_1402388f0

// @f4 0x140238d10
// BSTEventSource<Workshop::BuildableAreaEvent>::~BSTEventSource<Workshop::BuildableAreaEvent>
namespace f4m_140238d20 {
struct Workshop_BuildableAreaEventSink;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct Workshop_BuildableAreaEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::BuildableAreaEvent>
struct Workshop_BuildableAreaEventSource {
    BSSpinLock lock;
    Workshop_BuildableAreaEventSinkPtrArray sinks;
    Workshop_BuildableAreaEventSinkPtrArray pendingRegisters;
    Workshop_BuildableAreaEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_BuildableAreaEventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140238d20

// @f4 0x140238db0
// BSTEventSource<Workshop::ItemDestroyedEvent>::~BSTEventSource<Workshop::ItemDestroyedEvent>
namespace f4m_140238dc0 {
struct Workshop_ItemDestroyedEventSink;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemDestroyedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemDestroyedEvent>
struct Workshop_ItemDestroyedEventSource {
    BSSpinLock lock;
    Workshop_ItemDestroyedEventSinkPtrArray sinks;
    Workshop_ItemDestroyedEventSinkPtrArray pendingRegisters;
    Workshop_ItemDestroyedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_2();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemDestroyedEventSource::BSTEventSource_dtor_2()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140238dc0

// @f4 0x140238e50
// BSTEventSource<Workshop::ItemGrabbedEvent>::~BSTEventSource<Workshop::ItemGrabbedEvent>
namespace f4m_140238e60 {
struct Workshop_ItemGrabbedEventSink;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemGrabbedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemGrabbedEvent>
struct Workshop_ItemGrabbedEventSource {
    BSSpinLock lock;
    Workshop_ItemGrabbedEventSinkPtrArray sinks;
    Workshop_ItemGrabbedEventSinkPtrArray pendingRegisters;
    Workshop_ItemGrabbedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_3();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemGrabbedEventSource::BSTEventSource_dtor_3()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140238e60

// @f4 0x140238ef0
// BSTEventSource<Workshop::ItemMovedEvent>::~BSTEventSource<Workshop::ItemMovedEvent>
namespace f4m_140238f00 {
struct Workshop_ItemMovedEventSink;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemMovedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemMovedEvent>
struct Workshop_ItemMovedEventSource {
    BSSpinLock lock;
    Workshop_ItemMovedEventSinkPtrArray sinks;
    Workshop_ItemMovedEventSinkPtrArray pendingRegisters;
    Workshop_ItemMovedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_4();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemMovedEventSource::BSTEventSource_dtor_4()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140238f00

// @f4 0x140238f90
// BSTEventSource<Workshop::ItemPlacedEvent>::~BSTEventSource<Workshop::ItemPlacedEvent>
namespace f4m_140238fa0 {
struct Workshop_ItemPlacedEventSink;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemPlacedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemPlacedEvent>
struct Workshop_ItemPlacedEventSource {
    BSSpinLock lock;
    Workshop_ItemPlacedEventSinkPtrArray sinks;
    Workshop_ItemPlacedEventSinkPtrArray pendingRegisters;
    Workshop_ItemPlacedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor_5();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemPlacedEventSource::BSTEventSource_dtor_5()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140238fa0
