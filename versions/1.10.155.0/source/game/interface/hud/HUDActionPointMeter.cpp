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

// @f4 0x140a03d70
// Find<BSTEventSink<MeleeAttackJustReleasedEvent> *,ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTEventSink<MeleeAttackJustReleasedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MeleeA   bstarrayalg.h:197
namespace f4m_140a03d80 {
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
}   // namespace f4m_140a03d80

// @f4 0x140a03dc0
// Find<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator,BSTEventSink<MeleeAttackJustReleasedEvent> *>   bstarrayalg.h:220
namespace f4m_140a03dd0 {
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
}   // namespace f4m_140a03dd0

// @f4 0x140a03e10
// Find<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTEventSink<BSTValueRequestEvent<ShowingWideSubt   bstarrayalg.h:197
namespace f4m_140a03e20 {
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
}   // namespace f4m_140a03e20

// @f4 0x140a03e60
// Find<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *>   bstarrayalg.h:220
namespace f4m_140a03e70 {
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
}   // namespace f4m_140a03e70

// @f4 0x140a03eb0
// Find<BSTEventSink<ShowingWideSubtitleEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *,BSTEventSink<ShowingWideSubtitleEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingWideSubtitl   bstarrayalg.h:197
namespace f4m_140a03ec0 {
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
}   // namespace f4m_140a03ec0

// @f4 0x140a03f00
// Find<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingWideSubtitleEvent> *>   bstarrayalg.h:220
namespace f4m_140a03f10 {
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
}   // namespace f4m_140a03f10

// @f4 0x140a03f50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a03f60 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a601d0;   // the static object
extern LazyResult* DAT_145a601b8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a601b8) {
        DAT_145a601b8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a601d0, argument);
    }
}
}   // namespace f4m_140a03f60

// @f4 0x140a03f80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a03f90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a602b0;   // the static object
extern LazyResult* DAT_145a601c8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a601c8) {
        DAT_145a601c8 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a602b0, argument);
    }
}
}   // namespace f4m_140a03f90

// @f4 0x140a03fb0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a03fc0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60240;   // the static object
extern LazyResult* DAT_145a601c0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a601c0) {
        DAT_145a601c0 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60240, argument);
    }
}
}   // namespace f4m_140a03fc0

// @f4 0x140a03fe0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> > > >::InitSDM<BSTGlo   bstsingleton.h:111
namespace f4m_140a03ff0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a601d0;   // the static object
extern LazyResult* DAT_145a601b8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a601b8) {
        DAT_145a601b8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a601d0, argument);
    }
}
}   // namespace f4m_140a03ff0

// @f4 0x140a04010
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWide   bstsingleton.h:111
namespace f4m_140a04020 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a602b0;   // the static object
extern LazyResult* DAT_145a601c8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a601c8) {
        DAT_145a601c8 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a602b0, argument);
    }
}
}   // namespace f4m_140a04020

// @f4 0x140a04040
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a04050 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60240;   // the static object
extern LazyResult* DAT_145a601c0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a601c0) {
        DAT_145a601c0 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60240, argument);
    }
}
}   // namespace f4m_140a04050

// @f4 0x140a04070
// IsInArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,ArrayEqualFunctor<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTEventSink<MeleeAttackJustReleasedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<M   bstarrayalg.h:305
namespace f4m_140a04080 {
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
}   // namespace f4m_140a04080

// @f4 0x140a040d0
// IsInArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator,BSTEventSink<MeleeAttackJustReleasedEvent> *>   bstarrayalg.h:310
namespace f4m_140a040e0 {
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
}   // namespace f4m_140a040e0

// @f4 0x140a04130
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTEventSink<BSTValueRequestEvent<ShowingWid   bstarrayalg.h:305
namespace f4m_140a04140 {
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
}   // namespace f4m_140a04140

// @f4 0x140a04190
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *>   bstarrayalg.h:310
namespace f4m_140a041a0 {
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
}   // namespace f4m_140a041a0

// @f4 0x140a041f0
// IsInArray<BSTEventSink<ShowingWideSubtitleEvent> *,ArrayEqualFunctor<BSTEventSink<ShowingWideSubtitleEvent> *,BSTEventSink<ShowingWideSubtitleEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingWideSu   bstarrayalg.h:305
namespace f4m_140a04200 {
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
}   // namespace f4m_140a04200

// @f4 0x140a04250
// IsInArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowingWideSubtitleEvent> *>   bstarrayalg.h:310
namespace f4m_140a04260 {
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
}   // namespace f4m_140a04260

// @f4 0x140a042b0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingWideSubtitleEvent> >   bstglobalevent.h:86
namespace f4m_140a042c0 {
// 0x140a042c0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a601c8;
extern "C" char DAT_145a602b0;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);
extern "C" void BSTEventSource_Notify(void*, void*);

void BSTGlobalEvent_Notify(void* self) {
    void* p = DAT_145a601c8;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a602b0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a601c8 = p;
    }
    BSTEventSource_Notify((char*)p + 0x10, self);
}
}   // namespace f4m_140a042c0

// @f4 0x140a043f0
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a04400 {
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
}   // namespace f4m_140a04400

// @f4 0x140a04410
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a04420 {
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
}   // namespace f4m_140a04420

// @f4 0x140a04430
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a04440 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a04440

// @f4 0x140a04490
// BSTEventSource<MeleeAttackJustReleasedEvent>::BSTEventSource<MeleeAttackJustReleasedEvent>   bstevent.h:126
namespace f4m_140a044a0 {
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
struct LockedLists140A044A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A044A0();
};

// Starts unlocked with empty lists.
LockedLists140A044A0::LockedLists140A044A0() : flag(false)
{
}
}   // namespace f4m_140a044a0

// @f4 0x140a04500
// BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >   bstevent.h:126
namespace f4m_140a04510 {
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
struct LockedLists140A04510 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A04510();
};

// Starts unlocked with empty lists.
LockedLists140A04510::LockedLists140A04510() : flag(false)
{
}
}   // namespace f4m_140a04510

// @f4 0x140a04570
// BSTEventSource<ShowingWideSubtitleEvent>::BSTEventSource<ShowingWideSubtitleEvent>   bstevent.h:126
namespace f4m_140a04580 {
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
struct LockedLists140A04580 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A04580();
};

// Starts unlocked with empty lists.
LockedLists140A04580::LockedLists140A04580() : flag(false)
{
}
}   // namespace f4m_140a04580

// @f4 0x140a04730
// BSTValueEventSink<ShowingWideSubtitleEvent>::BSTValueEventSink<ShowingWideSubtitleEvent>   bstvalueevent.h:192
namespace f4m_140a04740 {
// Value event for the wide subtitle display.  src: RTTI
class ShowingWideSubtitleEvent {
public:
    bool showing;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a601c0;
extern GlobalEventSourceHolder* DAT_145a601c8;
extern char DAT_145a60240[];
extern char DAT_145a602b0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_3(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
void BSTEventSource_RegisterSink(void* source, BSTEventSink<ShowingWideSubtitleEvent>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<ShowingWideSubtitleEvent>* event);

template <>
BSTValueEventSink<ShowingWideSubtitleEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a601c0;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_3(DAT_145a60240, DAT_1458cec18 + 0x10);
        DAT_145a601c0 = holder;
    }
    BSTEventSource_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingWideSubtitleEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a601c8;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a602b0, DAT_1458cec18 + 0x10);
        DAT_145a601c8 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a04740

// @f4 0x140a04a30
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a04a40 {
struct BSTEventSinkMeleeAttackJustReleasedEvent;  // BSTEventSink<MeleeAttackJustReleasedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMeleeAttackJustReleasedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMeleeAttackJustReleasedEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a04a40

// @f4 0x140a04a70
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a04a80 {
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a04a80

// @f4 0x140a04ab0
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a04ac0 {
struct BSTEventSinkShowingWideSubtitleEvent;  // BSTEventSink<ShowingWideSubtitleEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingWideSubtitleEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a04ac0

// @f4 0x140a04af0
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::~BSTArray<HUDModeType,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a04b00 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_4(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 8;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a04b00

// @f4 0x140a04ba0
// BSTEventSource<MeleeAttackJustReleasedEvent>::~BSTEventSource<MeleeAttackJustReleasedEvent>
namespace f4m_140a04bb0 {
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
}   // namespace f4m_140a04bb0

// @f4 0x140a04c40
// BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::~BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >
namespace f4m_140a04c50 {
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
}   // namespace f4m_140a04c50

// @f4 0x140a04ce0
// BSTEventSource<ShowingWideSubtitleEvent>::~BSTEventSource<ShowingWideSubtitleEvent>
namespace f4m_140a04cf0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayCount* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct OwnedArray
{
    ArrayStorage storage;
    ArrayCount size;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            size.count = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayGroup
{
    void* vtable;
    OwnedArray first;
    OwnedArray second;
    OwnedArray third;
};

void BSTEventSource_dtor_3(ArrayGroup* group)
{
    group->third.Destroy();
    group->second.Destroy();
    group->first.Destroy();
}
}   // namespace f4m_140a04cf0

// @f4 0x140a04d80
// BSTOptional<BSFixedStringCS>::~BSTOptional<BSFixedStringCS>   bstoptional.h:178
namespace f4m_140a04d90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void BSFixedStringCS_dtor(Object* object);

void BSTOptional_dtor(Object* object)
{
    if (object->unknown008 != 0)
    {
        BSFixedStringCS_dtor(object);
        object->unknown008 = 0;
    }
}
}   // namespace f4m_140a04d90

// @f4 0x140a04e30
// BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink<ShowingWideSubtitleEvent>   bstvalueevent.h:201
namespace f4m_140a04e40 {
// BSTValueEventSink<ShowingWideSubtitleEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingWideSubtitleEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingWideSubtitleEvent> and of its base BSTEventSink<ShowingWideSubtitleEvent> (src: RTTI)
extern const void* const DAT_142d136b8[];
extern const void* const DAT_142d136a0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a601c0;
// BSTEventSource<ShowingWideSubtitleEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_2(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingWideSubtitleEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingWideSubtitleEvent(BSTValueEventSink_ShowingWideSubtitleEvent* sink)
{
    sink->vtable = DAT_142d136b8;
    if (DAT_145a601c0) {
        BSTEventSource_UnregisterSink_2(DAT_145a601c0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d136a0;
}
}   // namespace f4m_140a04e40

// @f4 0x140a04e80
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::~EventSource<MeleeAttackJustReleasedEvent>
namespace f4m_140a04e90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a601b8;

struct EventSource140a04e90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a04e90::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a601b8 = NULL;
}
}   // namespace f4m_140a04e90

// @f4 0x140a04eb0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::~EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >
namespace f4m_140a04ec0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a601c8;

struct EventSource140a04ec0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a04ec0::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a601c8 = NULL;
}
}   // namespace f4m_140a04ec0

// @f4 0x140a04ee0
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::~EventSource<ShowingWideSubtitleEvent>
namespace f4m_140a04ef0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a601c0;

struct EventSource140a04ef0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_3();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a04ef0::BSTGlobalEvent_EventSource_dtor_3()
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a601c0 = NULL;
}
}   // namespace f4m_140a04ef0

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

// @f4 0x140a04f90
// HUDComponentBase::~HUDComponentBase
namespace f4m_140a04fa0 {
struct Object_140a04fa0;
struct Object2_140a04fa0;

struct Object_140a04fa0
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

struct Object2_140a04fa0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2_140a04fa0*);
void BSTArrayHeapAllocator_dtor(Object2_140a04fa0*);
void BSFixedString_dtor(void*);
void BSGFxShaderFXTarget_dtor(Object_140a04fa0*);

void HUDComponentBase_dtor(Object_140a04fa0* apArg1)
{
    Object2_140a04fa0* sub = (Object2_140a04fa0*)&apArg1->mc8;
    void* value7 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value6 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSGFxShaderFXTarget_dtor(apArg1);
}
}   // namespace f4m_140a04fa0

// @f4 0x140a05020
// HUDMeterBase::~HUDMeterBase
namespace f4m_140a05030 {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

template <class T>
class BSTOptional {
public:
    ~BSTOptional()
    {
        if (engaged) {
            Get().~T();
            engaged = false;
        }
    }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    uint64_t storage;
    bool engaged;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint64_t unk08[21];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint64_t unk08[30];
};

class HUDMeterBase : public HUDComponentBase {
public:
    virtual ~HUDMeterBase();
    void HUDMeterBase_dtor();

    BSGFxShaderFXTarget DisplayText;
    BSGFxShaderFXTarget BarMC;
    BSGFxShaderFXTarget BracketMC;
    std::unique_ptr<BSGFxShaderFXTarget> OptionalBarMC;
    BSTOptional<BSFixedStringCS> CurrentLabelText;
};

// The body of HUDMeterBase::~HUDMeterBase(): members in reverse order, then the base.
void HUDMeterBase::HUDMeterBase_dtor()
{
    CurrentLabelText.~BSTOptional();
    OptionalBarMC.~unique_ptr();
    BracketMC.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    BarMC.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    DisplayText.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    HUDComponentBase::~HUDComponentBase();
}
}   // namespace f4m_140a05030

// @f4 0x140a050b0
// HUDModes::~HUDModes
namespace f4m_140a050c0 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void HUDModes_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 8;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a050c0

// @f4 0x140a05230
// BSTEventSink<MeleeAttackJustReleasedEvent>::`scalar deleting destructor'
namespace f4m_140a05240 {
struct MeleeAttackJustReleasedEvent;
template <class Event> struct BSTEventSink { virtual ~BSTEventSink() {} };
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
BSTEventSink<MeleeAttackJustReleasedEvent>* BSTEventSink_scalar_deleting_destructor(BSTEventSink<MeleeAttackJustReleasedEvent>* sink, unsigned int flags)
{
    sink->BSTEventSink<MeleeAttackJustReleasedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140a05240

// @f4 0x140a05280
// BSTEventSink<ShowingWideSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140a05290 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingWideSubtitleEvent;

// src: RTTI (BSTEventSink<ShowingWideSubtitleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingWideSubtitleEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a05290

// @f4 0x140a052d0
// BSTValueEventSink<ShowingWideSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140a052e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingWideSubtitleEvent>* DAT_145a601c0;  // the event's value source

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink()
{
    if (DAT_145a601c0) {
        BSTEventSource_UnregisterSink_2(DAT_145a601c0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingWideSubtitleEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingWideSubtitleEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<ShowingWideSubtitleEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a052e0

// @f4 0x140a05360
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::`scalar deleting destructor'
namespace f4m_140a05370 {
extern void* DAT_145a601b8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfMeleeAttackJustReleasedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfMeleeAttackJustReleasedEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a601b8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a05370

// @f4 0x140a053d0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::`scalar deleting destructor'
namespace f4m_140a053e0 {
extern void* DAT_145a601c8;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingWideSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingWideSubtitleEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a601c8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a053e0

// @f4 0x140a05440
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::`scalar deleting destructor'
namespace f4m_140a05450 {
extern void* DAT_145a601c0;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingWideSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingWideSubtitleEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a601c0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a05450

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

// @f4 0x140a05510
// HUDModeType::`scalar deleting destructor'
namespace f4m_140a05520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* HUDModeType_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a05520

// @f4 0x140a05570
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a05580 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a05580

// @f4 0x140a055d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a055e0 {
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
}   // namespace f4m_140a055e0

// @f4 0x140a05630
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a05640 {
// Vtable of the heap-allocator functor.  src: RTTI
extern const unsigned char DAT_142c4a948[];

namespace {

// Event shown when a wide subtitle appears.  src: PDB 1.10.155
struct ShowingWideSubtitleEvent;

// A sink for game events.  src: PDB 1.10.155
template <class Event>
struct BSTEventSink;

// Array of wide-subtitle event sinks with a heap allocator.  src: PDB 1.10.155
struct ShowingWideSubtitleSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Stored vtable pointer and owner of an allocator functor.
struct AllocatorFunctorStorage {
    const void* vftable;
    ShowingWideSubtitleSinkArray* allocator;
};

}  // namespace

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
uint32_t BSTArray_Add_3(ShowingWideSubtitleSinkArray* this_, BSTEventSink<ShowingWideSubtitleEvent>** apValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (index != 0xFFFFFFFFu) {
        BSTEventSink<ShowingWideSubtitleEvent>** slot =
            reinterpret_cast<BSTEventSink<ShowingWideSubtitleEvent>**>(this_->data) + index;
        if (slot != nullptr)
            *slot = *apValue;
    }
    return index;
}
}   // namespace f4m_140a05640

// @f4 0x140a05690
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140a056a0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_4(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140a056a0

// @f4 0x140a056f0
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a05700 {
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
}   // namespace f4m_140a05700

// @f4 0x140a05730
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a05740 {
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
}   // namespace f4m_140a05740

// @f4 0x140a05770
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a05780 {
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
}   // namespace f4m_140a05780

// @f4 0x140a057b0
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a057c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_4(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a057c0

// @f4 0x140a057f0
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a05800 {
struct BSTEventSinkMeleeAttackJustReleasedEvent;  // BSTEventSink<MeleeAttackJustReleasedEvent>

// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMeleeAttackJustReleasedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMeleeAttackJustReleasedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a05800

// @f4 0x140a05820
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a05830 {
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a05830

// @f4 0x140a05850
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a05860 {
struct BSTEventSinkShowingWideSubtitleEvent;  // BSTEventSink<ShowingWideSubtitleEvent>

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingWideSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a05860

// @f4 0x140a05880
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a05890 {
struct FixedString
{
    const void* entry;
};

struct StringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSFixedString_dtor(FixedString* value);
void BSTArrayHeapAllocator_Deallocate(StringArray* array);

void BSTArray_Clear(StringArray* array, bool releaseStorage)
{
    FixedString* current = array->entries;
    if (current)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(current);
                ++current;
            } while (--remaining);
        }

        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_140a05890

// @f4 0x140a058f0
// BSTOptional<BSFixedStringCS>::ClearValue   bstoptional.h:187
namespace f4m_140a05900 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedStringCS_dtor(NiAVObject* object);

void BSTOptional_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedStringCS_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a05900

// @f4 0x140a05970
// BSTArray<HUDModeType,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140a05980 {
void BSFixedString_dtor(void* element);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. One 0x8-byte element.
struct StringElement {
    char unk[0x8];
};

// src: reasoned name. An array of elements.
struct StringElementArray {
    StringElement* data;  // 00
};

// src: reasoned name (one instance of an array template). Destroys count elements from the index.
void BSTArray_DestructItems(StringElementArray* array, uint32_t index, uint32_t count)
{
    StringElement* element = array->data + index;
    if (count) {
        uint64_t left = count;
        do {
            BSFixedString_dtor(element);
            ++element;
        } while (--left);
    }
}
}   // namespace f4m_140a05980

// @f4 0x140a059b0
// BSTOptional<BSFixedStringCS>::DestructValue   bstoptional.h:368
namespace f4m_140a059c0 {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

void BSTOptional_DestructValue(void* param) {
    BSFixedStringCS_dtor(param);
    ((uint8_t*)param)[8] = 0;
}
}   // namespace f4m_140a059c0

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

// @f4 0x140a05a50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a05a60 {
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
};

extern BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent* g_145a601b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSingleton::KillSDM()
{
    if (g_145a601b8) {
        g_145a601b8->~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
        g_145a601b8 = nullptr;
    }
}
}   // namespace f4m_140a05a60

// @f4 0x140a05a80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a05a90 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent* g_145a601c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSingleton::KillSDM()
{
    if (g_145a601c8) {
        g_145a601c8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
        g_145a601c8 = nullptr;
    }
}
}   // namespace f4m_140a05a90

// @f4 0x140a05ab0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a05ac0 {
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingWideSubtitleEvent* g_145a601c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingWideSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingWideSubtitleEventSingleton::KillSDM()
{
    if (g_145a601c0) {
        g_145a601c0->~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
        g_145a601c0 = nullptr;
    }
}
}   // namespace f4m_140a05ac0

// @f4 0x140a05ae0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a05af0 {
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
};

extern BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent* g_145a601b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>
struct BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSDMBase::KillSDM()
{
    if (g_145a601b8) {
        g_145a601b8->~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
        g_145a601b8 = nullptr;
    }
}
}   // namespace f4m_140a05af0

// @f4 0x140a05b10
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWide   bstsingleton.h:128
namespace f4m_140a05b20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent* g_145a601c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSDMBase::KillSDM()
{
    if (g_145a601c8) {
        g_145a601c8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
        g_145a601c8 = nullptr;
    }
}
}   // namespace f4m_140a05b20

// @f4 0x140a05b40
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a05b50 {
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingWideSubtitleEvent* g_145a601c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>
struct BSTGlobalEvent_EventSourceShowingWideSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingWideSubtitleEventSDMBase::KillSDM()
{
    if (g_145a601c0) {
        g_145a601c0->~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
        g_145a601c0 = nullptr;
    }
}
}   // namespace f4m_140a05b50

// @f4 0x140a05b70
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a05b80 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a05b80

// @f4 0x140a05ba0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a05bb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a05bb0

// @f4 0x140a05bd0
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a05be0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_3(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a05be0

// @f4 0x140a05c00
// BSTEventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::Notify   bstevent.h:207
namespace f4m_140a05c10 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a05c10Functor {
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
        Unknown140a05c10Functor functor;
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

class UnknownEvent140a05c10;
class Unknown140a05c10;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a05c10 {
public:
    virtual ~UnknownSink140a05c10();
    virtual int ProcessEvent(const UnknownEvent140a05c10* event, Unknown140a05c10* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a05c10 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a05c10*> sinks;
    BSTArray<UnknownSink140a05c10*> pendingRegisters;
    BSTArray<UnknownSink140a05c10*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a05c10* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a05c10::BSTEventSource_Notify(const UnknownEvent140a05c10* event)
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
}   // namespace f4m_140a05c10

// @f4 0x140a05f10
// BSTValueEventSink<ShowingWideSubtitleEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a05f20 {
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

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingWideSubtitleEvent>, called from its ProcessEvent at 0x140a05fc0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<ShowingWideSubtitleEvent>* sink, const OptionalEventValue<ShowingWideSubtitleEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a05f20

// @f4 0x140a05fb0
// BSTValueEventSink<ShowingWideSubtitleEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a05fc0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a05fc0

// @f4 0x140a05fc0
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a05fd0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a601b8;
void BSTEventSource_UnregisterSink_3(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_3(target, source);
    if (DAT_145a601b8) {
        DAT_145a601b8->Destroy(false);
        DAT_145a601b8 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a05fd0

// @f4 0x140a06000
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a06010 {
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
struct BSTValueRequestEvent;
struct ShowingWideSubtitleEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >* g_145a601c8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a601c8) {
        g_145a601c8->~EventSource();
        g_145a601c8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a06010

// @f4 0x140a06040
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a06050 {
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

struct ShowingWideSubtitleEvent;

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

extern BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent >* g_145a601c0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a601c0) {
        g_145a601c0->~EventSource();
        g_145a601c0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a06050

// @f4 0x140a06210
// BSTEventSource<MeleeAttackJustReleasedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a06220 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140a06220

// @f4 0x140a063c0
// BSTEventSource<ShowingWideSubtitleEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a063d0 {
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
    source->lock.Unlock();
}
}   // namespace f4m_140a063d0

// @f4 0x140a06570
// HUDComponentBase::Reinitialize   hudcomponentbase.h:45
namespace f4m_140a06580 {
// Does nothing (an empty override or callback).
void HUDComponentBase_Reinitialize()
{
}
}   // namespace f4m_140a06580

// @f4 0x140a06580
// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a06590 {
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
}   // namespace f4m_140a06590

// @f4 0x140a065e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a065f0 {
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
}   // namespace f4m_140a065f0

// @f4 0x140a06640
// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a06650 {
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
}   // namespace f4m_140a06650

// @f4 0x140a066a0
// HUDMeter::SetForceVisible   hudmeterbase.h:61
namespace f4m_140a066b0 {
// src: reasoned name. An object with a uint8_t field at +0x32c.
struct FieldHolder_u8_32c {
    char unk00[0x32c];
    uint8_t field;  // 32c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void HUDMeter_SetForceVisible(FieldHolder_u8_32c* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_140a066b0

// @f4 0x140a066b0
// BSTEventSource<MeleeAttackJustReleasedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a066c0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
}   // namespace f4m_140a066c0

// @f4 0x140a06850
// BSTEventSource<ShowingWideSubtitleEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a06860 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
}   // namespace f4m_140a06860

// @f4 0x142a77d30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a77d40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a77d40

// @f4 0x142a77d50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a77d60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a77d60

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
