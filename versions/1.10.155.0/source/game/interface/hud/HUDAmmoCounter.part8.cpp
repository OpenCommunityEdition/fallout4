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
