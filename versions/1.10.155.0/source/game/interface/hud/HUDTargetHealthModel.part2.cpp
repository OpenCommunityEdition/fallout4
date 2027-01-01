#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include <type_traits>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140ad9b20
// HUDTargetHealthModel::UpdateHUDModel   hudtargethealthmodel.cpp:84
#pragma push_macro("DEFER")
namespace f4m_140ad9b30 {
class HUDTargetHealthModel;
class HUDEnemyHealthDisplayEvent;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

private:
    const char* text;
};

struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    float healthPercent;
    float actualHealthPercent;
    bool hostile;
    bool legendary;
    bool highLevel;
};

template <class Event>
class BSTValueEventSource {
public:
    bool SetValueIfDifferent(const HUDEnemyHealthDisplayData&);
    void ClearValueIfHasValue();

private:
    void* sinkVtable;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedExchangeAdd(&referenceCount, -1) - 1 & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long referenceCount;
};

class TESObjectREFR {
public:
    unsigned char form[0x20];
    BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

namespace ActorUtils {
bool IsLegendaryNPC(const TESObjectREFR&);
}

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (pointer) {
            pointer->handleRef.DecRefCount();
        }
    }

    T* pointer;
};

struct EventSmartPointer;
extern EventSmartPointer* BSPointerHandleSmartPointer_scalar_deleting_destructor(EventSmartPointer*, unsigned int);

struct EventSmartPointer {
    ~EventSmartPointer() { BSPointerHandleSmartPointer_scalar_deleting_destructor(this, 0); }
    TESObjectREFR* pointer;
};

template <class T>
class DeferredValue {
public:
    DeferredValue() : present(false) {}
    ~DeferredValue() { Clear(); }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    void Set(const T& value)
    {
        if (present) {
            Get() = value;
        } else {
            new (&storage) T(value);
            present = true;
        }
    }

    void Clear()
    {
        if (present) {
            Get().~T();
            present = false;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool present;
};

template <class T, class Evaluate>
struct Deferred {
    typedef Evaluate Capture;

    explicit Deferred(const Evaluate& function) : evaluate(function) {}

    template <class A, class B>
    Deferred(const A& a, const B& b) : evaluate(a, b) {}

    DeferredValue<T> value;
    Evaluate evaluate;

    const T& Get()
    {
        if (!value.present) {
            value.Set(evaluate());
        }
        return value.Get();
    }
};

template <class T, class Evaluate>
struct OneShotQuery {
    typedef Evaluate Capture;
    explicit OneShotQuery(const Evaluate& function) : evaluated(false), evaluate(function) {}

    T result;
    bool evaluated;
    Evaluate evaluate;
};

typedef OneShotQuery<bool, struct ClearOldTargetCapture> OldTargetQuery;

struct RefHandle {
    uint32_t id;
};

template <class T>
struct EventData {
    DeferredValue<T> data;
    bool changed;
};

struct ModelCapture {
    HUDTargetHealthModel* model;
};

typedef Deferred<EventData<RefHandle>, ModelCapture> RefEvent;
typedef Deferred<EventData<float>, ModelCapture> HealthEvent;
typedef Deferred<bool, ModelCapture> ModelTest;

struct RefEventCapture { RefEvent* event; };
typedef Deferred<bool, RefEventCapture> RefEventTest;
typedef Deferred<RefHandle, RefEventCapture> EventHandle;

struct VATSReleasedCapture {
    HUDTargetHealthModel* model;
    RefEvent* vatsEvent;
};
typedef Deferred<bool, VATSReleasedCapture> VATSReleasedTest;

struct AutoAimClearedCapture {
    HUDTargetHealthModel* model;
    RefEventTest* autoAimChanged;
    RefEventTest* autoAimHasHandle;
};
typedef Deferred<bool, AutoAimClearedCapture> AutoAimClearedTest;

struct ClearOldTargetCapture {
    HUDTargetHealthModel* model;
    ModelTest* graceExpired;
    VATSReleasedTest* vatsReleased;
    bool operator()() const;
};

struct EventHandleCapture { EventHandle* handle; };
typedef Deferred<EventSmartPointer, EventHandleCapture> EventRef;
typedef Deferred<NiPointer<TESObjectREFR>, EventHandleCapture> ActivationRef;

struct EventRefCapture {
    RefEvent* event;
    EventRef* ref;
};
typedef Deferred<bool, EventRefCapture> EventRefTest;

struct PickRefCapture { ActivationRef* ref; };
typedef Deferred<Actor*, PickRefCapture> PickActor;

struct PickActorCapture { PickActor* actor; };
typedef Deferred<bool, PickActorCapture> PickActorTest;

struct CommandedActorCapture {};
typedef Deferred<Actor*, CommandedActorCapture> CommandedActor;

struct PickMatchesCommandCapture {
    PickActor* actor;
    CommandedActor* commandedActor;
};
typedef Deferred<bool, PickMatchesCommandCapture> PickMatchesCommandTest;

struct PickCommandAvailabilityCapture {
    PickMatchesCommandTest* matchesCommand;
    PickActorTest* actorIsCommandable;
    PickActorTest* actorCanDoFavor;
};
typedef Deferred<bool, PickCommandAvailabilityCapture> PickCommandAvailabilityTest;

struct PickCommandTargetCapture {
    PickCommandAvailabilityTest* commandAvailable;
    PickActorTest* actorIsOrderTarget;
};
typedef Deferred<bool, PickCommandTargetCapture> PickCommandTargetTest;

struct ActivationPickCapture {
    RefEvent* event;
    ActivationRef* ref;
    PickCommandTargetTest* commandTarget;
};
typedef Deferred<bool, ActivationPickCapture> ActivationPickTest;

enum TargetSource {
    kVATS,
    kAutoAim,
    kActivationPick,
    kNoTarget
};

struct CandidateSourceCapture {
    EventRefTest* validVATS;
    EventRefTest* validAutoAim;
    ActivationPickTest* validActivationPick;
    EventRef* autoAimRef;
    ActivationRef* activationRef;
    TargetSource operator()() const;
};

struct CandidateSourceEvaluator {
    const CandidateSourceCapture* source;
    TargetSource operator()() const { return (*source)(); }
};
typedef Deferred<TargetSource, CandidateSourceEvaluator> CandidateSource;

struct PreferCandidateCapture {
    CandidateSource* candidate;
    HUDTargetHealthModel* model;
    bool operator()() const;
};
typedef Deferred<bool, PreferCandidateCapture> PreferCandidateTest;

struct CandidateHandleCapture {
    CandidateSource* source;
    EventHandle* vats;
    EventHandle* autoAim;
    EventHandle* activation;
};

struct ReplaceTargetCapture {
    PreferCandidateTest* preferCandidate;
    HUDTargetHealthModel* model;
    CandidateHandleCapture* handle;
    bool operator()() const;
};
typedef Deferred<bool, ReplaceTargetCapture> ReplaceTargetTest;

typedef Deferred<NiPointer<TESObjectREFR>, ModelCapture> SelectedRef;
struct SelectedRefCapture {
    SelectedRef* ref;
    Actor* operator()() const;
};
typedef Deferred<Actor*, SelectedRefCapture> SelectedActor;

struct SelectedActorCapture { SelectedActor* actor; };
typedef Deferred<bool, SelectedActorCapture> SelectedActorTest;
typedef Deferred<BSFixedString, SelectedActorCapture> SelectedName;

struct SelectedAngleCapture {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
};
typedef Deferred<int, SelectedAngleCapture> SelectedAngle;
struct AngleCapture { SelectedAngle* angle; };
typedef Deferred<bool, AngleCapture> AngleTest;

struct CrosshairCapture {};
typedef Deferred<RefHandle, CrosshairCapture> CrosshairHandle;
class NiAVObject;
typedef Deferred<NiAVObject*, SelectedActorCapture> SelectedNode;

struct SelectedNodeTestCapture {
    CrosshairHandle* crosshairHandle;
    HUDTargetHealthModel* model;
    SelectedNode* node;
};
typedef Deferred<bool, SelectedNodeTestCapture> SelectedNodeTest;

struct VisibilityTarget {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
    ModelTest* vatsSelected;
    SelectedActorTest* actorIsDead;
};

struct VisibilityPredicates {
    AngleTest* outsideAngle;
    SelectedNodeTest* interactionNode;
    SelectedActorTest* inCombat;
    ActivationPickTest* validActivationPick;
};

struct ShowTargetCapture {
    ShowTargetCapture(const VisibilityTarget& givenTarget, const VisibilityPredicates& givenPredicates)
        : target(givenTarget), predicates(givenPredicates)
    {}

    VisibilityTarget target;
    VisibilityPredicates predicates;

    bool operator()() const;
};
typedef Deferred<bool, ShowTargetCapture> ShowTargetTest;

struct RecomputeHostilityCapture {
    HUDTargetHealthModel* model;
    ReplaceTargetTest* targetChanged;
    PreferCandidateTest* preferCandidate;
    SelectedActorTest* actorIsDead;
};
typedef Deferred<bool, RecomputeHostilityCapture> RecomputeHostilityTest;

struct HostilityCapture {
    ModelTest* vatsSelected;
    SelectedActorTest* hostileToPlayer;
    SelectedActorTest* inCombat;
};
typedef Deferred<bool, HostilityCapture> Hostility;

struct DisplayHostilityCapture {
    RecomputeHostilityTest* recomputeHostility;
    Hostility* hostility;
    HUDTargetHealthModel* model;
    bool operator()() const;
};

struct ActorHealthCapture {
    SelectedActorTest* actorIsDead;
    SelectedActor* actor;
};
typedef Deferred<float, ActorHealthCapture> ActorHealth;
struct ScaledHealthCapture { ActorHealth* health; };
typedef Deferred<float, ScaledHealthCapture> ScaledHealth;

struct HealthEventCapture { HealthEvent* event; };
typedef Deferred<float, HealthEventCapture> ForcedHealth;
typedef Deferred<bool, HealthEventCapture> ForcedHealthPresent;

struct UseForcedHealthCapture {
    ModelTest* vatsSelected;
    ForcedHealthPresent* forcedHealthPresent;
};
typedef Deferred<bool, UseForcedHealthCapture> UseForcedHealthTest;

struct DisplayHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ForcedHealth* forcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ActualHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ClearGraceCapture {
    ShowTargetTest* showTarget;
    ModelTest* vatsSelected;
    HUDTargetHealthModel* model;
    EventRefTest* validAutoAim;
    RefEventTest* autoAimChanged;
    bool operator()() const;
};
typedef Deferred<bool, ClearGraceCapture> ClearGraceTest;

struct RestartGraceCapture {
    ClearGraceTest* clearGrace;
    PreferCandidateTest* preferCandidate;
    AutoAimClearedTest* autoAimCleared;
    bool operator()() const;
};

extern bool lambda_165293f3_op_call(const ClearOldTargetCapture*);
extern TargetSource lambda_80ecd673_op_call(const CandidateSourceCapture*);
extern bool lambda_fc4892b8_op_call(const ReplaceTargetCapture*);
extern bool lambda_52100ce3_op_call(const RestartGraceCapture*);
extern bool lambda_ede42fd1_op_call(const ClearGraceCapture*);
extern bool lambda_5dbb9043_op_call(const ShowTargetCapture*);
extern const BSFixedString& BSTCachedCalculation_op_call(SelectedName*);
extern float lambda_d21961f4_op_call(const DisplayHealthCapture*);
extern float lambda_3d413924_op_call(const ActualHealthCapture*);
extern bool lambda_f736af1e_op_call(const DisplayHostilityCapture*);
extern const NiPointer<TESObjectREFR>& BSTCachedCalculation_op_call_2(SelectedRef*);
extern Actor* GetAsActor(TESObjectREFR*);
extern bool lambda_c802a36f_op_call(const SelectedActorCapture*);
extern uint64_t DAT_145b5b6d8;
extern SettingT<GameSettingCollection> iEnemyHealthDisplayTime;

inline bool ClearOldTargetCapture::operator()() const { return lambda_165293f3_op_call(this); }
inline TargetSource CandidateSourceCapture::operator()() const { return lambda_80ecd673_op_call(this); }
inline bool ReplaceTargetCapture::operator()() const { return lambda_fc4892b8_op_call(this); }
inline Actor* SelectedRefCapture::operator()() const { return GetAsActor(BSTCachedCalculation_op_call_2(ref).pointer); }
inline bool ShowTargetCapture::operator()() const { return lambda_5dbb9043_op_call(this); }
inline bool DisplayHostilityCapture::operator()() const { return lambda_f736af1e_op_call(this); }
inline float DisplayHealthCapture::operator()() const { return lambda_d21961f4_op_call(this); }
inline float ActualHealthCapture::operator()() const { return lambda_3d413924_op_call(this); }
inline bool ClearGraceCapture::operator()() const { return lambda_ede42fd1_op_call(this); }
inline bool RestartGraceCapture::operator()() const { return lambda_52100ce3_op_call(this); }

class HUDTargetHealthModel {
public:
    void UpdateHUDModel();

private:
    friend struct PreferCandidateCapture;
    unsigned char targetEventSinks[0x80];
    uint64_t graceStart;
    uint64_t graceEnd;
    bool graceActive;
    unsigned char gracePadding[7];
    DeferredValue<RefHandle> target;
    TargetSource targetSource;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> displayEvent;
};

inline bool PreferCandidateCapture::operator()() const { return candidate->Get() <= model->targetSource; }

#define DEFER(Type, name, ...) const Type::Capture name##Capture = { __VA_ARGS__ }; Type name(name##Capture)

// src: PC_PDB_2019 0x140ad9b30
void HUDTargetHealthModel::UpdateHUDModel()
{
    DEFER(ModelTest, graceExpired, this);
    DEFER(RefEvent, vatsEvent, this);
    DEFER(VATSReleasedTest, vatsReleased, this, &vatsEvent);
    DEFER(RefEvent, autoAimEvent, this);
    DEFER(RefEventTest, autoAimChanged, &autoAimEvent);
    DEFER(RefEventTest, autoAimHasHandle, &autoAimEvent);
    DEFER(AutoAimClearedTest, autoAimCleared, this, &autoAimChanged, &autoAimHasHandle);
    DEFER(OldTargetQuery, clearOldTarget, this, &graceExpired, &vatsReleased);
    if (clearOldTarget.evaluate()) {
        target.Clear();
        targetSource = kNoTarget;
        graceActive = false;
    }

    DEFER(RefEvent, activationEvent, this);
    DEFER(EventHandle, vatsHandle, &vatsEvent);
    DEFER(EventHandle, autoAimHandle, &autoAimEvent);
    DEFER(EventHandle, activationHandle, &activationEvent);
    DEFER(EventRef, vatsRef, &vatsHandle);
    DEFER(EventRef, autoAimRef, &autoAimHandle);
    DEFER(ActivationRef, activationRef, &activationHandle);
    DEFER(EventRefTest, validVATS, &vatsEvent, &vatsRef);
    DEFER(EventRefTest, validAutoAim, &autoAimEvent, &autoAimRef);
    DEFER(PickActor, activationActor, &activationRef);
    DEFER(PickActorTest, activationIsCommandable, &activationActor);
    DEFER(CommandedActor, commandedActor);
    DEFER(PickMatchesCommandTest, activationMatchesCommand, &activationActor, &commandedActor);
    DEFER(PickActorTest, activationCanDoFavor, &activationActor);
    DEFER(PickActorTest, activationIsOrderTarget, &activationActor);
    DEFER(PickCommandAvailabilityTest, commandAvailable, &activationMatchesCommand, &activationIsCommandable,
          &activationCanDoFavor);
    DEFER(PickCommandTargetTest, commandTarget, &commandAvailable, &activationIsOrderTarget);
    DEFER(ActivationPickTest, validActivationPick, &activationEvent, &activationRef, &commandTarget);

    const CandidateSourceCapture resolveCandidate = {
        &validVATS, &validAutoAim, &validActivationPick, &autoAimRef, &activationRef
    };
    DEFER(CandidateSource, candidate, &resolveCandidate);
    DEFER(PreferCandidateTest, preferCandidate, &candidate, this);
    CandidateHandleCapture candidateHandle = { &candidate, &vatsHandle, &autoAimHandle, &activationHandle };
    if (preferCandidate.Get()) {
        targetSource = candidate.Get();
    }

    DEFER(ReplaceTargetTest, targetChanged, &preferCandidate, this, &candidateHandle);
    targetChanged.Get();

    DEFER(SelectedRef, selectedRef, this);
    DEFER(SelectedActor, selectedActor, &selectedRef);
    DEFER(SelectedActorTest, inCombat, &selectedActor);
    DEFER(SelectedActorTest, hostileToPlayer, &selectedActor);
    DEFER(SelectedActorTest, actorIsDead, &selectedActor);
    DEFER(SelectedAngle, selectedAngle, this, &selectedActor);
    DEFER(AngleTest, outsideAngle, &selectedAngle);
    DEFER(CrosshairHandle, crosshairHandle);
    DEFER(SelectedNode, selectedNode, &selectedActor);
    DEFER(SelectedNodeTest, interactionNode, &crosshairHandle, this, &selectedNode);
    DEFER(ModelTest, vatsSelected, this);
    const VisibilityTarget visibilityTarget = { this, &selectedActor, &vatsSelected, &actorIsDead };
    const VisibilityPredicates visibilityPredicates = { &outsideAngle, &interactionNode, &inCombat, &validActivationPick };
    ShowTargetTest showTarget(visibilityTarget, visibilityPredicates);
    DEFER(SelectedName, selectedName, &selectedActor);
    DEFER(RecomputeHostilityTest, recomputeHostility, this, &targetChanged, &preferCandidate, &actorIsDead);
    DEFER(Hostility, hostility, &vatsSelected, &hostileToPlayer, &inCombat);
    typedef OneShotQuery<bool, DisplayHostilityCapture> HostilityQuery;
    DEFER(HostilityQuery, displayHostility, &recomputeHostility, &hostility, this);
    DEFER(ActorHealth, actorHealth, &actorIsDead, &selectedActor);
    DEFER(ScaledHealth, scaledHealth, &actorHealth);
    DEFER(HealthEvent, forcedHealthEvent, this);
    DEFER(ForcedHealth, forcedHealth, &forcedHealthEvent);
    DEFER(ForcedHealthPresent, forcedHealthPresent, &forcedHealthEvent);
    DEFER(UseForcedHealthTest, useForcedHealth, &vatsSelected, &forcedHealthPresent);
    typedef OneShotQuery<float, DisplayHealthCapture> DisplayHealthQuery;
    typedef OneShotQuery<float, ActualHealthCapture> ActualHealthQuery;
    DEFER(DisplayHealthQuery, displayHealth, &useForcedHealth, &forcedHealth, &scaledHealth);
    DEFER(ActualHealthQuery, actualHealth, &useForcedHealth, &scaledHealth);

    DEFER(ClearGraceTest, clearGrace, &showTarget, &vatsSelected, this, &validAutoAim, &autoAimChanged);
    typedef OneShotQuery<bool, RestartGraceCapture> RestartGraceQuery;
    DEFER(RestartGraceQuery, restartGrace, &clearGrace, &preferCandidate, &autoAimCleared);
    if (restartGrace.evaluate()) {
        const uint64_t start = DAT_145b5b6d8;
        const uint32_t duration = static_cast<uint32_t>(iEnemyHealthDisplayTime.uValue.i);
        graceStart = start;
        graceEnd = DAT_145b5b6d8 + duration;
        graceActive = true;
    } else if (graceActive && clearGrace.Get()) {
        graceActive = false;
    }

    typedef OneShotQuery<bool, SelectedActorCapture> HighLevelQuery;
    DEFER(HighLevelQuery, highLevel, &selectedActor);
    if (showTarget.Get()) {
        HUDEnemyHealthDisplayData data;
        data.name = BSTCachedCalculation_op_call(&selectedName);
        data.healthPercent = displayHealth.evaluate();
        data.actualHealthPercent = actualHealth.evaluate();
        data.hostile = displayHostility.evaluate();
        data.legendary = ActorUtils::IsLegendaryNPC(*selectedActor.Get());
        data.highLevel = lambda_c802a36f_op_call(&highLevel.evaluate);
        displayEvent.SetValueIfDifferent(data);
    } else {
        target.Clear();
        targetSource = kNoTarget;
        displayEvent.ClearValueIfHasValue();
    }
}

#undef DEFER
}   // namespace f4m_140ad9b30
#pragma pop_macro("DEFER")

// @f4 0x140adac50
// <lambda_ba98617837fa1a780a8bad2ae1e3d4b8>::operator()   hudtargethealthmodel.cpp:129
namespace f4m_140adac60 {
template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandleValue;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    H m_Handle;
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& sp) : m_pObject(sp.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& GetValue() { return Value; }
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

// BSTCachedCalculation<<lambda_c5b5acc74751226b440a3634d1a93d8b> > (lambda type, not bindable)
class CachedTarget_140aded30
{
public:
    const ObjectRefHandle& BSTCachedCalculation_op_call_3();
};

// the cached calculation's lambda: captures the other cached calculation by reference
struct HandleCalc_140adac60
{
    CachedTarget_140aded30& rTarget;
    ObjectRefHandle operator()() const { return rTarget.BSTCachedCalculation_op_call_3(); }
};

template <class F> class BSTCachedCalculation
{
public:
    ObjectRefHandle& operator()()
    {
        if (!cachedValue.HasValue())
            cachedValue = calculate();
        return cachedValue.GetValue();
    }

    BSTOptional<ObjectRefHandle> cachedValue;
    F calculate;
};

struct Closure_140adac60
{
    NiPointer<TESObjectREFR> lambda_ba986178_op_call() const;
    BSTCachedCalculation<HandleCalc_140adac60>& rCachedHandle;
};

// <lambda_ba98617837fa1a780a8bad2ae1e3d4b8>::operator() (HUDTargetHealthModel.cpp; lambda closure stand-in)
NiPointer<TESObjectREFR> Closure_140adac60::lambda_ba986178_op_call() const
{
    ObjectRefHandle& hRef = rCachedHandle();
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    return spRef;
}
}   // namespace f4m_140adac60

// @f4 0x140ade760
// BSTCachedCalculation<<lambda_ab606b13b4bfb5741054d8316ffc9709> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade770 {
// src: PC_PDB_2019 0x140ade770

template <class T>
struct BSTOptional_140ade770 {
    BSTOptional_140ade770() : m_hasValue(false) {}
    BSTOptional_140ade770(const BSTOptional_140ade770& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ade770& operator=(const BSTOptional_140ade770& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ade770 {
    EventData_140ade770(const BSTOptional_140ade770<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ade770<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ade770 {
    uint64_t m_unk00;
    BSTOptional_140ade770<uint32_t> m_opt;
    bool m_dirty;
    char m_pad11[3];
    BSSpinLock m_lock;

    EventData_140ade770 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ade770 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140ade770 {
public:
    const BSTOptional_140ade770<EventData_140ade770>& GetEventData_140ade770();

    BSTOptional_140ade770<EventData_140ade770> m_data;
    EventSource_140ade770* m_source;
};

const BSTOptional_140ade770<EventData_140ade770>& EventSink_140ade770::GetEventData_140ade770() {
    if (!m_data.m_hasValue) {
        EventData_140ade770 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ade770(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ade770

// @f4 0x140ade850
// BSTCachedCalculation<<lambda_b43d918144cfba4af110d37f6d4c807e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ade860 {
// src: PC_PDB_2019 0x140ade860

template <class T>
struct BSTOptional_140ade860 {
    BSTOptional_140ade860() : m_hasValue(false) {}
    BSTOptional_140ade860(const BSTOptional_140ade860& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ade860& operator=(const BSTOptional_140ade860& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ade860 {
    EventData_140ade860(const BSTOptional_140ade860<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ade860<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ade860 {
    char m_unk00[0x28];
    BSTOptional_140ade860<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140ade860 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ade860 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140ade860 {
public:
    const BSTOptional_140ade860<EventData_140ade860>& GetEventData_140ade860();

    BSTOptional_140ade860<EventData_140ade860> m_data;
    EventSource_140ade860* m_source;
};

const BSTOptional_140ade860<EventData_140ade860>& EventSink_140ade860::GetEventData_140ade860() {
    if (!m_data.m_hasValue) {
        EventData_140ade860 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ade860(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ade860

// @f4 0x140aded20
// BSTCachedCalculation<<lambda_c5b5acc74751226b440a3634d1a93d8b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140aded30 {
// src: PC_PDB_2019 0x140aded30

template <class T>
struct BSTOptional_140aded30 {
    BSTOptional_140aded30() : m_hasValue(false) {}
    BSTOptional_140aded30(const BSTOptional_140aded30& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140aded30& operator=(const BSTOptional_140aded30& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140aded30 {
    EventData_140aded30(const BSTOptional_140aded30<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140aded30<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140aded30 {
    char m_unk00[0x48];
    BSTOptional_140aded30<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140aded30 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140aded30 out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink_140aded30 {
public:
    const BSTOptional_140aded30<EventData_140aded30>& GetEventData_140aded30();

    BSTOptional_140aded30<EventData_140aded30> m_data;
    EventSource_140aded30* m_source;
};

const BSTOptional_140aded30<EventData_140aded30>& EventSink_140aded30::GetEventData_140aded30() {
    if (!m_data.m_hasValue) {
        EventData_140aded30 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140aded30(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140aded30

// @f4 0x140adeeb0
// BSTCachedCalculation<<lambda_d2ce6ae46496636988806ecf67323ca1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140adeec0 {
// src: PC_PDB_2019 0x140adeec0

template <class T>
struct BSTOptional_140adeec0 {
    BSTOptional_140adeec0() : m_hasValue(false) {}
    BSTOptional_140adeec0(const BSTOptional_140adeec0& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140adeec0& operator=(const BSTOptional_140adeec0& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140adeec0 {
    EventData_140adeec0(const BSTOptional_140adeec0<float>& opt)
        : m_opt(opt) {}

    BSTOptional_140adeec0<float> m_opt;
    bool m_dirty;
};

struct EventSource_140adeec0 {
    char m_unk00[0x68];
    BSTOptional_140adeec0<float> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140adeec0 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140adeec0 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140adeec0 {
public:
    const BSTOptional_140adeec0<EventData_140adeec0>& GetEventData_140adeec0();

    BSTOptional_140adeec0<EventData_140adeec0> m_data;
    EventSource_140adeec0* m_source;
};

const BSTOptional_140adeec0<EventData_140adeec0>& EventSink_140adeec0::GetEventData_140adeec0() {
    if (!m_data.m_hasValue) {
        EventData_140adeec0 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140adeec0(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140adeec0

// @f4 0x142a81c10
// `dynamic initializer for 'iEnemyHealthDisplayAngle''   hudtargethealthmodel.cpp:36
namespace f4m_142a81c20 {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace f4m_142a81c20

// @f4 0x142a81c70
// `dynamic initializer for 'iEnemyHealthDisplayTime''   hudtargethealthmodel.cpp:37
namespace f4m_142a81c80 {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace f4m_142a81c80

// @f4 0x142bcb3b0
// `dynamic atexit destructor for 'iEnemyHealthDisplayAngle''
namespace f4m_142bcb3c0 {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace f4m_142bcb3c0

// @f4 0x142bcb3f0
// `dynamic atexit destructor for 'iEnemyHealthDisplayTime''
namespace f4m_142bcb400 {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace f4m_142bcb400
