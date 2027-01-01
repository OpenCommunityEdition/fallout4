#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "MemoryManager.h"

// @f4 0x140a03340
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a03350 {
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
}   // namespace f4m_140a03350

// @f4 0x140a03390
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a033a0 {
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
}   // namespace f4m_140a033a0

// @f4 0x140a03570
// HUDActionPointMeter::~HUDActionPointMeter   hudactionpointmeter.cpp:47
namespace f4m_140a03580 {
extern uint8_t DAT_142d13688[];
extern uint8_t DAT_142d136a0[];
extern uint8_t DAT_142d136b8[];
extern uint8_t DAT_142d136d8[];
extern uint8_t DAT_142d13760[];
extern uint8_t DAT_142d13778[];
extern uint64_t DAT_145a601b8;
extern uint64_t DAT_145a601c0;
extern void HUDMeterBase_dtor(uint64_t);
extern void BSTEventSource_UnregisterSink(uint64_t, uint64_t);
extern void BSTEventSource_UnregisterSink_2(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern void BSGFxShaderFXTarget_dtor(uint64_t);

void HUDActionPointMeter_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d136d8);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142d13760);
  argument1[0x81] = reinterpret_cast<uint64_t>(DAT_142d13778);
  if (DAT_145a601b8 != 0) {
    BSTEventSource_UnregisterSink((uint64_t)(DAT_145a601b8 + 0x10), (uint64_t)(argument1 + 0x81));
  }
  BSGFxShaderFXTarget_dtor((uint64_t)(argument1 + 0x85));
  argument1[0x82] = reinterpret_cast<uint64_t>(DAT_142d136b8);
  if (DAT_145a601c0 != 0) {
    BSTEventSource_UnregisterSink_2((uint64_t)(DAT_145a601c0 + 0x10), (uint64_t)(argument1 + 0x82));
  }
  if (*(char *)((int64_t)argument1 + 0x419) != '\0') {
    *(uint8_t *)((int64_t)argument1 + 0x419) = 0;
  }
  argument1[0x82] = reinterpret_cast<uint64_t>(DAT_142d136a0);
  argument1[0x81] = reinterpret_cast<uint64_t>(DAT_142d13688);
  BSFixedString_dtor((uint64_t)(argument1 + 0x7e));
  BSFixedString_dtor((uint64_t)(argument1 + 0x7d));
  BSFixedString_dtor((uint64_t)(argument1 + 0x7c));
  BSGFxShaderFXTarget_dtor((uint64_t)(argument1 + 0x66));
  HUDMeterBase_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a03580

// @f4 0x140a03670
// HUDActionPointMeter::UpdateDisplayObject   hudactionpointmeter.cpp:95
namespace f4m_140a03680 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class PlayerCharacter
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t uiEarlierValues[0x1E0];
    ActorValueInfo* pActionPoints;
};

extern PlayerCharacter* pPlayer_f;
extern float DAT_14372c528;

class HUDMeterBase
{
public:
    virtual ~HUDMeterBase();

protected:
    void SetBackgroundPercent(float afPercent);
};

class HUDMeter : public HUDMeterBase
{
protected:
    virtual void UpdateDisplayObject();
};

class HUDActorValueMeterBase : public HUDMeter
{
};

class HUDActionPointMeter : public HUDActorValueMeterBase
{
private:
    virtual void UpdateDisplayObject();
};

// src: PC_PDB_2019 0x140a03680
// Shows the player's current action points as a percentage of the maximum.
void HUDActionPointMeter::UpdateDisplayObject()
{
    PlayerCharacter* pPlayer = pPlayer_f;
    const float fMaxActionPoints = DAT_14372c528;
    const ActorValueInfo& rActionPoints = *ActorValue::QInstance().pActionPoints;
    const float fFraction = pPlayer->kActorValueOwner.GetActorValue(rActionPoints) / fMaxActionPoints;
    const float fClamped = fFraction > 1.0f ? 1.0f : (fFraction >= 0.0f ? fFraction : 0.0f);
    SetBackgroundPercent(fClamped * 100.0f);
    HUDMeter::UpdateDisplayObject();
}
}   // namespace f4m_140a03680

// @f4 0x140a03700
// HUDActionPointMeter::CanBeVisible   hudactionpointmeter.cpp:105
namespace f4m_140a03710 {
// addr: 0x140a03710
// src: public symbol name, PC_PDB_2019 0x140a03710
// HUDActionPointMeter::CanBeVisible; the base visibility test is HUDComponentBase::Impl_IsVisible.

class HUDActionPointMeter_140a03710
{
public:
    bool HUDActionPointMeter_CanBeVisible();

    char base[0x418];
    bool showingWideSubtitles;
    bool subtitlesActive;
    char pad[2];
    BSSpinLock dataLock;
};

bool HUDComponentBase_CanBeVisible(HUDActionPointMeter_140a03710* self);

// Reads the subtitle state under the data lock; expanded in place in the caller.
static inline bool IsHiddenByWideSubtitles(HUDActionPointMeter_140a03710* self)
{
    BSAutoLock<BSSpinLock> locker(self->dataLock);
    bool hidden = false;
    if (self->subtitlesActive)
    {
        hidden = self->showingWideSubtitles == true;
    }
    return hidden;
}

bool HUDActionPointMeter_140a03710::HUDActionPointMeter_CanBeVisible()
{
    return HUDComponentBase_CanBeVisible(this) && !IsHiddenByWideSubtitles(this);
}
}   // namespace f4m_140a03710

// @f4 0x140a038f0
// HUDActionPointMeter::SetColor   hudactionpointmeter.cpp:140
namespace f4m_140a03900 {
extern float DAT_142c48d60;

class AnimationGraph;
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* channel, int32_t channels, float value);

struct FaceAnimation {
    void HUDActionPointMeter_SetColor();

    uint8_t unk00[0xf8];
    uint8_t eyes[0xb0];
    uint8_t brows[0xb0];
    uint8_t mouth[0xb0];
    void* jaw;
    uint8_t unk310[0x118];
    uint8_t phonemes[8];
};

// Resets every face channel to the default value.
void FaceAnimation::HUDActionPointMeter_SetColor() {
    float value = DAT_142c48d60;
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(eyes, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(brows, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(mouth, 2, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(phonemes, 5, value);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(jaw, 5, value);
}
}   // namespace f4m_140a03900

// @f4 0x140a03980
// HUDActionPointMeter::GetValueInfo   hudactionpointmeter.cpp:155
namespace f4m_140a03990 {
extern void* pPlayer_f;
void Actor_GetActionCostActorValue(void*);

void HUDActionPointMeter_GetValueInfo()
{
    Actor_GetActionCostActorValue(pPlayer_f);
}
}   // namespace f4m_140a03990

// @f4 0x140a039a0
// HUDActionPointMeter::CanPlaySoundEffects   hudactionpointmeter.cpp:54
namespace f4m_140a039b0 {
struct ActionPointMeter {
    char base[0x4d8];
    bool disabled;
};

struct HudMode;
extern HudMode* DAT_145a601b0;
extern bool HUDComponentBase_CanBeVisible(ActionPointMeter*);
extern bool PowerArmorGeometry_GetPowerArmorShouldBeVisible(HudMode*);

bool HUDActionPointMeter_CanPlaySoundEffects(ActionPointMeter* meter)
{
    if (!meter->disabled && (HUDComponentBase_CanBeVisible(meter) || PowerArmorGeometry_GetPowerArmorShouldBeVisible(DAT_145a601b0)))
        return true;
    return false;
}
}   // namespace f4m_140a039b0

// @f4 0x140a039e0
// HUDActionPointMeter::OnBeginFlashingMeter   hudactionpointmeter.cpp:67
namespace f4m_140a039f0 {
struct HUDActionPointMeter {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool ShouldRefresh();

    char unknown[0x4d0];
    bool needsRefresh;

    void HUDActionPointMeter_OnBeginFlashingMeter();
};

void HUDActorValueMeterBase_OnBeginFlashingMeter(HUDActionPointMeter* meter);

void HUDActionPointMeter::HUDActionPointMeter_OnBeginFlashingMeter()
{
    HUDActorValueMeterBase_OnBeginFlashingMeter(this);
    if (ShouldRefresh()) {
        needsRefresh = true;
    }
}
}   // namespace f4m_140a039f0

// @f4 0x140a03a10
// HUDActionPointMeter::SetPercent   hudactionpointmeter.cpp:79
namespace f4m_140a03a20 {
struct ActionPointMeter;
struct ActionPointSource {
    void* owner;
    void* values;
};

extern ActionPointSource* BSTSingletonImplicit_QInstance(ActionPointMeter*);
extern float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* values);
extern void HUDMeter_SetPercent(ActionPointMeter*, bool);
extern const float DAT_142c4b7a8;

void HUDActionPointMeter_SetPercent(ActionPointMeter* meter, bool forceVisible)
{
    bool visible = forceVisible || !(HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_QInstance(meter)->values) >= DAT_142c4b7a8);
    HUDMeter_SetPercent(meter, visible);
}
}   // namespace f4m_140a03a20

// @f4 0x140a03a60
// HUDActionPointMeter::ProcessEvent   hudactionpointmeter.cpp:87
namespace f4m_140a03a70 {
// src: reasoned name. The fields this function touches.
struct Record_140a03a70 {
    char unk0[0xd0];
    bool flag;  // d0
};

// src: reasoned name. Clears the flag at +0xd0 and returns 0.
uint32_t HUDActionPointMeter_ProcessEvent(Record_140a03a70* record)
{
    record->flag = false;
    return 0;
}
}   // namespace f4m_140a03a70

// @f4 0x140a03a70
// <lambda_19ec17128a0926b7a1172b6ef976496b>::<lambda_19ec17128a0926b7a1172b6ef976496b>   bsqueuedresourcecollection.h:216
namespace f4m_140a03a80 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_19ec1712_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_19ec1712_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a03a80

// @f4 0x140a03a80
// <lambda_19ec17128a0926b7a1172b6ef976496b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a03a90 {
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
bool lambda_19ec1712_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a03a90

// @f4 0x140a03b00
// <lambda_6bd266e74c37d7e1722b964f750efee9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a03b10 {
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
bool lambda_6bd266e7_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a03b10

// @f4 0x140a03b90
// <lambda_ed686e09b1b1cab9ae7a0b88101c1a36>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a03ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed686e09_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a03ba0

// @f4 0x140a03be0
// <lambda_ed686e09b1b1cab9ae7a0b88101c1a36>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a03bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed686e09(ManagedObject* const& object)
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
}   // namespace f4m_140a03bf0

// @f4 0x140a03c60
// <lambda_7fc5fe640ff6e0e6fa65d2926e9383b6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a03c70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7fc5fe64_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a03c70

// @f4 0x140a03c80
// <lambda_7fc5fe640ff6e0e6fa65d2926e9383b6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a03c90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_7fc5fe64(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a03c90

// @f4 0x140a04f40
// HUDActorValueMeterBase::~HUDActorValueMeterBase
namespace f4m_140a04f50 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a04f50 {
    char unk0[0x330];  // 0
    char part330[8];    // 330
    char unk338[0xa8];  // 338
    char part3e0[8];    // 3e0
    char part3e8[8];    // 3e8
    char part3f0[8];    // 3f0
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSGFxShaderFXTarget_dtor(void* part);  // destroys one member
void HUDMeterBase_dtor(MemberChain_140a04f50* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void HUDActorValueMeterBase_dtor(MemberChain_140a04f50* object)
{
    BSFixedString_dtor(object->part3f0);
    BSFixedString_dtor(object->part3e8);
    BSFixedString_dtor(object->part3e0);
    BSGFxShaderFXTarget_dtor(object->part330);
    HUDMeterBase_dtor(object);
}
}   // namespace f4m_140a04f50

// @f4 0x140a054b0
// HUDActionPointMeter::`scalar deleting destructor'
namespace f4m_140a054c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDActionPointMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActionPointMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDActionPointMeter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a054c0

// @f4 0x140a059d0
// BSTValueEventSink<ShowingWideSubtitleEvent>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a059e0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a059e0

// @f4 0x142a77d70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a77d80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a77d80

// @f4 0x142a77d80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a77d90 {
extern float fHk2BSScaleSC_f;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC_f;
    return 1.0f / fHk2BSScaleSC_f;
}
}   // namespace f4m_142a77d90

// @f4 0x142a77da0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a77db0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a77db0

// @f4 0x142a77dc0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a77dd0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a77dd0

// @f4 0x142a77de0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a77df0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a77df0

// @f4 0x142a77e00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a77e10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a601a4;
extern float DAT_145a601a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a601a4 = fBS2HkScaleSC_f;
	DAT_145a601a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a77e10

// @f4 0x142a77e30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a77e40 {
// src: PDB 1.10.155 -- bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''
extern float fHk2BSScaleSC_f;   // fHk2BSScaleSC
extern float vHk2BSScaleSC_f;   // vHk2BSScaleSC[0]
extern float DAT_145a60194;   // vHk2BSScaleSC[1]
extern float DAT_145a60198;   // vHk2BSScaleSC[2]

void bhkConvert_init_vHk2BSScaleSC()
{
    float scale = fHk2BSScaleSC_f;
    vHk2BSScaleSC_f = scale;
    DAT_145a60194 = scale;
    DAT_145a60198 = scale;
}
}   // namespace f4m_142a77e40

// @f4 0x142bc7da0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7db0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc7db0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc7db0
