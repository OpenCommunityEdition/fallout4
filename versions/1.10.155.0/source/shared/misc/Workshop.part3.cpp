#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401ee000
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401ee010 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ee010

// @f4 0x1401ee050
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401ee060 {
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
}   // namespace f4m_1401ee060

// @f4 0x1401ee0c0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1401ee0d0 {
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
}   // namespace f4m_1401ee0d0

// @f4 0x1401ee120
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1401ee130 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401ee130;

class Checker_1401ee130 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401ee130* a_item);  // 20
};

struct Callback_1401ee130 {
    bool*              result;   // 00
    Checker_1401ee130* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_1401ee130* a_item);
};

uint32_t Callback_1401ee130::lambda_8070c6ed_op_call(void* a_key, Item_1401ee130* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401ee130

// @f4 0x1401ee660
// Workshop::FindNearbyWorkshop   workshop.cpp:15269
namespace f4m_1401ee670 {
class TESObjectREFR;

class Workshop
{
public:
    enum StartWorkshopStatus : uint8_t
    {
        kNone = 0,
        kStarted = 1,
        kAlreadyOwned = 2,
        kBlocked = 3
    };

    static TESObjectREFR* FindNearbyWorkshop(StartWorkshopStatus& arStatus);
};

extern TESObjectREFR* pPlayer_f;
extern uint8_t Workshop_bEnabled;

extern "C" TESObjectREFR* Workshop_FindNearestValidWorkshop(const TESObjectREFR& object);
extern "C" bool TESObjectREFR_IsActivationBlocked(const TESObjectREFR* object);
extern "C" bool PlayerCharacter_IsGodMode();

// src: PC_PDB_2019 0x1401ee670
TESObjectREFR* Workshop::FindNearbyWorkshop(StartWorkshopStatus& arStatus)
{
    arStatus = kStarted;
    TESObjectREFR* workshop = Workshop_FindNearestValidWorkshop(*pPlayer_f);
    if (workshop) {
        if (Workshop_bEnabled != 0) {
            arStatus = kAlreadyOwned;
        } else if (TESObjectREFR_IsActivationBlocked(workshop) && !PlayerCharacter_IsGodMode()) {
            arStatus = kBlocked;
        } else {
            arStatus = kNone;
        }
    }
    return workshop;
}
}   // namespace f4m_1401ee670

// @f4 0x1401ee6e0
// Workshop::StartNearbyWorkshop   workshop.cpp:15293
namespace f4m_1401ee6f0 {
extern uint64_t pPlayer_f;
extern uint8_t Workshop_bEnabled;
extern uint8_t Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;

void* Workshop_FindNearbyWorkshop();
void Workshop_ContextData_ctor(void* buffer, uint64_t value);
void Workshop_StartWorkshop(void* object);

struct Header_1401ee6f0
{
    uint8_t flag;
};

void* Workshop_StartNearbyWorkshop(Header_1401ee6f0* header)
{
    void* object = Workshop_FindNearbyWorkshop();
    if (object != 0 && header->flag == 0)
    {
        uint8_t buffer[0x30];
        Workshop_ContextData_ctor(buffer, pPlayer_f);
        if (Workshop_bEnabled == 0)
        {
            Workshop_StartWorkshop(object);
        }
        else
        {
            Workshop_ExitSignaled = 1;
            Workshop_AllowReentryOnExit = 1;
        }
        return object;
    }
    return object;
}
}   // namespace f4m_1401ee6f0

// @f4 0x1401ee7c0
// Workshop::GetGeneratedPower   workshop.cpp:14162
namespace f4m_1401ee7d0 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[832];
    uint64_t m_uField0x340;  // 0x340
};

// src: reasoned name
int Workshop_GetGeneratedPower(Self* self)
{
    Object* object = (Object*)BSTSingletonImplicit_QInstance(self);
    return (int)self->m_kField58.Method(object->m_uField0x340);
}
}   // namespace f4m_1401ee7d0

// @f4 0x1401ee800
// Workshop::GetFood   workshop.cpp:14167
namespace f4m_1401ee810 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[856];
    uint64_t m_uField0x358;  // 0x358
};

// src: reasoned name
int Workshop_GetFood(Self* self)
{
    Object* object = (Object*)BSTSingletonImplicit_QInstance(self);
    return (int)self->m_kField58.Method(object->m_uField0x358);
}
}   // namespace f4m_1401ee810

// @f4 0x1401ee840
// Workshop::GetWater   workshop.cpp:14172
namespace f4m_1401ee850 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[864];
    uint64_t m_uField0x360;  // 0x360
};

// src: reasoned name
int Workshop_GetWater(Self* self)
{
    Object* object = (Object*)BSTSingletonImplicit_QInstance(self);
    return (int)self->m_kField58.Method(object->m_uField0x360);
}
}   // namespace f4m_1401ee850

// @f4 0x1401ee880
// Workshop::GetBeds   workshop.cpp:14177
namespace f4m_1401ee890 {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x18];
    float (*m_pfn18)(void* aSelf, void* aArg);  // 0x18
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x370];
    void* m_p370;  // 0x370
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Workshop_GetBeds(Self* self)
{
    Object* obj = (Object*)BSTSingletonImplicit_QInstance(self);
    float value = self->m_inner.m_pVtbl->m_pfn18(&self->m_inner, obj->m_p370);
    return (int)value;
}
}   // namespace f4m_1401ee890

// @f4 0x1401ee8c0
// Workshop::GetSafety   workshop.cpp:14182
namespace f4m_1401ee8d0 {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x08];
    float (*m_pfn8)(void* aSelf, void* aArg);  // 0x08
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x368];
    void* m_p368;  // 0x368
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Workshop_GetSafety(Self* self)
{
    Object* obj = (Object*)BSTSingletonImplicit_QInstance(self);
    float value = self->m_inner.m_pVtbl->m_pfn8(&self->m_inner, obj->m_p368);
    return (int)value;
}
}   // namespace f4m_1401ee8d0

// @f4 0x1401ee900
// Workshop::GetPopulation   workshop.cpp:14187
namespace f4m_1401ee910 {
class ValueSource {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual float GetValue(void* context);
};

extern void* DAT_1459dc670;

struct ValueHolder {
    int32_t Workshop_GetPopulation();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Reads the value for the current context as an integer.
int32_t ValueHolder::Workshop_GetPopulation() {
    void* context = DAT_1459dc670;
    if (context) {
        return static_cast<int32_t>(source.GetValue(context));
    }
    return 0;
}
}   // namespace f4m_1401ee910

// @f4 0x1401ee940
// Workshop::GetHappiness   workshop.cpp:14203
namespace f4m_1401ee950 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1459dc6e0;

int Workshop_GetHappiness(Object* object)
{
    void* callbackData = DAT_1459dc6e0;
    if (callbackData != NULL)
    {
        return (int)object->unknown058.unknown008(callbackData);
    }
    return 0;
}
}   // namespace f4m_1401ee950

// @f4 0x1401ee980
// Workshop::GetHappinessRatingTarget   workshop.cpp:14220
namespace f4m_1401ee990 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1459dc750;

int Workshop_GetHappinessRatingTarget(Object* object)
{
    void* callbackData = DAT_1459dc750;
    if (callbackData != NULL)
    {
        return (int)object->unknown058.unknown008(callbackData);
    }
    return 0;
}
}   // namespace f4m_1401ee990

// @f4 0x1401ee9c0
// Workshop::GetHappinessTarget   workshop.cpp:14237
namespace f4m_1401ee9d0 {
extern void* DAT_1459dc750;
extern void* DAT_1459dc6e0;

class Source_1401ee9d0
{
public:
    virtual void Dummy0();
    virtual float GetValue(void* key);
};

class Owner_1401ee9d0
{
public:
    int Workshop_GetHappinessTarget();

    char pad[0x58];
    Source_1401ee9d0 source;    // 0x58
};

int Owner_1401ee9d0::Workshop_GetHappinessTarget()
{
    int b = 0;
    int a = b;
    if (DAT_1459dc750)
        a = (int)source.GetValue(DAT_1459dc750);
    if (DAT_1459dc6e0)
        b = (int)source.GetValue(DAT_1459dc6e0);
    return a - b;
}
}   // namespace f4m_1401ee9d0

// @f4 0x1401eea30
// Workshop::GetHappinessRating   workshop.cpp:14242
namespace f4m_1401eea40 {
struct ActorValueInfo;

extern ActorValueInfo* DAT_1459dc750;
extern ActorValueInfo* DAT_1459dc6e0;

// src: modding community (ActorValueOwner)
struct ActorValueOwner
{
    virtual void  unk00();
    virtual float GetValue(ActorValueInfo* info); // slot 1
};

struct Actor_1401eea40
{
    int32_t Workshop_GetHappinessRating();

    uint8_t         unk00[0x58];
    ActorValueOwner values; // 0x58
};

// Returns the difference between two of the actor's values, each truncated to a whole number.
int32_t Actor_1401eea40::Workshop_GetHappinessRating()
{
    int32_t second = 0;
    int32_t first = 0;
    if (DAT_1459dc750)
    {
        first = static_cast<int32_t>(values.GetValue(DAT_1459dc750));
    }
    if (DAT_1459dc6e0)
    {
        second = static_cast<int32_t>(values.GetValue(DAT_1459dc6e0));
    }
    return first - second;
}
}   // namespace f4m_1401eea40

// @f4 0x1401eeb00
// Workshop::GetFoodRating   workshop.cpp:14260
namespace f4m_1401eeb10 {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class ValueOwner {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* DAT_1458e04b8;

int Workshop_GetFoodRating(ValueOwner* self)
{
    ValueContext* context = DAT_1458e04b8;
    float value = context ? self->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace f4m_1401eeb10

// @f4 0x1401eeb60
// Workshop::GetWaterRating   workshop.cpp:14268
namespace f4m_1401eeb70 {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class ValueOwner {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* DAT_1458e04f0;

int Workshop_GetWaterRating(ValueOwner* self)
{
    ValueContext* context = DAT_1458e04f0;
    float value = context ? self->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace f4m_1401eeb70

// @f4 0x1401eebc0
// Workshop::GetSafetyRating   workshop.cpp:14276
namespace f4m_1401eebd0 {
extern void* DAT_1458e0528;

class ValueSource {
public:
    virtual void v00();
    virtual float GetValue(void* context);
};

struct ValueOwner {
    int32_t Workshop_GetSafetyRating();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Returns -1 when the current value is positive, else 0.
int32_t ValueOwner::Workshop_GetSafetyRating() {
    void* context = DAT_1458e0528;
    float value = context ? source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace f4m_1401eebd0

// @f4 0x1401eec20
// Workshop::GetBedsRating   workshop.cpp:14285
namespace f4m_1401eec30 {
bool Workshop_HasEnoughBeds();

// 0 on success, -1 on failure.
int Workshop_GetBedsRating()
{
    return Workshop_HasEnoughBeds() ? 0 : -1;
}
}   // namespace f4m_1401eec30

// @f4 0x1401eec40
// Workshop::IsTurret   workshop.cpp:208
namespace f4m_1401eec50 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
};

struct KeywordQuery
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    KeywordQuery keywordQuery;
};

extern Form* DAT_1458df678;
bool Actor_IsImmobile(Actor* actor);

inline Actor* AsActor(Form* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

inline bool HasExcludedKeyword(Form* reference)
{
    Actor* actor = AsActor(reference);
    if (actor && Actor_IsImmobile(actor))
    {
        Form* keyword = DAT_1458df678;
        if (!keyword || keyword->formType != 4)
            keyword = 0;
        return actor->keywordQuery.HasKeyword(keyword, false);
    }
    return false;
}

Actor* Workshop_IsTurret(Form* reference)
{
    if (reference)
    {
        Actor* actor = AsActor(reference);
        if (actor && Actor_IsImmobile(actor) && !HasExcludedKeyword(reference))
            return actor;
    }
    return 0;
}
}   // namespace f4m_1401eec50

// @f4 0x1401eece0
// Workshop::IsMannequin   workshop.cpp:196
namespace f4m_1401eecf0 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
};

struct KeywordQuery
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    KeywordQuery keywordQuery;
};

extern Form* DAT_1458df678;
bool Actor_IsImmobile(Actor* actor);

bool Workshop_IsMannequin(Form* reference)
{
    if (reference)
    {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor && Actor_IsImmobile(actor))
        {
            Form* keyword = DAT_1458df678;
            if (!keyword || keyword->formType != 4)
                keyword = 0;
            if (actor->keywordQuery.HasKeyword(keyword, false))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1401eecf0

// @f4 0x1401eed50
// Workshop::Repair   workshop.cpp:8473
namespace f4m_1401eed60 {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
};

class Actor;
class ActorValueInfo;
class BGSKeyword;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
  void Release() throw() { DeleteThis(); }
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() { return NotifyAnimationGraphImpl(arEventName); }
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESForm {
public:
  void **methods;
  void *pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  void SetDestroyed(bool abVal) throw();
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
class TESObjectREFR : public TESForm {
public:
  RefCountBase handleRef;
  char eventSinks[0x18];
  IAnimationGraphManagerHolder animGraphHolder;
  char keywordBase[8];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
};

enum ACTOR_LIFE_STATE { kAlive, kDying, kDead, kUnconscious, kReanimate, kRecycle, kRestrained, kEssentialDown };
struct ActorState {
  void *movementStateVtable;
  unsigned int moveMode : 14;
  unsigned int flyState : 3;
  ACTOR_LIFE_STATE lifeState : 4;
  unsigned int knockState : 4;
  unsigned int otherStates : 7;
  ACTOR_LIFE_STATE GetLifeState() const { return lifeState; }
  void SetLifeStateBits(ACTOR_LIFE_STATE aeState) { lifeState = aeState; }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x20];
  ActorState actorState;

  bool IsImmobile() const throw();
  void SetEssentialDown(bool abValue) throw();
  void SetUnconscious(bool abFlag) throw();
  void UpdateAfterRevive() throw() {
    typedef void (*Fn)(Actor *);
    reinterpret_cast<Fn>(methods[256])(this);
  }
};

class BGSDestructibleObjectForm {
public:
  static void ClearDestruction(TESObjectREFR *apRef) throw();
};
namespace PowerUtils {
bool ItemCanBePowered(const TESObjectREFR &arRefr) throw();
void SetInitialState(TESObjectREFR &arRefr) throw();
}

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *apObject) throw() : ptr(apObject) {
    if (ptr)
      _InterlockedIncrement(&ptr->handleRef.refs);
  }
  ~NiPointer() throw() {
    if (ptr) {
      RefCountBase *base = &ptr->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->Release();
    }
  }
};

template <class E> class BSTEventSource {
public:
  void Notify(const E &arEvent) throw();
};

extern BGSKeyword *DAT_1458dff40;

namespace Workshop {
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemRepairedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apItem) : workshop(apWorkshop), item(apItem) {}
};
template <class E> BSTEventSource<E> &QSource() throw();
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();
bool IsPowered(TESObjectREFR &arRefr) throw();
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) throw();
void QueueResourceRecalculation(TESObjectREFR &arWorkshop) throw();

static inline bool IsLifeState(ACTOR_LIFE_STATE aeState, ACTOR_LIFE_STATE aeTarget) { return aeState == aeTarget; }

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

// src: PC_PDB_2019 0x1401eed60
void Repair(TESObjectREFR &arRepairRef) {
  BGSDestructibleObjectForm::ClearDestruction(&arRepairRef);
  arRepairRef.SetDestroyed(false);
  Actor *pActor = AsActor(&arRepairRef);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arRepairRef)) {
    const Actor *pTurret = IsTurret(&arRepairRef);
    if (pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f)) {
      if (IsLifeState(pActor->actorState.GetLifeState(), kUnconscious))
        pActor->actorState.SetLifeStateBits(kEssentialDown);
      pActor->SetEssentialDown(false);
      pActor->UpdateAfterRevive();
      if (PowerUtils::ItemCanBePowered(*pActor)) {
        bool bPowered = IsPowered(*pActor);
        if (bPowered)
          pActor->actorState.SetLifeStateBits(kUnconscious);
        pActor->SetUnconscious(!bPowered);
      }
      HandleTurretLifeStateChange(*pActor);
    }
  }
  TESObjectREFR *pWorkshop = arRepairRef.pExtraList->GetLinkedRef(DAT_1458dff40, true);
  if (pWorkshop)
    QSource<ItemRepairedEvent>().Notify(ItemRepairedEvent(pWorkshop, &arRepairRef));
  BSFixedString resetEvent("Reset");
  arRepairRef.animGraphHolder.NotifyAnimationGraph(resetEvent);
  PowerUtils::SetInitialState(arRepairRef);
  if (pWorkshop && !((arRepairRef.formFlags >> 24) & 1))
    QueueResourceRecalculation(*pWorkshop);
}
} // namespace Workshop
}   // namespace f4m_1401eed60

// @f4 0x1401eef50
// Workshop::UpdateOffline   workshop.cpp:15517
namespace f4m_1401eef60 {
// Clear while the work is still pending.
extern bool Workshop_bEnabled;
void Workshop_ProcessResourceRecalculations();

void Workshop_UpdateOffline()
{
    if (!Workshop_bEnabled)
    {
        Workshop_ProcessResourceRecalculations();
    }
}
}   // namespace f4m_1401eef60

// @f4 0x1401f2c10
// Workshop::UpdateForegroundReferenceJob   workshop.cpp:15492
namespace f4m_1401f2c20 {
extern uint8_t Workshop_bEnabled;
extern uint8_t Workshop_bEditMode;
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t Workshop_hPlacementItem;
extern uint8_t Workshop_bActiveEdit;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Result {
    uint32_t val;
    Result() {}
};

Result Workshop_UpdateForegroundReference(void*, bool);
void BSPointerHandleManagerInterface_GetSmartPointer(void*, void**);
bool TESObjectREFR_IsSpline(void*);
Result Workshop_UpdateForegroundReference_2(void*, bool);

void Workshop_UpdateForegroundReferenceJob(void* arg)
{
    void* out;
    if (Workshop_bEnabled != 0)
    {
        if (Workshop_bEditMode != 0)
        {
            if (Workshop_hPlacementItem == BSUntypedPointerHandle_hNull || Workshop_bActiveEdit == 0)
            {
                Workshop_UpdateForegroundReference(arg, true);
            }
        }
        out = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hPlacementItem, &out);
        void* obj = out;
        if (obj != nullptr)
        {
            if (TESObjectREFR_IsSpline(obj))
            {
                Workshop_UpdateForegroundReference_2(arg, false);
            }
            Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
            if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
            {
                ((void(*)(Inner*))inner->vtbl[1])(inner);
            }
        }
    }
}
}   // namespace f4m_1401f2c20

// @f4 0x1401f2cd0
// Workshop::IsWorkshopActi   workshop.cpp:15452
namespace f4m_1401f2ce0 {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* pointer, uint32_t value);
};

struct Object
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* DAT_1458dfde8;

bool Workshop_IsWorkshopActi(Object* object)
{
    void* pointer = DAT_1458dfde8;
    if (pointer != NULL && object->unknown050.unknown008(pointer, 0))
        return true;
    return false;
}
}   // namespace f4m_1401f2ce0

// @f4 0x1401f2df0
// Workshop::IsWorkshopItem   workshop.cpp:16553
namespace f4m_1401f2e00 {
class BGSKeyword;
class ExtraDataList;
class TESObjectREFR;

extern BGSKeyword* DAT_1458dff40;
extern BGSKeyword* DAT_1458dfde8;

extern TESObjectREFR* ExtraDataList_GetLinkedRef(const ExtraDataList* list, BGSKeyword* keyword, bool allowEmpty);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, void* instanceData) const;
};

class TESObjectREFR {
public:
    virtual void VFunc000() {}
    virtual void VFunc001() {}
    virtual void VFunc002() {}
    virtual void VFunc003() {}
    virtual void VFunc004() {}
    virtual void VFunc005() {}
    virtual void VFunc006() {}
    virtual void VFunc007() {}
    virtual void VFunc008() {}
    virtual void VFunc009() {}
    virtual void VFunc00A() {}
    virtual void VFunc00B() {}
    virtual void VFunc00C() {}
    virtual void VFunc00D() {}
    virtual void VFunc00E() {}
    virtual void VFunc00F() {}
    virtual void VFunc010() {}
    virtual void VFunc011() {}
    virtual void VFunc012() {}
    virtual void VFunc013() {}
    virtual void VFunc014() {}
    virtual void VFunc015() {}
    virtual void VFunc016() {}
    virtual void VFunc017() {}
    virtual void VFunc018() {}
    virtual void VFunc019() {}
    virtual void VFunc01A() {}
    virtual void VFunc01B() {}
    virtual void VFunc01C() {}
    virtual void VFunc01D() {}
    virtual void VFunc01E() {}
    virtual void VFunc01F() {}
    virtual void VFunc020() {}
    virtual void VFunc021() {}
    virtual void VFunc022() {}
    virtual void VFunc023() {}
    virtual void VFunc024() {}
    virtual void VFunc025() {}
    virtual void VFunc026() {}
    virtual void VFunc027() {}
    virtual void VFunc028() {}
    virtual void VFunc029() {}
    virtual void VFunc02A() {}
    virtual void VFunc02B() {}
    virtual void VFunc02C() {}
    virtual void VFunc02D() {}
    virtual void VFunc02E() {}
    virtual void VFunc02F() {}
    virtual void VFunc030() {}
    virtual void VFunc031() {}
    virtual void VFunc032() {}
    virtual void VFunc033() {}
    virtual void VFunc034() {}
    virtual void VFunc035() {}
    virtual void VFunc036() {}
    virtual void VFunc037() {}
    virtual void VFunc038() {}
    virtual void VFunc039() {}
    virtual void VFunc03A() {}
    virtual void VFunc03B() {}
    virtual void VFunc03C() {}
    virtual void VFunc03D() {}
    virtual void VFunc03E() {}
    virtual void VFunc03F() {}
    virtual void VFunc040() {}
    virtual void VFunc041() {}
    virtual void VFunc042() {}
    virtual void VFunc043() {}
    virtual void VFunc044() {}
    virtual void VFunc045() {}
    virtual void VFunc046() {}
    virtual void VFunc047() {}
    virtual void VFunc048() {}
    virtual void VFunc049() {}
    virtual void VFunc04A() {}
    virtual void VFunc04B() {}
    virtual void VFunc04C() {}
    virtual void VFunc04D() {}
    virtual void VFunc04E() {}
    virtual void VFunc04F() {}
    virtual void VFunc050() {}
    virtual void VFunc051() {}
    virtual void VFunc052() {}
    virtual void VFunc053() {}
    virtual void VFunc054() {}
    virtual void VFunc055() {}
    virtual void VFunc056() {}
    virtual void VFunc057() {}
    virtual void VFunc058() {}
    virtual void VFunc059() {}
    virtual void VFunc05A() {}
    virtual void VFunc05B() {}
    virtual void VFunc05C() {}
    virtual void VFunc05D() {}
    virtual void VFunc05E() {}
    virtual void VFunc05F() {}
    virtual void VFunc060() {}
    virtual void VFunc061() {}
    virtual void VFunc062() {}
    virtual void VFunc063() {}
    virtual void VFunc064() {}
    virtual void VFunc065() {}
    virtual void VFunc066() {}
    virtual void VFunc067() {}
    virtual void VFunc068() {}
    virtual void VFunc069() {}
    virtual void VFunc06A() {}
    virtual void VFunc06B() {}
    virtual void VFunc06C() {}
    virtual void VFunc06D() {}
    virtual void VFunc06E() {}
    virtual void VFunc06F() {}
    virtual void VFunc070() {}
    virtual void VFunc071() {}
    virtual void VFunc072() {}
    virtual void VFunc073() {}
    virtual void VFunc074() {}
    virtual void VFunc075() {}
    virtual void VFunc076() {}
    virtual void VFunc077() {}
    virtual void VFunc078() {}
    virtual void VFunc079() {}
    virtual void VFunc07A() {}
    virtual void VFunc07B() {}
    virtual void VFunc07C() {}
    virtual void VFunc07D() {}
    virtual void VFunc07E() {}
    virtual void VFunc07F() {}
    virtual void VFunc080() {}
    virtual void VFunc081() {}
    virtual void VFunc082() {}
    virtual void VFunc083() {}
    virtual void VFunc084() {}
    virtual void VFunc085() {}
    virtual void VFunc086() {}
    virtual void VFunc087() {}
    virtual void VFunc088() {}
    virtual void VFunc089() {}
    virtual void VFunc08A() {}
    virtual void VFunc08B() {}
    virtual void VFunc08C() {}
    virtual void VFunc08D() {}
    virtual void VFunc08E() {}
    virtual void VFunc08F() {}
    virtual void VFunc090() {}
    virtual void VFunc091() {}
    virtual void VFunc092() {}
    virtual void VFunc093() {}
    virtual void VFunc094() {}
    virtual void VFunc095() {}
    virtual void VFunc096() {}
    virtual void VFunc097() {}
    virtual void VFunc098() {}
    virtual void VFunc099() {}
    virtual void VFunc09A() {}
    virtual void VFunc09B() {}
    virtual void VFunc09C() {}
    virtual void VFunc09D() {}
    virtual void VFunc09E() {}
    virtual void VFunc09F() {}
    virtual void VFunc0A0() {}
    virtual void VFunc0A1() {}
    virtual void VFunc0A2() {}
    virtual void VFunc0A3() {}
    virtual void VFunc0A4() {}
    virtual void VFunc0A5() {}
    virtual void VFunc0A6() {}
    virtual void VFunc0A7() {}
    virtual void VFunc0A8() {}
    virtual void VFunc0A9() {}
    virtual void VFunc0AA() {}
    virtual void VFunc0AB() {}
    virtual void VFunc0AC() {}
    virtual void VFunc0AD() {}
    virtual void VFunc0AE() {}
    virtual void VFunc0AF() {}
    virtual void VFunc0B0() {}
    virtual void VFunc0B1() {}
    virtual void VFunc0B2() {}
    virtual void VFunc0B3() {}
    virtual void VFunc0B4() {}
    virtual void VFunc0B5() {}
    virtual void VFunc0B6() {}
    virtual void VFunc0B7() {}
    virtual void VFunc0B8() {}
    virtual void VFunc0B9() {}
    virtual void VFunc0BA() {}
    virtual void VFunc0BB() {}
    virtual void VFunc0BC() {}
    virtual void VFunc0BD() {}
    virtual void VFunc0BE() {}
    virtual void VFunc0BF() {}
    virtual bool IsDead(bool notEssential) const;

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x35];
    IKeywordFormBase keywordBase;
    uint8_t pad58[0xa8];
    ExtraDataList* extraList;

    bool HasKeyword(const BGSKeyword* keyword) const {
        return keyword && keywordBase.HasKeyword(keyword, 0);
    }
};

namespace Workshop {
// src: PC_PDB_2019 0x1401f2e00
bool IsWorkshopItem(const TESObjectREFR& arRefr) {
    bool isWorkshop = true;
    const TESObjectREFR* actor = (arRefr.formType == 0x41) ? &arRefr : 0;
    if (actor) {
        isWorkshop = !arRefr.IsDead(true);
    }
    if (isWorkshop) {
        TESObjectREFR* linked = ExtraDataList_GetLinkedRef(arRefr.extraList, DAT_1458dff40, true);
        if (linked) {
            isWorkshop = linked->HasKeyword(DAT_1458dfde8);
        } else {
            isWorkshop = false;
        }
    }
    return isWorkshop;
}
}
}   // namespace f4m_1401f2e00

// @f4 0x1401f2e70
// Workshop::IsInventoryItem   workshop.cpp:16571
namespace f4m_1401f2e80 {
extern "C" bool TESContainer_ContainerCanHoldForm(void* self);

struct Cls_1401f2e80 {
    void** vtable;
    uint8_t unk08[0xd8];
    void* ptr0e0;
};

extern "C" bool Workshop_IsInventoryItem(Cls_1401f2e80* self)
{
    void* result = reinterpret_cast<void*(*)(Cls_1401f2e80*)>(self->vtable[0x5a8 / 8])(self);
    bool flag = (result == nullptr);
    bool other = TESContainer_ContainerCanHoldForm(self->ptr0e0);
    if (other && flag) {
        return true;
    }
    return false;
}
}   // namespace f4m_1401f2e80

// @f4 0x1401f2ed0
// Workshop::IsActiveEditItem   workshop.cpp:14070
namespace f4m_1401f2ee0 {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char Workshop_bActiveEdit;
extern unsigned int BSUntypedPointerHandle_hNull;
extern unsigned int Workshop_hPlacementItem;
Result0* TESObjectREFR_GetHandle(unsigned __int64, void*);

unsigned char Workshop_IsActiveEditItem(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	if (Workshop_bActiveEdit)
	{
	if (Workshop_hPlacementItem != BSUntypedPointerHandle_hNull)
	{
	Result0* r0 = TESObjectREFR_GetHandle(auiArg0, &kLocal10);
	if (Workshop_hPlacementItem == r0->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1401f2ee0

// @f4 0x1401f2f20
// Workshop::IsSelectedWorkshopItem   workshop.cpp:16545
namespace f4m_1401f2f30 {
extern uint32_t Workshop_hPlacementItem;

uint32_t* TESObjectREFR_GetHandle(void* object, uint32_t* handle);

// True when the handle TESObjectREFR_GetHandle produces for the object equals Workshop_hPlacementItem.
bool Workshop_IsSelectedWorkshopItem(void* object)
{
    uint32_t handle;
    return *TESObjectREFR_GetHandle(object, &handle) == Workshop_hPlacementItem;
}
}   // namespace f4m_1401f2f30

// @f4 0x14020cc60
// Workshop::CanPlaceItem   workshop.cpp:14149
namespace f4m_14020cc70 {
class RefObject_14020cc70
{
public:
    virtual void v0();
    virtual void Destroy();

    uint32_t refCount;      // 0x08
};

struct Entry_14020cc70
{
    char pad[0x20];
    RefObject_14020cc70 object;     // 0x20
};

extern char Workshop_hPlacementItem;
extern uint8_t Workshop_ExternalPlacementStatus;

void BSPointerHandleManagerInterface_GetSmartPointer(void* table, Entry_14020cc70** result) throw();

struct Ptr_14020cc70
{
    Ptr_14020cc70() throw() : entry(0) {}
    ~Ptr_14020cc70() throw()
    {
        if (entry)
        {
            RefObject_14020cc70* object = &entry->object;
            if (((_InterlockedExchangeAdd((long*)&object->refCount, -1) - 1) & 0x3ff) == 0)
                object->Destroy();
        }
    }
    Entry_14020cc70* entry;
};

bool Workshop_CanPlaceItem()
{
    Ptr_14020cc70 p;
    BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hPlacementItem, &p.entry);
    bool result = false;
    if (p.entry)
        result = Workshop_ExternalPlacementStatus == 1;
    return result;
}
}   // namespace f4m_14020cc70

// @f4 0x14020ccd0
// Workshop::DestroyCurrentItem   workshop.cpp:12989
namespace f4m_14020cce0 {
extern "C" void Workshop_PlacementItemData_Clear(void* self);
extern "C" void VatsEffectControl_Disable(char flag);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void Workshop_FindAndRemoveHolotapeFromTerminal(void* self);
extern "C" void Workshop_DestroyItem(void* self, void* a, uint8_t b, uint32_t c, uint8_t d);
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" uint32_t Workshop_hPlacementItem;
extern "C" uint8_t Workshop_CurrentPlacementItemData;

struct RefCounted_14020cce0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Workshop_DestroyCurrentItem(void* self, uint8_t flag)
{
    Workshop_PlacementItemData_Clear(&Workshop_CurrentPlacementItemData);
    if (Workshop_hPlacementItem != BSUntypedPointerHandle_hNull) {
        VatsEffectControl_Disable(1);
        void* result = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hPlacementItem, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            Workshop_FindAndRemoveHolotapeFromTerminal(ptr);
            Workshop_DestroyItem(self, &result, flag, 0, 0);
            Workshop_hPlacementItem = BSUntypedPointerHandle_hNull;
            RefCounted_14020cce0* rc = reinterpret_cast<RefCounted_14020cce0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_14020cce0

// @f4 0x14020d7e0
// Workshop::GetAvailableCount   workshop.cpp:13943
namespace f4m_14020d7f0 {
struct BSHandleRefObject {
    void* vtable;
    volatile long m_uiRefCount;
};

struct TESCondition;
struct TESObjectREFR;
struct WorkshopMenuNode;

struct WorkshopMenuNode {
    char pad0[8];                        // +0x00
    WorkshopMenuNode* pParent;          // +0x08
    WorkshopMenuNode** ChildA_pBuffer;  // +0x10
    char pad18[8];                      // +0x18
    uint32_t ChildA_iSize;              // +0x20
    char pad24[4];                      // +0x24
    TESCondition* pRecipe;              // +0x28
};

struct BSPointerHandleSmartPointer {
    TESObjectREFR* m_pObject;
};

struct BSPointerHandleManagerInterface;

struct TESCondition {
    char pad0[0x58];
    void* Conditions;  // offset 0x58 from pRecipe
};

extern "C" WorkshopMenuNode Workshop_WireNode;  // Workshop::WireNode
extern "C" __int64 Workshop_hCurrentWorkshop;            // Workshop::hCurrentWorkshop
extern "C" TESObjectREFR* pPlayer_f;     // pPlayer.m_pObject

WorkshopMenuNode* Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int* auiColumn);
unsigned int Workshop_GetBuildCount(WorkshopMenuNode* pNode, unsigned int* storedCount);
char TESCondition_IsTrue(void* pConditions, void* pSubject, void* pTarget);
char PlayerCharacter_IsGodMode();
char Workshop_FreeBuild();
void BSPointerHandleManagerInterface_GetSmartPointer(void* pHandle, BSPointerHandleSmartPointer* pSmartPtr);

bool Workshop_GetAvailableCount(unsigned int* auiTotalAvailable, unsigned int auiRow, unsigned int auiColumn)  // src: PC_PDB_2019 0x14020d7f0
{
    unsigned int uicolumn = auiColumn;
    WorkshopMenuNode* pSelected = Workshop_GetSelectedWorkshopMenuNode(auiRow, &uicolumn);
    if (pSelected == &Workshop_WireNode) {
        *auiTotalAvailable = 999;
        return true;
    }
    if (pSelected == nullptr)
        return false;
    WorkshopMenuNode* pParent = pSelected->pParent;
    if (auiColumn >= pParent->ChildA_iSize)
        return false;
    WorkshopMenuNode* pChild = pParent->ChildA_pBuffer[auiColumn];
    if (pChild == nullptr || pChild->pRecipe == nullptr)
        return false;
    unsigned int storedCount = 0;
    unsigned int BuildCount = Workshop_GetBuildCount(pChild, &storedCount);
    *auiTotalAvailable = BuildCount;
    if (storedCount == 0) {
        void* pConditions = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(pChild->pRecipe) + 0x58);
        if (!TESCondition_IsTrue(pConditions, pPlayer_f, pPlayer_f)) {
            *auiTotalAvailable = 0;
        }
    }
    BSPointerHandleSmartPointer spworkshop;
    spworkshop.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&Workshop_hCurrentWorkshop, &spworkshop);
    if (PlayerCharacter_IsGodMode() || Workshop_FreeBuild()) {
        *auiTotalAvailable = 999;
    }
    if (spworkshop.m_pObject == nullptr)
        return true;
    BSHandleRefObject* pRefObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(spworkshop.m_pObject) + 0x20);
    long refCount = _InterlockedDecrement(&pRefObj->m_uiRefCount);
    if ((refCount & 0x3FF) != 0)
        return true;
    void** pVtable = reinterpret_cast<void**>(pRefObj->vtable);
    typedef void (__fastcall* DeleteThisFn)(void*);
    DeleteThisFn pDeleteThis = reinterpret_cast<DeleteThisFn>(pVtable[1]);
    pDeleteThis(pRefObj);
    return true;
}
}   // namespace f4m_14020d7f0

// @f4 0x14020d920
// Workshop::UpdateAttachedSplines   workshop.cpp:8898
namespace f4m_14020d930 {
// addr: 0x14020d930
// src: reasoned structure

struct Owner;
struct List;

// A 32-bit handle value.
struct Handle_14020d930 {
    uint32_t value;
};

struct Source_14020d930 {
    char unknown000[0x100];
    List* list;
};

// Arguments and result for the visit.
struct Pack_14020d930 {
    Owner* owner;
    Handle_14020d930 id;
    bool result;
};

Handle_14020d930* TESObjectREFR_GetHandle(Source_14020d930* source, Handle_14020d930* out);
void ExtraDataList_ForEachPowerLink(List* list, Pack_14020d930* pack);

// Visits the source's list with its handle; returns the visit result.
bool Workshop_UpdateAttachedSplines(Owner* owner, Source_14020d930* source)
{
    Handle_14020d930 handle;
    Handle_14020d930 h = *TESObjectREFR_GetHandle(source, &handle);
    Pack_14020d930 pack = { owner, h, true };
    ExtraDataList_ForEachPowerLink(source->list, &pack);
    return pack.result;
}
}   // namespace f4m_14020d930

// @f4 0x14020d980
// Workshop::SetFurnitureUsed   workshop.cpp:13011
namespace f4m_14020d990 {
extern "C" bool TESObjectREFR_IsFurniture(void* self);
extern "C" void TESObjectREFR_FreeUpAllMarkers(void* self);
extern "C" void* TESObjectREFR_GetOriginalObjectReference(const void* self);
extern "C" void TESObjectREFR_SetMarkerUsed(void* self, uint32_t index, void* a, uint8_t b, uint8_t c);
extern "C" void* pPlayer_f;

struct Cls_14020d990 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0xc5];
    void* unk_e0;
};

struct Sub_14020d990 {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" void Workshop_SetFurnitureUsed(Cls_14020d990* self, uint8_t flag)
{
    if (!TESObjectREFR_IsFurniture(self)) {
        return;
    }
    TESObjectREFR_FreeUpAllMarkers(self);
    uint32_t i = 0;
    void* resolved = (self->unk1a == 0x41) ? static_cast<void*>(self) : nullptr;
    Sub_14020d990* sub;
    if (resolved != nullptr) {
        sub = static_cast<Sub_14020d990*>(TESObjectREFR_GetOriginalObjectReference(self));
    } else {
        sub = static_cast<Sub_14020d990*>(self->unk_e0);
    }
    if (sub->unk198 > 0) {
        do {
            void* r8 = pPlayer_f;
            TESObjectREFR_SetMarkerUsed(self, i, r8, flag, 1);
            ++i;
        } while (i < sub->unk198);
    }
}
}   // namespace f4m_14020d990

// @f4 0x140217240
// Workshop::InitAssignmentCategoryActorValuePointers   workshop.cpp:11532
namespace f4m_140217250 {
struct Singleton_140217250
{
    char pad000[0x358];
    void* first;                // 0x358
    char pad360[0x368 - 0x360];
    void* second;               // 0x368
};

Singleton_140217250* BSTSingletonImplicit_QInstance();

extern void* DAT_1458e0a28;
extern void* DAT_1458e0a30;

// Caches two pointers from the singleton in globals.
void Workshop_InitAssignmentCategoryActorValuePointers()
{
    DAT_1458e0a28 = BSTSingletonImplicit_QInstance()->first;
    DAT_1458e0a30 = BSTSingletonImplicit_QInstance()->second;
}
}   // namespace f4m_140217250

// @f4 0x140217540
// Workshop::SetBuildableAreaVisible   workshop.cpp:11898
namespace f4m_140217550 {
struct Object;
struct Local18;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	void* p0;
};

extern unsigned __int64 DAT_1458e0970;
void ExtraDataList_ForEachLinkedRefChild(unsigned __int64, void*, unsigned __int64);

void Workshop_SetBuildableAreaVisible(Object* apThis, unsigned char auiArg1)
{
	Local18 kLocal18;
	unsigned __int64 v0 = DAT_1458e0970;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u100;
	kLocal18.p0 = &auiArg1;
	ExtraDataList_ForEachLinkedRefChild(v1, &kLocal18, v0);
	}
}
}   // namespace f4m_140217550

// @f4 0x140217590
// <lambda_7de2ebf9674c28a09f16bcfba2ef5c0d>::operator()   workshop.cpp:11904
namespace f4m_1402175a0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" void TESObjectREFR_Enable(void* self, bool flag);

struct Cls_1402175a0 {
    uint8_t* unk00;
};

struct RefCounted_1402175a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_7de2ebf9_op_call(Cls_1402175a0* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(arg, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        uint8_t* rax = self->unk00;
        if (*rax != 0) {
            TESObjectREFR_Enable(rbx, true);
        } else {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[0xb0])(rbx);
        }
        RefCounted_1402175a0* rc = reinterpret_cast<RefCounted_1402175a0*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_1402175a0

// @f4 0x140217610
// Workshop::`anonymous namespace'::CreatePhysicsForScrappableWorkshopReferences   workshop.cpp:12047
namespace f4m_140217620 {
struct Item_140217620
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint32_t unk40; 
    uint8_t kind;   
};

struct Table_140217620
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t count; 
};

struct Global_140217620
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    Table_140217620* table;  
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint64_t unk48;          
    uint64_t unk50;          
    Item_140217620* handler; 
};

extern "C" Global_140217620* tes_f;

int TESObjectCELL_ForEachReference(Item_140217620* item, void** target);
Item_140217620** GridCellArray_Get(Table_140217620* table, uint32_t outer, uint32_t inner);
Item_140217620* TES_GetSkyCell(Global_140217620* global);

void Workshop_CreatePhysicsForScrappableWorkshopReferences(void* target)
{
    Global_140217620* global = tes_f;
    void* slot = target;
    if (global->handler != 0)
    {
        TESObjectCELL_ForEachReference(global->handler, &slot);
        return;
    }

    Table_140217620* table = global->table;
    int result = 1;
    uint32_t outer = 0;
    for (; outer < table->count; ++outer)
    {
        if (result != 1)
            break;
        for (uint32_t inner = 0; inner < table->count; ++inner)
        {
            if (result != 1)
                break;
            Item_140217620* item = *GridCellArray_Get(table, outer, inner);
            if (item != 0 && item->kind == 8)
                result = TESObjectCELL_ForEachReference(item, &slot);
        }
    }
    if (result != 1)
        return;

    Item_140217620* item = TES_GetSkyCell(global);
    if (item != 0 && item->kind == 8)
        TESObjectCELL_ForEachReference(item, &slot);
}
}   // namespace f4m_140217620

// @f4 0x140217be0
// Workshop::`anonymous namespace'::RemovePhysicsForScrappableWorkshopReferences   workshop.cpp:12099
namespace f4m_140217bf0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1458e0998;
extern void* DAT_1458e0988;
void BSTArray_ForEach(void*, void*);
void BSTArrayHeapAllocator_Deallocate(void*);

void Workshop_RemovePhysicsForScrappableWorkshopReferences()
{
    char tmp;
    BSTArray_ForEach(&DAT_1458e0988, &tmp);
    Object* value10 = (Object*)DAT_1458e0988;
    if (DAT_1458e0988 != 0)
    {
        Object* value8 = (Object*)DAT_1458e0988;
        if (DAT_1458e0998 != 0)
        {
            int value2 = DAT_1458e0998;
            void* value3 = DAT_1458e0988;
            Object* cur = (Object*)value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&DAT_1458e0988);
        DAT_1458e0998 = 0;
        value10 = value8;
    }
}
}   // namespace f4m_140217bf0

// @f4 0x140217c60
// <lambda_b5da813330e64efcd03d6070dc13b667>::operator()   workshop.cpp:12100
namespace f4m_140217c70 {
extern "C" long _InterlockedDecrement(volatile long* addend);

struct NiAVObject;

// Refcounted object held by an NiPointer slot in a scene graph object.
struct CollisionObject {
    void** vtable;               // 0x00
    long refCount;               // 0x08
    NiAVObject* m_pkSceneObject; // 0x10
};

struct NiAVObject {
    void** vtable; // 0x00
    char pad08[0xF8];
    CollisionObject* m_spCollisionObject; // 0x100
};

struct BhkNPCollisionObject {
    void** vtable; // 0x00
    char pad08[8];
    NiAVObject* m_pkSceneObject; // 0x10
};

void bhkNPCollisionObject_ReleaseSystemInstance(BhkNPCollisionObject* collision);

// src: PDB 1.10.155 -- <lambda_b5da813330e64efcd03d6070dc13b667>::operator()
__int64 lambda_b5da8133_op_call(void* apLambda, BhkNPCollisionObject** a2)
{
    ((void (*)(BhkNPCollisionObject*))(*a2)->vtable[47])(*a2);

    bhkNPCollisionObject_ReleaseSystemInstance(*a2);

    NiAVObject* sceneObject = (*a2)->m_pkSceneObject;
    if (sceneObject != nullptr)
    {
        CollisionObject* collisionObject = sceneObject->m_spCollisionObject;
        if (collisionObject != nullptr)
        {
            sceneObject->m_spCollisionObject = nullptr;
            if (_InterlockedDecrement(&collisionObject->refCount) == 0)
                ((void (*)(CollisionObject*))collisionObject->vtable[1])(collisionObject);
        }

        CollisionObject* currentCollision = sceneObject->m_spCollisionObject;
        if (currentCollision != nullptr && currentCollision->m_pkSceneObject != sceneObject)
            ((void (*)(CollisionObject*, NiAVObject*))currentCollision->vtable[40])(currentCollision,
                                                                                    sceneObject);

        ((void (*)(BhkNPCollisionObject*, void*))(*a2)->vtable[40])(*a2, nullptr);
    }
    return 1;
}
}   // namespace f4m_140217c70

// @f4 0x140217d20
// Workshop::ForceCloseWorkshop   workshop.cpp:12211
namespace f4m_140217d30 {
struct Params_FUN_1401ef4e0
{
    float a[3];             // 0x00
    float b[3];             // 0x0c
    float scale;            // 0x18
    uint32_t pad1c;
    void* ref;              // 0x20
    void* extra;            // 0x28
    ~Params_FUN_1401ef4e0() throw();
};

class Actor_140217d30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void Apply(Params_FUN_1401ef4e0* params, float* b, void* unused) throw();
    char pad[0xb8 - 8];
    void* ref;              // 0xb8
    char padc0[8];
    float scale;            // 0xc8
};

void* TESObjectREFR_GetWorldSpace(void* actor) throw();

extern Actor_140217d30* pPlayer_f;
extern uint8_t Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const float NiPoint3_UNIT_Y;
extern const float DAT_1438487b4;
extern const float DAT_1438487b8;

void Workshop_ForceCloseWorkshop() throw()
{
    Actor_140217d30* actor = pPlayer_f;
    Workshop_ExitSignaled = 1;
    Workshop_AllowReentryOnExit = 0;
    Params_FUN_1401ef4e0 p;
    p.a[0] = NiPoint3_ZERO;
    p.a[1] = DAT_145c08da4;
    p.a[2] = DAT_145c08da8;
    p.b[0] = NiPoint3_UNIT_Y;
    p.b[1] = DAT_1438487b4;
    p.b[2] = DAT_1438487b8;
    p.scale = actor->scale;
    p.ref = actor->ref;
    p.extra = TESObjectREFR_GetWorldSpace(actor);
    actor->Apply(&p, p.b, 0);
}
}   // namespace f4m_140217d30

// @f4 0x14021a8c0
// <lambda_c8f802081ce706e65a1a570fb5ae1a9e>::operator()   workshop.cpp:13664
namespace f4m_14021a8d0 {
extern "C" void BSTBTreePolicy_SetAtImpl(void* arg1, void* arg2, void* arg3);

int lambda_c8f80208_op_call(void* self, void* arg) {
    BSTBTreePolicy_SetAtImpl(*(void**)self, &arg, &arg);
    return 1;
}
}   // namespace f4m_14021a8d0

// @f4 0x14021a900
// <lambda_0dd64cbfa5ecce4601ba228cc57401e3>::operator()   workshop.cpp:13687
namespace f4m_14021a910 {
extern "C" void BSVisit_TraverseScenegraphNPCollision(void* self, void* ptr);

extern "C" int lambda_0dd64cbf_op_call(void* self, void* obj)
{
    if (obj != nullptr) {
        void* v = *reinterpret_cast<void**>(self);
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* r = reinterpret_cast<Fn>(vtbl[0x8C])(obj);
        BSVisit_TraverseScenegraphNPCollision(r, &v);
    }
    return 1;
}
}   // namespace f4m_14021a910

// @f4 0x14021a960
// <lambda_e48c2df348cb971fca616d8d5367bfb4>::operator()   workshop.cpp:13789
namespace f4m_14021a970 {
// src: PC_PDB_2019 0x14021a970

extern void* DAT_1458df790;
extern char DAT_1458dfe80;

void Workshop_AddMovingStackedItem(void*, void*, float);
void ExtraDataList_ForEachLinkedRefChild_2(void*, void*, void*);
void SetHightlightedItem(void*);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void bhkUtilFunctions_GatherNPCollisionObjects(void*, void*);
void BSTObjectArena_AppendTo(void*, void*);
void BSTObjectArena_dtor(void*);

struct LambdaState {
    void* position;
    float* magnitude;
};

struct Visitor {
    LambdaState* state;
    int* flag;
};

struct VTableStub {
    char pad[0x460];
    void* (*getCollision)(void*);
};

struct RefrStub {
    VTableStub* vtbl;
    char pad[0xf8];
    void* extraData;
};

struct ArrayPart {
    void* data;
    ArrayPart* selfRef;
    void* spare;
    int zeroInt[4];
    void* spare2;
    uint32_t count;
};

struct Arena {
    void* allocBase;
    ArrayPart array;
};

int lambda_e48c2df3_op_call(LambdaState* self, RefrStub* apRefr)
{
    if (!apRefr)
        return 1;

    Workshop_AddMovingStackedItem(apRefr, self->position, *self->magnitude);

    LambdaState copy = *self;
    int flag = 0;
    if (void* keyword = DAT_1458df790) {
        Visitor visitor = { &copy, &flag };
        ExtraDataList_ForEachLinkedRefChild_2(apRefr->extraData, &visitor, keyword);
    }

    SetHightlightedItem(apRefr->vtbl->getCollision(apRefr));

    Arena arena;
    BSTObjectArenaScrapAllocBase_ctor(&arena);
    arena.array.selfRef = &arena.array;
    arena.array.data = nullptr;
    arena.array.zeroInt[0]=0;
    arena.array.zeroInt[1]=0;
    arena.array.zeroInt[2]=0;
    arena.array.zeroInt[3]=0;
    arena.array.spare = nullptr;
    arena.array.spare2 = nullptr;
    arena.array.count = 0;

    bhkUtilFunctions_GatherNPCollisionObjects(apRefr->vtbl->getCollision(apRefr), &arena);
    BSTObjectArena_AppendTo(&arena, &DAT_1458dfe80);
    BSTObjectArena_dtor(&arena);
    return 1;
}
}   // namespace f4m_14021a970

// @f4 0x14021aa90
// <lambda_c99006e54b43b7a325b93546199d9442>::operator()   workshop.cpp:13691
namespace f4m_14021aaa0 {
struct Vec4Pair_14021aaa0
{
    __m128 min;
    __m128 max;
};

struct Vec4PairArray_14021aaa0
{
    Vec4Pair_14021aaa0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern const __m128 DAT_142c66ac0;

bool bhkNPCollisionObject_GetAabb(void* source, Vec4Pair_14021aaa0* out);

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

int lambda_c99006e5_op_call(Vec4PairArray_14021aaa0** arrayPtr, void* source)
{
    Vec4Pair_14021aaa0 bounds;
    if (!bhkNPCollisionObject_GetAabb(source, &bounds))
        return 0;

    bounds.max = _mm_add_ps(bounds.max, DAT_142c66ac0);
    bounds.min = _mm_sub_ps(bounds.min, DAT_142c66ac0);

    Vec4PairArray_14021aaa0* array = *arrayPtr;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Vec4Pair_14021aaa0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->min = bounds.min;
        slot->max = bounds.max;
    }

    array->size++;
    return 0;
}
}   // namespace f4m_14021aaa0

// @f4 0x14021ab50
// <lambda_842672ac09a1e4b18497bda843386691>::operator()   workshop.cpp:13796
namespace f4m_14021ab60 {
struct Holder
{
    void* first;
    float* second;
};

void Workshop_PrepareToMoveStackedItem(void* object, void* source, float value);

int lambda_842672ac_op_call(Holder* object, void* source)
{
    float* value = object->second;
    Workshop_PrepareToMoveStackedItem(source, object->first, *value);
    return 1;
}
}   // namespace f4m_14021ab60

// @f4 0x14021af50
// Workshop::QNewItemMode   workshop.cpp:14082
namespace f4m_14021af60 {
extern uint8_t Workshop_bEditMode;

bool Workshop_QNewItemMode() { return Workshop_bEditMode == 0; }
}   // namespace f4m_14021af60

// @f4 0x14021af70
// Workshop::IsNewWorkshopItem   workshop.cpp:14092
namespace f4m_14021af80 {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char Workshop_bEditMode;
extern unsigned char Workshop_bEnabled;
extern unsigned int Workshop_hPlacementItem;
Result0* TESObjectREFR_GetHandle(unsigned __int64, void*);

unsigned char Workshop_IsNewWorkshopItem(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	if (!Workshop_bEditMode)
	{
	if (Workshop_bEnabled)
	{
	Result0* r0 = TESObjectREFR_GetHandle(auiArg0, &kLocal10);
	if (r0->u0 == Workshop_hPlacementItem)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_14021af80

// @f4 0x14021afb0
// Workshop::IsPlacementItem   workshop.cpp:14102
namespace f4m_14021afc0 {
struct Reference;
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() : value(0) {}
};

struct Reference
{
    ReferenceHandle TESObjectREFR_GetHandle() const;
};

extern bool Workshop_bEnabled;
extern uint32_t Workshop_hPlacementItem;
extern bool Workshop_bEditMode;
extern bool Workshop_bActiveEdit;

bool Workshop_IsPlacementItem(const Reference* reference)
{
    if (Workshop_bEnabled && reference->TESObjectREFR_GetHandle().value == Workshop_hPlacementItem)
    {
        if (!Workshop_bEditMode || Workshop_bActiveEdit)
            return true;
    }
    return false;
}
}   // namespace f4m_14021afc0

// @f4 0x1429b93f0
// Workshop::`dynamic initializer for 'AllWorkshopsA''   workshop.cpp:15098
namespace f4m_1429b9400 {
extern unsigned char AllWorkshopsA_f[];
extern unsigned char DAT_1458e09c0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_AllWorkshopsA();

void Workshop_init_AllWorkshopsA()
{
    BSTArrayHeapAllocator_ctor(AllWorkshopsA_f);
    BSTArrayBase_ctor(DAT_1458e09c0);
    atexit_f(Workshop_destroy_AllWorkshopsA);
}
}   // namespace f4m_1429b9400

// @f4 0x1429b9420
// Workshop::`dynamic initializer for 'BuildableItemsMap''   workshop.cpp:4525
namespace f4m_1429b9430 {
extern uint8_t Workshop_destroy_BuildableItemsMap;
void* atexit_f(void*);

void* Workshop_init_BuildableItemsMap(void) {
    return atexit_f(&Workshop_destroy_BuildableItemsMap);
}
}   // namespace f4m_1429b9430

// @f4 0x1429b9430
// `dynamic initializer for 'CanBePowered''   workshop.cpp:1881
namespace f4m_1429b9440 {
extern unsigned char CanBePowered_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CanBePowered();

void init_CanBePowered()
{
    BGSDefaultObject_ctor(CanBePowered_f, "CanBePowered", 4, "Keyword to signify an object should receive power on/off events.");
    atexit_f(destroy_CanBePowered);
}
}   // namespace f4m_1429b9440

// @f4 0x1429b9470
// `dynamic initializer for 'CanBePoweredAV''   workshop.cpp:1882
namespace f4m_1429b9480 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char CanBePoweredAV_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CanBePoweredAV();

void init_CanBePoweredAV()
{
    BGSDefaultObject_ctor(CanBePoweredAV_f, "CanBePoweredAV", 0x62, "Actor Value to signify an object should receive power on/off events if nonzero.");
    atexit_f(destroy_CanBePoweredAV);
}
}   // namespace f4m_1429b9480

// @f4 0x1429b94b0
// Workshop::`dynamic initializer for 'ConnectPointArt''   workshop.cpp:5057
namespace f4m_1429b94c0 {
extern unsigned char Workshop_ConnectPointArt[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_ConnectPointArt();

void Workshop_init_ConnectPointArt()
{
    BGSDefaultObject_ctor(Workshop_ConnectPointArt, "WorkshopConnectPointArt", 0x81, "Art used to display Connect Points in Workshop.");
    atexit_f(Workshop_destroy_ConnectPointArt);
}
}   // namespace f4m_1429b94c0

// @f4 0x1429b94f0
// Workshop::`anonymous namespace'::`dynamic initializer for 'CreatedPhysicsA''   workshop.cpp:12041
namespace f4m_1429b9500 {
extern unsigned char DAT_1458e0988[];
extern unsigned char DAT_1458e0998[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_CreatedPhysicsA();

void Workshop_init_CreatedPhysicsA()
{
    BSTArrayHeapAllocator_ctor(DAT_1458e0988);
    BSTArrayBase_ctor(DAT_1458e0998);
    atexit_f(Workshop_destroy_CreatedPhysicsA);
}
}   // namespace f4m_1429b9500

// @f4 0x1429b9520
// Workshop::`dynamic initializer for 'CurrentPlacementItemData''   workshop.cpp:4959
namespace f4m_1429b9530 {
extern unsigned char Workshop_CurrentPlacementItemData[];
extern unsigned char DAT_1458dfe68[];
extern unsigned char DAT_1458dfe78[];
extern unsigned char DAT_1458dfe80[];
extern unsigned char DAT_1458dfe90[];
extern unsigned char DAT_1458dfe98[];
extern unsigned char DAT_1458dfea8[];
extern unsigned char DAT_1458dfec0[];
extern void* DAT_1458dfeb0;
void hkAabb_ctor(void*);
void Workshop_PlacementItemData_Clear(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_CurrentPlacementItemData();

void Workshop_init_CurrentPlacementItemData()
{
    BSTArrayHeapAllocator_ctor(DAT_1458dfe68);
    BSTArrayBase_ctor(DAT_1458dfe78);
    BSTArrayHeapAllocator_ctor(DAT_1458dfe80);
    BSTArrayBase_ctor(DAT_1458dfe90);
    BSTArrayHeapAllocator_ctor(DAT_1458dfe98);
    BSTArrayBase_ctor(DAT_1458dfea8);
    DAT_1458dfeb0 = 0;
    hkAabb_ctor(DAT_1458dfec0);
    Workshop_PlacementItemData_Clear(Workshop_CurrentPlacementItemData);
    atexit_f(Workshop_destroy_CurrentPlacementItemData);
}
}   // namespace f4m_1429b9530

// @f4 0x1429b95a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429b95b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429b95b0

// @f4 0x1429b95c0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_1429b95d0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_1429b95d0

// @f4 0x1429b95e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429b95f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429b95f0

// @f4 0x1429b9600
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_1429b9610 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_1429b9610

// @f4 0x1429b9620
// Workshop::`dynamic initializer for 'DropUnsupportedItemsA''   workshop.cpp:5855
namespace f4m_1429b9630 {
extern unsigned char Workshop_DropUnsupportedItemsA[];
extern unsigned char DAT_1458e07a8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_DropUnsupportedItemsA();

void Workshop_init_DropUnsupportedItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_DropUnsupportedItemsA);
    BSTArrayBase_ctor(DAT_1458e07a8);
    atexit_f(Workshop_destroy_DropUnsupportedItemsA);
}
}   // namespace f4m_1429b9630

// @f4 0x1429b9650
// Workshop::`dynamic initializer for 'EditItemAABB''   workshop.cpp:4520
namespace f4m_1429b9660 {
extern uint8_t Workshop_EditItemAABB;
void* hkAabb_ctor(void*);

void* Workshop_init_EditItemAABB(void) {
    return hkAabb_ctor(&Workshop_EditItemAABB);
}
}   // namespace f4m_1429b9660

// @f4 0x1429b9660
// Workshop::`dynamic initializer for 'EditItemLoc''   workshop.cpp:4550
namespace f4m_1429b9670 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float Workshop_EditItemLoc;
extern float DAT_1458dfe24;
extern float DAT_1458dfe28;

void Workshop_init_EditItemLoc()
{
    Workshop_EditItemLoc = NiPoint3_ZERO;
    DAT_1458dfe24 = DAT_145c08da4;
    DAT_1458dfe28 = DAT_145c08da8;
}
}   // namespace f4m_1429b9670

// @f4 0x1429b96a0
// Workshop::`dynamic initializer for 'EditItemRot''   workshop.cpp:4551
namespace f4m_1429b96b0 {
struct Point3
{
    float x;
    float y;
    float z;
};

extern Point3 Workshop_EditItemRot;
extern const Point3 NiPoint3_ZERO;

// Initialises the point from its default value.
void Workshop_init_EditItemRot()
{
    Workshop_EditItemRot.x = NiPoint3_ZERO.x;
    Workshop_EditItemRot.y = NiPoint3_ZERO.y;
    Workshop_EditItemRot.z = NiPoint3_ZERO.z;
}
}   // namespace f4m_1429b96b0

// @f4 0x1429b96e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429b96f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429b96f0

// @f4 0x1429b96f0
// PowerUtils::`dynamic initializer for 'GeneratesPower''   workshop.cpp:1892
namespace f4m_1429b9700 {
extern unsigned char PowerUtils_GeneratesPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_GeneratesPower();

void PowerUtils_init_GeneratesPower()
{
    BGSDefaultObject_ctor(PowerUtils_GeneratesPower, "GeneratesPower", 4, "Keyword to signify this object generates power.");
    atexit_f(PowerUtils_destroy_GeneratesPower);
}
}   // namespace f4m_1429b9700

// @f4 0x1429b9730
// Workshop::`dynamic initializer for 'ItemBoundOffset''   workshop.cpp:4563
namespace f4m_1429b9740 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float Workshop_ItemBoundOffset;
extern float DAT_1458dfe54;
extern float DAT_1458dfe58;

void Workshop_init_ItemBoundOffset()
{
    Workshop_ItemBoundOffset = NiPoint3_ZERO;
    DAT_1458dfe54 = DAT_145c08da4;
    DAT_1458dfe58 = DAT_145c08da8;
}
}   // namespace f4m_1429b9740

// @f4 0x1429b9770
// Workshop::`dynamic initializer for 'MaterialTypeTerrain''   workshop.cpp:5023
namespace f4m_1429b9780 {
extern unsigned char Workshop_MaterialTypeTerrain[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_MaterialTypeTerrain();

void Workshop_init_MaterialTypeTerrain()
{
    BGSDefaultObject_ctor(Workshop_MaterialTypeTerrain, "MaterialTypeTerrain", 0x5e, "List of material types to indicate terrain.");
    atexit_f(Workshop_destroy_MaterialTypeTerrain);
}
}   // namespace f4m_1429b9780

// @f4 0x1429b97b0
// Workshop::Budget::`dynamic initializer for 'MaxDraws''   workshop.cpp:5089
namespace f4m_1429b97c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint32_t DAT_1436dc128;
extern uint32_t Workshop_Budget_MaxDraws;

void Workshop_Budget_init_MaxDraws()
{
    Workshop_Budget_MaxDraws = DAT_1436dc128;
}
}   // namespace f4m_1429b97c0

// @f4 0x1429b97c0
// Workshop::Budget::`dynamic initializer for 'MaxTriangles''   workshop.cpp:5090
namespace f4m_1429b97d0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int DAT_1436dc110;
extern int Workshop_Budget_MaxTriangles;

void Workshop_Budget_init_MaxTriangles()
{
    Workshop_Budget_MaxTriangles = DAT_1436dc110;
}
}   // namespace f4m_1429b97d0

// @f4 0x1429b97d0
// Workshop::`dynamic initializer for 'MovingStackedItemsA''   workshop.cpp:5941
namespace f4m_1429b97e0 {
extern unsigned char Workshop_MovingStackedItemsA[];
extern unsigned char DAT_1458e07c0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_MovingStackedItemsA();

void Workshop_init_MovingStackedItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_MovingStackedItemsA);
    BSTArrayBase_ctor(DAT_1458e07c0);
    atexit_f(Workshop_destroy_MovingStackedItemsA);
}
}   // namespace f4m_1429b97e0

// @f4 0x1429b9800
// Workshop::`dynamic initializer for 'MovingStackedWiresA''   workshop.cpp:5942
namespace f4m_1429b9810 {
extern unsigned char Workshop_MovingStackedWiresA[];
extern unsigned char DAT_1458e07d8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_MovingStackedWiresA();

void Workshop_init_MovingStackedWiresA()
{
    BSTArrayHeapAllocator_ctor(Workshop_MovingStackedWiresA);
    BSTArrayBase_ctor(DAT_1458e07d8);
    atexit_f(Workshop_destroy_MovingStackedWiresA);
}
}   // namespace f4m_1429b9810

// @f4 0x1429b9830
// `dynamic initializer for 'MustSnapAVObject''   workshop.cpp:4463
namespace f4m_1429b9840 {
extern unsigned char MustSnapAVObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MustSnapAVObject();

void init_MustSnapAVObject()
{
    BGSDefaultObject_ctor(MustSnapAVObject_f, "WorkshopItemMustSnapAV_DO", 0x62, "Workshop items with this actor value nonzero cannot be placed in the world unless they are validly snapped.");
    atexit_f(destroy_MustSnapAVObject);
}
}   // namespace f4m_1429b9840

// @f4 0x1429b9870
// `dynamic initializer for 'MustSnapObject''   workshop.cpp:4461
namespace f4m_1429b9880 {
extern unsigned char MustSnapObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MustSnapObject();

void init_MustSnapObject()
{
    BGSDefaultObject_ctor(MustSnapObject_f, "WorkshopItemMustSnap_DO", 4, "Workshop items with this keyword cannot be placed in the world unless they are validly snapped.");
    atexit_f(destroy_MustSnapObject);
}
}   // namespace f4m_1429b9880

// @f4 0x1429b98b0
// Workshop::`dynamic initializer for 'ObjectTypeWaterKeyword_DO''   workshop.cpp:5047
namespace f4m_1429b98c0 {
extern unsigned char Workshop_ObjectTypeWaterKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_ObjectTypeWaterKeyword_DO();

void Workshop_init_ObjectTypeWaterKeyword_DO()
{
    BGSDefaultObject_ctor(Workshop_ObjectTypeWaterKeyword_DO, "ObjectTypeWaterKeyword_DO", 4, "Keyword used to designate an object type of Water.");
    atexit_f(Workshop_destroy_ObjectTypeWaterKeyword_DO);
}
}   // namespace f4m_1429b98c0

// @f4 0x1429b98f0
// Workshop::`dynamic initializer for 'PlacementItemTranslLS''   workshop.cpp:4554
namespace f4m_1429b9900 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float Workshop_PlacementItemTranslLS;
extern float DAT_1458dfe44;
extern float DAT_1458dfe48;

void Workshop_init_PlacementItemTranslLS()
{
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO;
    DAT_1458dfe44 = DAT_145c08da4;
    DAT_1458dfe48 = DAT_145c08da8;
}
}   // namespace f4m_1429b9900

// @f4 0x1429b9930
// PowerUtils::`dynamic initializer for 'PowerConnectionKeyword''   workshop.cpp:1889
namespace f4m_1429b9940 {
extern unsigned char PowerUtils_PowerConnectionKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_PowerConnectionKeyword();

void PowerUtils_init_PowerConnectionKeyword()
{
    BGSDefaultObject_ctor(PowerUtils_PowerConnectionKeyword, "PowerConnection", 4, "Keyword to signify a wire from the workshop can be connect to the item.");
    atexit_f(PowerUtils_destroy_PowerConnectionKeyword);
}
}   // namespace f4m_1429b9940

// @f4 0x1429b9970
// PowerUtils::`dynamic initializer for 'PowerLineCableStartSound''   workshop.cpp:1902
namespace f4m_1429b9980 {
extern unsigned char PowerUtils_PowerLineCableStartSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_PowerLineCableStartSound();

void PowerUtils_init_PowerLineCableStartSound()
{
    BGSDefaultObject_ctor(PowerUtils_PowerLineCableStartSound, "PowerLineCableStartSound", 0x84, "Default sound played when a power line is started");
    atexit_f(PowerUtils_destroy_PowerLineCableStartSound);
}
}   // namespace f4m_1429b9980

// @f4 0x1429b99b0
// PowerUtils::`dynamic initializer for 'PowerLineCableStopSound''   workshop.cpp:1903
namespace f4m_1429b99c0 {
extern unsigned char PowerUtils_PowerLineCableStopSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_PowerLineCableStopSound();

void PowerUtils_init_PowerLineCableStopSound()
{
    BGSDefaultObject_ctor(PowerUtils_PowerLineCableStopSound, "PowerLineCableStopSound", 0x84, "Default sound played when a power line is connected");
    atexit_f(PowerUtils_destroy_PowerLineCableStopSound);
}
}   // namespace f4m_1429b99c0

// @f4 0x1429b99f0
// PowerUtils::`dynamic initializer for 'PowerSparks''   workshop.cpp:1899
namespace f4m_1429b9a00 {
extern unsigned char PowerUtils_PowerSparks[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_PowerSparks();

void PowerUtils_init_PowerSparks()
{
    BGSDefaultObject_ctor(PowerUtils_PowerSparks, "PowerSparks", 0x26, "Sparks which fire from the wire spline when running cable.");
    atexit_f(PowerUtils_destroy_PowerSparks);
}
}   // namespace f4m_1429b9a00

// @f4 0x1429b9a30
// PowerUtils::`dynamic initializer for 'RadiatesPower''   workshop.cpp:1893
namespace f4m_1429b9a40 {
extern unsigned char PowerUtils_RadiatesPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void PowerUtils_destroy_RadiatesPower();

void PowerUtils_init_RadiatesPower()
{
    BGSDefaultObject_ctor(PowerUtils_RadiatesPower, "RadiatesPower", 4, "Keyword to signify this object radiates power to objects in the vicinity.");
    atexit_f(PowerUtils_destroy_RadiatesPower);
}
}   // namespace f4m_1429b9a40

// @f4 0x1429b9a70
// Workshop::`dynamic initializer for 'RecalculateResourcesA''   workshop.cpp:5766
namespace f4m_1429b9a80 {
extern unsigned char Workshop_RecalculateResourcesA[];
extern unsigned char DAT_1458e0788[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_RecalculateResourcesA();

void Workshop_init_RecalculateResourcesA()
{
    BSTArrayHeapAllocator_ctor(Workshop_RecalculateResourcesA);
    BSTArrayBase_ctor(DAT_1458e0788);
    atexit_f(Workshop_destroy_RecalculateResourcesA);
}
}   // namespace f4m_1429b9a80

// @f4 0x1429b9aa0
// Workshop::`dynamic initializer for 'RecalculateResourcesALock''   workshop.cpp:5765
namespace f4m_1429b9ab0 {
extern uint8_t Workshop_RecalculateResourcesALock;
void* BSReadWriteLock_ctor(void*);

void* Workshop_init_RecalculateResourcesALock(void) {
    return BSReadWriteLock_ctor(&Workshop_RecalculateResourcesALock);
}
}   // namespace f4m_1429b9ab0

// @f4 0x1429b9ab0
// Workshop::`dynamic initializer for 'RecalculateResourcesCurrentlyProcessing''   workshop.cpp:5769
namespace f4m_1429b9ac0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_RecalculateResourcesCurrentlyProcessing;

void Workshop_init_RecalculateResourcesCurrentlyProcessing()
{
	Workshop_RecalculateResourcesCurrentlyProcessing = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429b9ac0

// @f4 0x1429b9ac0
// Workshop::`dynamic initializer for 'RootNode''   workshop.cpp:7341
namespace f4m_1429b9ad0 {
extern __m128i DAT_1458e0880;
extern int DAT_1458e0894;
extern unsigned char DAT_1458e0860[];
extern unsigned char DAT_1458e0870[];
extern unsigned char DAT_1458e0898;
extern unsigned int DAT_1458e0890;
extern void* DAT_1458e0878;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_RootNode();

void Workshop_init_RootNode()
{
    BSTArrayHeapAllocator_ctor(DAT_1458e0860);
    BSTArrayBase_ctor(DAT_1458e0870);
    DAT_1458e0878 = 0;
    DAT_1458e0890 = 0xffffffff;
    DAT_1458e0894 = 0;
    DAT_1458e0880 = _mm_setzero_si128();
    DAT_1458e0898 = 0;
    atexit_f(Workshop_destroy_RootNode);
}
}   // namespace f4m_1429b9ad0

// @f4 0x1429b9b20
// Workshop::`dynamic initializer for 'ScrappableItemsMap''   workshop.cpp:4524
namespace f4m_1429b9b30 {
extern uint8_t Workshop_destroy_ScrappableItemsMap;
void* atexit_f(void*);

void* Workshop_init_ScrappableItemsMap(void) {
    return atexit_f(&Workshop_destroy_ScrappableItemsMap);
}
}   // namespace f4m_1429b9b30

// @f4 0x1429b9b30
// PowerUtils::`dynamic initializer for 'SendPoweredOffC''   workshop.cpp:1910
namespace f4m_1429b9b40 {
class BSFixedString;

extern BSFixedString SendPoweredOffC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void PowerUtils_destroy_SendPoweredOffC();
extern int atexit_f(void (*cleanup)());

void PowerUtils_init_SendPoweredOffC()
{
    BSFixedString_ctor(&SendPoweredOffC_f, "TurnOff");
    atexit_f(PowerUtils_destroy_SendPoweredOffC);
}
}   // namespace f4m_1429b9b40

// @f4 0x1429b9b60
// PowerUtils::`dynamic initializer for 'SendPoweredOnC''   workshop.cpp:1909
namespace f4m_1429b9b70 {
class BSFixedString;

extern BSFixedString SendPoweredOnC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void PowerUtils_destroy_SendPoweredOnC();
extern int atexit_f(void (*cleanup)());

void PowerUtils_init_SendPoweredOnC()
{
    BSFixedString_ctor(&SendPoweredOnC_f, "Powered");
    atexit_f(PowerUtils_destroy_SendPoweredOnC);
}
}   // namespace f4m_1429b9b70

// @f4 0x1429b9b90
// Workshop::`dynamic initializer for 'StatusHandler''   workshop.cpp:11567
namespace f4m_1429b9ba0 {
void MainStatus_RegisterForStageEvents(void* object);
void atexit_f(void (*callback)());
void Workshop_destroy_StatusHandler();
extern uint64_t Workshop_StatusHandler;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void Workshop_init_StatusHandler() {
    MainStatus_RegisterForStageEvents(&Workshop_StatusHandler);
    atexit_f(Workshop_destroy_StatusHandler);
}
}   // namespace f4m_1429b9ba0

// @f4 0x1429b9bb0
// Workshop::`dynamic initializer for 'UnsupportedItemsALock''   workshop.cpp:5854
namespace f4m_1429b9bc0 {
extern int DAT_1458e0794;

void Workshop_init_UnsupportedItemsALock()
{
    DAT_1458e0794 = 0;
}
}   // namespace f4m_1429b9bc0

// @f4 0x1429b9bc0
// Workshop::`dynamic initializer for 'UpdatePositionAndMakeStaticItemsA''   workshop.cpp:304
namespace f4m_1429b9bd0 {
extern unsigned char Workshop_UpdatePositionAndMakeStaticItemsA[];
extern unsigned char DAT_1458df768[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_UpdatePositionAndMakeStaticItemsA();

void Workshop_init_UpdatePositionAndMakeStaticItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_UpdatePositionAndMakeStaticItemsA);
    BSTArrayBase_ctor(DAT_1458df768);
    atexit_f(Workshop_destroy_UpdatePositionAndMakeStaticItemsA);
}
}   // namespace f4m_1429b9bd0

// @f4 0x1429b9bf0
// Workshop::`dynamic initializer for 'UpdatePositionItemsA''   workshop.cpp:303
namespace f4m_1429b9c00 {
extern unsigned char Workshop_UpdatePositionItemsA[];
extern unsigned char DAT_1458df750[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_UpdatePositionItemsA();

void Workshop_init_UpdatePositionItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_UpdatePositionItemsA);
    BSTArrayBase_ctor(DAT_1458df750);
    atexit_f(Workshop_destroy_UpdatePositionItemsA);
}
}   // namespace f4m_1429b9c00

// @f4 0x1429b9c20
// Workshop::`dynamic initializer for 'WireNode''   workshop.cpp:7342
namespace f4m_1429b9c30 {
extern __m128i DAT_1458e08d0;
extern int DAT_1458e08e4;
extern unsigned char DAT_1458e08b0[];
extern unsigned char DAT_1458e08c0[];
extern unsigned char DAT_1458e08e8;
extern unsigned int DAT_1458e08e0;
extern void* DAT_1458e08c8;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void Workshop_destroy_WireNode();

void Workshop_init_WireNode()
{
    BSTArrayHeapAllocator_ctor(DAT_1458e08b0);
    BSTArrayBase_ctor(DAT_1458e08c0);
    DAT_1458e08c8 = 0;
    DAT_1458e08e0 = 0xffffffff;
    DAT_1458e08e4 = 0;
    DAT_1458e08d0 = _mm_setzero_si128();
    DAT_1458e08e8 = 0;
    atexit_f(Workshop_destroy_WireNode);
}
}   // namespace f4m_1429b9c30

// @f4 0x1429b9c80
// `dynamic initializer for 'WorkshopAcousticSpaceAV_DO''   workshop.cpp:159
namespace f4m_1429b9c90 {
extern unsigned char WorkshopAcousticSpaceAV_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopAcousticSpaceAV_DO();

void init_WorkshopAcousticSpaceAV_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpaceAV_DO_f, "WorkshopAcousticSpaceAV_DO", 0x62, "Actor Value used to indicate a workshop piece should create an Acoustic Space ref when placed.");
    atexit_f(destroy_WorkshopAcousticSpaceAV_DO);
}
}   // namespace f4m_1429b9c90

// @f4 0x1429b9cc0
// `dynamic initializer for 'WorkshopAcousticSpaceKeyword_DO''   workshop.cpp:158
namespace f4m_1429b9cd0 {
extern unsigned char WorkshopAcousticSpaceKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopAcousticSpaceKeyword_DO();

void init_WorkshopAcousticSpaceKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpaceKeyword_DO_f, "WorkshopAcousticSpaceKeyword_DO", 4, "Keyword applied to AcousticSpace linked refs.");
    atexit_f(destroy_WorkshopAcousticSpaceKeyword_DO);
}
}   // namespace f4m_1429b9cd0

// @f4 0x1429b9d00
// `dynamic initializer for 'WorkshopAcousticSpace_DO''   workshop.cpp:160
namespace f4m_1429b9d10 {
extern unsigned char WorkshopAcousticSpace_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopAcousticSpace_DO();

void init_WorkshopAcousticSpace_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpace_DO_f, "WorkshopAcousticSpace_DO", 0x13, "Acoustic Space to place when workshop pieces indicate they should create one.");
    atexit_f(destroy_WorkshopAcousticSpace_DO);
}
}   // namespace f4m_1429b9d10

// @f4 0x1429b9d40
// Workshop::`dynamic initializer for 'WorkshopAllowFreeBuild_DO''   workshop.cpp:5643
namespace f4m_1429b9d50 {
extern unsigned char Workshop_WorkshopAllowFreeBuild_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopAllowFreeBuild_DO();

void Workshop_init_WorkshopAllowFreeBuild_DO()
{
    BGSDefaultObject_ctor(Workshop_WorkshopAllowFreeBuild_DO, "WorkshopAllowFreeBuild_DO", 4, "Keyword to indicate that the Workshop where this keyword is found allows for free building.");
    atexit_f(Workshop_destroy_WorkshopAllowFreeBuild_DO);
}
}   // namespace f4m_1429b9d50

// @f4 0x1429b9d80
// `anonymous namespace'::`dynamic initializer for 'WorkshopAlwaysShowIcon''   workshop.cpp:515
namespace f4m_1429b9d90 {
extern unsigned char DAT_1458df7a8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopAlwaysShowIcon();

void init_WorkshopAlwaysShowIcon()
{
    BGSDefaultObject_ctor(DAT_1458df7a8, "WorkshopAlwaysShowIcon", 4, "Icon should be shown even if it doesn't pass conditions, goes on Recipe/Constructable object");
    atexit_f(destroy_WorkshopAlwaysShowIcon);
}
}   // namespace f4m_1429b9d90

// @f4 0x1429b9dc0
// `dynamic initializer for 'WorkshopArmorRackKeyword_DO''   workshop.cpp:156
namespace f4m_1429b9dd0 {
extern unsigned char WorkshopArmorRackKeyword_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopArmorRackKeyword_DO();

void init_WorkshopArmorRackKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopArmorRackKeyword_DO_f, "WorkshopArmorRackKeyword_DO", 4, "Workshop actors with this keyword are Armor Racks/Mannequins.");
    atexit_f(destroy_WorkshopArmorRackKeyword_DO);
}
}   // namespace f4m_1429b9dd0

// @f4 0x1429b9e00
// Workshop::`dynamic initializer for 'WorkshopBlockInteractionKeyword''   workshop.cpp:6313
namespace f4m_1429b9e10 {
extern unsigned char Workshop_WorkshopBlockInteractionKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopBlockInteractionKeyword();

void Workshop_init_WorkshopBlockInteractionKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopBlockInteractionKeyword, "WorkshopBlockInteractionKeyword", 4, "Keyword to indicate that player interaction with the item in Workshop is blocked.");
    atexit_f(Workshop_destroy_WorkshopBlockInteractionKeyword);
}
}   // namespace f4m_1429b9e10

// @f4 0x1429b9e40
// Workshop::`dynamic initializer for 'WorkshopContainerLinkKeyword''   workshop.cpp:5008
namespace f4m_1429b9e50 {
extern unsigned char Workshop_WorkshopContainerLinkKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopContainerLinkKeyword();

void Workshop_init_WorkshopContainerLinkKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopContainerLinkKeyword, "WorkshopContainerLink", 4, "Keyword to link a workshop to its container of components.");
    atexit_f(Workshop_destroy_WorkshopContainerLinkKeyword);
}
}   // namespace f4m_1429b9e50

// @f4 0x1429b9e80
// `dynamic initializer for 'WorkshopEditorPowerGridKeywordObject''   workshop.cpp:16863
namespace f4m_1429b9e90 {
extern unsigned char WorkshopEditorPowerGridKeywordObject_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopEditorPowerGridKeywordObject();

void init_WorkshopEditorPowerGridKeywordObject()
{
    BGSDefaultObject_ctor(WorkshopEditorPowerGridKeywordObject_f, "WorkshopEditorPowerGridLink", 4, "Keyword used to link Workshop Power Connectors together in the editor.");
    atexit_f(destroy_WorkshopEditorPowerGridKeywordObject);
}
}   // namespace f4m_1429b9e90

// @f4 0x1429b9ec0
// Workshop::`dynamic initializer for 'WorkshopHideHappinessBarAVObject''   workshop.cpp:5064
namespace f4m_1429b9ed0 {
extern unsigned char Workshop_WorkshopHideHappinessBarAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopHideHappinessBarAVObject();

void Workshop_init_WorkshopHideHappinessBarAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopHideHappinessBarAVObject, "WorkshopHideHappinessBarAVObject", 0x62, "Actor Value used on Workshop references to hide the Happiness bar if nonzero.");
    atexit_f(Workshop_destroy_WorkshopHideHappinessBarAVObject);
}
}   // namespace f4m_1429b9ed0

// @f4 0x1429b9f00
// `dynamic initializer for 'WorkshopIconWire''   workshop.cpp:1883
namespace f4m_1429b9f10 {
extern unsigned char WorkshopIconWire_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopIconWire();

void init_WorkshopIconWire()
{
    BGSDefaultObject_ctor(WorkshopIconWire_f, "WorkshopIconWire", 4, "Keyword for wire art object");
    atexit_f(destroy_WorkshopIconWire);
}
}   // namespace f4m_1429b9f10

// @f4 0x1429b9f40
// `dynamic initializer for 'WorkshopIgnoreNonRefOccupiedSnapPoint''   workshop.cpp:4460
namespace f4m_1429b9f50 {
extern unsigned char WorkshopIgnoreNonRefOccupiedSnapPoint_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorkshopIgnoreNonRefOccupiedSnapPoint();

void init_WorkshopIgnoreNonRefOccupiedSnapPoint()
{
    BGSDefaultObject_ctor(WorkshopIgnoreNonRefOccupiedSnapPoint_f, "WorkshopIgnoreNonRefOccupiedSnapPoint", 0x62, "If nonzero, when we check the reference for occupied snap points ignore non-reference collisions.");
    atexit_f(destroy_WorkshopIgnoreNonRefOccupiedSnapPoint);
}
}   // namespace f4m_1429b9f50

// @f4 0x1429b9f80
// Workshop::`dynamic initializer for 'WorkshopItemDeleteOnlyList''   workshop.cpp:5002
namespace f4m_1429b9f90 {
extern unsigned char Workshop_WorkshopItemDeleteOnlyList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopItemDeleteOnlyList();

void Workshop_init_WorkshopItemDeleteOnlyList()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemDeleteOnlyList, "WorkshopItemDeleteOnlyList", 0x5e, "FormList of items whose refs can only be deleted in workshop edit mode.");
    atexit_f(Workshop_destroy_WorkshopItemDeleteOnlyList);
}
}   // namespace f4m_1429b9f90

// @f4 0x1429b9fc0
// Workshop::`dynamic initializer for 'WorkshopItemKeyword''   workshop.cpp:4999
namespace f4m_1429b9fd0 {
extern unsigned char Workshop_WorkshopItemKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void Workshop_destroy_WorkshopItemKeyword();

void Workshop_init_WorkshopItemKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemKeyword, "WorkshopItem", 4, "Keyword to signify a placed workshop item.");
    atexit_f(Workshop_destroy_WorkshopItemKeyword);
}
}   // namespace f4m_1429b9fd0
