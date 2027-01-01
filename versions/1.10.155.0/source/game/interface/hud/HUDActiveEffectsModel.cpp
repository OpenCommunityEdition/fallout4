#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x140a09c60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a09c70 {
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
}   // namespace f4m_140a09c70

// @f4 0x140a09cb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a09cc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a09cc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a09cc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a09cc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a09cc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a09cc0** item)
{
    EntryManager140a09cc0* manager = DAT_1458cd0a0;
    Entry140a09cc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a09cc0

// @f4 0x140a09d00
// nsHUDActiveEffects::GetDefaultSetting   hudactiveeffectsmodel.cpp:45
namespace f4m_140a09d10 {
// src: reasoned — constant 2
int nsHUDActiveEffects_GetDefaultSetting()
{
    return 2;
}
}   // namespace f4m_140a09d10

// @f4 0x140a09d10
// nsHUDActiveEffects::GetCurrentSetting   hudactiveeffectsmodel.cpp:57
namespace f4m_140a09d20 {
extern uint32_t DAT_14375c9d0;  // the stored level

// src: reasoned name. Returns the stored level, at most 2.
uint32_t nsHUDActiveEffects_GetCurrentSetting()
{
    uint32_t level = DAT_14375c9d0;
    uint32_t limit = 2;
    return level > limit ? limit : level;
}
}   // namespace f4m_140a09d20

// @f4 0x140a09d30
// nsHUDActiveEffects::UpdateSetting   hudactiveeffectsmodel.cpp:62
namespace f4m_140a09d40 {
extern uint32_t DAT_14375c9d0;  // the stored level

// src: reasoned name. Stores the level, at most 2.
void nsHUDActiveEffects_UpdateSetting(uint32_t level)
{
    uint32_t limit = 2;
    DAT_14375c9d0 = level > limit ? limit : level;
}
}   // namespace f4m_140a09d40

// @f4 0x140a09d50
// PlayerActiveEffectData::PlayerActiveEffectData   hudactiveeffectsmodel.cpp:117
namespace f4m_140a09d60 {
uint64_t nsPipboyStatsData_GetEffectIconID();
uint64_t nsHUDActiveEffects_CalculateIconColor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t PlayerActiveEffectData_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value3 == 0) {
        const uint64_t callResult1 = nsPipboyStatsData_GetEffectIconID();
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(callResult1);
        const uint64_t callResult2 = nsHUDActiveEffects_CalculateIconColor(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0xc) = static_cast<uint32_t>(callResult2);
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value3)->value);
    const uint64_t callResult1 = nsPipboyStatsData_GetEffectIconID();
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(callResult1);
    const uint64_t callResult2 = nsHUDActiveEffects_CalculateIconColor(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = static_cast<uint32_t>(callResult2);
    return arg1;
}
}   // namespace f4m_140a09d60

// @f4 0x140a09db0
// PlayerActiveEffectData::ShouldDisplayOnPipboy   hudactiveeffectsmodel.cpp:133
namespace f4m_140a09dc0 {
struct MagicItemData_140a09dc0
{
    char pad00[0x70];
    uint32_t flags;                   // 0x70
    char pad74[0xc8 - 0x74];
    float baseDuration;               // 0xc8
};

class EffectItem
{
public:
    char pad00[0x10];
    MagicItemData_140a09dc0* setting; // 0x10
    int GetDuration() const throw();
};

struct ActiveEffect_140a09dc0
{
    char pad00[0x50];
    EffectItem* pEffect;    // 0x50
};

struct SmartPtr_140a09dc0
{
    ActiveEffect_140a09dc0* ptr;
};

bool nsPipboyStatsData_ShouldDisplayEffect(const SmartPtr_140a09dc0& effect, float duration);

struct PlayerActiveEffectData
{
    SmartPtr_140a09dc0 spEffect;      // 0x00
    uint32_t eEffectID;               // 0x08
    uint32_t eColor;                  // 0x0c

    bool ShouldDisplayOnPipboy() const;
};

// src: PC_PDB_2019 0x140a09dc0
bool PlayerActiveEffectData::ShouldDisplayOnPipboy() const
{
    float duration = 0.0f;
    if (spEffect.ptr && spEffect.ptr->pEffect)
    {
        EffectItem* item = spEffect.ptr->pEffect;
        float base = (item->setting->flags & 0x600) == 0 ? item->setting->baseDuration : 0.0f;
        duration = (float)item->GetDuration() + base;
    }
    return nsPipboyStatsData_ShouldDisplayEffect(spEffect, duration);
}
}   // namespace f4m_140a09dc0

// @f4 0x140a09ec0
// PlayerActiveEffectData::GetFullDuration   hudactiveeffectsmodel.cpp:191
namespace f4m_140a09ed0 {
struct Base_140a09ed0
{
    char pad00[0x70];
    uint32_t flags;         // 0x70
    char pad74[0xc8 - 0x74];
    float value;            // 0xC8
};

struct Inner_140a09ed0
{
    char pad00[0x10];
    Base_140a09ed0* base;   // 0x10
};

struct Outer_140a09ed0
{
    char pad00[0x50];
    Inner_140a09ed0* inner; // 0x50
};

int EffectItem_GetDuration(Inner_140a09ed0* inner);

float PlayerActiveEffectData_GetFullDuration(Outer_140a09ed0** self)
{
    float result = 0.0f;
    Outer_140a09ed0* outer = *self;
    if (outer) {
        Inner_140a09ed0* inner = outer->inner;
        if (inner) {
            if (!(inner->base->flags & 0x600))
                result = inner->base->value;
            return (float)EffectItem_GetDuration(inner) + result;
        }
    }
    return result;
}
}   // namespace f4m_140a09ed0

// @f4 0x140a09f50
// PlayerActiveEffectIcons::PlayerActiveEffectIcons   hudactiveeffectsmodel.cpp:224
namespace f4m_140a09f60 {
// src: reasoned name. A 0x20-byte plain record copied as a block.
struct Block20 {
    char bytes[0x20];

    Block20* PlayerActiveEffectIcons_ctor(const Block20* other);
};

// Copies the other record (one instance of a block-copy helper) and returns this.
Block20* Block20::PlayerActiveEffectIcons_ctor(const Block20* other)
{
    memcpy_s(this, 0x20, other, 0x20);
    return this;
}
}   // namespace f4m_140a09f60

// @f4 0x140a09f80
// PlayerActiveEffectIcons::operator=   hudactiveeffectsmodel.cpp:232
namespace f4m_140a09f90 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct AssignedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name (operator= on the 0x20-byte value). Copies the other value with memcpy_s unless it is this one;
// returns this one.
AssignedBlock20* PlayerActiveEffectIcons_op_assign(AssignedBlock20* value, const AssignedBlock20* other)
{
    if (value != other) {
        memcpy_s(value, sizeof(AssignedBlock20), other, sizeof(AssignedBlock20));
    }
    return value;
}
}   // namespace f4m_140a09f90

// @f4 0x140a09fb0
// PlayerActiveEffectIcons::operator==   hudactiveeffectsmodel.cpp:244
namespace f4m_140a09fc0 {
// src: reasoned name. A 0x20-byte value compared whole.
struct ComparedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name (operator== on the 0x20-byte value). Whether both values hold the same bytes.
bool PlayerActiveEffectIcons_op_equals(const ComparedBlock20* first, const ComparedBlock20* second)
{
    return memcmp(first, second, sizeof(ComparedBlock20)) == 0;
}
}   // namespace f4m_140a09fc0

// @f4 0x140a0a130
// PlayerActiveEffectIcons::HasIcons   hudactiveeffectsmodel.cpp:304
namespace f4m_140a0a140 {
// src: reasoned name. The fields this function touches.
struct Record_140a0a140 {
    uint64_t word0;  // 0
    uint64_t word1;  // 8
    uint64_t word2;  // 10
    uint64_t word3;  // 18
};

// src: reasoned name. Whether any of the four words has a bit set.
bool PlayerActiveEffectIcons_HasIcons(const Record_140a0a140* record)
{
    return (record->word3 | record->word2 | record->word1 | record->word0) != 0;
}
}   // namespace f4m_140a0a140

// @f4 0x140a0a150
// PlayerActiveEffectIcons::GetMergedField   hudactiveeffectsmodel.cpp:292
namespace f4m_140a0a160 {
// src: reasoned name. The fields this function touches.
struct Record_140a0a160 {
    uint64_t word0;  // 0
    uint64_t word1;  // 8
    uint64_t word2;  // 10
    uint64_t word3;  // 18
};

// src: reasoned name. Returns the four words or-ed together.
uint64_t PlayerActiveEffectIcons_GetMergedField(const Record_140a0a160* record)
{
    return record->word3 | record->word2 | record->word1 | record->word0;
}
}   // namespace f4m_140a0a160

// @f4 0x140a0a170
// HUDActiveEffectsModel::HUDActiveEffectsModel   hudactiveeffectsmodel.cpp:313
namespace f4m_140a0a180 {
struct EndLoadGameEvent;
namespace PlayerActiveEffectChanged { struct Event; }

template <class Event>
class BSTEventSink {
public:
    virtual void ProcessEvent();
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

struct BSTGlobalEvent {
    template <class Event>
    struct EventSource {
        EventSource(void* owner) throw();
        char pad[0x10];
        BSTEventSource<Event> source;
    };
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct LockZero : BSSpinLock { LockZero() throw() { owningThread = 0; lockCount = 0; } };
struct SmallHead { uint32_t capacity; uint32_t pad; SmallHead() throw() : capacity(0x80000000) {} };
struct EventSource_140a0b9e0 { char pad[0x400]; };
void BSTValueEventSource_ctor(void*) throw();

namespace nsUIDebug { struct UIDebugLogger_NoOp {}; }

struct PlayerActiveEffectChangedUnreg;

extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* DAT_145a60490;
extern char DAT_145a604a0[];

void BSTArrayBase_ctor(void*) throw();
void PlayerActiveEffectChanged_RegisterSink(void*) throw();

class HUDActiveEffectsModel
    : public BSTEventSink<PlayerActiveEffectChanged::Event>,
      public BSTEventSink<EndLoadGameEvent>,
      public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDActiveEffectsModel() throw();
private:
    void PopulateActiveEffects() throw();
public:

    SmallHead head;
    void* effectsData;
    char effectsBuffer[0x3f8];
    BSTArrayBase_FUN_141b10d00 effectsSize;
    uint32_t sizePad;
    LockZero lock;
    EventSource_140a0b9e0 icons;
};

// src: PC_PDB_2019 0x140a0a180
HUDActiveEffectsModel::HUDActiveEffectsModel() throw()
{
    BSTValueEventSource_ctor(&icons);
    PlayerActiveEffectChanged_RegisterSink(this);
    if (!DAT_145a60490)
        DAT_145a60490 = new (DAT_145a604a0) BSTGlobalEvent::EventSource<EndLoadGameEvent>(DAT_1458cec18 + 0x10);
    DAT_145a60490->source.RegisterSink(this);
    PopulateActiveEffects();
}
}   // namespace f4m_140a0a180

// @f4 0x140a0a230
// HUDActiveEffectsModel::~HUDActiveEffectsModel   hudactiveeffectsmodel.cpp:321
namespace f4m_140a0a240 {
uint64_t PlayerActiveEffectChanged_UnregisterSink(uint64_t);
uint64_t BSTValueEventSource_dtor(uint64_t);
uint64_t BSTArray_dtor(uint64_t);
uint64_t BSTEventSource_UnregisterSink(uint64_t, uint64_t);

extern unsigned char DAT_142d13c28[];
extern unsigned char DAT_142d13c40[];
extern uint64_t DAT_145a60490;
extern unsigned char DAT_142d13be0[];
extern unsigned char DAT_142d13bc8[];

uint64_t HUDActiveEffectsModel_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d13c28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d13c40);
    const uint64_t value3 = DAT_145a60490;
    if (value3 == 0) {
        const uint64_t callResult1 = PlayerActiveEffectChanged_UnregisterSink(arg1);
        const uint64_t callResult2 = BSTValueEventSource_dtor(arg1 + 0x428);
        const uint64_t callResult3 = BSTArray_dtor(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d13be0);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d13bc8);
        return reinterpret_cast<uintptr_t>(DAT_142d13bc8);
    }
    const uint64_t callResult1 = BSTEventSource_UnregisterSink((value3 + 16), arg1 + 0x8);
    const uint64_t callResult2 = PlayerActiveEffectChanged_UnregisterSink(arg1);
    const uint64_t callResult3 = BSTValueEventSource_dtor(arg1 + 0x428);
    BSTArray_dtor(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d13be0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d13bc8);
    return reinterpret_cast<uintptr_t>(DAT_142d13bc8);
}
}   // namespace f4m_140a0a240

// @f4 0x140a0a540
// HUDActiveEffectsModel::ProcessEvent   hudactiveeffectsmodel.cpp:371
namespace f4m_140a0a550 {
class EffectSetting {
public:
    char formData[0x70];
    unsigned flags;
    char effectData[0x54];
    float taperDuration;
    float GetTaperDuration() const { return !(flags & 0x600) ? taperDuration : 0.0f; }
};
class EffectItem {
public:
    char data[16];
    EffectSetting* pEffectSetting;
    int GetDuration() const throw();
};
class ActiveEffect {
public:
    virtual ~ActiveEffect() throw();
    void DeleteThis() throw() { delete this; }
    long refCount;
    char activeEffectData[0x40];
    EffectItem* pEffect;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& rhs) throw() : ptr(rhs.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    T* get() const { return ptr; }
};

class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
namespace nsPipboyStatsData {
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect>& arspEffect) throw();
    bool ShouldStoreEffectData(const BSTSmartPointer<ActiveEffect>& arspEffect, PipboyInventoryData::ITEM_ICON_ID aeEffectID) throw();
    bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect>& arspEffect, float aDuration) throw();
}
namespace nsHUDActiveEffects {
    EffectIconColor CalculateIconColor(const BSTSmartPointer<ActiveEffect>& arspEffect) throw();
}

struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

struct PlayerActiveEffectChanged {
    struct Event {
        BSTSmartPointer<ActiveEffect> spEffect;
        int eChangeType;
    };
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
template<class T> class BSTEventSource;
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};
struct EndLoadGameEvent;

static inline float GetTotalDuration(const BSTSmartPointer<ActiveEffect>& arspEffect) {
    float fDuration = 0.0f;
    if (arspEffect.get() && arspEffect.get()->pEffect) {
        EffectItem* item = arspEffect.get()->pEffect;
        float taper = item->pEffectSetting->GetTaperDuration();
        fDuration = item->GetDuration() + taper;
    }
    return fDuration;
}

class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>* __formal);
private:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData) throw();
    void AddActiveEffect(const PlayerActiveEffectData& arEffectData) throw();
};

// src: PC_PDB_2019 0x140a0a550
BSEventNotifyControl HUDActiveEffectsModel::ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    PlayerActiveEffectData effectData = { arEvent.spEffect, nsPipboyStatsData::GetEffectIconID(effectData.spEffect), nsHUDActiveEffects::CalculateIconColor(arEvent.spEffect) };
    if (nsPipboyStatsData::ShouldStoreEffectData(effectData.spEffect, effectData.eEffectID)) {
        switch (arEvent.eChangeType) {
        case 0:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                AddActiveEffect(effectData);
            break;
        case 1:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                RemoveActiveEffect(effectData);
            break;
        case 2:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                AddActiveEffect(effectData);
            else
                RemoveActiveEffect(effectData);
            break;
        }
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a0a550

// @f4 0x140a0a710
// HUDActiveEffectsModel::ProcessEvent   hudactiveeffectsmodel.cpp:416
namespace f4m_140a0a720 {
// HUDActiveEffectsModel_ProcessEvent: 20 bytes.
// Adjustor forwarder on HUDActiveEffectsModel (src: RTTI): the incoming
// pointer addresses a subobject 8 bytes into the object, so it is stepped
// back to the object start before the call. Always returns 0.

struct HUDActiveEffectsModel;

void HUDActiveEffectsModel_PopulateActiveEffects(HUDActiveEffectsModel* object);

int HUDActiveEffectsModel_ProcessEvent(HUDActiveEffectsModel* object)
{
    HUDActiveEffectsModel_PopulateActiveEffects(reinterpret_cast<HUDActiveEffectsModel*>(reinterpret_cast<char*>(object) - 8));
    return 0;
}
}   // namespace f4m_140a0a720

// @f4 0x140a0a7d0
// HUDActiveEffectsModel::AddActiveEffect   hudactiveeffectsmodel.cpp:447
namespace f4m_140a0a7e0 {
struct EntryKey;

struct KeyedEntry
{
    EntryKey* key;
    void* value;
};

struct EntryList
{
    uint32_t capacityAndStorage;
    union
    {
        KeyedEntry inlineEntries[64];
        KeyedEntry* heapEntries;
    };
    uint32_t count;

    __forceinline const KeyedEntry* Entries() const
    {
        return (capacityAndStorage & 0x80000000u) ? inlineEntries : heapEntries;
    }

    __forceinline int32_t Find(EntryKey* const& key) const
    {
        const uint32_t size = count;
        int32_t found = -1;
        uint32_t index = 0;
        if (size)
        {
            do
            {
                if (found != -1)
                {
                    break;
                }
                const KeyedEntry* entry = &Entries()[index];
                if (entry->key == key)
                {
                    found = index;
                }
                ++index;
            }
            while (index < size);
        }
        return found;
    }
};

struct EntryLock
{
    uint32_t ownerThread;
    long depth;
};

void BSSpinLock_Lock(EntryLock* lock, uint32_t spinCount);
void BSTArray_Add(EntryList* entries, EntryKey* const& key);

struct EntryLockScope
{
    EntryLock* lock;

    void Enter(EntryLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->ownerThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct EntryRegistry
{
    void* dispatch;
    void* allocator;
    EntryList entries;
    EntryLock lock;
};

void HUDActiveEffectsModel_AddActiveEffect(EntryRegistry* registry, EntryKey* const& key)
{
    EntryLockScope scope;
    scope.Enter(&registry->lock);
    if (registry->entries.Find(key) == -1)
    {
        BSTArray_Add(&registry->entries, key);
    }
    scope.Leave();
}
}   // namespace f4m_140a0a7e0

// @f4 0x140a0a970
// nsHUDActiveEffects::CalculateIconColor   hudactiveeffectsmodel.cpp:67
namespace f4m_140a0a980 {
class BGSKeyword;
extern BGSKeyword* DAT_1459dca60;
extern BGSKeyword* DAT_1459dca98;
extern BGSKeyword* DAT_1459dcad0;

class BGSKeywordForm
{
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* a_keyword, const void* a_data) const;
};

class TESForm
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual int32_t GetMagicType() const;
    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;
};

class MagicItemForm : public TESForm
{
public:
    uint8_t unk20[0x80 - 0x20];
    BGSKeywordForm keywords;
};

class ActiveEffect
{
public:
    uint8_t unk00[0x48];
    TESForm* source;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
};

enum EffectIconColor
{
    kNone = 0,
    kColor1 = 1,
    kColor2 = 2,
    kColor3 = 3
};

namespace nsHUDActiveEffects
{
EffectIconColor CalculateIconColor(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const& arspEffect)
{
    EffectIconColor color = kNone;
    TESForm* source = arspEffect.pPtr->source;
    if (source && source->formType == 0x30)
    {
        BGSKeywordForm& keywords = static_cast<MagicItemForm*>(source)->keywords;
        if (keywords.HasKeyword(DAT_1459dca60, 0))
            color = kColor3;
        else if (keywords.HasKeyword(DAT_1459dca98, 0))
            color = kColor2;
        else if (keywords.HasKeyword(DAT_1459dcad0, 0))
            color = kColor1;
    }
    else if (arspEffect->source && arspEffect->source->GetMagicType() == 10)
    {
        color = kColor3;
    }
    return color;
}
}
}   // namespace f4m_140a0a980

// @f4 0x140a0acf0
// <lambda_26ed5e408957e56615c695a584a226bc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0ad00 {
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
bool lambda_26ed5e40_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0ad00

// @f4 0x140a0ad70
// <lambda_039f23f9c2fa158804eb3b9612631d8c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0ad80 {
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
bool lambda_039f23f9_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0ad80

// @f4 0x140a0adf0
// <lambda_279b925a6f5d7adcdaab57407bbeafca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0ae00 {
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
bool lambda_279b925a_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0ae00

// @f4 0x140a0ae80
// <lambda_48849f2e96c53ad2716ca56b5c3badea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0ae90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_48849f2e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a0ae90

// @f4 0x140a0aed0
// <lambda_48849f2e96c53ad2716ca56b5c3badea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0aee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_48849f2e(ManagedObject* const& object)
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
}   // namespace f4m_140a0aee0

// @f4 0x140a0af50
// <lambda_8b6391631e2cfb40dd205c4f3299a82d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0af60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8b639163_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a0af60

// @f4 0x140a0af70
// <lambda_8b6391631e2cfb40dd205c4f3299a82d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0af80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_8b639163(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a0af80

// @f4 0x140a0afa0
// <lambda_a9fd39b001d4a64714f33bec40eb25a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0afb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a9fd39b0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a0afb0

// @f4 0x140a0aff0
// <lambda_a9fd39b001d4a64714f33bec40eb25a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0b000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a9fd39b0(ManagedObject* const& object)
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
}   // namespace f4m_140a0b000

// @f4 0x140a0b2b0
// Find<BSTEventSink<EndLoadGameEvent> *,ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *,BSTEventSink<EndLoadGameEvent> *>,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:197
namespace f4m_140a0b2c0 {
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
}   // namespace f4m_140a0b2c0

// @f4 0x140a0b300
// Find<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:220
namespace f4m_140a0b310 {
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
}   // namespace f4m_140a0b310

// @f4 0x140a0b350
// Find<PlayerActiveEffectData,ArrayEqualFunctor<PlayerActiveEffectData,PlayerActiveEffectData>,BSTSmallArrayHeapAllocator<1024>,PlayerActiveEffectData>   bstarrayalg.h:197
namespace f4m_140a0b360 {
class ActiveEffect;
struct PlayerActiveEffectData {
    ActiveEffect* effect;
    unsigned char remainingData[8];

    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator> class BSTArray;
template<class T, unsigned N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const {
        const void* items = this->capacityAndFlags & 0x80000000u ? this->local : this->heap;
        return static_cast<const T*>(items)[i];
    }
};
template<class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x140a0b360
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >&,
                       const PlayerActiveEffectData&, unsigned, const ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>&);
}   // namespace f4m_140a0b360

// @f4 0x140a0b3b0
// Find<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024>,PlayerActiveEffectData>   bstarrayalg.h:220
namespace f4m_140a0b3c0 {
struct ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;

// BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>.  src: CommonLibF4
template <class T, class T_R>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// PlayerActiveEffectData: one entry of the HUD's list of the player's active
// magic effects - the effect, its pip-boy icon and its icon colour.  src: PDB 1.10.155
struct PlayerActiveEffectData
{
	BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
	unsigned int eEffectID; // PipboyInventoryData::ITEM_ICON_ID
	unsigned int eColor;    // EffectIconColor
};

// The buffer of a BSTSmallArrayHeapAllocator: the heap block, or the start of
// the inline storage.  src: PDB 1.10.155
union Buffer_t
{
	PlayerActiveEffectData* pExternal;
	PlayerActiveEffectData InternalA[64];
};

// BSTSmallArrayHeapAllocatorCore.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
	unsigned int uiAllocSize : 31;
	unsigned int uiUsingInternalBuffer : 1;
	Buffer_t Buffer;
};

// BSTSmallArrayHeapAllocator<N>: the core, or the raw inline storage area
// (the element array proper plus the buffer pointer that overlaps it).  src: PDB 1.10.155
template <unsigned int N>
struct BSTSmallArrayHeapAllocator
{
	union ExtendedBuffer_t
	{
		BSTSmallArrayHeapAllocatorCore Core;
		unsigned char BufferSpaceExtension[N + 8];
	};
	ExtendedBuffer_t ExtendedBuffer;
};

// BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>.  src: PDB 1.10.155
struct PlayerActiveEffectArray : BSTSmallArrayHeapAllocator<1024>, BSTArrayBase
{
};

// Find<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>, PlayerActiveEffectData>:
// the index of the entry whose effect is arValue's, or -1.  src: PDB 1.10.155
unsigned int Find_3(const PlayerActiveEffectArray* arArray, const PlayerActiveEffectData* arValue)
{
	unsigned int iSize = arArray->size;
	unsigned int result = 0xFFFFFFFF;
	unsigned int i = 0;
	if (iSize != 0) {
		do {
			if (result != 0xFFFFFFFF)
				break;
			const PlayerActiveEffectData* pBuffer =
				arArray->ExtendedBuffer.Core.uiUsingInternalBuffer != 0
					? arArray->ExtendedBuffer.Core.Buffer.InternalA
					: arArray->ExtendedBuffer.Core.Buffer.pExternal;
			if (pBuffer[i].spEffect.pPtr == arValue->spEffect.pPtr)
				result = i;
			++i;
		} while (i < iSize);
	}
	return result;
}
}   // namespace f4m_140a0b3c0

// @f4 0x140a0b410
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_7136aa7daa797b028adedcd7ff014b98> >   bstarray.h:676
namespace f4m_140a0b420 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_7136aa7d_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_7136aa7d_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140a0b420

// @f4 0x140a0b480
// ActiveEffectList::ForEach<<lambda_7136aa7daa797b028adedcd7ff014b98> >   magictarget.h:62
namespace f4m_140a0b490 {
class TESObjectREFR;

void BSTArray_ForEach(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach()
{
    unk18++;
    BSTArray_ForEach(this);
    unk18--;
}
}   // namespace f4m_140a0b490

// @f4 0x140a0b4a0
// MagicTarget::ForEachActiveEffect<<lambda_7136aa7daa797b028adedcd7ff014b98> >   magictarget.h:258
namespace f4m_140a0b4b0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140a0b4b0

// @f4 0x140a0b500
// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a0b510 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a604a0;   // the static object
extern LazyResult* DAT_145a60490;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60490) {
        DAT_145a60490 = BSTGlobalEvent_EventSource_ctor(&DAT_145a604a0, argument);
    }
}
}   // namespace f4m_140a0b510

// @f4 0x140a0b530
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent> > > >::InitSDM<BSTGlobalEvent::KillSDMEventSo   bstsingleton.h:111
namespace f4m_140a0b540 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a604a0;   // the static object
extern LazyResult* DAT_145a60490;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60490) {
        DAT_145a60490 = BSTGlobalEvent_EventSource_ctor(&DAT_145a604a0, argument);
    }
}
}   // namespace f4m_140a0b540

// @f4 0x140a0b560
// IsInArray<BSTEventSink<EndLoadGameEvent> *,ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *,BSTEventSink<EndLoadGameEvent> *>,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:305
namespace f4m_140a0b570 {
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
}   // namespace f4m_140a0b570

// @f4 0x140a0b5c0
// IsInArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:310
namespace f4m_140a0b5d0 {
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
}   // namespace f4m_140a0b5d0

// @f4 0x140a0b620
// BSTGlobalEvent::Notify<PlayerActiveEffectIconsEvent>   bstglobalevent.h:86
namespace f4m_140a0b630 {
// 0x140a0b630: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60368;
extern "C" char DAT_145a603e0;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);
extern "C" void BSTEventSource_Notify(void*, void*);

void BSTGlobalEvent_Notify(void* self) {
    void* p = DAT_145a60368;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a603e0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60368 = p;
    }
    BSTEventSource_Notify((char*)p + 0x10, self);
}
}   // namespace f4m_140a0b630

// @f4 0x140a0b750
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a0b760 {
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
}   // namespace f4m_140a0b760

// @f4 0x140a0b770
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:43
namespace f4m_140a0b780 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140a0b780

// @f4 0x140a0b830
// BSTEventSource<EndLoadGameEvent>::BSTEventSource<EndLoadGameEvent>   bstevent.h:126
namespace f4m_140a0b840 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A0B840 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A0B840();
};

// Starts unlocked with empty lists.
LockedLists140A0B840::LockedLists140A0B840() : flag(false)
{
}
}   // namespace f4m_140a0b840

// @f4 0x140a0b8a0
// BSTOptional<PlayerActiveEffectIcons>::BSTOptional<PlayerActiveEffectIcons>   bstoptional.h:155
namespace f4m_140a0b8b0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct CopiedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    CopiedBlock20 value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* BSTOptional_ctor(OptionalBlock20* optional, const CopiedBlock20* value)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(CopiedBlock20), value, sizeof(CopiedBlock20));
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a0b8b0

// @f4 0x140a0b940
// BSTSmallArray<PlayerActiveEffectData,64>::BSTSmallArray<PlayerActiveEffectData,64>   bstsmallarray.inl:129
namespace f4m_140a0b950 {
// Small-buffer allocator: 0x400 bytes stored inline while the top bit of the capacity is set.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heap;
        uint64_t local[0x80];
    };

    void Construct() { capacity = 0x80000000; }
};

void BSTArrayBase_ctor(BSTArrayBase* array);

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;

    SmallArray* BSTSmallArray_ctor();
};

SmallArray* SmallArray::BSTSmallArray_ctor() {
    allocator.Construct();
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace f4m_140a0b950

// @f4 0x140a0b990
// BSTValueEvent<PlayerActiveEffectIcons>::BSTValueEvent<PlayerActiveEffectIcons>   bstvalueevent.h:133
namespace f4m_140a0b9a0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct CopiedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    CopiedBlock20 value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* BSTValueEvent_ctor(OptionalBlock20* optional, const CopiedBlock20* value)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(CopiedBlock20), value, sizeof(CopiedBlock20));
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a0b9a0

// @f4 0x140a0b9d0
// BSTValueEventSource<PlayerActiveEffectIconsEvent>::BSTValueEventSource<PlayerActiveEffectIconsEvent>   bstvalueevent.h:323
namespace f4m_140a0b9e0 {
extern "C" void* DAT_142d13c10[];
extern "C" uint8_t* DAT_145a60360;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a60370[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_3(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140a0b9e0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a0b9e0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a0b9e0 {
    uint8_t pad00[0x20];
    uint8_t flag;
    PadBase_140a0b9e0() { flag = 0; }
};

struct EventSink_140a0b9e0 {
    void* vtbl;
    EventSink_140a0b9e0() { vtbl = DAT_142d13c10; }
};

struct EventSource_140a0b9e0 : EventSink_140a0b9e0, PadBase_140a0b9e0 {
    uint8_t pad_mid[0x7];
    LockFields_140a0b9e0 lock;
    EventSource_140a0b9e0();
};

// Constructs the 7_BSTValueEventSource_UPlayerActiveEffectIconsEv value event source and registers it with its manager.
// src: reasoned name
EventSource_140a0b9e0::EventSource_140a0b9e0()
{
    if (!DAT_145a60360) {
        DAT_145a60360 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a60370, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink(DAT_145a60360 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a0b9e0

// @f4 0x140a0bb20
// PlayerActiveEffectIconsEvent::PlayerActiveEffectIconsEvent   hudactiveeffectsmodel.h:107
namespace f4m_140a0bb30 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct CopiedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    CopiedBlock20 value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* PlayerActiveEffectIconsEvent_ctor(OptionalBlock20* optional, const CopiedBlock20* value)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(CopiedBlock20), value, sizeof(CopiedBlock20));
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a0bb30

// @f4 0x140a0bb60
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a0bb70 {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkEndLoadGameEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a0bb70

// @f4 0x140a0bba0
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::~BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >   bstarray.inl:155
namespace f4m_140a0bbb0 {
// src: PC_PDB_2019 0x140a0bbb0
// BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::~BSTArray()
// (Game/Interface/HUD/HUDActiveEffectsModel.cpp): destroys the entries, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// The effect object an entry holds (reduced: reference count at +8).
class ActiveEffect140a0bbb0
{
public:
    virtual ~ActiveEffect140a0bbb0();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerActiveEffectData, reduced)
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect140a0bbb0, BSTSmartPointerIntrusiveRefCount> spEffect;   // 00
    uint32_t uiFlags;                                                                    // 08
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace f4m_140a0bbb0

// @f4 0x140a0bca0
// BSTEventSource<EndLoadGameEvent>::~BSTEventSource<EndLoadGameEvent>
namespace f4m_140a0bcb0 {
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
}   // namespace f4m_140a0bcb0

// @f4 0x140a0bdb0
// BSTValueEventSource<PlayerActiveEffectIconsEvent>::~BSTValueEventSource<PlayerActiveEffectIconsEvent>   bstvalueevent.h:343
namespace f4m_140a0bdc0 {
extern "C" void* DAT_142d13c10[];
extern "C" void* DAT_142d13bf8[];
extern "C" uint8_t* DAT_145a60360;
extern "C" void BSTEventSource_UnregisterSink_2(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_140a0bdc0 {
    BSSpinLock* lock;
    AutoSpinLock_140a0bdc0(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140a0bdc0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140a0bdc0 {
    uint8_t val;
    ~FlagWrap_140a0bdc0() {
        if (val) val = 0;
    }
};

struct EventSink_140a0bdc0 {
    void* vtbl;
    ~EventSink_140a0bdc0() {
        vtbl = DAT_142d13bf8;
    }
};

struct EventSource_140a0bdc0 : EventSink_140a0bdc0 {
    uint8_t pad08[0x20];
    FlagWrap_140a0bdc0 flag28;
    uint8_t padMid[0x7];
    BSSpinLock lock;

    ~EventSource_140a0bdc0();
};

// Unregisters and clears the UPlayerActiveEffectIconsEvent value event source under spin-lock.
// src: reasoned name
EventSource_140a0bdc0::~EventSource_140a0bdc0()
{
    vtbl = DAT_142d13c10;
    if (DAT_145a60360) {
        BSTEventSource_UnregisterSink_2(DAT_145a60360 + 0x10, this);
    }
    {
        AutoSpinLock_140a0bdc0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_140a0bdc0

// @f4 0x140a0be40
// BSTGlobalEvent::EventSource<EndLoadGameEvent>::~EventSource<EndLoadGameEvent>
namespace f4m_140a0be50 {
struct RegisteredObject140a0be50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60490;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a0be50* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60490 = nullptr;
}
}   // namespace f4m_140a0be50

// @f4 0x140a0bf80
// BSTEventSink<EndLoadGameEvent>::`scalar deleting destructor'
namespace f4m_140a0bf90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct EndLoadGameEvent;

// src: RTTI (BSTEventSink<EndLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<EndLoadGameEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a0bf90

// @f4 0x140a0bfd0
// BSTEventSink<PlayerActiveEffectChanged::Event>::`scalar deleting destructor'
namespace f4m_140a0bfe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d13bc8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d13bc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a0bfe0

// @f4 0x140a0c020
// BSTEventSink<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::`scalar deleting destructor'
namespace f4m_140a0c030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d13bf8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142d13bf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a0c030

// @f4 0x140a0c070
// BSTValueEventSource<PlayerActiveEffectIconsEvent>::`scalar deleting destructor'
namespace f4m_140a0c080 {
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
}   // namespace f4m_140a0c080

// @f4 0x140a0c0d0
// BSTGlobalEvent::EventSource<EndLoadGameEvent>::`scalar deleting destructor'
namespace f4m_140a0c0e0 {
extern void* DAT_145a60490;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfEndLoadGameEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfEndLoadGameEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60490 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a0c0e0

// @f4 0x140a0c140
// HUDActiveEffectsModel::`scalar deleting destructor'
namespace f4m_140a0c150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDActiveEffectsModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActiveEffectsModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDActiveEffectsModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a0c150

// @f4 0x140a0c1a0
// PlayerActiveEffectData::`scalar deleting destructor'
namespace f4m_140a0c1b0 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* PlayerActiveEffectData_scalar_deleting_destructor(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a0c1b0

// @f4 0x140a0c220
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a0c230 {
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
}   // namespace f4m_140a0c230

// @f4 0x140a0c280
// BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140a0c290 {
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
uint32_t BSTArray_Add_3(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_140a0c290

// @f4 0x140a0c2e0
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::Add   bstarray.inl:584
namespace f4m_140a0c2f0 {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndMode;
    union
    {
        void* heap;
        uint64_t inlineStorage[InlineBytes / sizeof(uint64_t)];
    };

    void* Data()
    {
        if (capacityAndMode & 0x80000000u)
            return inlineStorage;
        return heap;
    }
};

struct RefCountedValue
{
    void* dispatch;
    long references;
};

struct SharedValue
{
    RefCountedValue* value;

    SharedValue(const SharedValue& other) : value(other.value)
    {
        if (other.value)
            _InterlockedIncrement(&other.value->references);
    }
};

struct Entry
{
    SharedValue value;
    uint32_t firstIndex;
    uint32_t secondIndex;
};

struct EntryArray
{
    BSTSmallArrayHeapAllocator<1024> storage;
    BSTArrayBase count;

    uint32_t BSTArray_Add(const Entry& entry);
};

uint32_t EntryArray::BSTArray_Add(const Entry& entry)
{
    const uint32_t capacity = storage.capacityAndMode & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > allocator(&storage);
    const uint32_t index = count.AddUninitialized(allocator, capacity, sizeof(Entry));
    if (index != uint32_t(-1))
        new (static_cast<Entry*>(storage.Data()) + index) Entry(entry);
    return index;
}
}   // namespace f4m_140a0c2f0

// @f4 0x140a0c380
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a0c390 {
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
}   // namespace f4m_140a0c390

// @f4 0x140a0c3c0
// BSTArray<ActiveEffectIcon,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a0c3d0 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a0c3d0

// @f4 0x140a0c400
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::AddUninitialized   bstarray.inl:731
namespace f4m_140a0c410 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x400 bytes inline (count after the inline space).
struct SmallArray400 : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(SmallArray400* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x10);
}
}   // namespace f4m_140a0c410

// @f4 0x140a0c440
// BSTValueEventSource<PlayerActiveEffectIconsEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a0c450 {
struct Payload_140a0c450 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Entry_140a0c450 {
    Entry_140a0c450() : valid(false) {}

    Payload_140a0c450 payload;
    bool valid;
};

struct Sink_140a0c450 {
    uint32_t unk00;
};

struct Manager_140a0c450 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Sink_140a0c450 sink;
};

struct Owner_140a0c450 {
    uint32_t unk00;
    uint32_t unk04;
    Payload_140a0c450 payload;
    bool enabled;
    uint8_t unk29;
    uint16_t unk2a;
    uint32_t unk2c;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
Manager_140a0c450* BSTGlobalEvent_EventSource_ctor_2(void* type, void* context);
void BSTEventSource_Notify(Sink_140a0c450* sink, Entry_140a0c450* entry);

extern char DAT_145a603e0;
extern uint8_t* DAT_1458cec18;
extern Manager_140a0c450* DAT_145a60368;

void BSTValueEventSource_BroadcastEvent(Owner_140a0c450* self)
{
    BSSpinLock* held = &self->lock;
    BSSpinLock_Lock(held, 0);

    if (self->enabled) {
        Entry_140a0c450 entry;
        memcpy_s(&entry.payload, sizeof(entry.payload), &self->payload, sizeof(self->payload));
        entry.valid = true;
        Manager_140a0c450* manager = DAT_145a60368;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a603e0, DAT_1458cec18 + 0x10);
            DAT_145a60368 = manager;
        }
        BSTEventSource_Notify(&manager->sink, &entry);
    } else {
        Entry_140a0c450 entry;
        Manager_140a0c450* manager = DAT_145a60368;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a603e0, DAT_1458cec18 + 0x10);
            DAT_145a60368 = manager;
        }
        BSTEventSource_Notify(&manager->sink, &entry);
    }

    if (held != 0) {
        uint32_t previous = held->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            held->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&held->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&held->lockCount);
        }
    }
}
}   // namespace f4m_140a0c450

// @f4 0x140a0c530
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a0c540 {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkEndLoadGameEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a0c540

// @f4 0x140a0c560
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::Clear   bstarray.inl:1188
namespace f4m_140a0c570 {
// src: PC_PDB_2019 0x140a0c570
// void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDActiveEffectsModel.cpp): destroys the entries and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// The effect object an entry holds (reduced: reference count at +8).
class ActiveEffect140a0c570
{
public:
    virtual ~ActiveEffect140a0c570();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerActiveEffectData, reduced)
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect140a0c570, BSTSmartPointerIntrusiveRefCount> spEffect;   // 00
    uint32_t uiFlags;                                                                    // 08
};

template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory);
}   // namespace f4m_140a0c570

// @f4 0x140a0c600
// BSTValueEventSource<PlayerActiveEffectIconsEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a0c610 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x20-byte held value, its flag at
// +0x28 and the lock at +0x30.
struct ValueSourceFieldsF28L30 {
    void* vtable;            // 00
    char value[0x20];        // 08
    bool present;            // 28
    char pad29[0x7];     // 29
    BSSpinLock lock;         // 30
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsF28L30* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue(ValueSourceFieldsF28L30* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a0c610

// @f4 0x140a0c680
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::DestructItems   bstarray.inl:1452
namespace f4m_140a0c690 {
struct RefCounted_140a0c690
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct SlotEntry_140a0c690
{
    RefCounted_140a0c690* object;
    uint64_t unk08;
};

struct SlotArrayHeader_140a0c690
{
    uint32_t flags;
    uint32_t unk04;
    SlotEntry_140a0c690* heapEntries;
};

static inline SlotEntry_140a0c690* GetSlotEntries_140a0c690(SlotArrayHeader_140a0c690* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry_140a0c690*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void BSTArray_DestructItems(SlotArrayHeader_140a0c690* header, uint32_t index, uint32_t count)
{
    SlotEntry_140a0c690* entry = GetSlotEntries_140a0c690(header) + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted_140a0c690* object = entry->object;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++entry;
    }
}
}   // namespace f4m_140a0c690

// @f4 0x140a0c6e0
// EffectItem::GetFullDuration   effectitem.h:134
namespace f4m_140a0c6f0 {
// src: reasoned name. The record: flags at +0x70 and a base value at +0xc8.
struct BaseValueRecord {
    char unk00[0x70];
    uint32_t flags;     // 70
    char unk74[0x54];
    float baseValue;    // C8
};

// src: reasoned name. An object with its record at +0x10.
struct RecordedObject {
    char unk00[0x10];
    BaseValueRecord* record;  // 10
};

int32_t EffectItem_GetDuration(RecordedObject* object);  // the whole-number part

// src: reasoned name. The whole-number part plus the record's base value (none when flags 0x600 are set).
float EffectItem_GetFullDuration(RecordedObject* object)
{
    BaseValueRecord* record = object->record;
    float base;
    if (!(record->flags & 0x600)) {
        base = record->baseValue;
    } else {
        base = 0.0f;
    }
    return (float)EffectItem_GetDuration(object) + base;
}
}   // namespace f4m_140a0c6f0

// @f4 0x140a0c750
// BSTOptional<PlayerActiveEffectIcons>::IsEqualValue   bstoptional.h:306
namespace f4m_140a0c760 {
// src: reasoned name. A 0x20-byte value that may be absent, its flag at +0x20.
struct OptionalCompared20 {
    char bytes[0x20];  // 00
    bool present;      // 20
};

// src: reasoned name. Whether the optional holds a value equal to the given one.
bool BSTOptional_IsEqualValue(const OptionalCompared20* optional, const void* value)
{
    if (optional->present && memcmp(optional, value, 0x20) == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a0c760

// @f4 0x140a0c780
// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a0c790 {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* g_145a60490;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSingleton::KillSDM()
{
    if (g_145a60490) {
        g_145a60490->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        g_145a60490 = nullptr;
    }
}
}   // namespace f4m_140a0c790

// @f4 0x140a0c7b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a0c7c0 {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* g_145a60490;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase::KillSDM()
{
    if (g_145a60490) {
        g_145a60490->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        g_145a60490 = nullptr;
    }
}
}   // namespace f4m_140a0c7c0

// @f4 0x140a0c7e0
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a0c7f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a0c7f0

// @f4 0x140a0c810
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::MoveItems   bstarray.inl:1478
namespace f4m_140a0c820 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x400 bytes inline (count after the inline space).
struct SmallArray400 : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x10-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems_2(SmallArray400* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x10);
}
}   // namespace f4m_140a0c820

// @f4 0x140a0c850
// BSTEventSource<PlayerActiveEffectIconsEvent>::Notify   bstevent.h:207
namespace f4m_140a0c860 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a0c860Functor {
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
        Unknown140a0c860Functor functor;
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

class UnknownEvent140a0c860;
class Unknown140a0c860;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a0c860 {
public:
    virtual ~UnknownSink140a0c860();
    virtual int ProcessEvent(const UnknownEvent140a0c860* event, Unknown140a0c860* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a0c860 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a0c860*> sinks;
    BSTArray<UnknownSink140a0c860*> pendingRegisters;
    BSTArray<UnknownSink140a0c860*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a0c860* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a0c860::BSTEventSource_Notify(const UnknownEvent140a0c860* event)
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
    uint32_t count = lock.lockCount;
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}
}   // namespace f4m_140a0c860

// @f4 0x140a0cbf0
// BSTGlobalEvent::EventSource<EndLoadGameEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a0cc00 {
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

struct EndLoadGameEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<EndLoadGameEvent >* g_145a60490;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<EndLoadGameEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a60490) {
        g_145a60490->~EventSource();
        g_145a60490 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a0cc00

// @f4 0x140a0ccb0
// BSTEventSource<EndLoadGameEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a0ccc0 {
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
}   // namespace f4m_140a0ccc0

// @f4 0x140a0ce60
// BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a0ce70 {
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
}   // namespace f4m_140a0ce70

// @f4 0x140a0d030
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::Remove   bstarray.inl:1040
namespace f4m_140a0d040 {
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[N];
    };
public:
    void* GetBuffer() { return local ? buffer : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    T* data() { return static_cast<T*>(this->GetBuffer()); }
    void DestructItems(unsigned start, unsigned count) {
        T* item = data() + start;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<>
// src: PC_PDB_2019 0x140a0d040
void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (data()) {
            DestructItems(0, size);
            size = 0;
        }
    } else {
        DestructItems(aiIndex, aiHowMany);
        unsigned moveCount = size - aiIndex - aiHowMany;
        MoveItems(data(), aiIndex, aiIndex + aiHowMany, moveCount, sizeof(PlayerActiveEffectData));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140a0d040

// @f4 0x140a0d160
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::RemoveAt   bstarray.inl:1076
namespace f4m_140a0d170 {
class ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* ptr; };
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void BSTArray_Remove(unsigned, unsigned);
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
typedef BSTArrayIterator<PlayerActiveEffectData> EffectIterator;

template<>
// src: PC_PDB_2019 0x140a0d170
EffectIterator EffectArray::RemoveAt(EffectIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    BSTArray_Remove(index, 1);
    return EffectIterator(*this, index);
}
}   // namespace f4m_140a0d170

// @f4 0x140a0d1f0
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a0d200 {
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
}   // namespace f4m_140a0d200

// @f4 0x140a0d250
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::RemoveFast   bstarray.inl:1121
namespace f4m_140a0d260 {
class ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* ptr; };
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void BSTArray_RemoveFast_2(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
typedef BSTArrayIterator<PlayerActiveEffectData> EffectIterator;

template<>
// src: PC_PDB_2019 0x140a0d260
EffectIterator EffectArray::RemoveFast(EffectIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    BSTArray_RemoveFast_2(index, 1);
    return EffectIterator(*this, index);
}
}   // namespace f4m_140a0d260

// @f4 0x140a0d2e0
// BSTArray<PlayerActiveEffectData,BSTSmallArrayHeapAllocator<1024> >::RemoveFast   bstarray.inl:1146
namespace f4m_140a0d2f0 {
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
    unsigned DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
template<>
// src: PC_PDB_2019 0x140a0d2f0
void EffectArray::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    PlayerActiveEffectData* item = static_cast<PlayerActiveEffectData*>(GetData()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~PlayerActiveEffectData();
            ++item;
        } while (--count);
    }
    const unsigned source = size - moved;
    MoveItems(GetData(), aiIndex, source, moved, sizeof(PlayerActiveEffectData));
    size -= aiHowMany;
}
}   // namespace f4m_140a0d2f0

// @f4 0x140a0d3d0
// BSTOptional<PlayerActiveEffectIcons>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_140a0d3e0 {
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs) {
        if (this != &rhs)
            memcpy_s(this, sizeof(*this), &rhs, sizeof(*this));
        return *this;
    }
    bool operator==(const PlayerActiveEffectIcons& rhs) const { return memcmp(this, &rhs, sizeof(*this)) == 0; }
    uint64_t uiIcons0, uiIcons1, uiIcons2, uiIcons3;
};
template <class T>
class BSTOptional {
public:
    bool operator==(const T& arValue) const { return bHasValue && value == arValue; }
    void SetValue(const T& arValue) {
        if (bHasValue)
            value = arValue;
        else {
            memcpy_s(&value, sizeof(T), &arValue, sizeof(T));
            bHasValue = true;
        }
    }
    bool SetValueIfDifferent(const T& arValue);
    T value;          // 00
    bool bHasValue;   // 20
};

// src: PC_PDB_2019 0x140a0d3e0
template <>
bool BSTOptional<PlayerActiveEffectIcons>::SetValueIfDifferent(const PlayerActiveEffectIcons& arValue) {
    bool bDifferent = !(*this == arValue);
    if (bDifferent)
        SetValue(arValue);
    return bDifferent;
}
}   // namespace f4m_140a0d3e0

// @f4 0x140a0d470
// BSTValueEventSource<PlayerActiveEffectIconsEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a0d480 {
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

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x30.
struct LockedValueOwner30 {
    void* vtable;          // 00
    char value[0x28];      // 08
    BSSpinLock lock;       // 30
};

bool BSTOptional_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_BroadcastEvent(LockedValueOwner30* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValueOwner30* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace f4m_140a0d480

// @f4 0x140a0d500
// BSTEventSource<EndLoadGameEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a0d510 {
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

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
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
}   // namespace f4m_140a0d510

// @f4 0x140a0d6a0
// BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a0d6b0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a0d6b0

// @f4 0x142a78050
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a78060 {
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
}   // namespace f4m_142a78060

// @f4 0x142a78080
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a78090 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a78090

// @f4 0x142a78090
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a780a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a780a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a780a0

// @f4 0x142a780e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a780f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a780f0

// @f4 0x142a780f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a78100 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a78100

// @f4 0x142a78100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a78110 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a78110

// @f4 0x142a78110
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a78120 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a78120

// @f4 0x142a78130
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a78140 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a78140

// @f4 0x142a78150
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a78160 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a78160

// @f4 0x142a78160
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a78170 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a78170

// @f4 0x142a78180
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a78190 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a78190

// @f4 0x142a781a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a781b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a781b0

// @f4 0x142a781c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a781d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a781d0

// @f4 0x142a781e0
// nsHUDActiveEffects::`dynamic initializer for 'uHUDActiveEffectWidget''   hudactiveeffectsmodel.cpp:49
namespace f4m_142a781f0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting nsHUDActiveEffects_uHUDActiveEffectWidget;   // INIPrefSetting "uHUDActiveEffectWidget:Interface"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void nsHUDActiveEffects_destroy_uHUDActiveEffectWidget();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "uHUDActiveEffectWidget:Interface": registers it with the INIPrefSettingCollection.
// src: STRING "uHUDActiveEffectWidget:Interface" (the key of the setting at nsHUDActiveEffects_uHUDActiveEffectWidget)
void InitINIPrefSetting_uHUDActiveEffectWidget_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&nsHUDActiveEffects_uHUDActiveEffectWidget);
    etMemContextS = uiSaved;
    atexit_f(nsHUDActiveEffects_destroy_uHUDActiveEffectWidget);
}
}   // namespace f4m_142a781f0

// @f4 0x142a78240
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a78250 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a60484;
extern float DAT_145a60488;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a60484 = fBS2HkScaleSC_f;
	DAT_145a60488 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a78250

// @f4 0x142a78270
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a78280 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a60474;
extern float DAT_145a60478;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a60474 = fHk2BSScaleSC;
	DAT_145a60478 = fHk2BSScaleSC;
}
}   // namespace f4m_142a78280

// @f4 0x142bc7ec0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7ed0 {
// Exit-time teardown of the global handle table: walks the 0x200000 entries from the last to the first and drops
// each entry's reference on its object; the last reference deletes the object.

class HandleRefObject142bc7ed0
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCountAndHandle;  // 08
};

struct HandleRefPtr142bc7ed0
{
	~HandleRefPtr142bc7ed0()
	{
		HandleRefObject142bc7ed0* released = object;
		if (released && (_InterlockedDecrement(&released->refCountAndHandle) & 0x3FF) == 0)
			released->DeleteThis();
	}

	HandleRefObject142bc7ed0* object;  // 00
};

struct HandleEntry142bc7ed0
{
	uint32_t handleBits;            // 00
	uint32_t unk04;                 // 04
	HandleRefPtr142bc7ed0 pointer;  // 08
};

extern HandleEntry142bc7ed0 BSPointerHandleManager_HandleEntries[0x200000];

void destroy_HandleEntries()
{
	HandleEntry142bc7ed0* entry = BSPointerHandleManager_HandleEntries + 0x200000;
	for (int32_t count = 0x1FFFFF; count >= 0; --count) {
		--entry;
		entry->~HandleEntry142bc7ed0();
	}
}
}   // namespace f4m_142bc7ed0

// @f4 0x142bc7f20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc7f30

// @f4 0x142bc7f30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc7f40

// @f4 0x142bc7f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7f50

// @f4 0x142bc7f50
// nsHUDActiveEffects::`dynamic atexit destructor for 'uHUDActiveEffectWidget''
namespace f4m_142bc7f60 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "uHUDActiveEffectWidget:Interface" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *nsHUDActiveEffects_uHUDActiveEffectWidget;

void SettingDestructor_uHUDActiveEffectWidget_Interface()
{
    nsHUDActiveEffects_uHUDActiveEffectWidget = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&nsHUDActiveEffects_uHUDActiveEffectWidget);

    Setting_dtor(&nsHUDActiveEffects_uHUDActiveEffectWidget);
}
}   // namespace f4m_142bc7f60
