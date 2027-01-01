#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x140236000
// Workshop::IsLocationValidPrimitiveVisitor::IsLocationValidPrimitiveVisitor   workshop.cpp:10935
namespace f4m_140236010 {
// src: reasoned name. Copies three words, clears two fields, nudges the float.
struct S
{
    int field00;        // 0x00
    int field04;        // 0x04
    float field08;      // 0x08
    int field0C;        // 0x0C
    unsigned char field10;  // 0x10
};

S* Workshop_IsLocationValidPrimitiveVisitor_ctor(S* self, S* src)
{
    int* counter = &self->field0C;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    *counter = 0;
    self->field10 = 0;
    self->field08 += 3.0f;
    return self;
}
}   // namespace f4m_140236010

// @f4 0x140236040
// Workshop::ItemScrappedEvent::ItemScrappedEvent   workshop.h:503
namespace f4m_140236050 {
// Returns the object it is given, unchanged.
void* Workshop_ItemScrappedEvent_ctor(void* object)
{
    return object;
}
}   // namespace f4m_140236050

// @f4 0x140236050
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_140236060 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140236060

// @f4 0x140236060
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_140236070 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_2(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_140236070

// @f4 0x140236080
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_140236090 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_3(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140236090

// @f4 0x140236090
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_1402360a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_4(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1402360a0

// @f4 0x1402360b0
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_1402360c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_5(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402360c0

// @f4 0x1402360c0
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_1402360d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_6(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1402360d0

// @f4 0x1402360e0
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_1402360f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_7(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402360f0

// @f4 0x1402360f0
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_140236100 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_8(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_140236100

// @f4 0x140236110
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:906
namespace f4m_140236120 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_Iterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140236120

// @f4 0x140236120
// Workshop::MainStatusHandler::MainStatusHandler   workshop.cpp:11540
namespace f4m_140236130 {
namespace Workshop
{
    class MainStatusHandler
    {
    public:
        MainStatusHandler() {}
        virtual void unknown000();
    };
}

void MainStatus_RegisterForStageEvents(void* object);

Workshop::MainStatusHandler* Workshop_MainStatusHandler_ctor(Workshop::MainStatusHandler* object)
{
    object->MainStatusHandler::MainStatusHandler();
    MainStatus_RegisterForStageEvents(object);
    return object;
}
}   // namespace f4m_140236130

// @f4 0x140236150
// Workshop::MatchingConnectPoint::MatchingConnectPoint   workshop.cpp:9185
namespace f4m_140236160 {
void NiTransform_MakeIdentity(void* bounds);

struct BoundedValue_140236160
{
    uint32_t unk00;      
    uint8_t unk04[0x1c]; 
    uint64_t unk20;      
    uint64_t unk28;      
    uint32_t unk30;      
    uint8_t unk34[0x0c]; 
    float unk40;         
    float unk44;         
};

BoundedValue_140236160* Workshop_MatchingConnectPoint_ctor(BoundedValue_140236160* self)
{
    uint8_t* bounds = (uint8_t*)self + 0x20;
    *(uint32_t*)(bounds - 0x20) = 0;
    *(uint32_t*)(bounds + 0x3c) = 0x3f800000;
    *(uint64_t*)(bounds - 0x18) = 0;
    *(uint64_t*)(bounds - 0x10) = 0;
    *(uint32_t*)(bounds + 0x40) = 0x7f7fffff;
    *(uint32_t*)(bounds + 0x44) = 0x7f7fffff;
    NiTransform_MakeIdentity(bounds);
    return self;
}
}   // namespace f4m_140236160

// @f4 0x140236380
// Workshop::PlacementItemData::PlacementItemData   workshop.cpp:4676
namespace f4m_140236390 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

struct RuntimeArray
{
    ArrayStorage storage;
    uint32_t count;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

struct Reference;
struct ReferenceState;
void Workshop_PlacementItemData_Set(ReferenceState* state, Reference* reference);

struct ReferenceState
{
    uint32_t referenceId;
    RuntimeArray attachedObjects;
    RuntimeArray activeEffects;
    RuntimeArray pendingUpdates;
    void* attachment;

    ReferenceState* Workshop_PlacementItemData_ctor(Reference* reference);
};

ReferenceState* ReferenceState::Workshop_PlacementItemData_ctor(Reference* reference)
{
    referenceId = 0;
    attachedObjects.Initialize();
    activeEffects.Initialize();
    pendingUpdates.Initialize();
    attachment = 0;
    Workshop_PlacementItemData_Set(this, reference);
    return this;
}
}   // namespace f4m_140236390

// @f4 0x140236400
// Workshop::PlacementItemData::PlacementItemData   workshop.cpp:4667
namespace f4m_140236410 {
// Workshop::PlacementItemData, from Workshop.cpp.  // src: PDB 1.10.155
namespace Workshop {

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void Workshop_PlacementItemData_Clear(struct PlacementItemData* self);

// A handle to the workshop object being placed.  src: PDB 1.10.155
struct PlacementItemHandle {
    PlacementItemHandle()
        : iBits(0)
    {
    }

    uint32_t iBits;
};

// One of the item's object arrays: the allocator block, then the element count.
struct PlacementItemArray {
    PlacementItemArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PlacementItemData {
    PlacementItemData();

    PlacementItemHandle hPlacementItem;
    PlacementItemArray DropProxyA;
    PlacementItemArray BodyA;
    PlacementItemArray SnapPointsA;
    void* spRecenterPoint;
};

PlacementItemData::PlacementItemData()
{
    spRecenterPoint = nullptr;
    Workshop_PlacementItemData_Clear(this);
}

}
}   // namespace f4m_140236410

// @f4 0x140236480
// PowerUtils::PowerGrid::PowerGrid   workshop.cpp:2213
namespace f4m_140236490 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436dc3a4;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace PowerUtils {
// The objects of a workshop joined by power wires.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PowerGrid {
public:
    PowerGrid();

    BSTHashMap<&DAT_1436dc3a4> nodes;
    BSTArray generators;
    void* unknown48;
    BSTArray consumers;
    void* workshop;
};

// src: modding community (Buffout 4 PDB)
PowerGrid::PowerGrid() : workshop(0)
{
}
}
}   // namespace f4m_140236490

// @f4 0x140236500
// TESObjectREFR::RemoveItemData::RemoveItemData   tesobjectrefr.h:971
namespace f4m_140236510 {
// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;

    union {
        uint32_t inlineEntries[InlineBytes / sizeof(uint32_t)];
        uint32_t* heapEntries;
    };

    uint32_t* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

typedef BSTSmallArrayHeapAllocator<16> IndexStorage;
typedef BSTArrayAllocatorFunctor<IndexStorage> IndexAllocatorFunctor;

void BSTArrayBase_ctor(BSTArrayBase* size);

// A selection over a range of element indices, with its small index array inline.
struct IndexSelection {
    IndexStorage storage;
    BSTArrayBase size;
    void* source;
    uint32_t first;
    uint32_t length;
    void* owner;
    void* filter;
    void* context;
};

// Fills in a selection and seeds its index array with the initial index.
IndexSelection* TESObjectREFR_RemoveItemData_ctor(IndexSelection* selection, void* source, uint32_t first, uint32_t length,
                             uint32_t initialIndex, void* owner, void* filter, void* context)
{
    selection->storage.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&selection->size);
    selection->source = source;
    selection->owner = owner;
    selection->filter = filter;
    selection->first = first;
    selection->length = length;
    selection->context = context;

    if (initialIndex != UINT32_MAX)
    {
        IndexAllocatorFunctor allocator(&selection->storage);
        uint32_t index = selection->size.AddUninitialized(
            allocator, selection->storage.capacityAndFlags & 0x7fffffffu, sizeof(initialIndex));
        if (index != UINT32_MAX)
            new (selection->storage.Data() + index) uint32_t(initialIndex);
    }
    return selection;
}
}   // namespace f4m_140236510

// @f4 0x1402365e0
// Workshop::RequestRepairCallback::RequestRepairCallback   workshop.cpp:8531
namespace f4m_1402365f0 {
class CallbackBase_1402365f0
{
public:
    CallbackBase_1402365f0() throw() : refCount(0) {}
    virtual ~CallbackBase_1402365f0() throw();

    uint32_t refCount;      // 0x08
};

struct Handle_1402365f0
{
    Handle_1402365f0() throw() : value(0) {}
    Handle_1402365f0(const Handle_1402365f0& other) throw() : value(other.value) {}
    Handle_1402365f0& operator=(const Handle_1402365f0& other) throw() { value = other.value; return *this; }
    uint32_t value;
};
class TESObjectREFR_1402365f0
{
public:
    Handle_1402365f0 TESObjectREFR_GetHandle() throw();
};
namespace Workshop
{
    class RequestRepairCallback : public CallbackBase_1402365f0
    {
    public:
        RequestRepairCallback(TESObjectREFR_1402365f0* object, void* owner) throw();
        virtual ~RequestRepairCallback() throw();
        Handle_1402365f0 handle;        // 0x10
        void* owner;            // 0x18
    };
    RequestRepairCallback::RequestRepairCallback(TESObjectREFR_1402365f0* object, void* ownerRef) throw()
    {
        handle = object->TESObjectREFR_GetHandle();
        owner = ownerRef;
    }
}
}   // namespace f4m_1402365f0

// @f4 0x140236630
// Workshop::RequestScrapCallback::RequestScrapCallback   workshop.cpp:8183
namespace f4m_140236640 {
struct Object;
struct Arg2;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
};

extern void* DAT_142c65de0[];
void TESObjectREFR_GetHandle(unsigned __int64, void*);

Object* Workshop_RequestScrapCallback_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142c65de0;
	TESObjectREFR_GetHandle(auiArg1, &apThis->k10);
	unsigned int v0 = apArg2->u0;
	apThis->u18 = auiArg3;
	apThis->u20 = v0;
	apThis->u24 = apArg2->u4;
	apThis->u28 = apArg2->u8;
	apThis->u2c = apArg2->uc;
	apThis->u30 = apArg2->u10;
	apThis->u34 = apArg2->u14;
	apThis->u38 = apArg2->u18;
	apThis->u40 = apArg2->u20;
	apThis->u48 = apArg2->u28;
	return apThis;
}
}   // namespace f4m_140236640

// @f4 0x1402366c0
// Workshop::RequestStoreCallback::RequestStoreCallback   workshop.cpp:8397
namespace f4m_1402366d0 {
struct Handle {
  uint64_t value;
};

struct SmartPtr_14000ac90 {
  uint64_t value;
};

extern const uint32_t *TESObjectREFR_GetHandle(void *ref, Handle &buffer);
bool ResolveHandle_14000ac90(const uint32_t *handle, SmartPtr_14000ac90 &out);

struct RequestData {
  uint32_t a;
  uint32_t b;
  uint32_t c;
  uint32_t d;
  uint32_t e;
  uint32_t f;
  uint32_t g;
  uint64_t h;
  uint64_t i;
};

struct RequestStoreBase {
  uint32_t status;
  RequestStoreBase() : status(0) {}
};

namespace Workshop {

// src: RTTI
class RequestStoreCallback : public RequestStoreBase {
public:
  virtual ~RequestStoreCallback();

  RequestStoreCallback(void *ref, const RequestData *source);

private:
  SmartPtr_14000ac90 smart;
  RequestData data;
};

RequestStoreCallback::RequestStoreCallback(void *ref, const RequestData *source)
{
  Handle buffer;
  const uint32_t *handle = TESObjectREFR_GetHandle(ref, buffer);
  smart.value = 0;
  ResolveHandle_14000ac90(handle, smart);
  data.a = source->a;
  data.b = source->b;
  data.c = source->c;
  data.d = source->d;
  data.e = source->e;
  data.f = source->f;
  data.g = source->g;
  data.h = source->h;
  data.i = source->i;
}

} // namespace Workshop
}   // namespace f4m_1402366d0

// @f4 0x1402367e0
// Workshop::WorkshopMenuNode::WorkshopMenuNode   workshop.h:552
namespace f4m_1402367f0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace Workshop {
// One entry of the workshop build menu.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class WorkshopMenuNode {
public:
    WorkshopMenuNode();

    void* form;
    void* recipe;
    BSTArray children;
    void* parent;
    void* keyword;
    void* filter;
    int32_t row;
    uint32_t column;
    bool selected;
};

// src: modding community (Buffout 4 PDB)
WorkshopMenuNode::WorkshopMenuNode() : form(0), recipe(0), parent(0), keyword(0), filter(0), row(-1), column(0), selected(false)
{
}
}
}   // namespace f4m_1402367f0

// @f4 0x140236a50
// hknpBody::hknpBody
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_140236a60 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    // Loads all four columns before storing them.  src: reasoned
    HK_FORCE_INLINE hkTransformf(const hkTransformf& t)
    {
        const __m128 c0 = t.m_rotation.m_col0.m_quad;
        const __m128 c1 = t.m_rotation.m_col1.m_quad;
        const __m128 c2 = t.m_rotation.m_col2.m_quad;
        const __m128 c3 = t.m_translation.m_quad;
        m_rotation.m_col0.m_quad = c0;
        m_rotation.m_col1.m_quad = c1;
        m_rotation.m_col2.m_quad = c2;
        m_translation.m_quad = c3;
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// A box in 16-bit integer coordinates.  src: modding community (Havok headers)
struct hkAabb16 {
    // Copies the box as one 16-byte block.  src: reasoned
    HK_FORCE_INLINE hkAabb16(const hkAabb16& other) { _mm_storeu_ps(reinterpret_cast<float*>(this), _mm_load_ps(reinterpret_cast<const float*>(&other))); }
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
// A 16-bit float.  src: modding community (Havok headers)
struct hkHalf {
    short m_value;
};
// A unit vector packed into N 16-bit values.  src: modding community (Havok headers)
template <int N>
struct hkPackedUnitVector {
    unsigned short m_vec[N];
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
struct hkFlags {
    STORAGE m_storage;
};
// Small id types of the physics system.  src: PC_PDB_2019 (type names); layouts src: reasoned
struct hknpCollisionFlags {
    unsigned int m_storage;
};
struct hknpBodyId {
    unsigned int m_serialAndIndex;
};
struct hknpMotionId {
    unsigned int m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};

// A rigid body of the physics world.  src: PC_PDB_2019 (class name, field names and types of 0x140236a60)
class hknpBody {
public:
    enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };

    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x140236a60
    hknpBody(const hknpBody& other);

    hkTransformf m_transform;                                  // +00
    hknpCollisionFlags m_flags;                                // +40
    unsigned int m_collisionFilterInfo;                        // +44
    const hknpShape* m_shape;                                  // +48
    hkAabb16 m_aabb;                                           // +50
    hknpBodyId m_id;                                           // +60
    hknpBodyId m_nextAttachedBodyId;                           // +64
    hknpMotionId m_motionId;                                   // +68
    unsigned int m_broadPhaseId;                               // +6C
    hknpMaterialId m_materialId;                               // +70
    hknpBodyQualityId m_qualityId;                             // +72
    unsigned char m_timAngle;                                  // +73
    unsigned short m_maxTimDistance;                           // +74
    unsigned short m_maxContactDistance;                       // +76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // +78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // +7C
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;           // +7E
    unsigned char m_shapeSizeDiv16;                            // +7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // +80
    unsigned __int64 m_userData;                               // +88
};

// src: PC_PDB_2019 0x140236a60
hknpBody::hknpBody(const hknpBody& other) :
    m_transform(other.m_transform), m_flags(other.m_flags), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_shape(other.m_shape), m_aabb(other.m_aabb), m_id(other.m_id), m_nextAttachedBodyId(other.m_nextAttachedBodyId),
    m_motionId(other.m_motionId), m_broadPhaseId(other.m_broadPhaseId), m_materialId(other.m_materialId),
    m_qualityId(other.m_qualityId), m_timAngle(other.m_timAngle), m_maxTimDistance(other.m_maxTimDistance),
    m_maxContactDistance(other.m_maxContactDistance),
    m_indexIntoActiveListOrDeactivatedIslandId(other.m_indexIntoActiveListOrDeactivatedIslandId),
    m_radiusOfComCenteredBoundingSphere(other.m_radiusOfComCenteredBoundingSphere), m_spuFlags(other.m_spuFlags),
    m_shapeSizeDiv16(other.m_shapeSizeDiv16), m_motionToBodyRotation(other.m_motionToBodyRotation),
    m_userData(other.m_userData)
{
}
}   // namespace f4m_140236a60
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x140236b10
// hknpCapsuleShape::hknpCapsuleShape   hknpcapsuleshape.inl:14
namespace f4m_140236b20 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpCapsuleShape@@IEAA@AEBVhkVector4f@@0M@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkRelArray;
class hkRefCountedProperties;
class hkcdVertex;
class hknpCapsuleShape;
struct hknpCollisionDispatchType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpShape;
template<class T0> class hkRelArray
{
public:
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face;
	struct Face
	{
		unsigned short m_firstIndex;
		unsigned char m_numIndices;
		unsigned char m_minHalfAngle;
	};
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
	hknpConvexPolytopeShape(float radius) throw()
	{
		m_convexRadius = radius;
		m_properties = 0;
		m_userData = 0;
		m_vertices.m_offset = 64;
		m_numShapeKeyBits = 0;
		m_dispatchType = (hknpCollisionDispatchType::Enum)1;
		m_planes.m_size = 8;
		m_planes.m_offset = 176;
		m_flags = 0x103;
		m_vertices.m_size = 8;
		m_faces.m_size = 6;
		m_faces.m_offset = 300;
		m_indices.m_size = 24;
		m_indices.m_offset = 328;
	}
	hkRelArray<unsigned char> m_indices;
};
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
protected:
	hknpCapsuleShape(hkVector4f const & posA, hkVector4f const & posB, float radius) throw();
	void init(hkVector4f const & a, hkVector4f const & b);
public:
	hkVector4f m_a;
	hkVector4f m_b;
};
hknpCapsuleShape::hknpCapsuleShape(hkVector4f const & posA, hkVector4f const & posB, float radius) throw()
	: hknpConvexPolytopeShape(radius)
{
	init(posA, posB);
}
}   // namespace f4m_140236b20

// @f4 0x140236b80
// Workshop::hknpCheckShelterHitsCollector::hknpCheckShelterHitsCollector   workshop.cpp:6824
namespace f4m_140236b90 {
// addr: 0x140236b90
// src: public symbol name, PC_PDB_2019 0x140236b90

extern void* DAT_142c4a7d8[];             // hknpCollisionQueryCollector vftable
extern void* DAT_142c4cec8[];             // hknpAllHitsCollector vftable
extern void* DAT_142c65ce8[];             // Workshop::hknpCheckShelterHitsCollector vftable
extern "C" const __m128 DAT_143828670;    // early out hit fraction reset value

extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, unsigned int bytes);

struct BodyInfo_140236b90
{
    uint32_t bodyId;      // 0x00
    uint16_t shapeTag;    // 0x04
    uint32_t shapeKey;    // 0x08
    uint32_t filterInfo;  // 0x0c
    void* userData;       // 0x10
};

struct Hit_140236b90
{
    __m128 position;                    // 0x00
    __m128 normal;                      // 0x10
    float fraction;                     // 0x20
    BodyInfo_140236b90 queryBodyInfo;   // 0x28
    BodyInfo_140236b90 hitBodyInfo;     // 0x40
    void* hitResult;                    // 0x58
};

struct ScrapSet_140236b90
{
    void* arena;         // 0x00
    uint32_t count;      // 0x08
    uint32_t entrySize;  // 0x0c
    void* nodes;         // 0x10
    void* root;          // 0x18
};

struct Collector_140236b90
{
    void* vftable;                             // 0x000
    uint32_t hints;                            // 0x008
    uint8_t pad0c[0x10 - 0x0c];                // 0x00c
    __m128 earlyOutHitFraction;                // 0x010
    Hit_140236b90* hits;                       // 0x020
    uint32_t hitCount;                         // 0x028
    uint32_t capacityAndFlags;                 // 0x02c
    Hit_140236b90 inlineHits[10];              // 0x030
    ScrapSet_140236b90 visited;                // 0x3f0
};

Collector_140236b90* Workshop_hknpCheckShelterHitsCollector_ctor(Collector_140236b90* self)
{
    self->vftable = DAT_142c4a7d8;
    ((uint32_t*)self)[2] = 0;
    self->earlyOutHitFraction = DAT_143828670;
    self->vftable = DAT_142c4cec8;
    self->hitCount = 0;
    Hit_140236b90* hits = self->inlineHits;
    self->hits = hits;
    self->capacityAndFlags = 0x8000000a;
    Hit_140236b90* hit = hits;
    for (int i = 9; i >= 0; --i)
    {
        hit->hitResult = 0;
        hit->position = _mm_setzero_ps();
        hit->normal = _mm_setzero_ps();
        hit->fraction = 3.402820018375656e+38f;
        hit->queryBodyInfo.bodyId = 0x7fffffff;
        hit->queryBodyInfo.shapeKey = 0xffffffff;
        hit->queryBodyInfo.shapeTag = 0xffff;
        hit->queryBodyInfo.filterInfo = 0;
        hit->queryBodyInfo.userData = 0;
        hit->hitBodyInfo.bodyId = 0x7fffffff;
        hit->hitBodyInfo.shapeKey = 0xffffffff;
        hit->hitBodyInfo.shapeTag = 0xffff;
        hit->hitBodyInfo.filterInfo = 0;
        hit->hitBodyInfo.userData = 0;
        ++hit;
    }
    self->earlyOutHitFraction = DAT_143828670;
    ((uint32_t*)self)[10] = 0;
    self->vftable = DAT_142c65ce8;
    ScrapSet_140236b90* visited = &self->visited;
    BSTObjectArenaScrapAllocBase_ctor(visited);
    visited->count = 0;
    visited->entrySize = 8;
    visited->nodes = 0;
    visited->root = 0;
    void* block = BSTObjectArenaScrapAlloc_Allocate(visited, 0x80);
    ((uint32_t*)block)[0x68 / 4] = 0;
    ((uint64_t*)block)[0x20 / 8] = 0;
    visited->nodes = block;
    return self;
}
}   // namespace f4m_140236b90

// @f4 0x140236c90
// Workshop::hknpClosestConnectPointCollector::hknpClosestConnectPointCollector   workshop.cpp:9213
namespace f4m_140236ca0 {
struct NiMatrix3 {
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const throw();
    float entry[3][4];
};

struct NiTransform {
    NiTransform() throw() : m_fScale(1.0f) {}
    void MakeIdentity() throw();

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class TESObjectREFR;
class bhkWorld;

class hknpUniqueBodyIdHitCollector {
public:
    hknpUniqueBodyIdHitCollector() throw();
    virtual ~hknpUniqueBodyIdHitCollector();
    char base_data[1016];
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

namespace Workshop {

struct MatchingConnectPoint;

// Stand-in for BSTArray<MatchingConnectPoint*, BSTArrayHeapAllocator>.
struct ConnectPointArray {
    ConnectPointArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t reserved[3];
};

struct MatchingConnectPoint {
    MatchingConnectPoint() throw()
        : uiIndex(0)
    {
        (&pConnectPoint)[0] = 0;
        fDistanceSquared = 3.402823466e+38f;
        pParent = 0;
        fZRotateDifference = 3.402823466e+38f;
        Transform.MakeIdentity();
    }

    unsigned int uiIndex;
    void* pConnectPoint;
    void* pParent;
    void* pReserved;
    NiTransform Transform;
    float fDistanceSquared;
    float fZRotateDifference;
    char pad[8];
};

struct MatchingConnectPointA {
    MatchingConnectPointA() throw()
        : uiIndex(0)
    {
        (&pConnectPoint)[0] = 0;
        pParent = 0;
        fDistanceSquared = 3.402823466e+38f;
        fZRotateDifference = 3.402823466e+38f;
        Transform.MakeIdentity();
    }

    unsigned int uiIndex;
    void* pConnectPoint;
    void* pParent;
    void* pReserved;
    NiTransform Transform;
    float fDistanceSquared;
    float fZRotateDifference;
    char pad[8];
};

class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector {
public:
    hknpClosestConnectPointCollector(const TESObjectREFR* apWorkshopItem, float afRadius, const NiTransform& arDetectTransfWS, const bhkWorld& arWorld) throw();

    const NiTransform& DetectTransfWS;
    NiPoint3 kParentConnectPointLocation;
    const bhkWorld& rWorld;
    ConnectPointArray CandidatesA;
    MatchingConnectPointA ClosestConnectPoint;
    MatchingConnectPoint SmallestZRotationConnectPoint;
    NiTransform ClosestSnapPointTransf;
    void* spParentConnectPoint;
    const TESObjectREFR* pWorkshopItem;
    unsigned int uiRejectedReferences;
    unsigned int uiMatchingReferences;
    float fRadiusSquared;
    float fWorkshopItemZRotate;
};

// src: PC_PDB_2019 0x140236ca0
hknpClosestConnectPointCollector::hknpClosestConnectPointCollector(const TESObjectREFR* apWorkshopItem, float afRadius, const NiTransform& arDetectTransfWS, const bhkWorld& arWorld) throw()
    : DetectTransfWS(arDetectTransfWS), rWorld(arWorld), spParentConnectPoint(0), pWorkshopItem(apWorkshopItem),
      uiRejectedReferences(0), uiMatchingReferences(0), fRadiusSquared(0)
{
    (&fRadiusSquared)[0] = afRadius * afRadius;
    (&kParentConnectPointLocation.x)[0] = NiPoint3_ZERO;
    (&kParentConnectPointLocation.x)[1] = DAT_145c08da4;
    (&kParentConnectPointLocation.x)[2] = DAT_145c08da8;
    NiPoint3 krefrCurrentRotate;
    DetectTransfWS.m_Rotate.ToEulerAnglesZXY(krefrCurrentRotate.z, krefrCurrentRotate.x, krefrCurrentRotate.y);
    fWorkshopItemZRotate = krefrCurrentRotate.z;
}

}
}   // namespace f4m_140236ca0

// @f4 0x140236e40
// hknpCollisionQueryDispatcher::hknpCollisionQueryDispatcher   hknpcollisionquerydispatcher.inl:1222
namespace f4m_140236e50 {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShape;
class hknpCollisionQueryCollector;

typedef void ClosestPointsFunc(hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
    const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
    const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
typedef void ShapeCastFunc(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
    const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
    const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *,
    hknpCollisionQueryCollector *);

extern ClosestPointsFunc notImplementedClosestPoints;
extern ClosestPointsFunc nopClosestPoints;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsConvex;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsCompressedMesh;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsExternMesh;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_2;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsStaticCompound;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_3;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsDynamicCompound;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_4;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsHeightField;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_5;
extern ClosestPointsFunc hknpClosestPointFuncs_compressedMeshVsCompressedMesh;
extern ClosestPointsFunc hknpClosestPointFuncs_heightFieldVsCompressedMesh;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_6;
extern ClosestPointsFunc hknpClosestPointFuncs_heightFieldVsHeightfield;
extern ClosestPointsFunc hknpClosestPointFuncs_externMeshVsShape;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_7;
extern ClosestPointsFunc hknpClosestPointFuncs_compoundVsShape;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_8;
extern ClosestPointsFunc hknpClosestPointFuncs_compoundVsCompound;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_2;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_3;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_2;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_3;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_2;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_3;

extern ShapeCastFunc notImplementedShapeCast;
extern ShapeCastFunc nopShapeCast;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeConvex;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_2;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_2;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_3;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_3;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_4;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_4;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_5;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_5;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_2;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_3;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_2;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_3;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_2;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_3;

namespace hknpShapeType {
enum Enum {
  CONVEX, CONVEX_POLYTOPE, SPHERE, CAPSULE, TRIANGLE,
  COMPRESSED_MESH, EXTERN_MESH, STATIC_COMPOUND, DYNAMIC_COMPOUND,
  HEIGHT_FIELD, COMPRESSED_HEIGHT_FIELD, SCALED_CONVEX,
  MASKED_FIRST, MASKED_LAST, LOD, EMPTY, USER_FIRST, USER_LAST = 19, COUNT
};
}

class hknpCollisionQueryDispatcherBase {
protected:
  enum BaseType {
    EMPTY, CONVEX, MESH, EXTERN, STATIC, DYNAMIC, HEIGHT, LOD, MASKED, SCALED, USER, COUNT
  };

  static __forceinline BaseType getBaseType(int shapeType) {
    switch (shapeType) {
    case hknpShapeType::EMPTY: return EMPTY;
    case hknpShapeType::CONVEX:
    case hknpShapeType::CONVEX_POLYTOPE:
    case hknpShapeType::SPHERE:
    case hknpShapeType::CAPSULE:
    case hknpShapeType::TRIANGLE: return CONVEX;
    case hknpShapeType::COMPRESSED_MESH: return MESH;
    case hknpShapeType::EXTERN_MESH: return EXTERN;
    case hknpShapeType::STATIC_COMPOUND: return STATIC;
    case hknpShapeType::DYNAMIC_COMPOUND: return DYNAMIC;
    case hknpShapeType::HEIGHT_FIELD:
    case hknpShapeType::COMPRESSED_HEIGHT_FIELD: return HEIGHT;
    case hknpShapeType::USER_FIRST:
    case hknpShapeType::USER_FIRST + 1:
    case hknpShapeType::USER_FIRST + 2:
    case hknpShapeType::USER_LAST: return USER;
    case hknpShapeType::LOD: return LOD;
    case hknpShapeType::MASKED_FIRST:
    case hknpShapeType::MASKED_LAST: return MASKED;
    case hknpShapeType::SCALED_CONVEX: return SCALED;
    default: return COUNT;
    }
  }

  static const unsigned defaultShapeMask = ~0u;

  template <class Func> struct DispatchTable {
    Func m_functions[COUNT][COUNT];

    void set(int queryType, int targetType, Func func, unsigned mask) {
      const unsigned required = (1 << queryType) | (1 << targetType);
      if ((mask & required) == required)
        m_functions[queryType][targetType] = func;
    }

    void init(Func unsupported, Func empty) {
      for (int i = 0; i < COUNT; ++i) {
        for (int j = 0; j < COUNT; ++j)
          set(i, j, unsupported, defaultShapeMask);
        set(i, EMPTY, empty, defaultShapeMask);
        set(EMPTY, i, empty, defaultShapeMask);
      }
    }
  };

  BaseType m_baseTypeMap[hknpShapeType::COUNT];
  DispatchTable<ClosestPointsFunc *> m_closestPointsDispatchTable;
  DispatchTable<ShapeCastFunc *> m_shapeCastDispatchTable;
};

class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
  explicit hknpCollisionQueryDispatcher(unsigned shapeMask);
};

// src: PC_PDB_2019 0x140236e50
hknpCollisionQueryDispatcher::hknpCollisionQueryDispatcher(unsigned shapeMask) {
  for (int i = 0; i < hknpShapeType::COUNT; ++i)
    m_baseTypeMap[i] = getBaseType(i);

  DispatchTable<ClosestPointsFunc *> &closest = m_closestPointsDispatchTable;
  closest.init(notImplementedClosestPoints, nopClosestPoints);
  closest.set(CONVEX, CONVEX, hknpClosestPointFuncs_convexVsConvex, shapeMask);
  closest.set(CONVEX, MESH, hknpClosestPointFuncs_convexVsCompressedMesh, shapeMask);
  closest.set(MESH, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped, shapeMask);
  closest.set(CONVEX, EXTERN, hknpClosestPointFuncs_convexVsExternMesh, shapeMask);
  closest.set(EXTERN, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_2, shapeMask);
  closest.set(CONVEX, STATIC, hknpClosestPointFuncs_convexVsStaticCompound, shapeMask);
  closest.set(STATIC, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_3, shapeMask);
  closest.set(CONVEX, DYNAMIC, hknpClosestPointFuncs_convexVsDynamicCompound, shapeMask);
  closest.set(DYNAMIC, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_4, shapeMask);
  closest.set(CONVEX, HEIGHT, hknpClosestPointFuncs_convexVsHeightField, shapeMask);
  closest.set(HEIGHT, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_5, shapeMask);
  closest.set(MESH, MESH, hknpClosestPointFuncs_compressedMeshVsCompressedMesh, shapeMask);
  closest.set(HEIGHT, MESH, hknpClosestPointFuncs_heightFieldVsCompressedMesh, shapeMask);
  closest.set(MESH, HEIGHT, hknpClosestPointFuncs_getClosestPointsFlipped_6, shapeMask);
  closest.set(HEIGHT, HEIGHT, hknpClosestPointFuncs_heightFieldVsHeightfield, shapeMask);
  closest.set(EXTERN, EXTERN, hknpClosestPointFuncs_externMeshVsShape, shapeMask);
  closest.set(EXTERN, MESH, hknpClosestPointFuncs_externMeshVsShape, shapeMask);
  closest.set(MESH, EXTERN, hknpClosestPointFuncs_getClosestPointsFlipped_7, shapeMask);
  closest.set(EXTERN, HEIGHT, hknpClosestPointFuncs_externMeshVsShape, shapeMask);
  closest.set(HEIGHT, EXTERN, hknpClosestPointFuncs_getClosestPointsFlipped_7, shapeMask);
  closest.set(STATIC, MESH, hknpClosestPointFuncs_compoundVsShape, shapeMask);
  closest.set(MESH, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_8, shapeMask);
  closest.set(STATIC, EXTERN, hknpClosestPointFuncs_compoundVsShape, shapeMask);
  closest.set(EXTERN, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_8, shapeMask);
  closest.set(STATIC, HEIGHT, hknpClosestPointFuncs_compoundVsShape, shapeMask);
  closest.set(HEIGHT, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_8, shapeMask);
  closest.set(STATIC, STATIC, hknpClosestPointFuncs_compoundVsCompound, shapeMask);
  closest.set(STATIC, DYNAMIC, hknpClosestPointFuncs_compoundVsCompound, shapeMask);
  closest.set(DYNAMIC, MESH, hknpClosestPointFuncs_compoundVsShape, shapeMask);
  closest.set(MESH, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_8, shapeMask);
  closest.set(DYNAMIC, EXTERN, hknpClosestPointFuncs_compoundVsShape, shapeMask);
  closest.set(EXTERN, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_8, shapeMask);
  closest.set(DYNAMIC, STATIC, hknpClosestPointFuncs_compoundVsCompound, shapeMask);
  closest.set(DYNAMIC, DYNAMIC, hknpClosestPointFuncs_compoundVsCompound, shapeMask);
  closest.set(DYNAMIC, HEIGHT, hknpClosestPointFuncs_compoundVsShape, shapeMask);
  closest.set(HEIGHT, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_8, shapeMask);

  for (int i = 0; i < COUNT; ++i) {
    closest.set(MASKED, i, unwrapMaskedShapeClosestPointsFunc, shapeMask);
    closest.set(i, MASKED, unwrapMaskedShapeClosestPointsFunc_2, shapeMask);
    closest.set(LOD, i, unwrapLodShapeClosestPointsFunc, shapeMask);
    closest.set(i, LOD, unwrapLodShapeClosestPointsFunc_2, shapeMask);
    closest.set(SCALED, i, unwrapScaledConvexShapeClosestPointsFunc, shapeMask);
    closest.set(i, SCALED, unwrapScaledConvexShapeClosestPointsFunc_2, shapeMask);
  }
  closest.set(MASKED, MASKED, unwrapMaskedShapeClosestPointsFunc_3, shapeMask);
  closest.set(LOD, LOD, unwrapLodShapeClosestPointsFunc_3, shapeMask);
  closest.set(SCALED, SCALED, unwrapScaledConvexShapeClosestPointsFunc_3, shapeMask);

  DispatchTable<ShapeCastFunc *> &casts = m_shapeCastDispatchTable;
  casts.init(notImplementedShapeCast, nopShapeCast);
  casts.set(CONVEX, CONVEX, hknpCastShapeFuncs_castShapeConvex, shapeMask);
  if (shapeMask & (1 << HEIGHT)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(HEIGHT, CONVEX, hknpCastShapeFuncs_shapeCastFlipped, shapeMask);
      casts.set(i, HEIGHT, hknpCastShapeFuncs_castShapeFunc, shapeMask);
    }
  }
  if (shapeMask & (1 << MESH)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(MESH, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_2, shapeMask);
      casts.set(i, MESH, hknpCastShapeFuncs_castShapeFunc_2, shapeMask);
    }
  }
  if (shapeMask & (1 << EXTERN)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(EXTERN, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_3, shapeMask);
      casts.set(i, EXTERN, hknpCastShapeFuncs_castShapeFunc_3, shapeMask);
    }
  }
  if (shapeMask & (1 << STATIC)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(STATIC, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_4, shapeMask);
      casts.set(i, STATIC, hknpCastShapeFuncs_castShapeFunc_4, shapeMask);
    }
  }
  if (shapeMask & (1 << DYNAMIC)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(DYNAMIC, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_5, shapeMask);
      casts.set(i, DYNAMIC, hknpCastShapeFuncs_castShapeFunc_5, shapeMask);
    }
  }

  for (int i = 0; i < COUNT; ++i) {
    casts.set(MASKED, i, unwrapMaskedShapeShapeCastFunc, shapeMask);
    casts.set(i, MASKED, unwrapMaskedShapeShapeCastFunc_2, shapeMask);
    casts.set(LOD, i, unwrapLodShapeShapeCastFunc, shapeMask);
    casts.set(i, LOD, unwrapLodShapeShapeCastFunc_2, shapeMask);
    casts.set(SCALED, i, unwrapScaledConvexShapeShapeCastFunc, shapeMask);
    casts.set(i, SCALED, unwrapScaledConvexShapeShapeCastFunc_2, shapeMask);
  }
  casts.set(MASKED, MASKED, unwrapMaskedShapeShapeCastFunc_3, shapeMask);
  casts.set(LOD, LOD, unwrapLodShapeShapeCastFunc_3, shapeMask);
  casts.set(SCALED, SCALED, unwrapScaledConvexShapeShapeCastFunc_3, shapeMask);
}
}   // namespace f4m_140236e50
