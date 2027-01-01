#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"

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

// @f4 0x142bc7f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7f50
