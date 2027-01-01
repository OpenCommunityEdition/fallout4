#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// @f4 0x140a0e4c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140a0e4d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140a0e4d0

// @f4 0x140a0e4e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140a0e4f0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140a0e4f0

// @f4 0x140a0e690
// HUDAmmoCounter::UpdateDisplayObject   hudammocounter.cpp:60
namespace f4m_140a0e6a0 {
template <class T> struct BSTOptional {
  T value;
  bool engaged;
  BSTOptional() : engaged(false) {}
  void set(const T &v) {
    if (engaged)
      value = v;
    else {
      value = v;
      engaged = true;
    }
  }
};
template <class T, class Inputs> struct LazyValue {
  BSTOptional<T> cached;
  Inputs inputs;
  explicit LazyValue(const Inputs &dependencies) : inputs(dependencies) {}
};

struct AmmoCounts {
  unsigned clip, reserve;
};
template <class T> struct EventData {
  struct {
    T value;
    bool engaged;
  } current;
  bool received;
};
enum WEAPON_STATE : unsigned;
enum CrosshairMode : unsigned;
class HUDComponentBase {
public:
  virtual void UpdateDisplayObject();
  bool IsWidgetDisplayEnabled() const;
  void EnableWidgetDisplayMS(unsigned);
  char componentState[0xf0];
};
class BSGFxDisplayObject {
public:
  bool SetText(const char *);
  char displayState[0x50];
};
class HUDAmmoCounter : public HUDComponentBase {
protected:
  virtual void UpdateDisplayObject();
  BSGFxDisplayObject ClipCount_tf, ReserveCount_tf;
  BSTOptional<unsigned> CurrentClipCount, CurrentReserveCount;
  BSTOptional<CrosshairMode> CurrentCrosshairMode;
  BSTOptional<WEAPON_STATE> CurrentWeaponState;
};
extern void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase *);
extern SettingT<INISettingCollection> uAmmoCounterFadeTimeMS;
extern const char DAT_142c4bb83[];

struct FixedText {
  char buffer[64];
  char *data;
  unsigned short length, capacity;
  FixedText() : data(0), length(0), capacity(0) {}
  const char *c_str() const { return data ? data : DAT_142c4bb83; }
};
extern int BSStringT_SPrintF(FixedText *, const char *, ...);

struct AmmoEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<AmmoCounts>, AmmoEventInputs> AmmoEvent;

struct AmmoEventReceivedInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<bool, AmmoEventReceivedInputs> AmmoEventReceived;

struct HasAmmoValueInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<bool, HasAmmoValueInputs> HasAmmoValue;

struct AmmoCountStructInputs {
  AmmoEvent &ammoEvent;
};
typedef LazyValue<AmmoCounts, AmmoCountStructInputs> AmmoCountStruct;

struct ClipAmmoInputs {
  AmmoCountStruct &ammoCountStruct;
};
typedef LazyValue<unsigned, ClipAmmoInputs> ClipAmmo;

struct ReserveAmmoInputs {
  AmmoCountStruct &ammoCountStruct;
};
typedef LazyValue<unsigned, ReserveAmmoInputs> ReserveAmmo;

struct PlayerOutOfAmmoInputs {
  HasAmmoValue &hasAmmoValue;
  ClipAmmo &clipAmmo;
  ReserveAmmo &reserveAmmo;
};
typedef LazyValue<bool, PlayerOutOfAmmoInputs> PlayerOutOfAmmo;

struct LimitedClipAmmoInputs {
  ClipAmmo &clipAmmo;
};
typedef LazyValue<unsigned, LimitedClipAmmoInputs> LimitedClipAmmo;

struct LimitedReserveAmmoInputs {
  ReserveAmmo &reserveAmmo;
};
typedef LazyValue<unsigned, LimitedReserveAmmoInputs> LimitedReserveAmmo;

struct WeaponReloadedInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, WeaponReloadedInputs> WeaponReloaded;

struct WeaponStateEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<WEAPON_STATE>, WeaponStateEventInputs>
    WeaponStateEvent;

struct HasWeaponStateInputs {
  WeaponStateEvent &weaponStateEvent;
};
typedef LazyValue<bool, HasWeaponStateInputs> HasWeaponState;

struct WeaponStateInputs {
  WeaponStateEvent &weaponStateEvent;
};
typedef LazyValue<WEAPON_STATE, WeaponStateInputs> WeaponState;

struct CrosshairEventInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<EventData<CrosshairMode>, CrosshairEventInputs>
    CrosshairEvent;

struct HasCrosshairModeInputs {
  CrosshairEvent &crosshairEvent;
};
typedef LazyValue<bool, HasCrosshairModeInputs> HasCrosshairMode;

struct NextCrosshairModeInputs {
  CrosshairEvent &crosshairEvent;
};
typedef LazyValue<CrosshairMode, NextCrosshairModeInputs> NextCrosshairMode;

struct ClipCountChangedInputs {
  HasAmmoValue &hasAmmoValue;
  HUDAmmoCounter *counter;
  LimitedClipAmmo &limitedClipAmmo;
};
typedef LazyValue<bool, ClipCountChangedInputs> ClipCountChanged;
extern bool lambda_464fb854_op_call(ClipCountChangedInputs *);

struct TotalCountChangedInputs {
  HasAmmoValue &hasAmmoValue;
  HUDAmmoCounter *counter;
  LimitedReserveAmmo &limitedReserveAmmo;
};
typedef LazyValue<bool, TotalCountChangedInputs> TotalCountChanged;
extern bool lambda_2a04e074_op_call(TotalCountChangedInputs *);

struct WeaponStateChangedInputs {
  HasWeaponState &hasWeaponState;
  HUDAmmoCounter *counter;
  WeaponState &weaponState;
};
typedef LazyValue<bool, WeaponStateChangedInputs> WeaponStateChanged;
extern bool lambda_f729c8d8_op_call(WeaponStateChangedInputs *);

struct CrosshairModeChangedInputs {
  HasCrosshairMode &hasCrosshairMode;
  HUDAmmoCounter *counter;
  NextCrosshairMode &nextCrosshairMode;
};
typedef LazyValue<bool, CrosshairModeChangedInputs> CrosshairModeChanged;
extern bool lambda_6c63619a_op_call(CrosshairModeChangedInputs *);

struct HasWeaponReticleInputs {
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, HasWeaponReticleInputs> HasWeaponReticle;

struct NextIsWeaponReticleInputs {
  NextCrosshairMode &nextCrosshairMode;
};
typedef LazyValue<bool, NextIsWeaponReticleInputs> NextIsWeaponReticle;

struct WeaponReticleStateChangedInputs {
  HUDAmmoCounter *counter;
  HasWeaponReticle &hasWeaponReticle;
  CrosshairModeChanged &crosshairModeChanged;
  NextIsWeaponReticle &nextIsWeaponReticle;
};
typedef LazyValue<bool, WeaponReticleStateChangedInputs>
    WeaponReticleStateChanged;

struct SuppressAmmoCounterInputs {
  HasAmmoValue &hasAmmoValue;
  HasCrosshairMode &hasCrosshairMode;
  HasWeaponState &hasWeaponState;
  WeaponState &weaponState;
  HUDAmmoCounter *counter;
};
typedef LazyValue<bool, SuppressAmmoCounterInputs> SuppressAmmoCounter;
extern bool lambda_d6ba5849_op_call(SuppressAmmoCounterInputs *);

struct DisplayAndWeaponEvents {
  SuppressAmmoCounter &suppressAmmoCounter;
  AmmoEventReceived &ammoEventReceived;
  WeaponReloaded &weaponReloaded;
  WeaponStateChanged &weaponStateChanged;
};
struct ReticleAndAmmoState {
  WeaponReticleStateChanged &weaponReticleStateChanged;
  PlayerOutOfAmmo &playerOutOfAmmo;
  ClipCountChanged &clipCountChanged;
  TotalCountChanged &totalCountChanged;
};
struct RefreshTimerInputs {
  DisplayAndWeaponEvents display;
  ReticleAndAmmoState changes;
  RefreshTimerInputs(const DisplayAndWeaponEvents &events,
                     const ReticleAndAmmoState &state)
      : display(events), changes(state) {}
  RefreshTimerInputs(const RefreshTimerInputs &other)
      : display(other.display), changes(other.changes) {}
};
typedef LazyValue<bool, RefreshTimerInputs> RefreshTimer;
extern bool lambda_6f50c1c6_op_call(RefreshTimerInputs *);

// src: PC_PDB_2019 0x140a0e6a0
void HUDAmmoCounter::UpdateDisplayObject() {
  AmmoEventInputs ammoEventInputs = {this};
  AmmoEvent ammoEvent(ammoEventInputs);
  AmmoEventReceivedInputs ammoEventReceivedInputs = {ammoEvent};
  AmmoEventReceived ammoEventReceived(ammoEventReceivedInputs);
  HasAmmoValueInputs hasAmmoValueInputs = {ammoEvent};
  HasAmmoValue hasAmmoValue(hasAmmoValueInputs);
  AmmoCountStructInputs ammoCountStructInputs = {ammoEvent};
  AmmoCountStruct ammoCountStruct(ammoCountStructInputs);
  ClipAmmoInputs clipAmmoInputs = {ammoCountStruct};
  ClipAmmo clipAmmo(clipAmmoInputs);
  ReserveAmmoInputs reserveAmmoInputs = {ammoCountStruct};
  ReserveAmmo reserveAmmo(reserveAmmoInputs);
  PlayerOutOfAmmoInputs playerOutOfAmmoInputs = {hasAmmoValue, clipAmmo,
                                                 reserveAmmo};
  PlayerOutOfAmmo playerOutOfAmmo(playerOutOfAmmoInputs);
  LimitedClipAmmoInputs limitedClipAmmoInputs = {clipAmmo};
  LimitedClipAmmo limitedClipAmmo(limitedClipAmmoInputs);
  LimitedReserveAmmoInputs limitedReserveAmmoInputs = {reserveAmmo};
  LimitedReserveAmmo limitedReserveAmmo(limitedReserveAmmoInputs);
  WeaponReloadedInputs weaponReloadedInputs = {this};
  WeaponReloaded weaponReloaded(weaponReloadedInputs);
  WeaponStateEventInputs weaponStateEventInputs = {this};
  WeaponStateEvent weaponStateEvent(weaponStateEventInputs);
  HasWeaponStateInputs hasWeaponStateInputs = {weaponStateEvent};
  HasWeaponState hasWeaponState(hasWeaponStateInputs);
  WeaponStateInputs weaponStateInputs = {weaponStateEvent};
  WeaponState weaponState(weaponStateInputs);
  CrosshairEventInputs crosshairEventInputs = {this};
  CrosshairEvent crosshairEvent(crosshairEventInputs);
  HasCrosshairModeInputs hasCrosshairModeInputs = {crosshairEvent};
  HasCrosshairMode hasCrosshairMode(hasCrosshairModeInputs);
  NextCrosshairModeInputs nextCrosshairModeInputs = {crosshairEvent};
  NextCrosshairMode nextCrosshairMode(nextCrosshairModeInputs);
  ClipCountChangedInputs clipCountChangedInputs = {hasAmmoValue, this,
                                                   limitedClipAmmo};
  ClipCountChanged clipCountChanged(clipCountChangedInputs);
  clipCountChanged.cached.set(lambda_464fb854_op_call(&clipCountChanged.inputs));
  TotalCountChangedInputs totalCountChangedInputs = {hasAmmoValue, this,
                                                     limitedReserveAmmo};
  TotalCountChanged totalCountChanged(totalCountChangedInputs);
  totalCountChanged.cached.set(lambda_2a04e074_op_call(&totalCountChanged.inputs));
  WeaponStateChangedInputs weaponStateChangedInputs = {hasWeaponState, this,
                                                       weaponState};
  WeaponStateChanged weaponStateChanged(weaponStateChangedInputs);
  weaponStateChanged.cached.set(lambda_f729c8d8_op_call(&weaponStateChanged.inputs));
  CrosshairModeChangedInputs crosshairModeChangedInputs = {
      hasCrosshairMode, this, nextCrosshairMode};
  CrosshairModeChanged crosshairModeChanged(crosshairModeChangedInputs);
  crosshairModeChanged.cached.set(lambda_6c63619a_op_call(&crosshairModeChanged.inputs));
  {
    HasWeaponReticleInputs hasWeaponReticleInputs = {this};
    HasWeaponReticle hasWeaponReticle(hasWeaponReticleInputs);
    NextIsWeaponReticleInputs nextIsWeaponReticleInputs = {nextCrosshairMode};
    NextIsWeaponReticle nextIsWeaponReticle(nextIsWeaponReticleInputs);
    WeaponReticleStateChangedInputs weaponReticleStateChangedInputs = {
        this, hasWeaponReticle, crosshairModeChanged, nextIsWeaponReticle};
    WeaponReticleStateChanged weaponReticleStateChanged(
        weaponReticleStateChangedInputs);
    SuppressAmmoCounterInputs suppressAmmoCounterInputs = {
        hasAmmoValue, hasCrosshairMode, hasWeaponState, weaponState, this};
    SuppressAmmoCounter suppressAmmoCounter(suppressAmmoCounterInputs);
    DisplayAndWeaponEvents display = {suppressAmmoCounter, ammoEventReceived,
                                      weaponReloaded, weaponStateChanged};
    ReticleAndAmmoState changes = {weaponReticleStateChanged, playerOutOfAmmo,
                                   clipCountChanged, totalCountChanged};
    RefreshTimerInputs refreshTimerInputs(display, changes);
    RefreshTimer refreshTimer(refreshTimerInputs);
    suppressAmmoCounter.cached.set(lambda_d6ba5849_op_call(&suppressAmmoCounter.inputs));
    if (suppressAmmoCounter.cached.value && IsWidgetDisplayEnabled())
      HUDComponentBase_DisableWidgetDisplay(this);
    if (lambda_6f50c1c6_op_call(&refreshTimer.inputs))
      EnableWidgetDisplayMS(uAmmoCounterFadeTimeMS.uValue.u);
  }
  if (!clipCountChanged.cached.engaged)
    clipCountChanged.cached.set(lambda_464fb854_op_call(&clipCountChanged.inputs));
  if (clipCountChanged.cached.value) {
    FixedText clipText;
    BSStringT_SPrintF(&clipText, "%03u", CurrentClipCount.value);
    ClipCount_tf.SetText(clipText.c_str());
  }
  if (!totalCountChanged.cached.engaged)
    totalCountChanged.cached.set(lambda_2a04e074_op_call(&totalCountChanged.inputs));
  if (totalCountChanged.cached.value) {
    FixedText reserveText;
    BSStringT_SPrintF(&reserveText, "%03u", CurrentReserveCount.value);
    ReserveCount_tf.SetText(reserveText.c_str());
  }
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a0e6a0

// @f4 0x140a0ec20
// HUDExplosiveAmmoCounter::~HUDExplosiveAmmoCounter   hudammocounter.cpp:153
namespace f4m_140a0ec30 {
struct HudEventSource {};
struct HudEventSink
{
    const void* dispatch;
};

struct HudEventRegistry
{
    void* dispatch;
    void* eventQueue;
    HudEventSource source;
};

extern HudEventRegistry* DAT_145a60558;
extern const void* const DAT_142d14038[];
extern const void* const DAT_142d14088[];
extern const void* const DAT_142d140a0[];
extern const void* const DAT_142d14020[];

struct HudFlashValue
{
    uint8_t valueState[0x50];
};

struct HUDExplosiveAmmoCounter
{
    const void* dispatch;
    uint8_t menuState[0x48];
    HudEventSink menuEvents;
    uint8_t counterState[0xa0];
    HudEventSink dataEvents;
    void* dataModel;
    void* hudBinding;
    HudFlashValue countDisplay;
    HudFlashValue ammoDisplay;

    void HUDExplosiveAmmoCounter_dtor();
};

void BSTEventSource_UnregisterSink(HudEventSource* source, HudEventSink* sink);
void BSGFxDisplayObject_dtor(HudFlashValue* value);
void HUDComponentBase_dtor(HUDExplosiveAmmoCounter* counter);

void HUDExplosiveAmmoCounter::HUDExplosiveAmmoCounter_dtor()
{
    dispatch = DAT_142d14038;
    menuEvents.dispatch = DAT_142d14088;
    dataEvents.dispatch = DAT_142d140a0;

    HudEventRegistry* registry = DAT_145a60558;
    if (registry)
        BSTEventSource_UnregisterSink(&registry->source, &dataEvents);

    BSGFxDisplayObject_dtor(&ammoDisplay);
    BSGFxDisplayObject_dtor(&countDisplay);
    dataEvents.dispatch = DAT_142d14020;
    return HUDComponentBase_dtor(this);
}
}   // namespace f4m_140a0ec30

// @f4 0x140a0ecb0
// HUDExplosiveAmmoCounter::UpdateDisplayObject   hudammocounter.cpp:158
namespace f4m_140a0ecc0 {
// A small formatted string with inline storage.
struct LocalString {
    LocalString() : data(0), length(0) {}
    const char* c_str() const;

    char buffer[0x40];
    char* data;
    uint32_t length;
};

extern const char DAT_142c4bde0[];
extern const char DAT_142c4bb83[];

inline const char* LocalString::c_str() const {
    return data ? data : DAT_142c4bb83;
}
extern uint32_t DAT_14375cf30;
void BSStringT_SPrintF(LocalString* string, const char* format, uint32_t value);
struct LabelText;
struct Counter;
void BSGFxDisplayObject_SetText(LabelText* text, const char* value);
void BSGFxDisplayObject_GotoAndStopI(Counter* counter, uint32_t value);

struct CountWidget {
    void HUDExplosiveAmmoCounter_UpdateDisplayObject();
    void HUDComponentBase_EnableWidgetDisplayMS(uint32_t color);
    void HUDComponentBase_UpdateDisplayObject();

    uint8_t unk000[0x100];
    uint32_t count;
    uint32_t total;
    bool dirty;
    uint8_t unk109[7];
    uint8_t label[0x50];
    uint8_t counter[0x10];
};

// Refreshes the count label when it changed, then redraws.
void CountWidget::HUDExplosiveAmmoCounter_UpdateDisplayObject() {
    if (dirty) {
        LocalString text;
        BSStringT_SPrintF(&text, DAT_142c4bde0, count > 99 ? 99 : count);
        BSGFxDisplayObject_SetText(reinterpret_cast<LabelText*>(label), text.c_str());
        BSGFxDisplayObject_GotoAndStopI(reinterpret_cast<Counter*>(counter), total);
        HUDComponentBase_EnableWidgetDisplayMS(DAT_14375cf30);
        dirty = false;
    }
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace f4m_140a0ecc0

// @f4 0x140a0ed50
// HUDExplosiveAmmoCounter::ProcessEvent   hudammocounter.cpp:178
namespace f4m_140a0ed60 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
};



unsigned int HUDExplosiveAmmoCounter_ProcessEvent(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u4;
	unsigned int v0 = apArg1->u0;
	apThis->u10 = 1;
	apThis->uc = v0;
	return 0;
}
}   // namespace f4m_140a0ed60

// @f4 0x140a0ed70
// <lambda_31be82fb1fd5889771efb5dfd72fa91e>::<lambda_31be82fb1fd5889771efb5dfd72fa91e>   hudammocounter.cpp:61
namespace f4m_140a0ed80 {
void* lambda_31be82fb_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140a0ed80

// @f4 0x140a0ed80
// <lambda_31be82fb1fd5889771efb5dfd72fa91e>::operator()   hudammocounter.cpp:61
namespace f4m_140a0ed90 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker_140a0ed90
{
    Locker_140a0ed90(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Result_140a0ed90
{
    uint64_t value;    // 0x00
    bool     hasValue; // 0x08
    uint8_t  pad09[3];
    bool     changed;  // 0x0C
};

struct State_140a0ed90
{
    uint8_t    unk000[0x1C0];
    uint64_t   value;    // 0x1C0
    bool       hasValue; // 0x1C8
    uint8_t    pad1C9[3];
    bool       changed;  // 0x1CC
    uint8_t    pad1CD[3];
    BSSpinLock lock;     // 0x1D0
};

struct Owner_140a0ed90
{
    Result_140a0ed90* lambda_31be82fb_op_call(Result_140a0ed90* result);

    State_140a0ed90* state; // 0x00
};

// Takes, under the lock, a copy of the state's value and its changed flag, clearing the flag.
Result_140a0ed90* Owner_140a0ed90::lambda_31be82fb_op_call(Result_140a0ed90* result)
{
    State_140a0ed90* source = state;
    Locker_140a0ed90 locker(&source->lock);
    result->hasValue = false;
    if (source->hasValue)
    {
        new (&result->value) uint64_t(source->value);
        result->hasValue = true;
    }
    result->changed = source->changed;
    source->changed = false;
    locker.Release();
    return result;
}
}   // namespace f4m_140a0ed90

// @f4 0x140a0ee30
// <lambda_ce88a556878960dac250d62c29fc11ed>::operator()   hudammocounter.cpp:62
namespace f4m_140a0ee40 {
class ByteLookupKey_140a0ee40;

// src: reasoned name. The record the lookup returns; the test reads its byte at +0xc.
struct ByteLookupRecord_140a0ee40 {
    char unk00[0xc];
    bool value;  // c
};

ByteLookupRecord_140a0ee40* BSTCachedCalculation_op_call(ByteLookupKey_140a0ee40* key);  // finds the record for the key

// src: reasoned name (one instance of a getter template). Looks the held key up and returns the record's flag.
bool lambda_ce88a556_op_call(ByteLookupKey_140a0ee40** holder)
{
    return BSTCachedCalculation_op_call(*holder)->value;
}
}   // namespace f4m_140a0ee40

// @f4 0x140a0ee60
// <lambda_6ea7338bfaf65a36697c7f4694dd3f7c>::operator()   hudammocounter.cpp:63
namespace f4m_140a0ee70 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* BSTCachedCalculation_op_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t lambda_6ea7338b_op_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_op_call(holder->key)->value;
}
}   // namespace f4m_140a0ee70

// @f4 0x140a0ee90
// <lambda_1450c01c3e179b6d033edd257f3ab47a>::operator()   hudammocounter.cpp:64
namespace f4m_140a0eea0 {
struct Object;
struct Result0;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

Result0* BSTCachedCalculation_op_call(unsigned __int64);

Arg1* lambda_1450c01c_op_call(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = BSTCachedCalculation_op_call(apThis->u0);
	apArg1->u0 = r0->u0;
	return apArg1;
}
}   // namespace f4m_140a0eea0

// @f4 0x140a0eed0
// <lambda_ffbf4f07c97768a447499a381c1c08de>::operator()   hudammocounter.cpp:65
namespace f4m_140a0eee0 {
uint64_t BSTCachedCalculation_op_call(uint64_t);

uint64_t lambda_ffbf4f07_op_call(uint64_t *argument1)



{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  

  destination1 = (uint64_t *)*argument1;

  if ((char)destination1[1] == '\0') {

    value2 = (uint64_t *)BSTCachedCalculation_op_call((uint64_t)(destination1[2]));

    value3 = *value2 & 0xffffffff;

    *destination1 = *value2;

    if ((char)destination1[1] == '\0') {

      *(uint8_t *)(destination1 + 1) = 1;

      return value3;

    }

  }

  else {

    value3 = (uint64_t)(uint32_t)*destination1;

  }

  return value3;

}
}   // namespace f4m_140a0eee0

// @f4 0x140a0ef20
// <lambda_03cacf6b5a5f4cc48252aeb3d36c1582>::operator()   hudammocounter.cpp:66
namespace f4m_140a0ef30 {
// src: reasoned name. Two 32-bit halves read together.
struct TwoHalves {
    uint32_t low;   // 00
    uint32_t high;  // 04
};

// src: reasoned name. A lazily read pair of halves: the value, whether it is set, and where it comes from.
struct LazyHalves {
    TwoHalves value;  // 00
    bool isSet;       // 08
    void* source;     // 10
};

const TwoHalves* BSTCachedCalculation_op_call(void* source);  // reads the halves

// src: reasoned name. A functor holding the lazy halves.
struct LazyHalvesHolder {
    LazyHalves* halves;  // 00
};

// src: reasoned name (one instance of a template). Reads the halves the first time; returns the high one.
uint32_t lambda_03cacf6b_op_call(LazyHalvesHolder* holder)
{
    LazyHalves* halves = holder->halves;
    if (!halves->isSet) {
        halves->value = *BSTCachedCalculation_op_call(halves->source);
        if (!halves->isSet) {
            halves->isSet = true;
        }
    }
    return halves->value.high;
}
}   // namespace f4m_140a0ef30

// @f4 0x140a0ef80
// <lambda_1a1f376f9e3645b1e3cd57aee7ac123a>::operator()   hudammocounter.cpp:67
namespace f4m_140a0ef90 {
struct AmmoCounterCache
{
    uint64_t ammoInfo;
    bool hasAmmoInfo;

    bool HasAmmoInfo() const { return hasAmmoInfo; }
};

struct AmmoInfoCalculation;
struct AmmoCountCalculation;

struct AmmoCounterState
{
    bool ready;
    bool initialized;
    AmmoInfoCalculation* source;

    void Emplace(bool value)
    {
        if (initialized)
            ready = value;
        else
        {
            new (&ready) bool(value);
            initialized = true;
        }
    }
};

struct AmmoCounterHandle
{
    AmmoCounterState* state;
    AmmoCountCalculation* first;
    AmmoCountCalculation* second;
};

extern "C" const AmmoCounterCache& BSTCachedCalculation_op_call(AmmoInfoCalculation* source);
extern "C" const int& BSTCachedCalculation_op_call_2(AmmoCountCalculation* source);
extern "C" const int& BSTCachedCalculation_op_call_3(AmmoCountCalculation* source);

// src: PC_PDB_2019 0x140a0ef90
bool lambda_1a1f376f_op_call(AmmoCounterHandle* handle)
{
    AmmoCounterState* state = handle->state;
    if (!state->initialized)
        state->Emplace(BSTCachedCalculation_op_call(state->source).HasAmmoInfo());

    if (state->ready &&
        BSTCachedCalculation_op_call_2(handle->first) == 0 &&
        BSTCachedCalculation_op_call_3(handle->second) == 0)
        return true;

    return false;
}
}   // namespace f4m_140a0ef90

// @f4 0x140a0f000
// <lambda_e0edfe61a2006653a6065c1530e0757c>::operator()   hudammocounter.cpp:68
namespace f4m_140a0f010 {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    Optional& operator=(const T& other)
    {
        if (engaged)
            value = other;
        else
        {
            value = other;
            engaged = true;
        }
        return *this;
    }
};

const uint64_t& BSTCachedCalculation_op_call(void* source);

// Value computed from its source on first use.
struct LazySourceValue
{
    Optional<uint64_t> cached;
    void* source;

    const uint64_t& Get()
    {
        if (!cached.engaged)
            cached = BSTCachedCalculation_op_call(source);
        return cached.value;
    }
};

struct LazyCount
{
    Optional<uint32_t> cached;
    LazySourceValue* source;

    uint32_t Get()
    {
        if (!cached.engaged)
            cached = static_cast<uint32_t>(source->Get());
        return cached.value;
    }
};

struct CountQuery
{
    LazyCount* count;

    uint32_t lambda_e0edfe61_op_call();
};

uint32_t CountQuery::lambda_e0edfe61_op_call()
{
    uint32_t value = count->Get();
    return value > 999 ? 999 : value;
}
}   // namespace f4m_140a0f010

// @f4 0x140a0f080
// <lambda_8a64afcbe7eaa393d672becf32ca09da>::operator()   hudammocounter.cpp:69
namespace f4m_140a0f090 {
// src: PC_PDB_2019 0x140a0f090

template <class T>
struct Optional140a0f090 {
    Optional140a0f090& operator=(const T& v)
    {
        if (hasValue) {
            value = v;
        } else {
            ::new (&value) T(v);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct Value140a0f090 {
    uint32_t unk0;
    uint32_t count;
};

struct Source140a0f090;

const Value140a0f090& BSTCachedCalculation_op_call(Source140a0f090* source);

struct Inner140a0f090 {
    const Value140a0f090& Get()
    {
        if (!cached.hasValue) {
            cached = BSTCachedCalculation_op_call(source);
        }
        return cached.value;
    }

    Optional140a0f090<Value140a0f090> cached;
    Source140a0f090* source;
};

struct Outer140a0f090 {
    void SetCount(uint32_t v)
    {
        count = v;
        if (!hasCount) {
            hasCount = true;
        }
    }

    uint32_t GetCount()
    {
        if (!hasCount) {
            SetCount(inner->Get().count);
        }
        return count;
    }

    uint32_t count;
    bool hasCount;
    Inner140a0f090* inner;
};

uint32_t lambda_8a64afcb_op_call(Outer140a0f090** a0)
{
    uint32_t count = (*a0)->GetCount();
    return count > 999 ? 999 : count;
}
}   // namespace f4m_140a0f090

// @f4 0x140a0f100
// <lambda_e2dcf18fb68f1d629dcc12ee96553cee>::operator()   hudammocounter.cpp:71
namespace f4m_140a0f110 {
// addr: 0x140a0f110
// src: public symbol name, PC_PDB_2019 0x140a0f110
// HUDAmmoCounter lambda: takes and clears the pending flag under the data lock.

struct HUDAmmoCounter_140a0f110
{
    char base[0x1e2];
    bool pendingUpdate;
    char pad[1];
    BSSpinLock dataLock;
};

struct Lambda_140a0f110
{
    bool lambda_e2dcf18f_op_call();

    HUDAmmoCounter_140a0f110* self;
};

bool Lambda_140a0f110::lambda_e2dcf18f_op_call()
{
    HUDAmmoCounter_140a0f110* owner = self;
    BSAutoLock<BSSpinLock> locker(owner->dataLock);
    bool result[3];
    result[2] = owner->pendingUpdate;
    owner->pendingUpdate = false;
    return result[2];
}
}   // namespace f4m_140a0f110

// @f4 0x140a0f190
// <lambda_4010ab3c44c4d08979c12be5f16558a0>::operator()   hudammocounter.cpp:73
namespace f4m_140a0f1a0 {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct OutputRecord {
    uint32_t value;
    uint8_t found;
    uint8_t reserved[3];
    uint8_t extra;
};


uint32_t * lambda_4010ab3c_op_call(int64_t *argument1,uint32_t *argument2)
{
  OutputRecord *out;
  uint32_t *value1;
  int64_t value2;
  uint8_t *foundSlot;

  value2 = *argument1;
  value1 = (uint32_t *)(value2 + 0x224);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out = (OutputRecord *)argument2;
  foundSlot = &out->found;
  *foundSlot = 0;
  if (*(char *)(value2 + 0x21c) != '\0') {
    out->value = *(uint32_t *)(value2 + 0x218);
    *foundSlot = 1;
  }
  out->extra = *(uint8_t *)(value2 + 0x220);
  *(uint8_t *)(value2 + 0x220) = 0;

  return argument2;
}
}   // namespace f4m_140a0f1a0

// @f4 0x140a0f240
// <lambda_1c90b0f75606d5a99facb47ec222ed6a>::operator()   hudammocounter.cpp:74
namespace f4m_140a0f250 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* BSTCachedCalculation_op_call_4(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t lambda_1c90b0f7_op_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_op_call_4(holder->key)->value;
}
}   // namespace f4m_140a0f250

// @f4 0x140a0f270
// <lambda_789b706ffa18db2f162609838837c1c8>::operator()   hudammocounter.cpp:75
namespace f4m_140a0f280 {
class LookupKeyF280;
uint32_t* BSTCachedCalculation_op_call_4(LookupKeyF280* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t lambda_789b706f_op_call(LookupKeyF280* const* holder)
{
    return *BSTCachedCalculation_op_call_4(*holder);
}
}   // namespace f4m_140a0f280

// @f4 0x140a0f2a0
// <lambda_2e96cedd98f3e3b00b7add49766911f8>::operator()   hudammocounter.cpp:77
namespace f4m_140a0f2b0 {
struct OptionalValue_140a0f2b0
{
    OptionalValue_140a0f2b0() throw() : hasValue(false) {}
    OptionalValue_140a0f2b0(const OptionalValue_140a0f2b0& other) throw() : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) uint32_t(other.value);
            hasValue = true;
        }
    }
    uint32_t value;
    bool hasValue;
};

struct Result_140a0f2b0
{
    Result_140a0f2b0(const OptionalValue_140a0f2b0& o) throw() : optional(o) {}
    OptionalValue_140a0f2b0 optional;   // 0x00
    bool flag;                          // 0x08
};

struct SharedData_140a0f2b0
{
    char pad00[0x1f8];
    OptionalValue_140a0f2b0 optional;   // 0x1f8
    bool flag;                  // 0x200
    char pad201[3];
    BSSpinLock lock;            // 0x204
};

struct BSAutoLock_140a0f2b0
{
    explicit BSAutoLock_140a0f2b0(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~BSAutoLock_140a0f2b0() throw()
    {
        if (lock)
            lock->Unlock();
    }
    BSSpinLock* lock;
};

// src: PC_PDB_2019 0x140a0f2b0 (HUDAmmoCounter.cpp lambda operator(); returns the optional value + flag under the lock)
struct Handle_140a0f2b0
{
    SharedData_140a0f2b0* data;

    Result_140a0f2b0 lambda_2e96cedd_op_call();
};

Result_140a0f2b0 Handle_140a0f2b0::lambda_2e96cedd_op_call()
{
    SharedData_140a0f2b0* d = data;
    BSAutoLock_140a0f2b0 guard(&d->lock);
    Result_140a0f2b0 result(d->optional);
    result.flag = d->flag;
    d->flag = false;
    return result;
}
}   // namespace f4m_140a0f2b0

// @f4 0x140a0f350
// <lambda_452f79037f1baf9002b4889daae94808>::operator()   hudammocounter.cpp:78
namespace f4m_140a0f360 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* BSTCachedCalculation_op_call_5(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t lambda_452f7903_op_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_op_call_5(holder->key)->value;
}
}   // namespace f4m_140a0f360

// @f4 0x140a0f380
// <lambda_863e09c6a098adfec9ab857e0ad0f5df>::operator()   hudammocounter.cpp:79
namespace f4m_140a0f390 {
class LookupKeyF390;
uint32_t* BSTCachedCalculation_op_call_5(LookupKeyF390* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t lambda_863e09c6_op_call(LookupKeyF390* const* holder)
{
    return *BSTCachedCalculation_op_call_5(*holder);
}
}   // namespace f4m_140a0f390

// @f4 0x140a0f3c0
// <lambda_464fb8545ad2d1e4b5b55fcc0eb34869>::operator()   hudammocounter.cpp:81
namespace f4m_140a0f3d0 {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};

struct PlayerAmmoCountEvent {};

template <class T>
struct BSTValueEventSink {
    struct BSTEventValueData {
        uint32_t clipCount;
        uint32_t reserveCount;
        bool bShowAmmo;
    };
};

struct PlayerAmmoCountCalculation {
    typedef BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ResultType;
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

template <>
class BSTCachedCalculation<PlayerAmmoCountCalculation> {
public:
    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData& operator()();
};

struct ShowAmmoCalculation {
    typedef bool ResultType;
    BSTCachedCalculation<PlayerAmmoCountCalculation>* pAmmoCalc;

    bool operator()() const {
        return (*pAmmoCalc)().bShowAmmo;
    }
};

extern "C" uint32_t lambda_e0edfe61_op_call(const void* apCalculation);

struct AmmoCountCalculation {
    typedef uint32_t ResultType;
    void* pSource;

    uint32_t operator()() const {
        return lambda_e0edfe61_op_call(this);
    }
};

// Base UI display object (0x50 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct BSGFxDisplayObject {
    void* vftable;
    uint64_t movieImpl;
    uint64_t gfxValue[5];
    uint64_t parentObject;
    uint64_t displayState[2];
};

// Base HUD component (0xf8 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct HUDComponentBase : public BSGFxDisplayObject {
    void* applyColorSinkVftable;
    uint64_t componentFields[20];
};

class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
};

struct AmmoDisplayCheckFunctor {
    BSTCachedCalculation<ShowAmmoCalculation>* pbShowAmmo;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<AmmoCountCalculation>* puAmmoCount;
};

// src: PC_PDB_2019 0x140a0f3d0
extern "C" bool lambda_464fb854_op_call(const AmmoDisplayCheckFunctor* apContext) {
    return (*apContext->pbShowAmmo)() &&
           apContext->pCounter->cachedClipCount.SetValueIfDifferent((*apContext->puAmmoCount)());
}
}   // namespace f4m_140a0f3d0

// @f4 0x140a0f4b0
// <lambda_2a04e074e365a5cb3761d51edc823ce2>::operator()   hudammocounter.cpp:82
namespace f4m_140a0f4c0 {
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData: only the flag at +8 is read here.
struct PlayerAmmoCountEventValueData
{
    void* pad00;
    bool  bValue;   // 08
};

// Stand-in for BSTCachedCalculation<PlayerAmmoCountCalculation> (0x140a145c0).
struct PlayerAmmoCountCachedCalculation;
PlayerAmmoCountEventValueData& BSTCachedCalculation_op_call(PlayerAmmoCountCachedCalculation* apCalc);

// Stand-in for <lambda_8a64afcbe7eaa393d672becf32ca09da> (0x140a0f090).
struct AmmoCountLambda
{
    uint32_t lambda_8a64afcb_op_call() const;
    uint32_t operator()() const { return lambda_8a64afcb_op_call(); }

    void* pCapture;
};

// Stand-in for the lambda the cached flag is built on.
struct ShownLambda
{
    bool operator()() const { return BSTCachedCalculation_op_call(pCalc).bValue; }

    PlayerAmmoCountCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1a0];
    BSTOptional<uint32_t> optAmmoCount;   // 1a0
};

// Stand-in for <lambda_2a04e074e365a5cb3761d51edc823ce2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool lambda_2a04e074_op_call() const;

    BSTCachedCalculation<bool, ShownLambda>&         rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, AmmoCountLambda>& rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f4c0 (<lambda_2a04e074e365a5cb3761d51edc823ce2>::operator())
bool UpdateAmmoCountLambda::lambda_2a04e074_op_call() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace f4m_140a0f4c0

// @f4 0x140a0f5a0
// <lambda_f729c8d81003cfa60821a82fa9c49dc2>::operator()   hudammocounter.cpp:83
namespace f4m_140a0f5b0 {
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    bool operator==(const T& arValue) const { return hasValue && QValue() == arValue; }

    bool SetValueIfDifferent(const T& arValue)
    {
        bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool                           hasValue;
};

template <class T, class F>
class BSTCachedCalculation
{
public:
    const T& operator()()
    {
        if (!Value.HasValue())
            Value.SetValue(Function());
        return Value.QValue();
    }

    BSTOptional<T> Value;
    F              Function;
};

// Stand-in for BSTCachedCalculation<<lambda_4010ab3c44c4d08979c12be5f16558a0> > (0x140a146d0): returns an optional count.
struct AmmoEventCachedCalculation;
const BSTOptional<uint32_t>& BSTCachedCalculation_op_call_4(AmmoEventCachedCalculation* apCalc);

// Stand-in for the lambda the cached flag is built on.
struct HasCountLambda
{
    bool operator()() const { return BSTCachedCalculation_op_call_4(pCalc).HasValue(); }

    AmmoEventCachedCalculation* pCalc;
};

// Stand-in for the lambda the cached count is built on.
struct CountLambda
{
    uint32_t operator()() const { return BSTCachedCalculation_op_call_4(pCalc).QValue(); }

    AmmoEventCachedCalculation* pCalc;
};

struct HUDAmmoCounterData
{
    char                  pad000[0x1b0];
    BSTOptional<uint32_t> optAmmoCount;   // 1b0
};

// Stand-in for <lambda_f729c8d81003cfa60821a82fa9c49dc2> (HUDAmmoCounter.cpp): captures by reference.
struct UpdateAmmoCountLambda
{
    bool lambda_f729c8d8_op_call() const;

    BSTCachedCalculation<bool, HasCountLambda>&      rShown;
    HUDAmmoCounterData&                              rData;
    BSTCachedCalculation<uint32_t, CountLambda>&     rAmmoCount;
};

// src: PC_PDB_2019 0x140a0f5b0 (<lambda_f729c8d81003cfa60821a82fa9c49dc2>::operator())
bool UpdateAmmoCountLambda::lambda_f729c8d8_op_call() const
{
    return rShown() && rData.optAmmoCount.SetValueIfDifferent(rAmmoCount());
}
}   // namespace f4m_140a0f5b0

// @f4 0x140a0f690
// <lambda_6c63619ad1e31aa10c16f26924c6c249>::operator()   hudammocounter.cpp:84
namespace f4m_140a0f6a0 {
// Template matching BSTOptional<T> layout in HUDAmmoCounter (0x140a0e530 / 0x140a13e60).
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return value; }
    T& GetValue() { return value; }

    void SetValue(const T& arValue) {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
    }

    bool operator==(const T& arOther) const {
        return bHasValue && value == arOther;
    }

    bool operator!=(const T& arOther) const {
        return !(*this == arOther);
    }

    bool SetValueIfDifferent(const T& arValue) {
        const bool bChanged = (*this != arValue);
        if (bChanged) {
            SetValue(arValue);
        }
        return bChanged;
    }

private:
    T value;
    bool bHasValue;
};

struct EventData_140a144c0 {
    uint32_t value;
    bool bFlag;
};

template <class T>
struct BSTOptional_140a144c0 : public T {};

class EventSink_140a144c0 {
public:
    const BSTOptional_140a144c0<EventData_140a144c0>& GetEventData_140a144c0();
};

template <class Func>
class BSTCachedCalculation {
public:
    typedef typename Func::ResultType ValueType;

    const ValueType& operator()() {
        if (!cachedValue.HasValue()) {
            cachedValue.SetValue(func());
        }
        return cachedValue.GetValue();
    }

private:
    BSTOptional<ValueType> cachedValue;
    Func func;
};

struct ShowFlagCalculation {
    typedef bool ResultType;
    EventSink_140a144c0* pEventSink;

    bool operator()() const {
        return pEventSink->GetEventData_140a144c0().bFlag;
    }
};

struct ValueCalculation {
    typedef uint32_t ResultType;
    EventSink_140a144c0* pEventSink;

    uint32_t operator()() const {
        return pEventSink->GetEventData_140a144c0().value;
    }
};

// Base UI display object (0x50 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct BSGFxDisplayObject {
    void* vftable;
    uint64_t movieImpl;
    uint64_t gfxValue[5];
    uint64_t parentObject;
    uint64_t displayState[2];
};

// Base HUD component (0xf8 bytes, verified from HUDAmmoCounter ctor 0x140a0e530).
struct HUDComponentBase : public BSGFxDisplayObject {
    void* applyColorSinkVftable;
    uint64_t componentFields[20];
};

class HUDAmmoCounter : public HUDComponentBase {
public:
    BSGFxDisplayObject ClipCount_tf;
    BSGFxDisplayObject ReserveCount_tf;
    BSTOptional<uint32_t> cachedClipCount;
    BSTOptional<uint32_t> cachedReserveCount;
    BSTOptional<uint32_t> cachedAmmoDisplay;
};

struct AmmoReserveCheckFunctor {
    BSTCachedCalculation<ShowFlagCalculation>* pbShouldShow;
    HUDAmmoCounter* pCounter;
    BSTCachedCalculation<ValueCalculation>* puValue;
};

// src: PC_PDB_2019 0x140a0f6a0
extern "C" bool lambda_6c63619a_op_call(const AmmoReserveCheckFunctor* apContext) {
    return (*apContext->pbShouldShow)() &&
           apContext->pCounter->cachedAmmoDisplay.SetValueIfDifferent((*apContext->puValue)());
}
}   // namespace f4m_140a0f6a0

// @f4 0x140a0f7b0
// <lambda_750144627ce3cda796eafb0daa866af8>::operator()   hudammocounter.cpp:86
namespace f4m_140a0f7c0 {
struct Object;
struct Type1_0;
struct Result0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Result0
{
	unsigned int u0;
};

Result0* BSTCachedCalculation_op_call_5(unsigned __int64);

unsigned char lambda_75014462_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u4)
	{
	Result0* r0 = BSTCachedCalculation_op_call_5(v0->u8);
	v0->u0 = r0->u0;
	if (!v0->u4)
	{
	v0->u4 = 1;
	}
	}
	return (v0->u0 - 1) <= 5;
}
}   // namespace f4m_140a0f7c0

// @f4 0x140a0f810
// <lambda_ba15a9ef8b732efa56b580080b2ad0c3>::operator()   hudammocounter.cpp:87
namespace f4m_140a0f820 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object5* m10;
    Object6* m18;
};

struct Object2
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x1a8];
    int m1a8;
    unsigned char m1ac;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object6
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object7* m8;
};

struct Object7
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object8
{
    int m0;
};

extern "C" unsigned char lambda_6c63619a_op_call(void*);
extern "C" Object8* BSTCachedCalculation_op_call_5(void*);

bool lambda_ba15a9ef_op_call(Object* apArg1)
{
    Object3* value3;
    Object3* value2;
    Object5* value6;
    Object5* value4;
    Object6* value15;
    Object7* value11;
    Object6* value12;
    Object7* value7;
    Object8* result2;
    if (apArg1->m0->m1ac != 0)
    {
        value3 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            unsigned char value;
            if (apArg1->m8->m8->m1ac == 0 || ((unsigned int)(apArg1->m8->m8->m1a8 - 1)) > 5)
            {
                value = 0;
            }
            else
            {
                value = 1;
            }
            value2 = apArg1->m8;
            apArg1->m8->m0 = value;
            value2->m1 = 1;
            value3 = value2;
        }
        if (value3->m0 == 0)
        {
            goto L_c5;
        }
    }
    value6 = apArg1->m10;
    if (apArg1->m10->m1 == 0)
    {
        value4 = apArg1->m10;
        value4->m0 = lambda_6c63619a_op_call(&apArg1->m10->m8);
        if (value4->m1 == 0)
        {
            value4->m1 = 1;
        }
        value6 = value4;
    }
    if (value6->m0 == 0)
    {
        goto L_c5;
    }
    value15 = apArg1->m18;
    if (apArg1->m18->m1 == 0)
    {
        value11 = apArg1->m18->m8;
        value12 = apArg1->m18;
        if (apArg1->m18->m8->m4 == 0)
        {
            value7 = apArg1->m18->m8;
            result2 = BSTCachedCalculation_op_call_5(apArg1->m18->m8->m8);
            value7->m0 = result2->m0;
            if (value7->m4 == 0)
            {
                value7->m4 = 1;
            }
            value11 = value7;
        }
        value12->m0 = (((unsigned int)(value11->m0 - 1)) <= 5);
        if (value12->m1 == 0)
        {
            value12->m1 = 1;
        }
        value15 = value12;
    }
    if (value15->m0 == 0)
    {
        goto L_c5;
    }
    return true;
    L_c5: ;
    return false;
}
}   // namespace f4m_140a0f820

// @f4 0x140a0f920
// <lambda_d6ba5849b2cb581c720e1cfae7d6396b>::operator()   hudammocounter.cpp:98
namespace f4m_140a0f930 {
struct CachedResult4 {
    int32_t value0;
    bool flag4;
};

struct CachedResult8 {
    char pad0[8];
    bool flag8;
};

extern CachedResult4* BSTCachedCalculation_op_call_5(void* ctx);
extern CachedResult8* BSTCachedCalculation_op_call(void* ctx);
extern CachedResult4* BSTCachedCalculation_op_call_4(void* ctx);

template <typename T>
struct CachedValue {
    T value;
    bool valid;
    void* ctx;

    void set(T v) {
        if (valid) {
            value = v;
        } else {
            value = v;
            valid = true;
        }
    }
};

struct HUDAmmoCounter {
    char pad0[0x1a8];
    uint32_t count;
    bool flag;
};

struct AmmoCounterLambda {
    CachedValue<bool>* check1;
    CachedValue<bool>* check2;
    CachedValue<bool>* check3;
    CachedValue<int32_t>* check4;
    HUDAmmoCounter* counter;
};

// src: PC_PDB_2019 0x140a0f930
bool lambda_d6ba5849_op_call(AmmoCounterLambda* self) {
    CachedValue<bool>* c1 = self->check1;
    if (!c1->valid) {
        c1->set(BSTCachedCalculation_op_call(c1->ctx)->flag8);
    }
    if (!c1->value) {
        return true;
    }

    CachedValue<bool>* c2 = self->check2;
    if (!c2->valid) {
        c2->set(BSTCachedCalculation_op_call_5(c2->ctx)->flag4);
    }
    if (!c2->value) {
        return true;
    }

    CachedValue<bool>* c3 = self->check3;
    if (!c3->valid) {
        c3->set(BSTCachedCalculation_op_call_4(c3->ctx)->flag4);
    }
    if (!c3->value) {
        return true;
    }

    CachedValue<int32_t>* c4 = self->check4;
    if (!c4->valid) {
        c4->set(BSTCachedCalculation_op_call_4(c4->ctx)->value0);
    }
    if (c4->value == 5) {
        return true;
    }

    HUDAmmoCounter* hud = self->counter;
    if (!hud->flag || hud->count <= 3) {
        return true;
    }

    return false;
}
}   // namespace f4m_140a0f930

// @f4 0x140a0fa60
// <lambda_6f50c1c681271c464a4aef2ba94a2a43>::operator()   hudammocounter.cpp:108
namespace f4m_140a0fa70 {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object_140a0fa70;
struct Object2_140a0fa70;
struct Object3_140a0fa70;
struct Object4_140a0fa70;
struct Object5_140a0fa70;
struct Object6_140a0fa70;
struct Object7_140a0fa70;
struct Object8_140a0fa70;
struct Object9_140a0fa70;
struct Object10_140a0fa70;

struct Object_140a0fa70
{
    Object2_140a0fa70* m0; // +0x0
    Object3_140a0fa70* m8; // +0x8
    Object5_140a0fa70* m10; // +0x10
    Object6_140a0fa70* m18; // +0x18
    Object7_140a0fa70* m20; // +0x20
    Object8_140a0fa70* m28; // +0x28
    Object9_140a0fa70* m30; // +0x30
    Object10_140a0fa70* m38; // +0x38
};

struct Object2_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4_140a0fa70
{
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
};

struct Object5_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object6_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object7_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object9_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object10_140a0fa70
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char lambda_1a1f376f_op_call(void*);
unsigned char lambda_e2dcf18f_op_call(void*);
unsigned char lambda_464fb854_op_call(void*);
unsigned char lambda_2a04e074_op_call(void*);
unsigned char lambda_f729c8d8_op_call(void*);
unsigned char lambda_ba15a9ef_op_call(void*);
unsigned char lambda_d6ba5849_op_call(void*);
Object4_140a0fa70* BSTCachedCalculation_op_call(void*);

bool lambda_6f50c1c6_op_call(Object_140a0fa70* apArg1)
{
    Object2_140a0fa70* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140a0fa70* value = apArg1->m0;
        unsigned char result = lambda_d6ba5849_op_call(&apArg1->m0->m8);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object3_140a0fa70* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3_140a0fa70* value4 = apArg1->m8;
            Object4_140a0fa70* result2 = (Object4_140a0fa70*)BSTCachedCalculation_op_call(apArg1->m8->m8);
            value4->m0 = result2->mc;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value31 = value7;
        if (value7->m0 == 0)
        {
            Object5_140a0fa70* value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5_140a0fa70* value8 = apArg1->m10;
                unsigned char result3 = lambda_e2dcf18f_op_call(&apArg1->m10->m8);
                value8->m0 = result3;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value10 = value8;
            }
            void* value30 = value10;
            if (value10->m0 == 0)
            {
                Object6_140a0fa70* value13 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6_140a0fa70* value11 = apArg1->m18;
                    unsigned char result4 = lambda_f729c8d8_op_call(&apArg1->m18->m8);
                    value11->m0 = result4;
                    if (value11->m1 == 0)
                    {
                        value11->m1 = 1;
                    }
                    value13 = value11;
                }
                void* value29 = value13;
                if (value13->m0 == 0)
                {
                    Object7_140a0fa70* value16 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7_140a0fa70* value14 = apArg1->m20;
                        unsigned char result5 = lambda_ba15a9ef_op_call(&apArg1->m20->m8);
                        value14->m0 = result5;
                        if (value14->m1 == 0)
                        {
                            value14->m1 = 1;
                        }
                        value16 = value14;
                    }
                    void* value28 = value16;
                    if (value16->m0 == 0)
                    {
                        Object8_140a0fa70* value19 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object8_140a0fa70* value17 = apArg1->m28;
                            unsigned char result6 = lambda_1a1f376f_op_call(&apArg1->m28->m8);
                            value17->m0 = result6;
                            if (value17->m1 == 0)
                            {
                                value17->m1 = 1;
                            }
                            value19 = value17;
                        }
                        void* value27 = value19;
                        if (value19->m0 == 0)
                        {
                            Object9_140a0fa70* value22 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                Object9_140a0fa70* value20 = apArg1->m30;
                                unsigned char result7 = lambda_464fb854_op_call(&apArg1->m30->m8);
                                value20->m0 = result7;
                                if (value20->m1 == 0)
                                {
                                    value20->m1 = 1;
                                }
                                value22 = value20;
                            }
                            void* value26 = value22;
                            if (value22->m0 == 0)
                            {
                                Object10_140a0fa70* value25 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    Object10_140a0fa70* value23 = apArg1->m38;
                                    unsigned char result8 = lambda_2a04e074_op_call(&apArg1->m38->m8);
                                    value23->m0 = result8;
                                    if (value23->m1 == 0)
                                    {
                                        value23->m1 = 1;
                                    }
                                    value25 = value23;
                                }
                                if (value25->m0 == 0)
                                {
                                    return false;
                                }
                                value26 = value25;
                            }
                            value27 = value26;
                        }
                        value28 = value27;
                    }
                    value29 = value28;
                }
                value30 = value29;
            }
            value31 = value30;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140a0fa70

// @f4 0x140a0fbe0
// <lambda_a675ec88272b64bf64ac58ef6767cc29>::operator()   hudammocounter.cpp:110
namespace f4m_140a0fbf0 {
// lambda_a675ec88_op_call: computes a cached flag once (on first use) and returns it combined with a second check.
// src: reasoned (name unknown)

struct Source_140a0fbf0
{
	uint64_t unk00;  // 00
};
struct Target_140a0fbf0;

bool lambda_d6ba5849_op_call(Source_140a0fbf0* a_source);
bool HUDComponentBase_IsWidgetDisplayEnabled(Target_140a0fbf0* a_target);

struct CachedFlag_140a0fbf0
{
	bool     value;     // 00
	bool     computed;  // 01
	uint16_t unk02;     // 02
	uint32_t unk04;     // 04
	Source_140a0fbf0 source;  // 08
};

struct Check_140a0fbf0
{
	CachedFlag_140a0fbf0* cache;   // 00
	Target_140a0fbf0*     target;  // 08

	bool lambda_a675ec88_op_call();
};

bool Check_140a0fbf0::lambda_a675ec88_op_call()
{
	CachedFlag_140a0fbf0* c = cache;
	if (!c->computed) {
		c->value = lambda_d6ba5849_op_call(&c->source);
		if (!c->computed) {
			c->computed = true;
		}
	}
	return c->value && HUDComponentBase_IsWidgetDisplayEnabled(target);
}
}   // namespace f4m_140a0fbf0

// @f4 0x140a0fc50
// <lambda_83e1562e935908aa99585e58198f9702>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0fc60 {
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

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_83e1562e_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0fc60

// @f4 0x140a0fcd0
// <lambda_eb9a17ac4216866d80d651d3ebb2b9c5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a0fce0 {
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

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_eb9a17ac_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a0fce0

// @f4 0x140a0fd60
// <lambda_94639596310c4f1e820cee6be77c1f4a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0fd70 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a0fd70 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a0fd70 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a0fd70* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a0fd70* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_94639596_op_call(void* context, Entry140a0fd70** item)
{
    EntryManager140a0fd70* manager = DAT_1438ccfd0;
    Entry140a0fd70* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a0fd70

// @f4 0x140a0fdb0
// <lambda_94639596310c4f1e820cee6be77c1f4a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0fdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_94639596(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a0fdc0

// @f4 0x140a0fe30
// <lambda_80f602515e23ea73b13b1b327700ed0d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a0fe40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_80f60251_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a0fe40

// @f4 0x140a0fe50
// <lambda_80f602515e23ea73b13b1b327700ed0d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a0fe60 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_80f60251(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a0fe60

// @f4 0x140a10340
// Find<BSTEventSink<HUDExplosiveAmmoCounterData> *,ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTEventSink<HUDExplosiveAmmoCounterData> *>,BSTArrayHeapAllocator,BSTEventSink<HUDExplos   bstarrayalg.h:197
namespace f4m_140a10350 {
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
}   // namespace f4m_140a10350

// @f4 0x140a10390
// Find<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator,BSTEventSink<HUDExplosiveAmmoCounterData> *>   bstarrayalg.h:220
namespace f4m_140a103a0 {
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
}   // namespace f4m_140a103a0

// @f4 0x140a103e0
// Find<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> >   bstarrayalg.h:197
namespace f4m_140a103f0 {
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
}   // namespace f4m_140a103f0

// @f4 0x140a10430
// Find<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *>   bstarrayalg.h:220
namespace f4m_140a10440 {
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
}   // namespace f4m_140a10440

// @f4 0x140a10480
// Find<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerCrosshair   bstarrayalg.h:197
namespace f4m_140a10490 {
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
}   // namespace f4m_140a10490

// @f4 0x140a104d0
// Find<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *>   bstarrayalg.h:220
namespace f4m_140a104e0 {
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
}   // namespace f4m_140a104e0

// @f4 0x140a10520
// Find<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerSetWeap   bstarrayalg.h:197
namespace f4m_140a10530 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_7(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10530

// @f4 0x140a10570
// Find<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *>   bstarrayalg.h:220
namespace f4m_140a10580 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_8(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10580

// @f4 0x140a105c0
// Find<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloa   bstarrayalg.h:197
namespace f4m_140a105d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_9(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a105d0

// @f4 0x140a10610
// Find<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *>   bstarrayalg.h:220
namespace f4m_140a10620 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_10(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10620

// @f4 0x140a10660
// Find<BSTEventSink<PlayerAmmoCountEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *,BSTEventSink<PlayerAmmoCountEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerAmmoCountEvent> *>   bstarrayalg.h:197
namespace f4m_140a10670 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_11(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10670

// @f4 0x140a106b0
// Find<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerAmmoCountEvent> *>   bstarrayalg.h:220
namespace f4m_140a106c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_12(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a106c0

// @f4 0x140a10700
// Find<BSTEventSink<PlayerCrosshairModeEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *,BSTEventSink<PlayerCrosshairModeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerCrosshairMod   bstarrayalg.h:197
namespace f4m_140a10710 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_13(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10710

// @f4 0x140a10750
// Find<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerCrosshairModeEvent> *>   bstarrayalg.h:220
namespace f4m_140a10760 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_14(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10760

// @f4 0x140a107a0
// Find<BSTEventSink<PlayerSetWeaponStateEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTEventSink<PlayerSetWeaponStateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerSetWeapon   bstarrayalg.h:197
namespace f4m_140a107b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_15(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a107b0

// @f4 0x140a107f0
// Find<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerSetWeaponStateEvent> *>   bstarrayalg.h:220
namespace f4m_140a10800 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_16(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10800

// @f4 0x140a10840
// Find<BSTEventSink<PlayerWeaponReloadEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *,BSTEventSink<PlayerWeaponReloadEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerWeaponReloadEve   bstarrayalg.h:197
namespace f4m_140a10850 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_17(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a10850

// @f4 0x140a10890
// Find<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerWeaponReloadEvent> *>   bstarrayalg.h:220
namespace f4m_140a108a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_18(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a108a0

// @f4 0x140a108e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a108f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a605a0;   // the static object
extern LazyResult* DAT_145a60558;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60558) {
        DAT_145a60558 = BSTGlobalEvent_EventSource_ctor(&DAT_145a605a0, argument);
    }
}
}   // namespace f4m_140a108f0

// @f4 0x140a10910
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a10920 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60680;   // the static object
extern LazyResult* DAT_145a60568;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60568) {
        DAT_145a60568 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60680, argument);
    }
}
}   // namespace f4m_140a10920

// @f4 0x140a10940
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a10950 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60840;   // the static object
extern LazyResult* DAT_145a60588;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a60588) {
        DAT_145a60588 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60840, argument);
    }
}
}   // namespace f4m_140a10950

// @f4 0x140a10970
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a10980 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_4(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60920;   // the static object
extern LazyResult* DAT_145a60598;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_4(LazyArgument* argument)
{
    if (!DAT_145a60598) {
        DAT_145a60598 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a60920, argument);
    }
}
}   // namespace f4m_140a10980

// @f4 0x140a109a0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a109b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_5(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60760;   // the static object
extern LazyResult* DAT_145a60578;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_5(LazyArgument* argument)
{
    if (!DAT_145a60578) {
        DAT_145a60578 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a60760, argument);
    }
}
}   // namespace f4m_140a109b0

// @f4 0x140a109d0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a109e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_6(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60610;   // the static object
extern LazyResult* DAT_145a60560;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_6(LazyArgument* argument)
{
    if (!DAT_145a60560) {
        DAT_145a60560 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a60610, argument);
    }
}
}   // namespace f4m_140a109e0

// @f4 0x140a10a00
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a10a10 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_7(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a607d0;   // the static object
extern LazyResult* DAT_145a60580;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_7(LazyArgument* argument)
{
    if (!DAT_145a60580) {
        DAT_145a60580 = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a607d0, argument);
    }
}
}   // namespace f4m_140a10a10

// @f4 0x140a10a30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a10a40 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_8(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a608b0;   // the static object
extern LazyResult* DAT_145a60590;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_8(LazyArgument* argument)
{
    if (!DAT_145a60590) {
        DAT_145a60590 = BSTGlobalEvent_EventSource_ctor_8(&DAT_145a608b0, argument);
    }
}
}   // namespace f4m_140a10a40

// @f4 0x140a10a60
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a10a70 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_9(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a606f0;   // the static object
extern LazyResult* DAT_145a60570;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_9(LazyArgument* argument)
{
    if (!DAT_145a60570) {
        DAT_145a60570 = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a606f0, argument);
    }
}
}   // namespace f4m_140a10a70

// @f4 0x140a10a90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> > > >::InitSDM<BSTGloba   bstsingleton.h:111
namespace f4m_140a10aa0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a605a0;   // the static object
extern LazyResult* DAT_145a60558;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60558) {
        DAT_145a60558 = BSTGlobalEvent_EventSource_ctor(&DAT_145a605a0, argument);
    }
}
}   // namespace f4m_140a10aa0

// @f4 0x140a10ac0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCount   bstsingleton.h:111
namespace f4m_140a10ad0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60680;   // the static object
extern LazyResult* DAT_145a60568;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60568) {
        DAT_145a60568 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60680, argument);
    }
}
}   // namespace f4m_140a10ad0

// @f4 0x140a10af0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCross   bstsingleton.h:111
namespace f4m_140a10b00 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60840;   // the static object
extern LazyResult* DAT_145a60588;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_3(LazyArgument* argument)
{
    if (!DAT_145a60588) {
        DAT_145a60588 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60840, argument);
    }
}
}   // namespace f4m_140a10b00

// @f4 0x140a10b20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetW   bstsingleton.h:111
namespace f4m_140a10b30 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_4(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60920;   // the static object
extern LazyResult* DAT_145a60598;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_4(LazyArgument* argument)
{
    if (!DAT_145a60598) {
        DAT_145a60598 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a60920, argument);
    }
}
}   // namespace f4m_140a10b30

// @f4 0x140a10b50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeapon   bstsingleton.h:111
namespace f4m_140a10b60 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_5(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60760;   // the static object
extern LazyResult* DAT_145a60578;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_5(LazyArgument* argument)
{
    if (!DAT_145a60578) {
        DAT_145a60578 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a60760, argument);
    }
}
}   // namespace f4m_140a10b60

// @f4 0x140a10b80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> > > >::InitSDM<BSTGlobalEvent::KillSD   bstsingleton.h:111
namespace f4m_140a10b90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_6(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60610;   // the static object
extern LazyResult* DAT_145a60560;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_6(LazyArgument* argument)
{
    if (!DAT_145a60560) {
        DAT_145a60560 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a60610, argument);
    }
}
}   // namespace f4m_140a10b90

// @f4 0x140a10bb0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a10bc0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_7(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a607d0;   // the static object
extern LazyResult* DAT_145a60580;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_7(LazyArgument* argument)
{
    if (!DAT_145a60580) {
        DAT_145a60580 = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a607d0, argument);
    }
}
}   // namespace f4m_140a10bc0

// @f4 0x140a10be0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> > > >::InitSDM<BSTGlobalEve   bstsingleton.h:111
namespace f4m_140a10bf0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_8(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a608b0;   // the static object
extern LazyResult* DAT_145a60590;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_8(LazyArgument* argument)
{
    if (!DAT_145a60590) {
        DAT_145a60590 = BSTGlobalEvent_EventSource_ctor_8(&DAT_145a608b0, argument);
    }
}
}   // namespace f4m_140a10bf0

// @f4 0x140a10c10
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> > > >::InitSDM<BSTGlobalEvent::   bstsingleton.h:111
namespace f4m_140a10c20 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_9(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a606f0;   // the static object
extern LazyResult* DAT_145a60570;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_9(LazyArgument* argument)
{
    if (!DAT_145a60570) {
        DAT_145a60570 = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a606f0, argument);
    }
}
}   // namespace f4m_140a10c20

// @f4 0x140a10c40
// IsInArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,ArrayEqualFunctor<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTEventSink<HUDExplosiveAmmoCounterData> *>,BSTArrayHeapAllocator,BSTEventSink<HUDE   bstarrayalg.h:305
namespace f4m_140a10c50 {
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
}   // namespace f4m_140a10c50

// @f4 0x140a10ca0
// IsInArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator,BSTEventSink<HUDExplosiveAmmoCounterData> *>   bstarrayalg.h:310
namespace f4m_140a10cb0 {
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
}   // namespace f4m_140a10cb0

// @f4 0x140a10d00
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEve   bstarrayalg.h:305
namespace f4m_140a10d10 {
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
}   // namespace f4m_140a10d10

// @f4 0x140a10d60
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *>   bstarrayalg.h:310
namespace f4m_140a10d70 {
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
}   // namespace f4m_140a10d70

// @f4 0x140a10dc0
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerCros   bstarrayalg.h:305
namespace f4m_140a10dd0 {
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
}   // namespace f4m_140a10dd0

// @f4 0x140a10e20
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *>   bstarrayalg.h:310
namespace f4m_140a10e30 {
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
}   // namespace f4m_140a10e30

// @f4 0x140a10e80
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerSe   bstarrayalg.h:305
namespace f4m_140a10e90 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_7(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10e90

// @f4 0x140a10ee0
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *>   bstarrayalg.h:310
namespace f4m_140a10ef0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_8(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10ef0

// @f4 0x140a10f40
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerWeapon   bstarrayalg.h:305
namespace f4m_140a10f50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_9(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10f50

// @f4 0x140a10fa0
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *>   bstarrayalg.h:310
namespace f4m_140a10fb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_10(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a10fb0

// @f4 0x140a11000
// IsInArray<BSTEventSink<PlayerAmmoCountEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerAmmoCountEvent> *,BSTEventSink<PlayerAmmoCountEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerAmmoCountEvent> *>   bstarrayalg.h:305
namespace f4m_140a11010 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_11(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a11010

// @f4 0x140a11060
// IsInArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerAmmoCountEvent> *>   bstarrayalg.h:310
namespace f4m_140a11070 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(void* const& key) const
    {
        uint32_t position = UINT32_MAX;
        const uint32_t length = count;
        for (uint32_t index = 0; index < length; ++index)
        {
            if (position != UINT32_MAX)
                break;
            if (entries[index] == key)
                position = index;
        }
        return position;
    }

    bool IsInArray_12(void* const& key) const;
};

bool PointerArray::IsInArray_12(void* const& key) const
{
    return Find(key) != UINT32_MAX;
}
}   // namespace f4m_140a11070

// @f4 0x140a110c0
// IsInArray<BSTEventSink<PlayerCrosshairModeEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerCrosshairModeEvent> *,BSTEventSink<PlayerCrosshairModeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerCrossha   bstarrayalg.h:305
namespace f4m_140a110d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_13(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a110d0

// @f4 0x140a11120
// IsInArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerCrosshairModeEvent> *>   bstarrayalg.h:310
namespace f4m_140a11130 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_14(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a11130

// @f4 0x140a11180
// IsInArray<BSTEventSink<PlayerSetWeaponStateEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTEventSink<PlayerSetWeaponStateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerSetW   bstarrayalg.h:305
namespace f4m_140a11190 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_15(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a11190

// @f4 0x140a111e0
// IsInArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerSetWeaponStateEvent> *>   bstarrayalg.h:310
namespace f4m_140a111f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_16(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a111f0

// @f4 0x140a11240
// IsInArray<BSTEventSink<PlayerWeaponReloadEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerWeaponReloadEvent> *,BSTEventSink<PlayerWeaponReloadEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerWeaponRelo   bstarrayalg.h:305
namespace f4m_140a11250 {
struct Form;

struct FormArray
{
    Form** entries;
    uint64_t capacity;
    uint32_t count;

    bool IsInArray_17(Form* const& form) const;
};

bool FormArray::IsInArray_17(Form* const& form) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (entries[index] == form)
            found = index;
    }
    return found != UINT32_MAX;
}
}   // namespace f4m_140a11250

// @f4 0x140a112a0
// IsInArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerWeaponReloadEvent> *>   bstarrayalg.h:310
namespace f4m_140a112b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_18(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a112b0

// @f4 0x140a11300
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerAmmoCountEvent> >   bstglobalevent.h:86
namespace f4m_140a11310 {
// 0x140a11310: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60568;
extern "C" char DAT_145a60680;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);
extern "C" void BSTEventSource_Notify(void*, void*);

void BSTGlobalEvent_Notify(void* self) {
    void* p = DAT_145a60568;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60680, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60568 = p;
    }
    BSTEventSource_Notify((char*)p + 0x10, self);
}
}   // namespace f4m_140a11310

// @f4 0x140a11350
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerCrosshairModeEvent> >   bstglobalevent.h:86
namespace f4m_140a11360 {
// 0x140a11360: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60588;
extern "C" char DAT_145a60840;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);
extern "C" void BSTEventSource_Notify_2(void*, void*);

void BSTGlobalEvent_Notify_2(void* self) {
    void* p = DAT_145a60588;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a60840, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60588 = p;
    }
    BSTEventSource_Notify_2((char*)p + 0x10, self);
}
}   // namespace f4m_140a11360

// @f4 0x140a113a0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >   bstglobalevent.h:86
namespace f4m_140a113b0 {
struct Manager140a113b0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a113b0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a113b0* DAT_145a60598;
extern Source140a113b0* DAT_1458cec18;
extern char DAT_145a60920[];
Manager140a113b0* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140a113b0* manager = DAT_145a60598;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_4(DAT_145a60920, DAT_1458cec18->data);
        DAT_145a60598 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140a113b0

// @f4 0x140a113f0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerWeaponReloadEvent> >   bstglobalevent.h:86
namespace f4m_140a11400 {
// 0x140a11400: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60578;
extern "C" char DAT_145a60760;
extern "C" void* DAT_1458cec18;
extern "C" void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);
extern "C" void BSTEventSource_Notify_4(void*, void*);

void BSTGlobalEvent_Notify_4(void* self) {
    void* p = DAT_145a60578;
    if (!p) {
        p = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a60760, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60578 = p;
    }
    BSTEventSource_Notify_4((char*)p + 0x10, self);
}
}   // namespace f4m_140a11400

// @f4 0x140a116c0
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a116d0 {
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
}   // namespace f4m_140a116d0

// @f4 0x140a116e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a116f0 {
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
}   // namespace f4m_140a116f0

// @f4 0x140a11700
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a11710 {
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
}   // namespace f4m_140a11710

// @f4 0x140a11720
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a11730 {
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
}   // namespace f4m_140a11730

// @f4 0x140a11740
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a11750 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a11750

// @f4 0x140a11760
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a11770 {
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
}   // namespace f4m_140a11770

// @f4 0x140a11780
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a11790 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a11790

// @f4 0x140a117a0
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a117b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a117b0

// @f4 0x140a117c0
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a117d0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

struct ArrayHeader
{
    ArrayStorage storage;
    uint32_t count;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

ArrayHeader* BSTArray_ctor_9(ArrayHeader* array)
{
    BSTArrayHeapAllocator_ctor(&array->storage);
    BSTArrayBase_ctor(&array->count);
    return array;
}
}   // namespace f4m_140a117d0

// @f4 0x140a11b30
// BSTEventSource<HUDExplosiveAmmoCounterData>::BSTEventSource<HUDExplosiveAmmoCounterData>   bstevent.h:126
namespace f4m_140a11b40 {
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
struct LockedLists140A11B40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11B40();
};

// Starts unlocked with empty lists.
LockedLists140A11B40::LockedLists140A11B40() : flag(false)
{
}
}   // namespace f4m_140a11b40

// @f4 0x140a11ba0
// BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >   bstevent.h:126
namespace f4m_140a11bb0 {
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
struct LockedLists140A11BB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11BB0();
};

// Starts unlocked with empty lists.
LockedLists140A11BB0::LockedLists140A11BB0() : flag(false)
{
}
}   // namespace f4m_140a11bb0

// @f4 0x140a11c10
// BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >   bstevent.h:126
namespace f4m_140a11c20 {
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
struct LockedLists140A11C20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11C20();
};

// Starts unlocked with empty lists.
LockedLists140A11C20::LockedLists140A11C20() : flag(false)
{
}
}   // namespace f4m_140a11c20

// @f4 0x140a11c80
// BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >   bstevent.h:126
namespace f4m_140a11c90 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace f4m_140a11c90

// @f4 0x140a11cf0
// BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >   bstevent.h:126
namespace f4m_140a11d00 {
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
class BSTEventSource_140a11d00 {
public:
    BSTEventSource_140a11d00();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a11d00::BSTEventSource_140a11d00() : notifying(false)
{
}
}   // namespace f4m_140a11d00

// @f4 0x140a11d60
// BSTEventSource<PlayerAmmoCountEvent>::BSTEventSource<PlayerAmmoCountEvent>   bstevent.h:126
namespace f4m_140a11d70 {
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
struct LockedLists140A11D70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11D70();
};

// Starts unlocked with empty lists.
LockedLists140A11D70::LockedLists140A11D70() : flag(false)
{
}
}   // namespace f4m_140a11d70

// @f4 0x140a11dd0
// BSTEventSource<PlayerCrosshairModeEvent>::BSTEventSource<PlayerCrosshairModeEvent>   bstevent.h:126
namespace f4m_140a11de0 {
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
struct LockedLists140A11DE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11DE0();
};

// Starts unlocked with empty lists.
LockedLists140A11DE0::LockedLists140A11DE0() : flag(false)
{
}
}   // namespace f4m_140a11de0

// @f4 0x140a11e40
// BSTEventSource<PlayerSetWeaponStateEvent>::BSTEventSource<PlayerSetWeaponStateEvent>   bstevent.h:126
namespace f4m_140a11e50 {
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
struct LockedLists140A11E50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11E50();
};

// Starts unlocked with empty lists.
LockedLists140A11E50::LockedLists140A11E50() : flag(false)
{
}
}   // namespace f4m_140a11e50

// @f4 0x140a11eb0
// BSTEventSource<PlayerWeaponReloadEvent>::BSTEventSource<PlayerWeaponReloadEvent>   bstevent.h:126
namespace f4m_140a11ec0 {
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
struct LockedLists140A11EC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11EC0();
};

// Starts unlocked with empty lists.
LockedLists140A11EC0::LockedLists140A11EC0() : flag(false)
{
}
}   // namespace f4m_140a11ec0

// @f4 0x140a12400
// BSTValueEventSink<PlayerAmmoCountEvent>::BSTValueEventSink<PlayerAmmoCountEvent>   bstvalueevent.h:192
namespace f4m_140a12410 {
// vtable of BSTValueEventSink<PlayerAmmoCountEvent> (src: RTTI)
extern const void* const DAT_142d13f08[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a12410 {
    const void* const* vtable;
    SinkVtableSlot140a12410() : vtable(DAT_142d13f08) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a12410 {
    bool value;
    SinkFlag140a12410() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a12410 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a12410() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<PlayerAmmoCountEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_PlayerAmmoCountEvent {
public: // members
    BSTValueEventSink_PlayerAmmoCountEvent();

    SinkVtableSlot140a12410 vtable;
    uint8_t value[8];
    SinkFlag140a12410 hasValue;
    uint8_t pad11[3];
    SinkFlag140a12410 pending;
    uint8_t pad15[3];
    SinkLock140a12410 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60560;
extern char* DAT_145a60568;
extern uint8_t DAT_145a60610[];
extern uint8_t DAT_145a60680[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_PlayerAmmoCountEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_PlayerAmmoCountEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<PlayerAmmoCountEvent> (registers with the value event source)
BSTValueEventSink_PlayerAmmoCountEvent::BSTValueEventSink_PlayerAmmoCountEvent()
{
    char* source = DAT_145a60560;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_6(DAT_145a60610, DAT_1458cec18 + 0x10);
        DAT_145a60560 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_PlayerAmmoCountEvent* self = this;
    char* requests = DAT_145a60568;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60680, DAT_1458cec18 + 0x10);
        DAT_145a60568 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a12410

// @f4 0x140a124b0
// BSTValueEventSink<PlayerCrosshairModeEvent>::BSTValueEventSink<PlayerCrosshairModeEvent>   bstvalueevent.h:192
namespace f4m_140a124c0 {
// Value event for the player crosshair mode.  src: RTTI
class PlayerCrosshairModeEvent {
public:
    int mode;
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

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a60580;
extern GlobalEventSourceHolder* DAT_145a60588;
extern char DAT_145a607d0[];
extern char DAT_145a60840[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_7(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_3(void* buffer, void* manager);
void BSTEventSource_RegisterSink_2(void* source, BSTEventSink<PlayerCrosshairModeEvent>* sink);
void BSTEventSource_Notify_2(void* source, BSTValueRequestEvent<PlayerCrosshairModeEvent>* event);

template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a60580;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_7(DAT_145a607d0, DAT_1458cec18 + 0x10);
        DAT_145a60580 = holder;
    }
    BSTEventSource_RegisterSink_2(holder->source, this);

    BSTValueRequestEvent<PlayerCrosshairModeEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60588;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_3(DAT_145a60840, DAT_1458cec18 + 0x10);
        DAT_145a60588 = requestHolder;
    }
    BSTEventSource_Notify_2(requestHolder->source, &request);
}
}   // namespace f4m_140a124c0

// @f4 0x140a12560
// BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTValueEventSink<PlayerSetWeaponStateEvent>   bstvalueevent.h:192
namespace f4m_140a12570 {
// Value event PlayerSetWeaponStateEvent.  src: RTTI
class PlayerSetWeaponStateEvent {
public:
    int value;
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

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a60590;
extern GlobalEventSourceHolder* DAT_145a60598;
extern char DAT_145a608b0[];
extern char DAT_145a60920[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_8(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_4(void* buffer, void* manager);
void BSTEventSource_RegisterSink_3(void* source, BSTEventSink<PlayerSetWeaponStateEvent>* sink);
void BSTEventSource_Notify_3(void* source, BSTValueRequestEvent<PlayerSetWeaponStateEvent>* event);

template <>
BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a60590;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_8(DAT_145a608b0, DAT_1458cec18 + 0x10);
        DAT_145a60590 = holder;
    }
    BSTEventSource_RegisterSink_3(holder->source, this);

    BSTValueRequestEvent<PlayerSetWeaponStateEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60598;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_4(DAT_145a60920, DAT_1458cec18 + 0x10);
        DAT_145a60598 = requestHolder;
    }
    BSTEventSource_Notify_3(requestHolder->source, &request);
}
}   // namespace f4m_140a12570

// @f4 0x140a12610
// BSTValueEventSink<PlayerWeaponReloadEvent>::BSTValueEventSink<PlayerWeaponReloadEvent>   bstvalueevent.h:192
namespace f4m_140a12620 {
// Value event PlayerWeaponReloadEvent.  src: RTTI
class PlayerWeaponReloadEvent {
public:
    bool value;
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

extern GlobalEventSourceHolder* DAT_145a60570;
extern GlobalEventSourceHolder* DAT_145a60578;
extern char DAT_145a606f0[];
extern char DAT_145a60760[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_9(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_5(void* buffer, void* manager);
void BSTEventSource_RegisterSink_4(void* source, BSTEventSink<PlayerWeaponReloadEvent>* sink);
void BSTEventSource_Notify_4(void* source, BSTValueRequestEvent<PlayerWeaponReloadEvent>* event);

template <>
BSTValueEventSink<PlayerWeaponReloadEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a60570;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_9(DAT_145a606f0, DAT_1458cec18 + 0x10);
        DAT_145a60570 = holder;
    }
    BSTEventSource_RegisterSink_4(holder->source, this);

    BSTValueRequestEvent<PlayerWeaponReloadEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a60578;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_5(DAT_145a60760, DAT_1458cec18 + 0x10);
        DAT_145a60578 = requestHolder;
    }
    BSTEventSource_Notify_4(requestHolder->source, &request);
}
}   // namespace f4m_140a12620

// @f4 0x140a12e40
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12e50 {
struct BSTEventSinkHUDExplosiveAmmoCounterData;  // BSTEventSink<HUDExplosiveAmmoCounterData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12e50

// @f4 0x140a12e80
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12e90 {
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12e90

// @f4 0x140a12ec0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12ed0 {
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12ed0

// @f4 0x140a12f00
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12f10 {
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12f10

// @f4 0x140a12f40
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12f50 {
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12f50

// @f4 0x140a12f80
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12f90 {
struct BSTEventSinkPlayerAmmoCountEvent;  // BSTEventSink<PlayerAmmoCountEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerAmmoCountEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerAmmoCountEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12f90

// @f4 0x140a12fc0
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a12fd0 {
struct BSTEventSinkPlayerCrosshairModeEvent;  // BSTEventSink<PlayerCrosshairModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCrosshairModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCrosshairModeEventPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a12fd0

// @f4 0x140a13000
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a13010 {
struct BSTEventSinkPlayerSetWeaponStateEvent;  // BSTEventSink<PlayerSetWeaponStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerSetWeaponStateEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a13010

// @f4 0x140a13040
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a13050 {
struct BSTEventSinkPlayerWeaponReloadEvent;  // BSTEventSink<PlayerWeaponReloadEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerWeaponReloadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerWeaponReloadEventPtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a13050

// @f4 0x140a13320
// BSTEventSource<HUDExplosiveAmmoCounterData>::~BSTEventSource<HUDExplosiveAmmoCounterData>
namespace f4m_140a13330 {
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
}   // namespace f4m_140a13330

// @f4 0x140a133c0
// BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::~BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >
namespace f4m_140a133d0 {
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
}   // namespace f4m_140a133d0

// @f4 0x140a13460
// BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::~BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >
namespace f4m_140a13470 {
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
}   // namespace f4m_140a13470

// @f4 0x140a13500
// BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::~BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >
namespace f4m_140a13510 {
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
    void BSTEventSource_dtor_4();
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

void ObjectStub::BSTEventSource_dtor_4()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13510

// @f4 0x140a135a0
// BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::~BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >
namespace f4m_140a135b0 {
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
    void BSTEventSource_dtor_5();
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

void ObjectStub::BSTEventSource_dtor_5()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a135b0

// @f4 0x140a13640
// BSTEventSource<PlayerAmmoCountEvent>::~BSTEventSource<PlayerAmmoCountEvent>
namespace f4m_140a13650 {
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
    void BSTEventSource_dtor_6();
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

void ObjectStub::BSTEventSource_dtor_6()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13650

// @f4 0x140a136e0
// BSTEventSource<PlayerCrosshairModeEvent>::~BSTEventSource<PlayerCrosshairModeEvent>
namespace f4m_140a136f0 {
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
    void BSTEventSource_dtor_7();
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

void ObjectStub::BSTEventSource_dtor_7()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a136f0

// @f4 0x140a13780
// BSTEventSource<PlayerSetWeaponStateEvent>::~BSTEventSource<PlayerSetWeaponStateEvent>
namespace f4m_140a13790 {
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
    void BSTEventSource_dtor_8();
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

void ObjectStub::BSTEventSource_dtor_8()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13790

// @f4 0x140a13820
// BSTEventSource<PlayerWeaponReloadEvent>::~BSTEventSource<PlayerWeaponReloadEvent>
namespace f4m_140a13830 {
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
    void BSTEventSource_dtor_9();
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

void ObjectStub::BSTEventSource_dtor_9()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13830

// @f4 0x140a13b10
// BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink<PlayerAmmoCountEvent>   bstvalueevent.h:201
namespace f4m_140a13b20 {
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

// src: RTTI (PlayerAmmoCountEvent): the event, seen only as its 0x8 bytes.
class PlayerAmmoCountEvent {
public:
    char unk[0x8];
};

struct LazyResult;
extern LazyResult* DAT_145a60560;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();  // removes the sink from the event source

// src: reasoned name. Forgets a sink's kept value as it goes out of scope.
struct KeptValueForget {
    ~KeptValueForget()
    {
        if (*present) {
            *present = false;
        }
    }

    bool* present;
};

// Takes the sink off the value source; the kept value is forgotten last.
template <>
inline BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (DAT_145a60560) {
        BSTEventSource_UnregisterSink_2(reinterpret_cast<BSTValueEventSourceSingleton<PlayerAmmoCountEvent>*>(DAT_145a60560)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<PlayerAmmoCountEvent>'s destructor, written out as a free function).
void BSTValueEventSink_dtor(BSTValueEventSink<PlayerAmmoCountEvent>* sink)
{
    sink->BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a13b20

// @f4 0x140a13b60
// BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink<PlayerCrosshairModeEvent>   bstvalueevent.h:201
namespace f4m_140a13b70 {
// BSTValueEventSink<PlayerCrosshairModeEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerCrosshairModeEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerCrosshairModeEvent> and of its base BSTEventSink<PlayerCrosshairModeEvent> (src: RTTI)
extern const void* const DAT_142d13f68[];
extern const void* const DAT_142d13f50[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60580;
// BSTEventSource<PlayerCrosshairModeEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_3(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerCrosshairModeEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerCrosshairModeEvent(BSTValueEventSink_PlayerCrosshairModeEvent* sink)
{
    sink->vtable = DAT_142d13f68;
    if (DAT_145a60580) {
        BSTEventSource_UnregisterSink_3(DAT_145a60580 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d13f50;
}
}   // namespace f4m_140a13b70

// @f4 0x140a13bb0
// BSTValueEventSink<PlayerSetWeaponStateEvent>::~BSTValueEventSink<PlayerSetWeaponStateEvent>   bstvalueevent.h:201
namespace f4m_140a13bc0 {
// BSTValueEventSink<PlayerSetWeaponStateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerSetWeaponStateEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerSetWeaponStateEvent> and of its base BSTEventSink<PlayerSetWeaponStateEvent> (src: RTTI)
extern const void* const DAT_142d13f98[];
extern const void* const DAT_142d13f80[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60590;
// BSTEventSource<PlayerSetWeaponStateEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_4(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerSetWeaponStateEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerSetWeaponStateEvent(BSTValueEventSink_PlayerSetWeaponStateEvent* sink)
{
    sink->vtable = DAT_142d13f98;
    if (DAT_145a60590) {
        BSTEventSource_UnregisterSink_4(DAT_145a60590 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d13f80;
}
}   // namespace f4m_140a13bc0

// @f4 0x140a13c00
// BSTValueEventSink<PlayerWeaponReloadEvent>::~BSTValueEventSink<PlayerWeaponReloadEvent>   bstvalueevent.h:201
namespace f4m_140a13c10 {
// BSTValueEventSink<PlayerWeaponReloadEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerWeaponReloadEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerWeaponReloadEvent> and of its base BSTEventSink<PlayerWeaponReloadEvent> (src: RTTI)
extern const void* const DAT_142d13f38[];
extern const void* const DAT_142d13f20[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60570;
// BSTEventSource<PlayerWeaponReloadEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_5(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerWeaponReloadEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerWeaponReloadEvent(BSTValueEventSink_PlayerWeaponReloadEvent* sink)
{
    sink->vtable = DAT_142d13f38;
    if (DAT_145a60570) {
        BSTEventSource_UnregisterSink_5(DAT_145a60570 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d13f20;
}
}   // namespace f4m_140a13c10

// @f4 0x140a13c50
// BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::~EventSource<HUDExplosiveAmmoCounterData>
namespace f4m_140a13c60 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60558;

struct EventSource140a13c60 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13c60::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60558 = NULL;
}
}   // namespace f4m_140a13c60

// @f4 0x140a13c80
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::~EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >
namespace f4m_140a13c90 {
struct RegisteredObject140a13c90 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60568;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a13c90* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60568 = nullptr;
}
}   // namespace f4m_140a13c90

// @f4 0x140a13cb0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::~EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >
namespace f4m_140a13cc0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60588;

struct EventSource140a13cc0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_3();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13cc0::BSTGlobalEvent_EventSource_dtor_3()
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a60588 = NULL;
}
}   // namespace f4m_140a13cc0

// @f4 0x140a13ce0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::~EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >
namespace f4m_140a13cf0 {
struct RegisteredObject140a13cf0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_4(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60598;

void BSTGlobalEvent_EventSource_dtor_4(RegisteredObject140a13cf0* self)
{
    BSTEventSource_dtor_4(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60598 = nullptr;
}
}   // namespace f4m_140a13cf0

// @f4 0x140a13d10
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::~EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >
namespace f4m_140a13d20 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60578;

struct EventSource140a13d20 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_5();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_5(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13d20::BSTGlobalEvent_EventSource_dtor_5()
{
    BSTEventSource_dtor_5(source);
    vftable = DAT_142c4b900;
    DAT_145a60578 = NULL;
}
}   // namespace f4m_140a13d20

// @f4 0x140a13d40
// BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::~EventSource<PlayerAmmoCountEvent>
namespace f4m_140a13d50 {
struct RegisteredObject140a13d50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_6(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60560;

void BSTGlobalEvent_EventSource_dtor_6(RegisteredObject140a13d50* self)
{
    BSTEventSource_dtor_6(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60560 = nullptr;
}
}   // namespace f4m_140a13d50

// @f4 0x140a13d70
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::~EventSource<PlayerCrosshairModeEvent>
namespace f4m_140a13d80 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60580;

struct EventSource140a13d80 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_7();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_7(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13d80::BSTGlobalEvent_EventSource_dtor_7()
{
    BSTEventSource_dtor_7(source);
    vftable = DAT_142c4b900;
    DAT_145a60580 = NULL;
}
}   // namespace f4m_140a13d80

// @f4 0x140a13da0
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::~EventSource<PlayerSetWeaponStateEvent>
namespace f4m_140a13db0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60590;

struct EventSource140a13db0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_8();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_8(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13db0::BSTGlobalEvent_EventSource_dtor_8()
{
    BSTEventSource_dtor_8(source);
    vftable = DAT_142c4b900;
    DAT_145a60590 = NULL;
}
}   // namespace f4m_140a13db0

// @f4 0x140a13dd0
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::~EventSource<PlayerWeaponReloadEvent>
namespace f4m_140a13de0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60570;

struct EventSource140a13de0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_9();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_9(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13de0::BSTGlobalEvent_EventSource_dtor_9()
{
    BSTEventSource_dtor_9(source);
    vftable = DAT_142c4b900;
    DAT_145a60570 = NULL;
}
}   // namespace f4m_140a13de0

// @f4 0x140a13e50
// HUDAmmoCounter::~HUDAmmoCounter
namespace f4m_140a13e60 {
struct HUDAmmoCounter;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

static inline void ClearOptional(unsigned char* a_flag)
{
    if (*a_flag != 0)
    {
        *a_flag = 0;
    }
}

struct HUDAmmoCounter
{
    uint8_t pad0[0xf8];
    unsigned char mf8;
    uint8_t padf9[0x4f];
    unsigned char m148;
    uint8_t pad149[0x53];
    unsigned char m19c;
    uint8_t pad19d[0x7];
    unsigned char m1a4;
    uint8_t pad1a5[0x7];
    unsigned char m1ac;
    uint8_t pad1ad[0x7];
    unsigned char m1b4;
    uint8_t pad1b5[0x3];
    void* m1b8;
    uint8_t pad1c0[0x8];
    unsigned char m1c8;
    uint8_t pad1c9[0xf];
    void* m1d8;
    uint8_t pad1e0[0x1];
    unsigned char m1e1;
    uint8_t pad1e2[0xe];
    void* m1f0;
    uint8_t pad1f8[0x4];
    unsigned char m1fc;
    uint8_t pad1fd[0x13];
    void* m210;
    uint8_t pad218[0x4];
    unsigned char m21c;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern Object2* DAT_145a60590;
extern Object3* DAT_145a60580;
extern Object4* DAT_145a60570;
extern Object5* DAT_145a60560;
extern unsigned char DAT_142d13ef0[];
extern unsigned char DAT_142d13f08[];
extern unsigned char DAT_142d13f20[];
extern unsigned char DAT_142d13f38[];
extern unsigned char DAT_142d13f50[];
extern unsigned char DAT_142d13f68[];
extern unsigned char DAT_142d13f80[];
extern unsigned char DAT_142d13f98[];
void HUDComponentBase_dtor(void*);
void* BSTEventSource_UnregisterSink_2(void*, void*);
void* BSTEventSource_UnregisterSink_3(void*, void*);
void* BSTEventSource_UnregisterSink_4(void*, void*);
void* BSTEventSource_UnregisterSink_5(void*, void*);
void* BSGFxDisplayObject_dtor(void*);

void HUDAmmoCounter_dtor(HUDAmmoCounter* apThis)
{
    apThis->m210 = DAT_142d13f98;
    if (DAT_145a60590 != 0)
    {
        BSTEventSource_UnregisterSink_4(&DAT_145a60590->m10, &apThis->m210);
    }
    if (apThis->m21c != 0)
    {
        apThis->m21c = 0;
    }
    apThis->m210 = DAT_142d13f80;
    apThis->m1f0 = DAT_142d13f68;
    if (DAT_145a60580 != 0)
    {
        BSTEventSource_UnregisterSink_3(&DAT_145a60580->m10, &apThis->m1f0);
    }
    if (apThis->m1fc != 0)
    {
        apThis->m1fc = 0;
    }
    apThis->m1f0 = DAT_142d13f50;
    apThis->m1d8 = DAT_142d13f38;
    if (DAT_145a60570 != 0)
    {
        BSTEventSource_UnregisterSink_5(&DAT_145a60570->m10, &apThis->m1d8);
    }
    if (apThis->m1e1 != 0)
    {
        apThis->m1e1 = 0;
    }
    apThis->m1d8 = DAT_142d13f20;
    apThis->m1b8 = DAT_142d13f08;
    if (DAT_145a60560 != 0)
    {
        BSTEventSource_UnregisterSink_2(&DAT_145a60560->m10, &apThis->m1b8);
    }
    if (apThis->m1c8 != 0)
    {
        apThis->m1c8 = 0;
    }
    apThis->m1b8 = DAT_142d13ef0;
    ClearOptional(&apThis->m1b4);
    ClearOptional(&apThis->m1ac);
    ClearOptional(&apThis->m1a4);
    ClearOptional(&apThis->m19c);
    BSGFxDisplayObject_dtor(&apThis->m148);
    BSGFxDisplayObject_dtor(&apThis->mf8);
    HUDComponentBase_dtor(apThis);
}
}   // namespace f4m_140a13e60

// @f4 0x140a14350
// BSTCachedCalculation<<lambda_03cacf6b5a5f4cc48252aeb3d36c1582> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14360 {
// Bethesda's optional value: the value storage and a flag. Assigning to an
// empty one constructs the value in place, otherwise it assigns.
template <class T>
struct BSTOptional
{
    T value;
    bool hasValue;

    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue)
            value = a_value;
        else
        {
            ::new (&value) T(a_value);
            hasValue = true;
        }
        return *this;
    }
};

struct Pair_140a14360
{
    uint32_t lo;
    uint32_t hi;
};

const Pair_140a14360& BSTCachedCalculation_op_call(void* source);

struct InnerCalc_140a14360
{
    BSTOptional<Pair_140a14360> cache;
    void* source;

    const Pair_140a14360& operator()()
    {
        if (!cache.hasValue)
            cache = BSTCachedCalculation_op_call(source);
        return cache.value;
    }
};

struct OuterCalc_140a14360
{
    BSTOptional<uint32_t> cache;
    InnerCalc_140a14360* inner;

    uint32_t& BSTCachedCalculation_op_call_3();
};

// BSTCachedCalculation<lambda>::operator(): computes the value once through the
// captured inner calculation, stores it and marks the cache valid.
uint32_t& OuterCalc_140a14360::BSTCachedCalculation_op_call_3()
{
    if (!cache.hasValue)
    {
        cache.value = (*inner)().hi;
        if (!cache.hasValue)
            cache.hasValue = true;
    }
    return cache.value;
}
}   // namespace f4m_140a14360

// @f4 0x140a143b0
// BSTCachedCalculation<<lambda_1450c01c3e179b6d033edd257f3ab47a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a143c0 {
extern "C" void* BSTCachedCalculation_op_call(void* self);

struct FUN_140a143c0_Struct {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    void* unk10;
};

extern "C" FUN_140a143c0_Struct* BSTCachedCalculation_op_call_6(FUN_140a143c0_Struct* self)
{
    if (self->unk08 == 0) {
        void* result = BSTCachedCalculation_op_call(self->unk10);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk00 = *reinterpret_cast<void**>(result);
        if (self->unk08 == 0) {
            self->unk08 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a143c0

// @f4 0x140a143f0
// BSTCachedCalculation<<lambda_1a1f376f9e3645b1e3cd57aee7ac123a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14400 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_1a1f376f_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_7(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_1a1f376f_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14400

// @f4 0x140a14430
// BSTCachedCalculation<<lambda_1c90b0f75606d5a99facb47ec222ed6a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14440 {
// src: reasoned name. The record the lookup returns; its byte at +4 is cached.
struct CachedByteSourceRecord {
    uint32_t unk00;  // 00
    uint8_t value;   // 04
};

class CachedByteKey;

CachedByteSourceRecord* BSTCachedCalculation_op_call_4(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_8(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call_4(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a14440

// @f4 0x140a14470
// BSTCachedCalculation<<lambda_2a04e074e365a5cb3761d51edc823ce2> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14480 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_2a04e074_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_9(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_2a04e074_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14480

// @f4 0x140a147c0
// BSTCachedCalculation<<lambda_452f79037f1baf9002b4889daae94808> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a147d0 {
// src: reasoned name. The record the lookup returns; its byte at +0x4 is cached.
struct CachedByteSourceRecord4 {
    char unk00[0x4];
    uint8_t value;   // 4
};

class CachedByteKey;

CachedByteSourceRecord4* BSTCachedCalculation_op_call_5(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_10(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call_5(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a147d0

// @f4 0x140a14800
// BSTCachedCalculation<<lambda_464fb8545ad2d1e4b5b55fcc0eb34869> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14810 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_464fb854_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_11(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_464fb854_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14810

// @f4 0x140a14840
// BSTCachedCalculation<<lambda_6c63619ad1e31aa10c16f26924c6c249> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14850 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_6c63619a_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_12(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_6c63619a_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14850

// @f4 0x140a14880
// BSTCachedCalculation<<lambda_6ea7338bfaf65a36697c7f4694dd3f7c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14890 {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* BSTCachedCalculation_op_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_13(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a14890

// @f4 0x140a148c0
// BSTCachedCalculation<<lambda_6f50c1c681271c464a4aef2ba94a2a43> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a148d0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_6f50c1c6_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_14(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_6f50c1c6_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a148d0

// @f4 0x140a14900
// BSTCachedCalculation<<lambda_750144627ce3cda796eafb0daa866af8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14910 {
class LazySource;

uint32_t* BSTCachedCalculation_op_call_5(LazySource* source);  // the value slot for the source

// src: reasoned name. A 32-bit value read on first use through the source held at +8.
struct LazyDerefWord {
    uint32_t value;        // 00
    bool present;          // 04
    char unk05[3];
    LazySource* source;    // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyDerefWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns its value.
inline uint32_t GetCached(LazyDerefWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_op_call_5(cache->source));
    }
    return cache->value;
}

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_W {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    LazyDerefWord* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_W* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Whether the inner value is between 1 and 6, computed
// the first time; returns the cache.
LazyTestOver_W* BSTCachedCalculation_op_call_15(LazyTestOver_W* test)
{
    if (!test->present) {
        LazyDerefWord* cache = test->inner;
        AssignCached(test, GetCached(cache) - 1 <= 5);
    }
    return test;
}
}   // namespace f4m_140a14910

// @f4 0x140a14970
// BSTCachedCalculation<<lambda_789b706ffa18db2f162609838837c1c8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14980 {
class LazySource;

uint32_t* BSTCachedCalculation_op_call_4(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_u32_4_ptr8* BSTCachedCalculation_op_call_16(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_op_call_4(cache->source));
    }
    return cache;
}
}   // namespace f4m_140a14980

// @f4 0x140a149f0
// BSTCachedCalculation<<lambda_863e09c6a098adfec9ab857e0ad0f5df> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14a00 {
class LazySource;

uint32_t* BSTCachedCalculation_op_call_5(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_u32_4_ptr8* BSTCachedCalculation_op_call_17(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_op_call_5(cache->source));
    }
    return cache;
}
}   // namespace f4m_140a14a00

// @f4 0x140a14a30
// BSTCachedCalculation<<lambda_8a64afcbe7eaa393d672becf32ca09da> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14a40 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_8a64afcb_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_op_call_18(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_8a64afcb_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14a40

// @f4 0x140a14a70
// BSTCachedCalculation<<lambda_a675ec88272b64bf64ac58ef6767cc29> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14a80 {
class HUDComponentBase {
public:
    bool IsWidgetDisplayEnabled() const;
};

struct InnerLambda;
extern "C" bool lambda_d6ba5849_op_call(InnerLambda* self);

struct InnerLambda {
    void* capture;
    bool operator()() {
        return lambda_d6ba5849_op_call(this);
    }
};

template <typename Fn>
class BSTCachedCalculation {
public:
    bool value;
    bool bCalculated;
    Fn fn;

    bool& operator()() {
        if (!bCalculated) {
            value = fn();
            if (!bCalculated) {
                bCalculated = true;
            }
        }
        return value;
    }
};

struct OuterLambda {
    BSTCachedCalculation<InnerLambda>* inner;
    const HUDComponentBase* hud;

    bool operator()() {
        if ((*inner)() && hud->IsWidgetDisplayEnabled()) {
            return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 0x140a14a80
template bool& BSTCachedCalculation<OuterLambda>::operator()();
}   // namespace f4m_140a14a80

// @f4 0x140a14ae0
// BSTCachedCalculation<<lambda_ba15a9ef8b732efa56b580080b2ad0c3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14af0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_ba15a9ef_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_19(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_ba15a9ef_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14af0

// @f4 0x140a14b20
// BSTCachedCalculation<<lambda_ce88a556878960dac250d62c29fc11ed> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14b30 {
// src: reasoned name. The record the lookup returns; its byte at +0xc is cached.
struct CachedByteSourceRecordc {
    char unk00[0xc];
    uint8_t value;   // c
};

class CachedByteKey;

CachedByteSourceRecordc* BSTCachedCalculation_op_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_20(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a14b30

// @f4 0x140a14b60
// BSTCachedCalculation<<lambda_d6ba5849b2cb581c720e1cfae7d6396b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14b70 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_d6ba5849_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_21(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_d6ba5849_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14b70

// @f4 0x140a14ba0
// BSTCachedCalculation<<lambda_e0edfe61a2006653a6065c1530e0757c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14bb0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_e0edfe61_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_op_call_22(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_e0edfe61_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bb0

// @f4 0x140a14be0
// BSTCachedCalculation<<lambda_e2dcf18fb68f1d629dcc12ee96553cee> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14bf0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint8_t lambda_e2dcf18f_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedByte {
    uint8_t value;  // 00
    bool present;   // 01
    char unk02[6];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedByte* BSTCachedCalculation_op_call_23(CachedByte* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_e2dcf18f_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a14bf0

// @f4 0x140a14c20
// BSTCachedCalculation<<lambda_f729c8d81003cfa60821a82fa9c49dc2> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14c30 {
struct CachedCondition;
struct CachedState;
struct EvaluationTarget;

struct ConditionEvaluator
{
    CachedCondition* prerequisite;
    EvaluationTarget* target;
    CachedState* state;
};

struct CachedCondition
{
    bool value;
    bool evaluated;
    ConditionEvaluator evaluator;
};

bool lambda_f729c8d8_op_call(ConditionEvaluator* evaluator);

CachedCondition* BSTCachedCalculation_op_call_24(CachedCondition* condition)
{
    if (!condition->evaluated)
    {
        condition->value = lambda_f729c8d8_op_call(&condition->evaluator);
        if (!condition->evaluated)
            condition->evaluated = true;
    }
    return condition;
}
}   // namespace f4m_140a14c30

// @f4 0x140a14c60
// BSTCachedCalculation<<lambda_ffbf4f07c97768a447499a381c1c08de> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a14c70 {
extern "C" void* BSTCachedCalculation_op_call(void* self);

struct Cls_140a14c70 {
    uint32_t value;
    uint8_t flag04;
    uint8_t unk_field_1[3];
    void* ptr08;
};

struct Node_140a14c70 {
    uint64_t value;
    uint8_t flag08;
    uint8_t unk_field_3[7];
    void* ptr10;
};

extern "C" Cls_140a14c70* BSTCachedCalculation_op_call_2(Cls_140a14c70* self)
{
    if (self->flag04 == 0) {
        Node_140a14c70* node = static_cast<Node_140a14c70*>(self->ptr08);
        if (node->flag08 == 0) {
            void* p = BSTCachedCalculation_op_call(node->ptr10);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            node->value = *static_cast<uint64_t*>(p);
            if (node->flag08 == 0) {
                node->flag08 = 1;
            }
        }
        self->value = static_cast<uint32_t>(node->value);
        if (self->flag04 == 0) {
            self->flag04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a14c70

// @f4 0x140a14ce0
// BSTEventSink<HUDExplosiveAmmoCounterData>::`scalar deleting destructor'
namespace f4m_140a14cf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDExplosiveAmmoCounterData;

// src: RTTI (BSTEventSink<HUDExplosiveAmmoCounterData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDExplosiveAmmoCounterData>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14cf0

// @f4 0x140a14d30
// BSTEventSink<PlayerAmmoCountEvent>::`scalar deleting destructor'
namespace f4m_140a14d40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerAmmoCountEvent;

// src: RTTI (BSTEventSink<PlayerAmmoCountEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerAmmoCountEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14d40

// @f4 0x140a14d80
// BSTEventSink<PlayerCrosshairModeEvent>::`scalar deleting destructor'
namespace f4m_140a14d90 {
class PlayerCrosshairModeEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct CrosshairModeEventSink : BSTEventSink<PlayerCrosshairModeEvent>
{
    CrosshairModeEventSink* BSTEventSink_scalar_deleting_destructor_3(uint32_t deletionFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CrosshairModeEventSink* CrosshairModeEventSink::BSTEventSink_scalar_deleting_destructor_3(uint32_t deletionFlags)
{
    BSTEventSink<PlayerCrosshairModeEvent>::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a14d90

// @f4 0x140a14dd0
// BSTEventSink<PlayerSetWeaponStateEvent>::`scalar deleting destructor'
namespace f4m_140a14de0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerSetWeaponStateEvent;

// src: RTTI (BSTEventSink<PlayerSetWeaponStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerSetWeaponStateEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14de0

// @f4 0x140a14e20
// BSTEventSink<PlayerWeaponReloadEvent>::`scalar deleting destructor'
namespace f4m_140a14e30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerWeaponReloadEvent;

// src: RTTI (BSTEventSink<PlayerWeaponReloadEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerWeaponReloadEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a14e30

// @f4 0x140a14e70
// BSTValueEventSink<PlayerAmmoCountEvent>::`scalar deleting destructor'
namespace f4m_140a14e80 {
extern "C" void* DAT_142d13f08;
extern "C" void* DAT_142d13ef0;
extern "C" void* DAT_145a60560;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void BSTEventSource_UnregisterSink_2(void* self, void* sink);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct BSTValueEventSink_140a14e80 {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
};

extern "C" BSTValueEventSink_140a14e80* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink_140a14e80* self, uint32_t flags)
{
    self->vtable = &DAT_142d13f08;
    void* reg = DAT_145a60560;
    if (reg != nullptr) {
        BSTEventSource_UnregisterSink_2(reinterpret_cast<uint8_t*>(reg) + 0x10, self);
    }
    if (self->unk10 != 0) {
        self->unk10 = 0;
    }
    self->vtable = &DAT_142d13ef0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140a14e80

// @f4 0x140a14f00
// BSTValueEventSink<PlayerCrosshairModeEvent>::`scalar deleting destructor'
namespace f4m_140a14f10 {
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

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is four bytes.
class PlayerCrosshairModeEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<PlayerCrosshairModeEvent>* DAT_145a60580;  // the event's value source

void BSTEventSource_UnregisterSink_3(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink()
{
    if (DAT_145a60580) {
        BSTEventSource_UnregisterSink_3(DAT_145a60580->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerCrosshairModeEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerCrosshairModeEvent>* BSTValueEventSink_scalar_deleting_destructor_2(BSTValueEventSink<PlayerCrosshairModeEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerCrosshairModeEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a14f10

// @f4 0x140a14f90
// BSTValueEventSink<PlayerSetWeaponStateEvent>::`scalar deleting destructor'
namespace f4m_140a14fa0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

extern const void* DAT_142d13f98[];
extern const void* DAT_142d13f80[];

struct WeaponStateSink
{
    const void* dispatch;
    uint32_t weaponState;
    bool hasValue;
};

struct WeaponStateListeners;
struct WeaponStateEventSource
{
    void* dispatch;
    void* eventContext;
    WeaponStateListeners& GetListeners()
    {
        return *reinterpret_cast<WeaponStateListeners*>(this + 1);
    }
};

extern WeaponStateEventSource* DAT_145a60590;
void BSTEventSource_UnregisterSink_4(WeaponStateListeners* listeners, WeaponStateSink* sink);

WeaponStateSink* BSTValueEventSink_scalar_deleting_destructor_3(WeaponStateSink* sink, uint32_t flags)
{
    sink->dispatch = DAT_142d13f98;
    WeaponStateEventSource* source = DAT_145a60590;
    if (source)
        BSTEventSource_UnregisterSink_4(&source->GetListeners(), sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->dispatch = DAT_142d13f80;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140a14fa0

// @f4 0x140a15020
// BSTValueEventSink<PlayerWeaponReloadEvent>::`scalar deleting destructor'
namespace f4m_140a15030 {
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

// src: RTTI (PlayerWeaponReloadEvent): the event; its value is one byte.
class PlayerWeaponReloadEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<PlayerWeaponReloadEvent>* DAT_145a60570;  // the event's value source

void BSTEventSource_UnregisterSink_5(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerWeaponReloadEvent>::~BSTValueEventSink()
{
    if (DAT_145a60570) {
        BSTEventSource_UnregisterSink_5(DAT_145a60570->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerWeaponReloadEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerWeaponReloadEvent>* BSTValueEventSink_scalar_deleting_destructor_4(BSTValueEventSink<PlayerWeaponReloadEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerWeaponReloadEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a15030

// @f4 0x140a150b0
// BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::`scalar deleting destructor'
namespace f4m_140a150c0 {
extern void* DAT_145a60558;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDExplosiveAmmoCounterData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDExplosiveAmmoCounterData(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60558 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a150c0

// @f4 0x140a15120
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::`scalar deleting destructor'
namespace f4m_140a15130 {
extern void* DAT_145a60568;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerAmmoCountEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerAmmoCountEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60568 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a15130

// @f4 0x140a15190
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::`scalar deleting destructor'
namespace f4m_140a151a0 {
extern void* DAT_145a60588;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerCrosshairModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerCrosshairModeEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60588 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a151a0

// @f4 0x140a15200
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::`scalar deleting destructor'
namespace f4m_140a15210 {
extern void* DAT_145a60598;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerSetWeaponStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerSetWeaponStateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60598 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a15210

// @f4 0x140a15270
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::`scalar deleting destructor'
namespace f4m_140a15280 {
// Virtual slot 0 of the player weapon reload value-event source: tears the event source down and,
// when asked to, frees the instance through the memory manager.
// src: RTTI

extern void* DAT_142c4b900[];          // vtable of the sink base
extern void* DAT_145a60578;            // the singleton slot holding this instance
extern unsigned char DAT_1438cc980[];  // memory manager initialization buffer
extern unsigned DAT_1438cce00;         // memory manager initialization fence

void BSTEventSource_dtor_5(void* source);  // ~BSTEventSource<...>
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);

// BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>  src: PDB 1.10.155
struct BSTValueRequestSource
{
    char state[8];
};

// The singleton base carries the vtable, the event source follows it.  src: PDB 1.10.155
struct BSTGlobalEventSource
{
    void** __vftable;
    __int64 unk08;
    BSTValueRequestSource source;
};

void* BSTGlobalEvent_EventSource_scalar_deleting_destructor(BSTGlobalEventSource* self, int flags)
{
    BSTEventSource_dtor_5(&self->source);
    self->__vftable = DAT_142c4b900;
    DAT_145a60578 = nullptr;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140a15280

// @f4 0x140a152e0
// BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::`scalar deleting destructor'
namespace f4m_140a152f0 {
extern void* DAT_145a60560;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_6(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerAmmoCountEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerAmmoCountEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_6(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60560 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a152f0

// @f4 0x140a15350
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::`scalar deleting destructor'
namespace f4m_140a15360 {
extern void* DAT_145a60580;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_7(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerCrosshairModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerCrosshairModeEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_7(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60580 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a15360

// @f4 0x140a153c0
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::`scalar deleting destructor'
namespace f4m_140a153d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60590;

struct EventSource140a153d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a153d0* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_8(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a153d0* EventSource140a153d0::BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags)
{
    BSTEventSource_dtor_8(source);
    vftable = DAT_142c4b900;
    DAT_145a60590 = NULL;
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
}   // namespace f4m_140a153d0

// @f4 0x140a15430
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::`scalar deleting destructor'
namespace f4m_140a15440 {
extern void* DAT_145a60570;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_9(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPlayerWeaponReloadEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPlayerWeaponReloadEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_9(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60570 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a15440

// @f4 0x140a154a0
// BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140a154b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x8.
struct OptionalHolderF8 {
    char unk00[0x8];
    bool present;  // 8
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF8* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor(OptionalHolderF8* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a154b0

// @f4 0x140a154f0
// BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140a15500 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_2: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_2(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140a15500

// @f4 0x140a15540
// BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140a15550 {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_3: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_3(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140a15550

// @f4 0x140a15590
// HUDAmmoCounter::`scalar deleting destructor'
namespace f4m_140a155a0 {
void HUDAmmoCounter_dtor(void* object);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// Scalar deleting destructor: runs the destructor, then returns the memory to the pool when asked.
void* HUDAmmoCounter_scalar_deleting_destructor(void* object, uint32_t flags)
{
    HUDAmmoCounter_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a155a0

// @f4 0x140a155f0
// HUDExplosiveAmmoCounter::`scalar deleting destructor'
namespace f4m_140a15600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDExplosiveAmmoCounter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDExplosiveAmmoCounter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDExplosiveAmmoCounter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a15600

// @f4 0x140a15650
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a15660 {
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
}   // namespace f4m_140a15660

// @f4 0x140a156b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a156c0 {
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
}   // namespace f4m_140a156c0

// @f4 0x140a15710
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a15720 {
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
}   // namespace f4m_140a15720

// @f4 0x140a15770
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a15780 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a15780

// @f4 0x140a157d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a157e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a157e0

// @f4 0x140a15830
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a15840 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a15840

// @f4 0x140a15890
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a158a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a158a0

// @f4 0x140a158f0
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a15900 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_8(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a15900

// @f4 0x140a15950
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a15960 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_9(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a15960

// @f4 0x140a159b0
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a159c0 {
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
}   // namespace f4m_140a159c0

// @f4 0x140a159f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15a00 {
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
}   // namespace f4m_140a15a00

// @f4 0x140a15a30
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15a40 {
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
}   // namespace f4m_140a15a40

// @f4 0x140a15a70
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15a80 {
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
}   // namespace f4m_140a15a80

// @f4 0x140a15ab0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15ac0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a15ac0

// @f4 0x140a15af0
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15b00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_6(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a15b00

// @f4 0x140a15b30
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15b40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_7(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a15b40

// @f4 0x140a15b70
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15b80 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_8(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a15b80

// @f4 0x140a15bb0
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a15bc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_9(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a15bc0

// @f4 0x140a15c00
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15c10 {
struct BSTEventSinkHUDExplosiveAmmoCounterData;  // BSTEventSink<HUDExplosiveAmmoCounterData>

// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDExplosiveAmmoCounterDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15c10

// @f4 0x140a15c30
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15c40 {
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerAmmoCountEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15c40

// @f4 0x140a15c60
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15c70 {
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerCrosshairModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15c70

// @f4 0x140a15c90
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15ca0 {
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerSetWeaponStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15ca0

// @f4 0x140a15cc0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15cd0 {
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerWeaponReloadEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15cd0

// @f4 0x140a15cf0
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15d00 {
struct BSTEventSinkPlayerAmmoCountEvent;  // BSTEventSink<PlayerAmmoCountEvent>

// BSTArray<BSTEventSink<PlayerAmmoCountEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAmmoCountEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerAmmoCountEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15d00

// @f4 0x140a15d20
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15d30 {
struct BSTEventSinkPlayerCrosshairModeEvent;  // BSTEventSink<PlayerCrosshairModeEvent>

// BSTArray<BSTEventSink<PlayerCrosshairModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCrosshairModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCrosshairModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15d30

// @f4 0x140a15d50
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15d60 {
struct BSTEventSinkPlayerSetWeaponStateEvent;  // BSTEventSink<PlayerSetWeaponStateEvent>

// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerSetWeaponStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15d60

// @f4 0x140a15d80
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a15d90 {
struct BSTEventSinkPlayerWeaponReloadEvent;  // BSTEventSink<PlayerWeaponReloadEvent>

// BSTArray<BSTEventSink<PlayerWeaponReloadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerWeaponReloadEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a15d90

// @f4 0x140a15e50
// BSTValueEventSink<PlayerAmmoCountEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a15e60 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct PlayerAmmoCounts {
    uint32_t ClipAmmo;
    uint32_t ReserveAmmo;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<PlayerAmmoCounts> OptionalValue;     // +0x00
        bool EventReceived;     // +0x0c
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x18
};

// src: PC_PDB_2019 0x140a15e60
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData
BSTValueEventSink<PlayerAmmoCountEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a15e60

// @f4 0x140a15ef0
// BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a15f00 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

enum CrosshairMode { kCrosshairModeNone = 0 };

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class PlayerCrosshairModeEvent : public BSTValueEvent<CrosshairMode> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<CrosshairMode> OptionalValue;     // +0x00
        bool EventReceived;                           // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a15f00
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData
BSTValueEventSink<PlayerCrosshairModeEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a15f00

// @f4 0x140a15f90
// BSTValueEventSink<PlayerSetWeaponStateEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a15fa0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

enum WEAPON_STATE { kWeaponStateSheathed = 0 };

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class PlayerSetWeaponStateEvent : public BSTValueEvent<WEAPON_STATE> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<WEAPON_STATE> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140a15fa0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerSetWeaponStateEvent>::BSTEventValueData
BSTValueEventSink<PlayerSetWeaponStateEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a15fa0

// @f4 0x140a16030
// BSTValueEventSink<PlayerWeaponReloadEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a16040 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a16040

// @f4 0x140a16410
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a16420 {
struct ManagedObject;

struct ManagedObjectDispatch
{
    void (*destroy)(ManagedObject* object, uint32_t deletionFlags);
};

struct ManagedObject
{
    const ManagedObjectDispatch* dispatch;
};

extern ManagedObject* DAT_145a60558;

void BSTSingletonSDM_KillSDM()
{
    ManagedObject* object = DAT_145a60558;
    if (object)
    {
        object->dispatch->destroy(object, 0);
        DAT_145a60558 = 0;
    }
}
}   // namespace f4m_140a16420

// @f4 0x140a16440
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a16450 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent* g_145a60568;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSingleton::KillSDM()
{
    if (g_145a60568) {
        g_145a60568->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
        g_145a60568 = nullptr;
    }
}
}   // namespace f4m_140a16450

// @f4 0x140a16470
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a16480 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent* g_145a60588;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSingleton::KillSDM()
{
    if (g_145a60588) {
        g_145a60588->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
        g_145a60588 = nullptr;
    }
}
}   // namespace f4m_140a16480

// @f4 0x140a164a0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a164b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent* g_145a60598;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSingleton::KillSDM()
{
    if (g_145a60598) {
        g_145a60598->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
        g_145a60598 = nullptr;
    }
}
}   // namespace f4m_140a164b0

// @f4 0x140a164d0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a164e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent* g_145a60578;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSingleton::KillSDM()
{
    if (g_145a60578) {
        g_145a60578->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
        g_145a60578 = nullptr;
    }
}
}   // namespace f4m_140a164e0

// @f4 0x140a16500
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a16510 {
struct ManagedObject;
struct ManagedObjectDispatch
{
    void (*destroy)(ManagedObject* object, uint32_t flags);
};

struct ManagedObject
{
    const ManagedObjectDispatch* dispatch;
};

extern ManagedObject* DAT_145a60560;

void BSTSingletonSDM_KillSDM_2()
{
    if (DAT_145a60560)
    {
        DAT_145a60560->dispatch->destroy(DAT_145a60560, 0);
        DAT_145a60560 = 0;
    }
}
}   // namespace f4m_140a16510

// @f4 0x140a16530
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a16540 {
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent* g_145a60580;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSingleton::KillSDM()
{
    if (g_145a60580) {
        g_145a60580->~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
        g_145a60580 = nullptr;
    }
}
}   // namespace f4m_140a16540

// @f4 0x140a16560
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a16570 {
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent* g_145a60590;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSingleton::KillSDM()
{
    if (g_145a60590) {
        g_145a60590->~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
        g_145a60590 = nullptr;
    }
}
}   // namespace f4m_140a16570

// @f4 0x140a16590
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a165a0 {
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent* g_145a60570;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSingleton::KillSDM()
{
    if (g_145a60570) {
        g_145a60570->~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
        g_145a60570 = nullptr;
    }
}
}   // namespace f4m_140a165a0

// @f4 0x140a165c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a165d0 {
// BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData();
};

extern BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData* g_145a60558;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>>>>
struct BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterDataSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterDataSingleton::KillSDM()
{
    if (g_145a60558) {
        g_145a60558->~BSTGlobalEvent_EventSourceHUDExplosiveAmmoCounterData();
        g_145a60558 = nullptr;
    }
}
}   // namespace f4m_140a165d0

// @f4 0x140a165f0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCount   bstsingleton.h:128
namespace f4m_140a16600 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent* g_145a60568;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEventSDMBase::KillSDM()
{
    if (g_145a60568) {
        g_145a60568->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerAmmoCountEvent();
        g_145a60568 = nullptr;
    }
}
}   // namespace f4m_140a16600

// @f4 0x140a16620
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCross   bstsingleton.h:128
namespace f4m_140a16630 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent* g_145a60588;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEventSDMBase::KillSDM()
{
    if (g_145a60588) {
        g_145a60588->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCrosshairModeEvent();
        g_145a60588 = nullptr;
    }
}
}   // namespace f4m_140a16630

// @f4 0x140a16650
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetW   bstsingleton.h:128
namespace f4m_140a16660 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent* g_145a60598;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEventSDMBase::KillSDM()
{
    if (g_145a60598) {
        g_145a60598->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerSetWeaponStateEvent();
        g_145a60598 = nullptr;
    }
}
}   // namespace f4m_140a16660

// @f4 0x140a16680
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeapon   bstsingleton.h:128
namespace f4m_140a16690 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent* g_145a60578;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEventSDMBase::KillSDM()
{
    if (g_145a60578) {
        g_145a60578->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerWeaponReloadEvent();
        g_145a60578 = nullptr;
    }
}
}   // namespace f4m_140a16690

// @f4 0x140a166b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a166c0 {
// BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerAmmoCountEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerAmmoCountEvent();
};

extern BSTGlobalEvent_EventSourcePlayerAmmoCountEvent* g_145a60560;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerAmmoCountEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerAmmoCountEventSingleton::KillSDM()
{
    if (g_145a60560) {
        g_145a60560->~BSTGlobalEvent_EventSourcePlayerAmmoCountEvent();
        g_145a60560 = nullptr;
    }
}
}   // namespace f4m_140a166c0

// @f4 0x140a166e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a166f0 {
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent* g_145a60580;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCrosshairModeEventSDMBase::KillSDM()
{
    if (g_145a60580) {
        g_145a60580->~BSTGlobalEvent_EventSourcePlayerCrosshairModeEvent();
        g_145a60580 = nullptr;
    }
}
}   // namespace f4m_140a166f0

// @f4 0x140a16710
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a16720 {
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
};

extern BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent* g_145a60590;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerSetWeaponStateEventSDMBase::KillSDM()
{
    if (g_145a60590) {
        g_145a60590->~BSTGlobalEvent_EventSourcePlayerSetWeaponStateEvent();
        g_145a60590 = nullptr;
    }
}
}   // namespace f4m_140a16720

// @f4 0x140a16740
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a16750 {
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
};

extern BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent* g_145a60570;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerWeaponReloadEventSDMBase::KillSDM()
{
    if (g_145a60570) {
        g_145a60570->~BSTGlobalEvent_EventSourcePlayerWeaponReloadEvent();
        g_145a60570 = nullptr;
    }
}
}   // namespace f4m_140a16750

// @f4 0x140a16770
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a16780 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16780

// @f4 0x140a167a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a167b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a167b0

// @f4 0x140a167d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a167e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_3(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a167e0

// @f4 0x140a16800
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a16810 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_4(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16810

// @f4 0x140a16830
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a16840 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_5(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16840

// @f4 0x140a16860
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a16870 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_6(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16870

// @f4 0x140a16890
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a168a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_7(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a168a0

// @f4 0x140a168c0
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a168d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_8(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a168d0

// @f4 0x140a168f0
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a16900 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_9(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a16900

// @f4 0x140a16920
// BSTEventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::Notify   bstevent.h:207
namespace f4m_140a16930 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a16930Functor {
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
        Unknown140a16930Functor functor;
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

class UnknownEvent140a16930;
class Unknown140a16930;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a16930 {
public:
    virtual ~UnknownSink140a16930();
    virtual int ProcessEvent(const UnknownEvent140a16930* event, Unknown140a16930* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a16930 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a16930*> sinks;
    BSTArray<UnknownSink140a16930*> pendingRegisters;
    BSTArray<UnknownSink140a16930*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a16930* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a16930::BSTEventSource_Notify(const UnknownEvent140a16930* event)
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
}   // namespace f4m_140a16930

// @f4 0x140a16c20
// BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::Notify   bstevent.h:207
namespace f4m_140a16c30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a16c30Functor {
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
        Unknown140a16c30Functor functor;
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

class UnknownEvent140a16c30;
class Unknown140a16c30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a16c30 {
public:
    virtual ~UnknownSink140a16c30();
    virtual int ProcessEvent(const UnknownEvent140a16c30* event, Unknown140a16c30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a16c30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a16c30*> sinks;
    BSTArray<UnknownSink140a16c30*> pendingRegisters;
    BSTArray<UnknownSink140a16c30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a16c30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a16c30::BSTEventSource_Notify_2(const UnknownEvent140a16c30* event)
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
}   // namespace f4m_140a16c30

// @f4 0x140a16f20
// BSTEventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::Notify   bstevent.h:207
namespace f4m_140a16f30 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a16f30Functor {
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
        Unknown140a16f30Functor functor;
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

class UnknownEvent140a16f30;
class Unknown140a16f30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a16f30 {
public:
    virtual ~UnknownSink140a16f30();
    virtual int ProcessEvent(const UnknownEvent140a16f30* event, Unknown140a16f30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a16f30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a16f30*> sinks;
    BSTArray<UnknownSink140a16f30*> pendingRegisters;
    BSTArray<UnknownSink140a16f30*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140a16f30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a16f30::BSTEventSource_Notify_3(const UnknownEvent140a16f30* event)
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
}   // namespace f4m_140a16f30

// @f4 0x140a17220
// BSTEventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::Notify   bstevent.h:207
namespace f4m_140a17230 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a17230Functor {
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
        Unknown140a17230Functor functor;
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

class UnknownEvent140a17230;
class Unknown140a17230;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a17230 {
public:
    virtual ~UnknownSink140a17230();
    virtual int ProcessEvent(const UnknownEvent140a17230* event, Unknown140a17230* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a17230 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a17230*> sinks;
    BSTArray<UnknownSink140a17230*> pendingRegisters;
    BSTArray<UnknownSink140a17230*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140a17230* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a17230::BSTEventSource_Notify_4(const UnknownEvent140a17230* event)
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
}   // namespace f4m_140a17230

// @f4 0x140a17600
// BSTValueEventSink<PlayerAmmoCountEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a17610 {
struct LockGuard140a17610 {
    BSSpinLock* m_lock;
    LockGuard140a17610(BSSpinLock* lock) : m_lock(lock) {
        m_lock->Lock(0);
    }
    ~LockGuard140a17610() {
        if (m_lock) {
            m_lock->Unlock();
        }
    }
};

struct Opt140a17610 {
    uint64_t m_o0;
    uint8_t m_o8;
};

struct Obj140a17610 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint8_t m_o10;
    uint8_t m_o11;
    uint16_t m_o12;
    uint8_t m_o14;
    BSSpinLock m_o18;
};

void BSTValueEventSink_OnEventReceived(Obj140a17610* pThis, const Opt140a17610* pArg) {
    LockGuard140a17610 guard(&pThis->m_o18);
    Opt140a17610* pDst = (Opt140a17610*)&pThis->m_o8;
    if (pArg != pDst) {
        if (pArg->m_o8) {
            if (pDst->m_o8) {
                pDst->m_o0 = pArg->m_o0;
            } else {
                pDst->m_o0 = pArg->m_o0;
                pDst->m_o8 = 1;
            }
        } else if (pDst->m_o8) {
            pDst->m_o8 = 0;
        }
    }
    pThis->m_o14 = 1;
}
}   // namespace f4m_140a17610

// @f4 0x140a176a0
// BSTValueEventSink<PlayerCrosshairModeEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a176b0 {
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

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is four bytes.
class PlayerCrosshairModeEvent {
public:
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<PlayerCrosshairModeEvent>, called from its ProcessEvent at 0x140a178a0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_2(ValueEventSinkFields<PlayerCrosshairModeEvent>* sink, const OptionalEventValue<PlayerCrosshairModeEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a176b0

// @f4 0x140a17740
// BSTValueEventSink<PlayerSetWeaponStateEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a17750 {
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

// src: RTTI (PlayerSetWeaponStateEvent): the event; its value is four bytes.
class PlayerSetWeaponStateEvent {
public:
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<PlayerSetWeaponStateEvent>, called from its ProcessEvent at 0x140a178b0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_3(ValueEventSinkFields<PlayerSetWeaponStateEvent>* sink, const OptionalEventValue<PlayerSetWeaponStateEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a17750

// @f4 0x140a177e0
// BSTValueEventSink<PlayerWeaponReloadEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a177f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventValueData  // src: PDB 1.10.155
{
    uint8_t value;        // OptionalValue._Val
    uint8_t hasValue;     // OptionalValue.hasValue
    bool EventReceived;
};

struct BSTValueEventSink_PlayerWeaponReloadEvent  // src: PDB 1.10.155
{
    void* vftable;                        // BSTEventSink base
    BSTEventValueData EventDataStruct;    // +8
    uint8_t pad0;                         // +0xb
    BSSpinLock DataLock;                  // +0xc

    void BSTValueEventSink_OnEventReceived_4(BSTEventValueData* arRHS);
};

// BSTValueEventSink<PlayerWeaponReloadEvent>::OnEventReceived  // src: PDB 1.10.155
void BSTValueEventSink_PlayerWeaponReloadEvent::BSTValueEventSink_OnEventReceived_4(BSTEventValueData* arRHS)
{
    BSSpinLock* p_DataLock = &this->DataLock;
    BSSpinLock_Lock(&this->DataLock, nullptr);

    BSTEventValueData* eventData = &this->EventDataStruct;
    if (arRHS != eventData)
    {
        if (arRHS->hasValue)
        {
            bool wasSet = !eventData->hasValue;
            eventData->value = arRHS->value;
            if (wasSet)
                eventData->hasValue = true;
        }
        else if (eventData->hasValue)
        {
            eventData->hasValue = false;
        }
    }
    this->EventDataStruct.EventReceived = true;

    if (p_DataLock != nullptr)
    {
        long lockCount = p_DataLock->lockCount;
        if (lockCount - 1 == 0)
        {
            p_DataLock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, 0, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
}
}   // namespace f4m_140a177f0

// @f4 0x140a17880
// BSTValueEventSink<PlayerAmmoCountEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a17890 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a17890

// @f4 0x140a17890
// BSTValueEventSink<PlayerCrosshairModeEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a178a0 {
void BSTValueEventSink_OnEventReceived_2();

int BSTValueEventSink_ProcessEvent_2()
{
    BSTValueEventSink_OnEventReceived_2();
    return 0;
}
}   // namespace f4m_140a178a0

// @f4 0x140a178a0
// BSTValueEventSink<PlayerSetWeaponStateEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a178b0 {
void BSTValueEventSink_OnEventReceived_3();

int BSTValueEventSink_ProcessEvent_3()
{
    BSTValueEventSink_OnEventReceived_3();
    return 0;
}
}   // namespace f4m_140a178b0

// @f4 0x140a178b0
// BSTValueEventSink<PlayerWeaponReloadEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a178c0 {
void BSTValueEventSink_OnEventReceived_4();

int BSTValueEventSink_ProcessEvent_4()
{
    BSTValueEventSink_OnEventReceived_4();
    return 0;
}
}   // namespace f4m_140a178c0

// @f4 0x140a178c0
// BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a178d0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60558;
void BSTEventSource_UnregisterSink_6(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_6(target, source);
    if (DAT_145a60558) {
        DAT_145a60558->Destroy(false);
        DAT_145a60558 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a178d0

// @f4 0x140a17900
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17910 {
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
class PlayerAmmoCountEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent > >* g_145a60568;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAmmoCountEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60568) {
        g_145a60568->~EventSource();
        g_145a60568 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17910

// @f4 0x140a17940
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17950 {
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
class PlayerCrosshairModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent > >* g_145a60588;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60588) {
        g_145a60588->~EventSource();
        g_145a60588 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17950

// @f4 0x140a17980
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17990 {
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
class PlayerSetWeaponStateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent > >* g_145a60598;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerSetWeaponStateEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60598) {
        g_145a60598->~EventSource();
        g_145a60598 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17990

// @f4 0x140a179c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a179d0 {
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
class PlayerWeaponReloadEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent > >* g_145a60578;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerWeaponReloadEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60578) {
        g_145a60578->~EventSource();
        g_145a60578 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a179d0

// @f4 0x140a17a00
// BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17a10 {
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

class PlayerAmmoCountEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<PlayerAmmoCountEvent >* g_145a60560;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerAmmoCountEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60560) {
        g_145a60560->~EventSource();
        g_145a60560 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17a10

// @f4 0x140a17a40
// BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17a50 {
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

class PlayerCrosshairModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent >* g_145a60580;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60580) {
        g_145a60580->~EventSource();
        g_145a60580 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17a50

// @f4 0x140a17a80
// BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17a90 {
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

class PlayerSetWeaponStateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent >* g_145a60590;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerSetWeaponStateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60590) {
        g_145a60590->~EventSource();
        g_145a60590 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17a90

// @f4 0x140a17ac0
// BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a17ad0 {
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

class PlayerWeaponReloadEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent >* g_145a60570;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a60570) {
        g_145a60570->~EventSource();
        g_145a60570 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a17ad0

// @f4 0x140a18080
// BSTEventSource<HUDExplosiveAmmoCounterData>::RegisterSink   bstevent.h:131
namespace f4m_140a18090 {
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
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a18090

// @f4 0x140a18230
// BSTEventSource<PlayerAmmoCountEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a18240 {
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
}   // namespace f4m_140a18240

// @f4 0x140a183e0
// BSTEventSource<PlayerCrosshairModeEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a183f0 {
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
    source->lock.Unlock();
}
}   // namespace f4m_140a183f0

// @f4 0x140a18590
// BSTEventSource<PlayerSetWeaponStateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a185a0 {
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
void BSTEventSource_RegisterSink_3(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a185a0

// @f4 0x140a18740
// BSTEventSource<PlayerWeaponReloadEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a18750 {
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
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a18750

// @f4 0x140a188f0
// BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18900 {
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
}   // namespace f4m_140a18900

// @f4 0x140a18950
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerAmmoCountEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18960 {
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
}   // namespace f4m_140a18960

// @f4 0x140a189b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a189c0 {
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
}   // namespace f4m_140a189c0

// @f4 0x140a18a10
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerSetWeaponStateEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18a20 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a18a20

// @f4 0x140a18a70
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerWeaponReloadEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18a80 {
void BSTArray_RemoveFast_5(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a18a80

// @f4 0x140a18ad0
// BSTArray<BSTEventSink<PlayerAmmoCountEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18ae0 {
void BSTArray_RemoveFast_6(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a18ae0

// @f4 0x140a18b30
// BSTArray<BSTEventSink<PlayerCrosshairModeEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18b40 {
void BSTArray_RemoveFast_7(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a18b40

// @f4 0x140a18b90
// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18ba0 {
void BSTArray_RemoveFast_8(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a18ba0

// @f4 0x140a18bf0
// BSTArray<BSTEventSink<PlayerWeaponReloadEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a18c00 {
void BSTArray_RemoveFast_9(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a18c00

// @f4 0x140a18c50
// BSStringT<char,64,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140a18c60 {
void BSStringT_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140a19880.
void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    BSStringT_VSPrintF(target, format, arguments);
}
}   // namespace f4m_140a18c60

// @f4 0x140a18c80
// BSStringT<char,64,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140a18c90 {
struct _140a18c90_StaticString {
    char buf[0x40];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140a18c90(const char* src, size_t maxLen);
};


bool _140a18c90_StaticString::Set_140a18c90(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x40;
        if (maxLen > 0x40) {
            maxLen = 0x40;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140a18c90

// @f4 0x140a19050
// BSTEventSource<HUDExplosiveAmmoCounterData>::UnregisterSink   bstevent.h:166
namespace f4m_140a19060 {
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
}   // namespace f4m_140a19060

// @f4 0x140a191f0
// BSTEventSource<PlayerAmmoCountEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a19200 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_6(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_6(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a19200

// @f4 0x140a19390
// BSTEventSource<PlayerCrosshairModeEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a193a0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_7(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_7(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a193a0

// @f4 0x140a19530
// BSTEventSource<PlayerSetWeaponStateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a19540 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_8(void* array, uint32_t index, uint32_t count);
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

    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_8(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a19540

// @f4 0x140a196d0
// BSTEventSource<PlayerWeaponReloadEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a196e0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_9(void* array, uint32_t index, uint32_t count);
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

    void BSTEventSource_UnregisterSink_5(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_5(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_9(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a196e0

// @f4 0x140a19870
// BSStringT<char,64,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140a19880 {
struct FixedString64_140a19880 {
    uint64_t b00;
    uint64_t b08;
    uint64_t b10;
    uint64_t b18;
    uint64_t b20;
    uint64_t b28;
    uint64_t b30;
    uint64_t b38;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString64_140a19880::BSStringT_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 64;
        if (needed > 64) {
            needed = 64;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_140a19880

// @f4 0x142a78490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a784a0 {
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
}   // namespace f4m_142a784a0

// @f4 0x142a784c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a784d0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a784d0

// @f4 0x142a784d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a784e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a784e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a784e0

// @f4 0x142a78520
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a78530 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a78530

// @f4 0x142a78530
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a78540 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a78540

// @f4 0x142a78540
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a78550 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a78550

// @f4 0x142bc8020
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8030 {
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
void DestroyNiPtrArray_142bc8030() {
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
}   // namespace f4m_142bc8030

// @f4 0x142bc8080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc8090

// @f4 0x142bc8090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc80a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc80a0
