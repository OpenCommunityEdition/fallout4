#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140a26c40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a26c50 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a26c50

// @f4 0x140a26c90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a26ca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a26ca0

// @f4 0x140a27680
// HUDDirectionalHitIndicatorDataModel::ProcessEvent   huddirectionalhitindicatordatamodel.cpp:48
namespace f4m_140a27690 {
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x58.
struct CollectionAt58 {
    char unk00[0x58];
    char collection[1];  // 58
};

void HUDModes_OnHUDModesChanged(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x58 and
// returns 0.
uint32_t HUDDirectionalHitIndicatorDataModel_ProcessEvent(CollectionAt58* object, ForwardedItem** item)
{
    HUDModes_OnHUDModesChanged(object->collection, *item);
    return 0;
}
}   // namespace f4m_140a27690

// @f4 0x140a276a0
// HUDDirectionalHitIndicatorDataModel::ProcessEvent   huddirectionalhitindicatordatamodel.cpp:57
namespace f4m_140a276b0 {
class Actor;
class NiPoint3;

class NiCamera {
public:
    bool WorldPtToScreenPt(const NiPoint3& point, float& x, float& y, float tolerance) const;
};

extern "C" NiCamera* Main_WorldRootCamera();
extern "C" uint64_t DAT_145b5b6d8;

class TESForm {
public:
    enum FormType { kActorReference = 0x41 };

    unsigned char formState[0x1a];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {};
extern "C" TESObjectREFR* pPlayer;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class TESHitEvent {
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    unsigned char hitState[0x90];
    float damage;
    unsigned char additionalHitState[0x6c];
    bool hasHitData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value)
    {
        const unsigned int index = AddUninitialized();
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        Allocator& heap = *this;
        const unsigned int capacity = heap.capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(&heap);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }
};

template <class Event> class BSTEventSource;
enum class BSEventNotifyControl { kContinue };

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDModeEvent;

class HUDModes {
public:
    unsigned char modeState[0x1c];
    bool enabled;
};

class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent> {
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source) override;
    BSEventNotifyControl ProcessEvent(const TESHitEvent& event, BSTEventSource<TESHitEvent>* source) override;

    struct DirectionalHit {
        DirectionalHit(const BSPointerHandle<Actor>& actor, uint64_t time) : time(time), actor(actor) {}
        DirectionalHit(const DirectionalHit& other) : time(other.time), actor(other.actor) {}

        uint64_t time;
        BSPointerHandle<Actor> actor;
    };

    unsigned char hitIndicatorResult[0x30];
    BSTArray<DirectionalHit> pendingHits;
    HUDModes modes;
};

// src: PC_PDB_2019 0x140a276b0
BSEventNotifyControl HUDDirectionalHitIndicatorDataModel::ProcessEvent(const TESHitEvent& event,
                                                                       BSTEventSource<TESHitEvent>*)
{
    if (modes.enabled) {
        const TESObjectREFR* player = pPlayer;
        if (event.GetTarget() == player && event.GetCause()) {
            TESObjectREFR* cause = event.GetCause();
            Actor* actor = cause->formType == TESForm::kActorReference ? static_cast<Actor*>(cause) : 0;
            if (actor && actor != pPlayer && event.hasHitData && !(event.damage <= 0.0f)) {
                float x = 0.0f;
                float y = 0.0f;
                const NiPoint3& position = actor->GetLocationOnActor();
                if (!Main_WorldRootCamera()->WorldPtToScreenPt(position, x, y, 0.00001f)) {
                    const uint64_t time = DAT_145b5b6d8;
                    const DirectionalHit hit(actor->GetActorHandle(), time);
                    pendingHits.Add(hit);
                }
            }
        }
    }
    return BSEventNotifyControl::kContinue;
}
}   // namespace f4m_140a276b0

// @f4 0x140a27930
// <lambda_10e8fcb1c7812df51e85715a0f96a408>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a27940 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_10e8fcb1_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a27940

// @f4 0x140a279b0
// <lambda_17da203d9796c047817f4bb741426d59>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a279c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_17da203d_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a279c0

// @f4 0x140a27a40
// <lambda_2487a46b005b24b6aee5b4fc231288fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a27a50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a27a50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a27a50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a27a50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a27a50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_2487a46b_op_call(void* context, Entry140a27a50** item)
{
    EntryManager140a27a50* manager = DAT_1438ccfd0;
    Entry140a27a50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a27a50

// @f4 0x140a27a90
// <lambda_2487a46b005b24b6aee5b4fc231288fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a27aa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2487a46b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a27aa0

// @f4 0x140a27b10
// <lambda_01f36e3c289d249dd18f84288cda1170>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a27b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_01f36e3c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a27b20

// @f4 0x140a27b30
// <lambda_01f36e3c289d249dd18f84288cda1170>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a27b40 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_01f36e3c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a27b40

// @f4 0x140a27f90
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140a27fa0 {
struct HUDDirectionalHitIndicatorData
{
    HUDDirectionalHitIndicatorData& operator=(const HUDDirectionalHitIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk08 = arOther.unk08;
            unk00 = arOther.unk00;
            unk10 = arOther.unk10;
            unk14 = arOther.unk14;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint8_t unk14;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a27fa0
template <>
template <>
bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDDirectionalHitIndicatorData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a27fa0

// @f4 0x140a28810
// BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>    bstarray.inl:43
namespace f4m_140a28820 {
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
}   // namespace f4m_140a28820

// @f4 0x140a29110
// BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>   bstarray.inl:155
namespace f4m_140a29120 {
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a29120

// @f4 0x140a29b50
// HUDDirectionalHitIndicatorDataModel::`scalar deleting destructor'
namespace f4m_140a29b60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDDirectionalHitIndicatorDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDDirectionalHitIndicatorDataModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDDirectionalHitIndicatorDataModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a29b60

// @f4 0x140a29cd0
// BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a29ce0 {
// BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215 {
    BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::Add(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_140a29ce0

// @f4 0x140a29e80
// BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a29e90 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_4(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140a29e90

// @f4 0x140a2a0f0
// BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2a100 {
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2a100

// @f4 0x142a79870
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a79880 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a79880

// @f4 0x142a798a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a798b0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a798b0

// @f4 0x142a798b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a798c0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a798c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a798c0

// @f4 0x142a79900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a79910 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a79910

// @f4 0x142a79910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a79920 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a79920

// @f4 0x142a79920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a79930 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a79930

// @f4 0x142a79970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79980

// @f4 0x142a79980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a79990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a79990

// @f4 0x142a799a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a799b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a799b0

// @f4 0x142a799c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a799d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a799d0

// @f4 0x142a799e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a799f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a799f0

// @f4 0x142a79a60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a79a70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60e64;
extern float DAT_145a60e68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60e64 = fBS2HkScaleSC_f;
	DAT_145a60e68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a79a70

// @f4 0x142a79a90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a79aa0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60e54;
extern float DAT_145a60e58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60e54 = fHk2BSScaleSC;
	DAT_145a60e58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a79aa0

// @f4 0x142bc8790
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc87a0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc87a0

// @f4 0x142bc87f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8800

// @f4 0x142bc8800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc8810

// @f4 0x142bc8810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8820
