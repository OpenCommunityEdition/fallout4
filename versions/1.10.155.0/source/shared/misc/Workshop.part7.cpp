#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142b60160
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'inputIsFalse''
namespace f4m_142b60170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0aa0;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_inputIsFalse() { BSFixedString_dtor(&DAT_1458e0aa0); }
}   // namespace f4m_142b60170

// @f4 0x142b60170
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'inputIsTrue''
namespace f4m_142b60180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0a90;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_inputIsTrue() { BSFixedString_dtor(&DAT_1458e0a90); }
}   // namespace f4m_142b60180

// @f4 0x142b60180
// Workshop::`dynamic atexit destructor for 'kLastGroundInfo''
namespace f4m_142b60190 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray Workshop_kLastGroundInfo;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void Workshop_destroy_kLastGroundInfo()
{
    if (Workshop_kLastGroundInfo.heap.data) {
        BSTArray_DestructItems(&Workshop_kLastGroundInfo, 0, Workshop_kLastGroundInfo.base.size);
        Workshop_kLastGroundInfo.heap.Deallocate();
        Workshop_kLastGroundInfo.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_kLastGroundInfo.base);
    BSTArrayHeapAllocator_dtor(&Workshop_kLastGroundInfo.heap);
}
}   // namespace f4m_142b60190

// @f4 0x142b601e0
// Workshop::`dynamic atexit destructor for 'kReferenceEventSink''
namespace f4m_142b601f0 {
struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class WorkshopReferenceEventSink :
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESHarvestEvent::ItemHarvested>,
    public BSTEventSink<LocationLinked::Event>,
    public BSTEventSink<Bleedout::Event>
{
};
extern WorkshopReferenceEventSink kReferenceEventSink_f;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void Workshop_destroy_kReferenceEventSink()
{
    kReferenceEventSink_f.WorkshopReferenceEventSink::~WorkshopReferenceEventSink();
}
}   // namespace f4m_142b601f0

// @f4 0x142b60230
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'outputIsFalse''
namespace f4m_142b60240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ab0;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_outputIsFalse() { BSFixedString_dtor(&DAT_1458e0ab0); }
}   // namespace f4m_142b60240

// @f4 0x142b60240
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'outputIsTrue''
namespace f4m_142b60250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0aa8;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_outputIsTrue() { BSFixedString_dtor(&DAT_1458e0aa8); }
}   // namespace f4m_142b60250

// @f4 0x142b60250
// `PowerUtils::PowerGrid::GatherPowered'::`122'::`dynamic atexit destructor for 'outputIsUndetermined''
namespace f4m_142b60260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0ab8;
void BSFixedString_dtor(void *object);

void GatherPowered_122_destroy_outputIsUndetermined() { BSFixedString_dtor(&DAT_1458e0ab8); }
}   // namespace f4m_142b60260

// @f4 0x142b60260
// ``anonymous namespace'::IsValidSnapPoint'::`2'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b60270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char parentNameStr_f;
void BSFixedString_dtor(void *object);

void IsValidSnapPoint_2_destroy_parentNameStr() { BSFixedString_dtor(&parentNameStr_f); }
}   // namespace f4m_142b60270

// @f4 0x142b60270
// ``anonymous namespace'::ForEachConnectPoint<<lambda_09033b360aa59d8c0bfd0730523e16da> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b60280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0c10;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr() { BSFixedString_dtor(&DAT_1458e0c10); }
}   // namespace f4m_142b60280

// @f4 0x142b60280
// ``anonymous namespace'::ForEachConnectPoint<<lambda_251b328ca0810e9aa5057e781d3511e9> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b60290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b00;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_2() { BSFixedString_dtor(&DAT_1458e0b00); }
}   // namespace f4m_142b60290

// @f4 0x142b60290
// ``anonymous namespace'::ForEachConnectPoint<<lambda_4b299c8a200705ad441c2845ed38a042> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b10;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_3() { BSFixedString_dtor(&DAT_1458e0b10); }
}   // namespace f4m_142b602a0

// @f4 0x142b602a0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_5a6045c16f6fe1a592ed05ef81bcbebb> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b30;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_4() { BSFixedString_dtor(&DAT_1458e0b30); }
}   // namespace f4m_142b602b0

// @f4 0x142b602b0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_711f7a2c204187dfe096886a41265be1> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b40;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_5() { BSFixedString_dtor(&DAT_1458e0b40); }
}   // namespace f4m_142b602c0

// @f4 0x142b602c0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_7cb1745168a5ef10ad8964deffaf0890> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0b20;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_6() { BSFixedString_dtor(&DAT_1458e0b20); }
}   // namespace f4m_142b602d0

// @f4 0x142b602d0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_9dace97028ed6782c305bf9b35cffcb0> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0af0;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_7() { BSFixedString_dtor(&DAT_1458e0af0); }
}   // namespace f4m_142b602e0

// @f4 0x142b602e0
// ``anonymous namespace'::ForEachConnectPoint<<lambda_e75324c6453d2a766407621717bc32eb> >'::`20'::`dynamic atexit destructor for 'parentNameStr''
namespace f4m_142b602f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e0da0;
void BSFixedString_dtor(void *object);

void ForEachConnectPoint_20_destroy_parentNameStr_8() { BSFixedString_dtor(&DAT_1458e0da0); }
}   // namespace f4m_142b602f0

// @f4 0x142b609b0
// Workshop::`dynamic atexit destructor for 'spInputLayer''
namespace f4m_142b609c0 {
struct Object;
struct MemoryManager;

extern Object* Workshop_spInputLayer;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

int BSInputEnableLayer_DecRef(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void Workshop_destroy_spInputLayer()
{
    Object* object = Workshop_spInputLayer;
    if (object == NULL)
        return;
    if (BSInputEnableLayer_DecRef(object) != 0)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
}
}   // namespace f4m_142b609c0

// @f4 0x142b60a10
// Workshop::`anonymous namespace'::`dynamic atexit destructor for 'spSharedScrappableNPSystemData''
namespace f4m_142b60a20 {
class RefObject_142b60a20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142b60a20* DAT_1458e09a0;

// Releases the reference held at 0x1458e09a0 and clears it.
void Workshop_destroy_spSharedScrappableNPSystemData()
{
    if (DAT_1458e09a0) {
        DAT_1458e09a0->RemoveReference();
    }
    DAT_1458e09a0 = 0;
}
}   // namespace f4m_142b60a20
