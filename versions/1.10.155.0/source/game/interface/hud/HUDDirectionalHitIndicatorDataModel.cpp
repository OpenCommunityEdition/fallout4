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

// @f4 0x140a26d00
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140a26d10 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140a26d10

// @f4 0x140a26d60
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140a26d70 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140a26d70;

class Checker_140a26d70 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140a26d70* a_item);  // 20
};

struct Callback_140a26d70 {
    bool*              result;   // 00
    Checker_140a26d70* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140a26d70* a_item);
};

uint32_t Callback_140a26d70::lambda_8070c6ed_op_call(void* a_key, Item_140a26d70* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140a26d70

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

// @f4 0x140a27e50
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::ConstructItems<HUDDirectionalHitIndicatorData const &>   bstarray.inl:1352
namespace f4m_140a27e60 {
struct ObjectHandle {
    unsigned value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};

struct HUDDirectionalHitIndicatorData {
    void* indicator;
    float amount;
    float direction;
    ObjectHandle handle;
    bool active;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140a27e60
void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructItems<const HUDDirectionalHitIndicatorData&>(
    unsigned aiStartIndex, unsigned aiCount, const HUDDirectionalHitIndicatorData& aP0)
{
    HUDDirectionalHitIndicatorData* next = static_cast<HUDDirectionalHitIndicatorData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) HUDDirectionalHitIndicatorData(aP0);
}
}   // namespace f4m_140a27e60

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

// @f4 0x140a28140
// Find<BSTEventSink<HUDModeEvent> *,ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *,BSTEventSink<HUDModeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDModeEvent> *>   bstarrayalg.h:197
namespace f4m_140a28150 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a28150

// @f4 0x140a28190
// Find<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDModeEvent> *>   bstarrayalg.h:220
namespace f4m_140a281a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a281a0

// @f4 0x140a281e0
// Find<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTEventSink<BSTValueRequestE   bstarrayalg.h:197
namespace f4m_140a281f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a281f0

// @f4 0x140a28230
// Find<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *>   bstarrayalg.h:220
namespace f4m_140a28240 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a28240

// @f4 0x140a28280
// Find<BSTEventSink<DirectionalHitIndicatorResultEvent> *,ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTEventSink<DirectionalHitIndicatorResultEvent> *>,BSTArrayHeapAllocator,B   bstarrayalg.h:197
namespace f4m_140a28290 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_5(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a28290

// @f4 0x140a282d0
// Find<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator,BSTEventSink<DirectionalHitIndicatorResultEvent> *>   bstarrayalg.h:220
namespace f4m_140a282e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_6(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a282e0

// @f4 0x140a28320
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a28330 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60e90;   // the static object
extern LazyResult* DAT_145a60e70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60e70) {
        DAT_145a60e70 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60e90, argument);
    }
}
}   // namespace f4m_140a28330

// @f4 0x140a28350
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a28360 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f00;   // the static object
extern LazyResult* DAT_145a60e78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60e78) {
        DAT_145a60e78 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60f00, argument);
    }
}
}   // namespace f4m_140a28360

// @f4 0x140a28380
// BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a28390 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f70;   // the static object
extern LazyResult* DAT_145a60e80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a60e80) {
        DAT_145a60e80 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60f70, argument);
    }
}
}   // namespace f4m_140a28390

// @f4 0x140a283b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent> > > >::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:111
namespace f4m_140a283c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60e90;   // the static object
extern LazyResult* DAT_145a60e70;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60e70) {
        DAT_145a60e70 = BSTGlobalEvent_EventSource_ctor(&DAT_145a60e90, argument);
    }
}
}   // namespace f4m_140a283c0

// @f4 0x140a283e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<D   bstsingleton.h:111
namespace f4m_140a283f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f00;   // the static object
extern LazyResult* DAT_145a60e78;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60e78) {
        DAT_145a60e78 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60f00, argument);
    }
}
}   // namespace f4m_140a283f0

// @f4 0x140a28410
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> > > >::In   bstsingleton.h:111
namespace f4m_140a28420 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60f70;   // the static object
extern LazyResult* DAT_145a60e80;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a60e80) {
        DAT_145a60e80 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60f70, argument);
    }
}
}   // namespace f4m_140a28420

// @f4 0x140a28440
// IsInArray<BSTEventSink<HUDModeEvent> *,ArrayEqualFunctor<BSTEventSink<HUDModeEvent> *,BSTEventSink<HUDModeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDModeEvent> *>   bstarrayalg.h:305
namespace f4m_140a28450 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28450

// @f4 0x140a284a0
// IsInArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDModeEvent> *>   bstarrayalg.h:310
namespace f4m_140a284b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a284b0

// @f4 0x140a28500
// IsInArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTEventSink<BSTValueReq   bstarrayalg.h:305
namespace f4m_140a28510 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28510

// @f4 0x140a28560
// IsInArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *>   bstarrayalg.h:310
namespace f4m_140a28570 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28570

// @f4 0x140a285c0
// IsInArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,ArrayEqualFunctor<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTEventSink<DirectionalHitIndicatorResultEvent> *>,BSTArrayHeapAlloca   bstarrayalg.h:305
namespace f4m_140a285d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_5(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a285d0

// @f4 0x140a28620
// IsInArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator,BSTEventSink<DirectionalHitIndicatorResultEvent> *>   bstarrayalg.h:310
namespace f4m_140a28630 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_6(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a28630

// @f4 0x140a28680
// BSTGlobalEvent::Notify<DirectionalHitIndicatorResultEvent>   bstglobalevent.h:86
namespace f4m_140a28690 {
struct Manager140a28690 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a28690 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a28690* DAT_145a60e80;
extern Source140a28690* DAT_1458cec18;
extern char DAT_145a60f70[];
Manager140a28690* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a28690* manager = DAT_145a60e80;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a60f70, DAT_1458cec18->data);
        DAT_145a60e80 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a28690

// @f4 0x140a287b0
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a287c0 {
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
}   // namespace f4m_140a287c0

// @f4 0x140a287d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHe   bstarray.inl:43
namespace f4m_140a287e0 {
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
}   // namespace f4m_140a287e0

// @f4 0x140a287f0
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a28800 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray of one element type: the heap block, then the element count.
struct ElementArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    ElementArray* BSTArray_ctor_3();
};

// Constructor: an empty array.
ElementArray* ElementArray::BSTArray_ctor_3()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_140a28800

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

// @f4 0x140a28830
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140a28840 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a28840Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140a28840Functor& functor, uint32_t count, uint32_t itemSize);

class Actor;

// A handle to an Actor.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
struct Unknown140a28840Handle {
    uint32_t handle;
};

// One hit marker of the HUD.  src: PC_PDB_2019 HUDDirectionalHitIndicatorData
struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(const HUDDirectionalHitIndicatorData& aCopy)
        : TimeHitOccurred(aCopy.TimeHitOccurred), AngleToPlayer(aCopy.AngleToPlayer), CalculatedAlpha(aCopy.CalculatedAlpha), hWhoHitMe(aCopy.hWhoHitMe), IsNew(aCopy.IsNew)
    {
    }

    uint64_t TimeHitOccurred;
    float AngleToPlayer;
    float CalculatedAlpha;
    Unknown140a28840Handle hWhoHitMe;
    bool IsNew;
};
// A position in a BSTArray.
template <class T>
class Unknown140a28840Iterator {
public:
    explicit Unknown140a28840Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown140a28840Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a28840Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x140a28840
template <class T, class Allocator>
class BSTArray {
public:
    Unknown140a28840Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown140a28840Iterator<const T>(first);
    }
    Unknown140a28840Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown140a28840Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140a28840Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown140a28840Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140a28840
    BSTArray* BSTArray_ctor_5(const BSTArray& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::BSTArray_ctor_5(const BSTArray& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>;
}   // namespace f4m_140a28840

// @f4 0x140a28940
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a28950 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a28950

// @f4 0x140a289d0
// BSTEventSource<HUDModeEvent>::BSTEventSource<HUDModeEvent>   bstevent.h:126
namespace f4m_140a289e0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a289e0 {
public:
    BSTEventSource_140a289e0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a289e0::BSTEventSource_140a289e0() : notifying(false)
{
}
}   // namespace f4m_140a289e0

// @f4 0x140a28a40
// BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >   bstevent.h:126
namespace f4m_140a28a50 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a28a50 {
public:
    BSTEventSource_140a28a50();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a28a50::BSTEventSource_140a28a50() : notifying(false)
{
}
}   // namespace f4m_140a28a50

// @f4 0x140a28ab0
// BSTEventSource<DirectionalHitIndicatorResultEvent>::BSTEventSource<DirectionalHitIndicatorResultEvent>   bstevent.h:126
namespace f4m_140a28ac0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a28ac0 {
public:
    BSTEventSource_140a28ac0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a28ac0::BSTEventSource_140a28ac0() : notifying(false)
{
}
}   // namespace f4m_140a28ac0

// @f4 0x140a28b20
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::BSTOptional<HUDDirectionalHitIndicatorDataArray>   bstoptional.h:155
namespace f4m_140a28b30 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_5(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTOptional_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_ctor_5(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a28b30

// @f4 0x140a28cc0
// BSTValueEvent<HUDDirectionalHitIndicatorDataArray>::BSTValueEvent<HUDDirectionalHitIndicatorDataArray>   bstvalueevent.h:133
namespace f4m_140a28cd0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_5(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTValueEvent_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_ctor_5(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a28cd0

// @f4 0x140a28cf0
// BSTValueEventSource<DirectionalHitIndicatorResultEvent>::BSTValueEventSource<DirectionalHitIndicatorResultEvent>   bstvalueevent.h:323
namespace f4m_140a28d00 {
extern "C" void* DAT_142d15388[];
extern "C" uint8_t* DAT_145a60e78;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a60f00[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_2(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140a28d00 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a28d00() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a28d00 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a28d00() { flag = 0; }
};

struct EventSink_140a28d00 {
    void* vtbl;
    EventSink_140a28d00() { vtbl = DAT_142d15388; }
};

struct EventSource_140a28d00 : EventSink_140a28d00, PadBase_140a28d00 {
    uint8_t pad_mid[0x7];
    LockFields_140a28d00 lock;
    EventSource_140a28d00();
};

// Constructs the 7_BSTValueEventSource_VDirectionalHitIndicatorRe value event source and registers it with its manager.
// src: reasoned name
EventSource_140a28d00::EventSource_140a28d00()
{
    if (!DAT_145a60e78) {
        DAT_145a60e78 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60f00, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink(DAT_145a60e78 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a28d00

// @f4 0x140a28f70
// DirectionalHitIndicatorResultEvent::DirectionalHitIndicatorResultEvent   hudevents.h:552
namespace f4m_140a28f80 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_5(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* DirectionalHitIndicatorResultEvent_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_ctor_5(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a28f80

// @f4 0x140a29010
// HUDDirectionalHitIndicatorDataArray::HUDDirectionalHitIndicatorDataArray
namespace f4m_140a29020 {
void BSTArray_ctor_5(void* apThis);

void* HUDDirectionalHitIndicatorDataArray_ctor(void* apThis)
{
	BSTArray_ctor_5(apThis);
	return apThis;
}
}   // namespace f4m_140a29020

// @f4 0x140a29030
// HUDDirectionalHitIndicatorDataArray::HUDDirectionalHitIndicatorDataArray
namespace f4m_140a29040 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* HUDDirectionalHitIndicatorDataArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a29040

// @f4 0x140a29050
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a29060 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a29060

// @f4 0x140a29090
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayH   bstarray.inl:155
namespace f4m_140a290a0 {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a290a0

// @f4 0x140a290d0
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a290e0 {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a290e0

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

// @f4 0x140a29150
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::~BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a29160 {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HUDDirectionalHitIndicatorDataArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a29160

// @f4 0x140a29200
// BSTEventSource<HUDModeEvent>::~BSTEventSource<HUDModeEvent>
namespace f4m_140a29210 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a29210

// @f4 0x140a292a0
// BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::~BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >
namespace f4m_140a292b0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a292b0

// @f4 0x140a29340
// BSTEventSource<DirectionalHitIndicatorResultEvent>::~BSTEventSource<DirectionalHitIndicatorResultEvent>
namespace f4m_140a29350 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_3();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_3()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a29350

// @f4 0x140a293e0
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::~BSTOptional<HUDDirectionalHitIndicatorDataArray>   bstoptional.h:178
namespace f4m_140a293f0 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a293f0

// @f4 0x140a294b0
// BSTValueEvent<HUDDirectionalHitIndicatorDataArray>::~BSTValueEvent<HUDDirectionalHitIndicatorDataArray>
namespace f4m_140a294c0 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTValueEvent_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a294c0

// @f4 0x140a29570
// BSTGlobalEvent::EventSource<HUDModeEvent>::~EventSource<HUDModeEvent>
namespace f4m_140a29580 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60e70;

struct EventSource140a29580 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a29580::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60e70 = NULL;
}
}   // namespace f4m_140a29580

// @f4 0x140a295a0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::~EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >
namespace f4m_140a295b0 {
struct EventSource;
struct KillSDMDispatch;

struct KillSDMEventSink
{
    const KillSDMDispatch* dispatch;
    void* listenerState;
    EventSource* source;
};

extern const KillSDMDispatch DAT_142c4b900;
extern KillSDMEventSink* DAT_145a60e78;

void BSTEventSource_dtor_2(EventSource** source);

void BSTGlobalEvent_EventSource_dtor_2(KillSDMEventSink* sink)
{
    BSTEventSource_dtor_2(&sink->source);
    sink->dispatch = &DAT_142c4b900;
    DAT_145a60e78 = 0;
}
}   // namespace f4m_140a295b0

// @f4 0x140a295d0
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::~EventSource<DirectionalHitIndicatorResultEvent>
namespace f4m_140a295e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60e80;

struct EventSource140a295e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_3();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a295e0::BSTGlobalEvent_EventSource_dtor_3()
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a60e80 = NULL;
}
}   // namespace f4m_140a295e0

// @f4 0x140a29600
// DirectionalHitIndicatorResultEvent::~DirectionalHitIndicatorResultEvent
namespace f4m_140a29610 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void DirectionalHitIndicatorResultEvent_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a29610

// @f4 0x140a29640
// HUDDirectionalHitIndicatorDataArray::~HUDDirectionalHitIndicatorDataArray
namespace f4m_140a29650 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void HUDDirectionalHitIndicatorDataArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a29650

// @f4 0x140a29880
// BSTEventSink<HUDModeEvent>::`scalar deleting destructor'
namespace f4m_140a29890 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDModeEvent;

// src: RTTI (BSTEventSink<HUDModeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDModeEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a29890

// @f4 0x140a298d0
// BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::`scalar deleting destructor'
namespace f4m_140a298e0 {
// The event sink's virtual table.
extern const void* const DAT_142d15370[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSTEventSink_scalar_deleting_destructor_2(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d15370;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_140a298e0

// @f4 0x140a29920
// BSTValueEventSource<DirectionalHitIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_140a29930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a29930

// @f4 0x140a29980
// BSTGlobalEvent::EventSource<HUDModeEvent>::`scalar deleting destructor'
namespace f4m_140a29990 {
extern void* DAT_145a60e70;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_dtor(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60e70 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a29990

// @f4 0x140a299f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::`scalar deleting destructor'
namespace f4m_140a29a00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

template <class Event>
class BSTEventSource;

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Global engine events.  src: RTTI
struct BSTGlobalEvent
{
    struct KillSDMEvent;
};

// Global event source singleton (BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>):
// listens for the kill-singletons event; the instance pointer is cleared on destruction.
class HitIndicatorEventSource : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    HitIndicatorEventSource* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags);

    uint64_t unk08;
    uint8_t source[0x58];  // 0x10
};

extern HitIndicatorEventSource* DAT_145a60e78;

void BSTEventSource_dtor_2(void* source);

// Deleting destructor: tears down the source, the sink base, clears the instance pointer and frees when asked to.
HitIndicatorEventSource* HitIndicatorEventSource::BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags)
{
    BSTEventSource_dtor_2(source);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a60e78 = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a29a00

// @f4 0x140a29a60
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_140a29a70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60e80;

struct EventSource140a29a70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a29a70* BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a29a70* EventSource140a29a70::BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(uint32_t flags)
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a60e80 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a29a70

// @f4 0x140a29ad0
// HUDDirectionalHitIndicatorDataArray::`scalar deleting destructor'
namespace f4m_140a29ae0 {
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, void* c);

// A BSTArray holder: the allocator occupies offset 0, the lock at 0x10.
class ArrayHolder : public BSTArrayHeapAllocator {
public:
    BSSpinLock lock;

    ArrayHolder* HUDDirectionalHitIndicatorDataArray_scalar_deleting_destructor(uint32_t flags);
};

ArrayHolder* ArrayHolder::HUDDirectionalHitIndicatorDataArray_scalar_deleting_destructor(uint32_t flags) {
    if (data != 0) {
        Deallocate();
        lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&lock);
    BSTArrayHeapAllocator_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140a29ae0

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

// @f4 0x140a29bb0
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a29bc0 {
// BSTEventSink<HUDModeEvent>  // src: PDB 1.10.155
struct HUDModeEvent;
struct BSTEventSink;

// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SinkArray
{
    BSTEventSink** pBuffer; // +0x00
    uint32_t iAllocSize;    // +0x08
    uint32_t pad;           // +0x0c
    BSTArrayBase base;      // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    SinkArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add(SinkArray* array, BSTEventSink** value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BSTEventSink** dest = &array->pBuffer[index];
        if (dest != nullptr)
            *dest = *value;
    }
    return index;
}
}   // namespace f4m_140a29bc0

// @f4 0x140a29c10
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a29c20 {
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
}   // namespace f4m_140a29c20

// @f4 0x140a29c70
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a29c80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a29c80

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

// @f4 0x140a29d30
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a29d40 {
// HUDDirectionalHitIndicatorData
struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(const HUDDirectionalHitIndicatorData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint64_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint8_t value4;
};

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const HUDDirectionalHitIndicatorData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HUDDirectionalHitIndicatorDataArray::Add(const HUDDirectionalHitIndicatorData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HUDDirectionalHitIndicatorData));
    if (index != (uint32_t)-1) {
        new (&static_cast<HUDDirectionalHitIndicatorData*>(data)[index]) HUDDirectionalHitIndicatorData(item);
    }
    return index;
}
}   // namespace f4m_140a29d40

// @f4 0x140a29dc0
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a29dd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a29dd0

// @f4 0x140a29e00
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a29e10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a29e10

// @f4 0x140a29e40
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a29e50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a29e50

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

// @f4 0x140a29ec0
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a29ed0 {
// A BSTArray of 0x18-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray18 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(HeapArray18* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x18);
}
}   // namespace f4m_140a29ed0

// @f4 0x140a29f00
// BSTValueEventSource<DirectionalHitIndicatorResultEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a29f10 {
extern __int64 DAT_1458cec18;
extern __int64 DAT_145a60e80;
extern unsigned char DAT_145a60f70[];
void BSSpinLock_Lock(__int64, int);
void BSTArray_ctor_5(__int64, __int64);
__int64 BSTGlobalEvent_EventSource_ctor_3(__int64, __int64);
void BSTEventSource_Notify(__int64, __int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);

void BSTValueEventSource_BroadcastEvent(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
        unsigned char fifth;
        char sixth;
        char seventh;
        char eighth;
        int ninth;
        __int64 tenth;
        __int64 eleventh;
        int twelfth;
        int item13;
        unsigned char item14;
        char item15;
        char item16;
        char item17;
        int item18;
    } locals;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned int value6;
    ptr = obj + 40;
    BSSpinLock_Lock(ptr, 0);
    if (*(unsigned char*)((char*)obj + 0x20) != 0) {
        value = obj + 8;
        value2 = (__int64)&locals;
        locals.fifth = (unsigned char)0;
        BSTArray_ctor_5(value2, value);
        value3 = DAT_145a60e80;
        locals.fifth = 1;
        if (value3 == 0) {
            value3 = BSTGlobalEvent_EventSource_ctor_3((__int64)DAT_145a60f70, DAT_1458cec18 + 16);
            DAT_145a60e80 = value3;
        }
        BSTEventSource_Notify(value3 + 16, (__int64)&locals);
        if (locals.fifth == (unsigned char)0) goto done;
        if (locals.first != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals);
            locals.third = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.third);
        value4 = (__int64)&locals;
    } else {
        value5 = DAT_145a60e80;
        locals.item14 = (unsigned char)0;
        if (value5 == 0) {
            value5 = BSTGlobalEvent_EventSource_ctor_3((__int64)DAT_145a60f70, DAT_1458cec18 + 16);
            DAT_145a60e80 = value5;
        }
        BSTEventSource_Notify(value5 + 16, (__int64)&locals.tenth);
        if (locals.item14 == (unsigned char)0) goto done;
        if (locals.tenth != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals.tenth);
            locals.twelfth = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.twelfth);
        value4 = (__int64)&locals.tenth;
    }
    BSTArrayHeapAllocator_dtor(value4);
    done:
    if (ptr != 0) {
        value6 = *(int*)((char*)ptr + 4);
        if (value6 + -1 == 0) {
            *(int*)ptr = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr + 4), (long)0, (long)(int)value6);
            return;
        }
        _InterlockedDecrement((long*)((char*)ptr + 4));
    }
}
}   // namespace f4m_140a29f10

// @f4 0x140a2a060
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2a070 {
struct BSTEventSinkHUDModeEvent;  // BSTEventSink<HUDModeEvent>

// BSTArray<BSTEventSink<HUDModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2a070

// @f4 0x140a2a090
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2a0a0 {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2a0a0

// @f4 0x140a2a0c0
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2a0d0 {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2a0d0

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

// @f4 0x140a2a120
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2a130 {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HUDDirectionalHitIndicatorDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2a130

// @f4 0x140a2a150
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::ClearValue   bstoptional.h:187
namespace f4m_140a2a160 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_ClearValue(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a2a160

// @f4 0x140a2a230
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140a2a240 {
struct ObjectHandle {
    unsigned int value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};
extern ObjectHandle BSUntypedPointerHandle_hNull;

struct HUDDirectionalHitIndicatorData {
    void* indicator;
    float amount;
    float direction;
    ObjectHandle handle;
    bool active;

    HUDDirectionalHitIndicatorData() : indicator(0), amount(0.0f), handle(BSUntypedPointerHandle_hNull), active(true) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140a2a240
void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    HUDDirectionalHitIndicatorData* next = static_cast<HUDDirectionalHitIndicatorData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) HUDDirectionalHitIndicatorData;
}
}   // namespace f4m_140a2a240

// @f4 0x140a2a270
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::Create   bstoptional.h:348
namespace f4m_140a2a280 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalPlacedF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_5(OptionalPlacedF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create(OptionalPlacedF18* optional)
{
    if (optional) {
        BSTArray_ctor_5(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a2a280

// @f4 0x140a2a320
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::DestructValue   bstoptional.h:368
namespace f4m_140a2a330 {
// A BSTArray on the engine heap (items need no destructor).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one (+0x18).
struct OptionalPlainHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Frees the
// array's block, runs its base destructors and marks the optional empty.
void BSTOptional_DestructValue(OptionalPlainHeapArray* optional)
{
    PlainHeapArray* array = &optional->array;
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
    optional->present = false;
}
}   // namespace f4m_140a2a330

// @f4 0x140a2a360
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a2a370 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x18 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x18);
}
}   // namespace f4m_140a2a370

// @f4 0x140a2a3a0
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::IsEqualValue   bstoptional.h:306
namespace f4m_140a2a3b0 {
// src: reasoned name. What the check fills in (unused here).
struct CheckScratch {
    void* value;  // 00
};

// src: reasoned name. A checker enabled by the flag at +0x18.
struct EnabledChecker {
    char unk00[0x18];
    bool enabled;  // 18
};

bool CompareArrays(void* subject, EnabledChecker* checker, CheckScratch* scratch);  // the check

// src: reasoned name (one instance of a template). Whether the checker is enabled and the subject passes its check.
bool BSTOptional_IsEqualValue(EnabledChecker* checker, void* subject)
{
    if (checker->enabled) {
        CheckScratch scratch;
        if (CompareArrays(subject, checker, &scratch)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a2a3b0

// @f4 0x140a2a3d0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDModeEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2a3e0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60e70;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145a60e70) {
        DAT_145a60e70->Destroy(false);
        DAT_145a60e70 = nullptr;
    }
}
}   // namespace f4m_140a2a3e0

// @f4 0x140a2a400
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2a410 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent* g_145a60e78;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSingleton::KillSDM()
{
    if (g_145a60e78) {
        g_145a60e78->~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
        g_145a60e78 = nullptr;
    }
}
}   // namespace f4m_140a2a410

// @f4 0x140a2a430
// BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2a440 {
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent* g_145a60e80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSingleton::KillSDM()
{
    if (g_145a60e80) {
        g_145a60e80->~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
        g_145a60e80 = nullptr;
    }
}
}   // namespace f4m_140a2a440

// @f4 0x140a2a460
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a2a470 {
// BSTGlobalEvent::EventSource<HUDModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDModeEvent();
};

extern BSTGlobalEvent_EventSourceHUDModeEvent* g_145a60e70;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>
struct BSTGlobalEvent_EventSourceHUDModeEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDModeEventSingleton::KillSDM()
{
    if (g_145a60e70) {
        g_145a60e70->~BSTGlobalEvent_EventSourceHUDModeEvent();
        g_145a60e70 = nullptr;
    }
}
}   // namespace f4m_140a2a470

// @f4 0x140a2a490
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<D   bstsingleton.h:128
namespace f4m_140a2a4a0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent* g_145a60e78;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSDMBase::KillSDM()
{
    if (g_145a60e78) {
        g_145a60e78->~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
        g_145a60e78 = nullptr;
    }
}
}   // namespace f4m_140a2a4a0

// @f4 0x140a2a4c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent> > > >::Ki   bstsingleton.h:128
namespace f4m_140a2a4d0 {
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent* g_145a60e80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>
struct BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSDMBase::KillSDM()
{
    if (g_145a60e80) {
        g_145a60e80->~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
        g_145a60e80 = nullptr;
    }
}
}   // namespace f4m_140a2a4d0

// @f4 0x140a2a4f0
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2a500 {
struct BSTEventSinkHUDModeEvent;  // BSTEventSink<HUDModeEvent>

// BSTArray<BSTEventSink<HUDModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDModeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDModeEvent*));
}
}   // namespace f4m_140a2a500

// @f4 0x140a2a520
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2a530 {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent*));
}
}   // namespace f4m_140a2a530

// @f4 0x140a2a550
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2a560 {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDirectionalHitIndicatorResultEvent*));
}
}   // namespace f4m_140a2a560

// @f4 0x140a2a580
// BSTEventSource<DirectionalHitIndicatorResultEvent>::Notify   bstevent.h:207
namespace f4m_140a2a590 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a2a590Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a2a590Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a2a590;
class Unknown140a2a590;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a2a590 {
public:
    virtual ~UnknownSink140a2a590();
    virtual int ProcessEvent(const UnknownEvent140a2a590* event, Unknown140a2a590* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a2a590 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a2a590*> sinks;
    BSTArray<UnknownSink140a2a590*> pendingRegisters;
    BSTArray<UnknownSink140a2a590*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a2a590* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a2a590::BSTEventSource_Notify(const UnknownEvent140a2a590* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a2a590

// @f4 0x140a2a9b0
// BSTGlobalEvent::EventSource<HUDModeEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a2a9c0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDModeEvent >* g_145a60e70;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDModeEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a60e70) {
        g_145a60e70->~EventSource();
        g_145a60e70 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a2a9c0

// @f4 0x140a2a9f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a2aa00 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class DirectionalHitIndicatorResultEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent > >* g_145a60e78;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a60e78) {
        g_145a60e78->~EventSource();
        g_145a60e78 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a2aa00

// @f4 0x140a2aa30
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a2aa40 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class DirectionalHitIndicatorResultEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent >* g_145a60e80;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a60e80) {
        g_145a60e80->~EventSource();
        g_145a60e80 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a2aa40

// @f4 0x140a2aae0
// BSTValueEventSource<DirectionalHitIndicatorResultEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a2aaf0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a2aaf0

// @f4 0x140a2ac30
// BSTEventSource<HUDModeEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a2ac40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a2ac40

// @f4 0x140a2ade0
// BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a2adf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a2adf0

// @f4 0x140a2af90
// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a2afa0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a2afa0

// @f4 0x140a2aff0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a2b000 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a2b000

// @f4 0x140a2b050
// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a2b060 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a2b060

// @f4 0x140a2b0b0
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140a2b0c0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x18-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x18);
}
}   // namespace f4m_140a2b0c0

// @f4 0x140a2b0f0
// BSTArray<HUDDirectionalHitIndicatorData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140a2b100 {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool HUDDirectionalHitIndicatorDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(HUDDirectionalHitIndicatorData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(HUDDirectionalHitIndicatorData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140a2b100

// @f4 0x140a2b190
// BSTOptional<HUDDirectionalHitIndicatorDataArray>::SetValue   bstoptional.h:242
namespace f4m_140a2b1a0 {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct ExchangedOptional {
    char value[0x18];  // 00
    bool present;      // 18
};

void BSTArray_CopyTo(void* target, ExchangedOptional* optional);  // copies the held value out
void BSTArray_ctor_5(ExchangedOptional* optional, void* source);  // constructs the value from the source

// src: reasoned name (one instance of a template). When a value is held, copies it out to the target; otherwise
// constructs it from the target and marks it held.
void BSTOptional_SetValue(ExchangedOptional* optional, void* other)
{
    if (optional->present) {
        BSTArray_CopyTo(other, optional);
    } else {
        BSTArray_ctor_5(optional, other);
        optional->present = true;
    }
}
}   // namespace f4m_140a2b1a0

// @f4 0x140a2b260
// BSTValueEventSource<DirectionalHitIndicatorResultEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a2b270 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x28.
struct LockedValueOwner28 {
    void* vtable;          // 00
    char value[0x20];      // 08
    BSSpinLock lock;       // 28
};

bool BSTOptional_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_BroadcastEvent(LockedValueOwner28* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValueOwner28* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace f4m_140a2b270

// @f4 0x140a2b2f0
// BSTEventSource<HUDModeEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a2b300 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a2b300

// @f4 0x140a2b490
// BSTEventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a2b4a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a2b4a0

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

// @f4 0x142a79930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a79940 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a79940

// @f4 0x142a79950
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a79960 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a79960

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
