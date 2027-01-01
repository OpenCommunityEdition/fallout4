#include "f4_common.h"
#include "ActorValue.h"
#include <new>
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140c3af20
// PipboyPlayerInfoData::Populate   pipboyplayerinfodata.cpp:124
namespace f4m_140c3af30 {
class Calendar;
class PipboyThrottleManager;
class TBO_InstanceData;

// callees that are members of kit classes without a declaration there, or free functions (PC_PDB_2019 names)
extern void BSTEventSource_RegisterSink(void *self, void *pSink);            // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::RegisterSink
extern void BSTEventSource_RegisterSink_2(void *self, void *pSink);            // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::RegisterSink
extern void BSTEventSource_RegisterSink_3(void *self, void *pSink);            // BSTEventSource<PerkPointIncreaseEvent>::RegisterSink
extern void BSTEventSource_RegisterSink_4(void *self, void *pSink);            // BSTEventSource<ActorEquipManagerEvent::Event>::RegisterSink
extern void TESObjectREFR_RegisterInventoryEventSink(TESObjectREFR *self, void *apSink);  // TESObjectREFR::RegisterInventoryEventSink
extern void LevelIncrease_RegisterSink(void *apSink);                       // LevelIncrease::UnregisterSink (PDB name)
extern void SPECIALMenuEvent_RegisterSink(void *apSink);                       // SPECIALMenuEvent::UnregisterSink (PDB name)
extern void HourPassed_RegisterSink(void *apSink);                       // HourPassed::UnregisterSink (PDB name)
extern void BGSInventoryItemEvent_RegisterSink(void *apSink);                       // BGSInventoryItemEvent::UnregisterSink (PDB name)
extern void PlayerActiveEffectChanged_RegisterSink(void *apSink);                       // PlayerActiveEffectChanged::UnregisterSink (PDB name)
extern void PlayerCharacterQuestEvent_RegisterSink(void *apSink);                       // PlayerCharacterQuestEvent::UnregisterSink (PDB name)
extern void PlayerDifficultySettingChanged_RegisterSink(void *apSink);                       // PlayerDifficultySettingChanged::UnregisterSink (PDB name)
extern unsigned int TESObjectREFR_GetGoldAmount(const TESObjectREFR *self);  // TESObjectREFR::GetGoldAmount
extern unsigned short Actor_GetLevel(const Actor *self);        // Actor::GetLevel
extern const char *TESObjectREFR_GetBaseFullName(const TESObjectREFR *self);   // TESObjectREFR::GetBaseFullName
extern int Calendar_GetMonth(const Calendar *self);                // Calendar::GetMonth
extern char Calendar_GetDay(const Calendar *self);               // Calendar day of month (the PDB name at this address is unproven)
extern unsigned int Calendar_GetYear(const Calendar *self);       // Calendar::GetYear
extern float Calendar_GetHour(const Calendar *self);              // Calendar::GetHour

extern ActorValue &BSTSingletonImplicit_QInstance();   // BSTSingletonImplicit<ActorValue>::QInstance

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // BSIntrusiveRefCounted, 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }
    TESForm *pObject;                    // 0x0
    TBO_InstanceData *spInstanceData;    // 0x8 (BSTSmartPointer)
};

// Actor's virtual at vftable slot 300 (+0x960); the kit Actor.h has no virtual list to call it by name
inline void ActorVirtual300(Actor *apActor, BGSObjectInstance *apInstance) {
    typedef void (*Slot)(Actor *, BGSObjectInstance *);
    (*reinterpret_cast<Slot **>(apActor))[300](apActor, apInstance);
}

class PlayerCharacter : public Actor {
public:
    void GetInventoryEncumbrance(float &afCurrentEncumbrance, float &afMaxEncumbrance);
    float GetLevelProgressPct(float afProgress) const;

    char afterActor[0xcf1 - 0x490];
    unsigned char _PerkCount;          // 0xcf1
    char afterPerkCount[0xd80 - 0xcf2];
    TESObjectREFR *pWeaponAmmoRef;     // 0xd80
};
extern PlayerCharacter *pPlayer_f;   // PlayerCharacter singleton
// inline, our name: the argument is evaluated before the vftable load, as in the listing (a direct virtual call
// loads the vftable first)
inline float GetValueOf(Actor *apActor, const ActorValueInfo &arInfo) { return apActor->GetActorValue(arInfo); }
// The listing forms player+0x58 (the ActorValueOwner base of Actor) once, with no null test, before both QInstance
// calls of the second value of each pair. A C++ upcast of the pointer or of the dereferenced reference carries a null
// test with this compiler, and the kit ActorValueOwner has no non-virtual member to make the adjusted call through,
// so the base address is formed by offset here.
inline const ActorValueOwner *OwnerOf(const Actor *apActor) {
    return reinterpret_cast<const ActorValueOwner *>(reinterpret_cast<const char *>(apActor) + 0x58);
}
extern Calendar *DAT_1458d0ac0;          // Calendar singleton

namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }

class ActorEquipManager {
public:
    void *singletonBase;
    BSTEventSource<ActorEquipManagerEvent::Event> eventSource;   // 0x8
};
extern ActorEquipManager *DAT_1459d75c8;

namespace BSTGlobalEvent {
    template <class T> class EventSource {
    public:
        EventSource(void *apKillSwitch);
        char singletonBase[0x10];
        BSTEventSource<T> eventSource;   // 0x10
    };
}
extern char *DAT_1458cec18;                                               // BSTGlobalEvent singleton
extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> *DAT_145a69a68;   // the event source singleton
extern char DAT_145a69a70[];                                              // its storage

// inline registration with a global event source (our name)
inline void RegisterPerkPointIncreaseSink(BSTEventSink<PerkPointIncreaseEvent> *apSink) {
    if (!DAT_145a69a68)
        DAT_145a69a68 = new (DAT_145a69a70) BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>(DAT_1458cec18 + 0x10);
    BSTEventSource_RegisterSink_3(&DAT_145a69a68->eventSource, apSink);
}

class BSFixedStringCS {
public:
    explicit BSFixedStringCS(const char *apString);
    ~BSFixedStringCS();
    BSStringPool::Entry *pData;
};

// Stand-in for the VS2012 std::function inside PipboyThrottleSettings (std::function itself is refused by the checker).
struct FuncImplBase {
    virtual FuncImplBase *Copy(void *);
    virtual FuncImplBase *Move(void *);
    virtual bool DoCall();
    virtual const void *TargetType();
    virtual void DeleteThis(bool abDeallocate);
};
struct ThrottleCompare {
    void *Space[3];
    FuncImplBase *pImpl;

    ThrottleCompare() { pImpl = 0; }
    // copy as the VS2012 std::function does: an empty source gives an empty copy, a source held in its own small
    // buffer is copied into this buffer, any other source onto the heap
    void CopyFrom(const ThrottleCompare &arOther) {
        if (arOther.pImpl == 0)
            pImpl = 0;
        else if (arOther.Local())
            pImpl = arOther.pImpl->Copy(&Space);
        else
            pImpl = arOther.pImpl->Copy(0);
    }
    ~ThrottleCompare() { Tidy(); }
    bool Local() const { return (void *)pImpl == (void *)&Space; }
    void Tidy() {
        if (pImpl != 0) {
            pImpl->DeleteThis(!Local());
            pImpl = 0;
        }
    }
};
// Our name. A named constant, not a literal at the two constructors: two literal 500.0f arguments merge into
// immediate stores, the listing loads the pool constant into xmm0 at each constructor.
const float fTHROTTLE_MILLISECONDS = 500.0f;
template <class T> struct PipboyThrottleSettings {
    explicit PipboyThrottleSettings(T aThreshold) : fThreshold(aThreshold) {}   // our constructor; the PDB has no record
    T fThreshold;
    ThrottleCompare Compare;
};

class PipboyValue {
public:
    PipboyValue(unsigned __int64 aParent);
    virtual ~PipboyValue();
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    unsigned int uiId;
    bool bDirtyGame, bDirtyCompanion;
    PipboyValue *pParent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(T aInitial, PipboyValue *apParent) : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aInitial) {}
    T Value;
};
// Layout of PipboyPrimitiveThrottledValue<float> (PC_PDB_2019), as plain data for the constructor body below.
// The constructor is PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue<float> in the PDB; it is
// written as the free function PipboyPrimitiveThrottledValue_ctor because the listing only keeps each settings' implementation pointer in
// a register (reloaded after the constructor call) when the compiler can see the constructor body.
extern unsigned __int64 BSPrecisionTimer_GetTimer();   // current timer value (name unproven)
extern float BSPrecisionTimer_fFrequencyMS;   // timer units per millisecond (a global in .data, not a pool constant)
// BSPrecisionTimer (PC_PDB_2019 type name; member and method names are ours). The two fields are zeroed through the
// timer's own method: with direct stores on the outer object the manager store is issued after the vftable stores,
// the listing issues it first.
struct BSPrecisionTimer {
    void Clear() {
        uiStart = 0;
        uiInterval = 0;
    }
    void Start(float afMilliseconds) {
        uiStart = BSPrecisionTimer_GetTimer();
        uiInterval = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afMilliseconds);
    }
    unsigned __int64 uiStart;
    unsigned __int64 uiInterval;
};
struct PipboyThrottledFloat {
    void *pVtable;                              // 0x0, PipboyPrimitiveValue<float> part
    unsigned int uiId;
    bool bDirtyGame, bDirtyCompanion;
    PipboyValue *pParent;
    float Value;                                // 0x18
    void *pThrottledVtable;                     // 0x20, the throttled-value base
    PipboyThrottleManager *rManager;            // 0x28
    float LastCleanValue;                       // 0x30
    BSPrecisionTimer LastUpdateTimer;           // 0x38
    PipboyThrottleSettings<float> Settings;     // 0x48
};
extern void *DAT_142d2b970[];   // PipboyPrimitiveThrottledValue<float> vftable
extern void *DAT_142d2b9a8[];   // its throttled-value base vftable
extern void *PipboyValue_ctor(void *self, PipboyValue *apParent);   // PipboyValue::PipboyValue
extern unsigned int PipboyValue_GetId(void *self);                     // PipboyValue id getter (name unproven)
extern void PipboyThrottleManager_Register(PipboyThrottleManager *self, void *apValue, unsigned int auiId);   // manager registration (name unproven)
// @f4-second-body 0x140c2c0d0
PipboyThrottledFloat *PipboyPrimitiveThrottledValue_ctor(PipboyThrottledFloat *self, PipboyThrottleManager &arManager, float aValue,
                                    PipboyValue *apParent, const PipboyThrottleSettings<float> &arSettings) {
    PipboyValue_ctor(self, apParent);
    self->Value = aValue;
    self->rManager = &arManager;
    self->LastCleanValue = aValue;
    self->pVtable = DAT_142d2b970;
    self->pThrottledVtable = DAT_142d2b9a8;
    self->LastUpdateTimer.Clear();
    self->Settings.fThreshold = arSettings.fThreshold;
    self->Settings.Compare.CopyFrom(arSettings.Compare);
    PipboyThrottleManager_Register(self->rManager, &self->pThrottledVtable, PipboyValue_GetId(self));
    float fThreshold = self->Settings.fThreshold;
    if (fThreshold != -1.0f)
        self->LastUpdateTimer.Start(fThreshold);
    return self;
}
class PipboyArray : public PipboyValue {
public:
    PipboyArray(PipboyValue *apParent);
    char elements[0x80 - 0x18];
};
class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &arName, const T &aValue) {
        PipboyPrimitiveValue<T> *pMember = new PipboyPrimitiveValue<T>(aValue, this);
        AddMember(arName, pMember);
        return *pMember;
    }
    // inline, our names: the throttled and the array forms of CreateMember
    template <class T>
    PipboyValue &CreateThrottledMember(const BSFixedString &arName, PipboyThrottleManager &arManager,
                                                            const T &aValue, const PipboyThrottleSettings<T> &arSettings) {
        void *pMemory = PipboyValue::operator new(sizeof(PipboyThrottledFloat));
        PipboyValue *pMember = pMemory ? reinterpret_cast<PipboyValue *>(PipboyPrimitiveThrottledValue_ctor(static_cast<PipboyThrottledFloat *>(pMemory), arManager, aValue, this, arSettings)) : 0;
        AddMember(arName, pMember);
        return *pMember;
    }
    PipboyArray &CreateArrayMember(const BSFixedString &arName) {
        PipboyArray *pMember = new PipboyArray(this);
        AddMember(arName, pMember);
        return *pMember;
    }

private:
    void AddMember(const BSFixedString &arName, PipboyValue *apMember);
};
template <> PipboyPrimitiveValue<BSFixedStringCS> &PipboyObject::CreateMember(const BSFixedString &, const BSFixedStringCS &);

extern BSFixedString PipboyPlayerInfoData_CurrentHealthKeySC, PipboyPlayerInfoData_MaxHealthKeySC, PipboyPlayerInfoData_InventoryEncumbranceKeySC, PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, PipboyPlayerInfoData_GoldKeySC, PipboyPlayerInfoData_PerkPointsKeySC, PipboyPlayerInfoData_ActionPointKeySC,
    PipboyPlayerInfoData_MaxActionPointKeySC, PipboyPlayerInfoData_LevelKeySC, PipboyPlayerInfoData_ExperiencePercentKeySC, PipboyPlayerInfoData_PlayerNameKeySC, PipboyPlayerInfoData_DateMonthKeySC, PipboyPlayerInfoData_DateDayKeySC, PipboyPlayerInfoData_DateYearKeySC, PipboyPlayerInfoData_TimeHourKeySC,
    PipboyPlayerInfoData_TotalDamageKeySC, PipboyPlayerInfoData_TotalResistKeySC, PipboyPlayerInfoData_SlotResistKeySC, PipboyPlayerInfoData_CurrentHPGainKeySC;

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    char groupState[0x80];
    PipboyThrottleManager &rThrottleManager;   // 0x88
    char groupTail[8];
};

class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual void Populate(bool);

    PipboyObject &rPlayerInfoObject;   // 0x100

private:
    bool UpdateHPGain();
    void FillWeaponData();
    void FillArmorData();
};

// src: PC_PDB_2019 0x140c3af30
void PipboyPlayerInfoData::Populate(bool) {
    // the kit BSTEventSource.h does not declare RegisterSink: the source is passed as the address of its first member
    // (a member access adjusts the pointer without the null test of a pointer cast, as the game's member call does)
    BSTEventSource_RegisterSink(&pPlayer_f->BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::mLock,
                  static_cast<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(this));
    BSTEventSource_RegisterSink_2(&pPlayer_f->BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::mLock,
                  static_cast<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(this));
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_f, static_cast<BSTEventSink<BGSInventoryListEvent::Event> *>(this));
    if (pPlayer_f->pWeaponAmmoRef)
        TESObjectREFR_RegisterInventoryEventSink(pPlayer_f->pWeaponAmmoRef, static_cast<BSTEventSink<BGSInventoryListEvent::Event> *>(this));
    LevelIncrease_RegisterSink(static_cast<BSTEventSink<LevelIncrease::Event> *>(this));
    RegisterPerkPointIncreaseSink(this);
    SPECIALMenuEvent_RegisterSink(static_cast<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(this));
    BSTEventSource_RegisterSink_4(&DAT_1459d75c8->eventSource, static_cast<BSTEventSink<ActorEquipManagerEvent::Event> *>(this));
    HourPassed_RegisterSink(static_cast<BSTEventSink<HourPassed::Event> *>(this));
    BGSInventoryItemEvent_RegisterSink(static_cast<BSTEventSink<BGSInventoryItemEvent::Event> *>(this));
    PlayerActiveEffectChanged_RegisterSink(static_cast<BSTEventSink<PlayerActiveEffectChanged::Event> *>(this));
    PlayerCharacterQuestEvent_RegisterSink(static_cast<BSTEventSink<PlayerCharacterQuestEvent::Event> *>(this));
    PlayerDifficultySettingChanged_RegisterSink(static_cast<BSTEventSink<PlayerDifficultySettingChanged::Event> *>(this));
    {
        BGSObjectInstance emptyInstance(0, 0);
        ActorVirtual300(pPlayer_f, &emptyInstance);
    }

    PipboyThrottleSettings<float> healthThrottleSettings(fTHROTTLE_MILLISECONDS);
    {
        PlayerCharacter *pPlayer = pPlayer_f;   // not a PDB local: the listing loads the player before QInstance
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_CurrentHealthKeySC, rThrottleManager, GetValueOf(pPlayer, *BSTSingletonImplicit_QInstance().pHEALTH), healthThrottleSettings);
    }

    {
        // pOwner, rDamage, rValue are not PDB locals: the listing's order is owner, damage info, value info, calls
        const ActorValueOwner *pOwner = OwnerOf(pPlayer_f);
        const ActorValueInfo &rDamage = *BSTSingletonImplicit_QInstance().pHEALTH;
        const ActorValueInfo &rValue = *BSTSingletonImplicit_QInstance().pHEALTH;
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_MaxHealthKeySC, rThrottleManager, pOwner->GetActorValue(rValue) - pOwner->GetModifier(static_cast<ACTOR_VALUE_MODIFIER>(2), rDamage), healthThrottleSettings);
    }

    float fcurrenc;
    float fmaxenc;
    pPlayer_f->GetInventoryEncumbrance(fcurrenc, fmaxenc);
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_InventoryEncumbranceKeySC, fcurrenc);
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, fmaxenc);
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_GoldKeySC, static_cast<int>(TESObjectREFR_GetGoldAmount(pPlayer_f)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_PerkPointsKeySC, static_cast<unsigned int>(pPlayer_f->_PerkCount));

    PipboyThrottleSettings<float> actionPointsThrottleSettings(fTHROTTLE_MILLISECONDS);
    {
        PlayerCharacter *pPlayer = pPlayer_f;   // not a PDB local: the listing loads the player before QInstance
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_ActionPointKeySC, rThrottleManager, GetValueOf(pPlayer, *BSTSingletonImplicit_QInstance().pACTION_POINTS), actionPointsThrottleSettings);
    }

    {
        // pOwner, rDamage, rValue are not PDB locals: the listing's order is owner, damage info, value info, calls
        const ActorValueOwner *pOwner = OwnerOf(pPlayer_f);
        const ActorValueInfo &rDamage = *BSTSingletonImplicit_QInstance().pACTION_POINTS;
        const ActorValueInfo &rValue = *BSTSingletonImplicit_QInstance().pACTION_POINTS;
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_MaxActionPointKeySC, rThrottleManager, pOwner->GetActorValue(rValue) - pOwner->GetModifier(static_cast<ACTOR_VALUE_MODIFIER>(2), rDamage), actionPointsThrottleSettings);
    }

    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_LevelKeySC, static_cast<int>(Actor_GetLevel(pPlayer_f)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_ExperiencePercentKeySC, pPlayer_f->GetLevelProgressPct(-1.0f));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_PlayerNameKeySC, BSFixedStringCS(TESObjectREFR_GetBaseFullName(pPlayer_f)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_DateMonthKeySC, static_cast<unsigned int>(Calendar_GetMonth(DAT_1458d0ac0)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_DateDayKeySC, Calendar_GetDay(DAT_1458d0ac0));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_DateYearKeySC, Calendar_GetYear(DAT_1458d0ac0));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_TimeHourKeySC, Calendar_GetHour(DAT_1458d0ac0));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_CurrentHPGainKeySC, 0.0f);
    UpdateHPGain();
    rPlayerInfoObject.CreateArrayMember(PipboyPlayerInfoData_TotalDamageKeySC);
    FillWeaponData();
    rPlayerInfoObject.CreateArrayMember(PipboyPlayerInfoData_TotalResistKeySC);
    rPlayerInfoObject.CreateArrayMember(PipboyPlayerInfoData_SlotResistKeySC);
    FillArmorData();
}
}   // namespace f4m_140c3af30

// @f4 0x140c3c730
// PipboyPlayerInfoData::ProcessEvent   pipboyplayerinfodata.cpp:419
namespace f4m_140c3c740 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// An event source; only its lock and sink array are modelled.  src: RTTI (BSTEventSource)
template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock SourceLock;
    BSTArrayHeapAllocator SinksAllocator;
    BSTArrayBase Sinks;
};

// The empty singleton base.  src: PC_PDB_2019 (BSTSingletonSDM)
template <class T, class Storage>
struct BSTSingletonSDM {
    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// Sent when the player is updated.  src: RTTI (PlayerUpdateEvent)
struct PlayerUpdateEvent;

// The owner of the global event sources.  src: PC_PDB_2019 (BSTGlobalEvent)
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    // Sent to the global event sources when they are to be destroyed.  src: PC_PDB_2019 (BSTGlobalEvent::KillSDMEvent)
    struct KillSDMEvent;

    // The source of the kill events.  src: PC_PDB_2019 (BSTGlobalEvent::KillSDMEventSource)
    class KillSDMEventSource {
    public:
        uint64_t unk00;
    };

    // A global source of one event type.  src: PC_PDB_2019 (BSTGlobalEvent::EventSource<PlayerUpdateEvent>)
    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T>, BSTSingletonSDMOpStaticBuffer> {
    public:
        EventSource(KillSDMEventSource* apKillSource);

        virtual BSEventNotifyControl ProcessEvent(const KillSDMEvent& arEvent, BSTEventSource<KillSDMEvent>* source);

        BSTEventSource<T> Source;
    };

    virtual ~BSTGlobalEvent();

    KillSDMEventSource EventSourceSDMKiller;
};

// The global event owner.
extern BSTGlobalEvent* DAT_1458cec18;

// The global PlayerUpdateEvent source, once it is made, and the static buffer it is made in.
extern BSTGlobalEvent::EventSource<PlayerUpdateEvent>* DAT_145a697b0;
extern unsigned char DAT_145a697c0[];

// The global PlayerUpdateEvent source, made on first use.
inline BSTGlobalEvent::EventSource<PlayerUpdateEvent>* Unknown140c3c740GetPlayerUpdateSource()
{
    if (!DAT_145a697b0) {
        DAT_145a697b0 = new (DAT_145a697c0) BSTGlobalEvent::EventSource<PlayerUpdateEvent>(&DAT_1458cec18->EventSourceSDMKiller);
    }
    return DAT_145a697b0;
}

// Adds a sink to the global PlayerUpdateEvent source, making the source first if needed.
inline void Unknown140c3c740RegisterSink(BSTEventSink<PlayerUpdateEvent>* apSink)
{
    Unknown140c3c740GetPlayerUpdateSource()->Source.RegisterSink(apSink);
}

// Removes a sink from the global PlayerUpdateEvent source, if the source exists.
inline void Unknown140c3c740UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink)
{
    if (DAT_145a697b0) {
        DAT_145a697b0->Source.UnregisterSink(apSink);
    }
}

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {
struct Event;
}
struct PerkPointIncreaseEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    // Lock and unlock the group's data.  src: PC_PDB_2019 0x140c05110, 0x140c05130
    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData); only the sinks up to this one are modelled
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*);

private:
    bool UpdateHPGain();
};

// Updates the health gain; while the player gains health the data group listens to the player updates.
// src: PC_PDB_2019 0x140c3c740
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    PipboyDataGroup_LockDataGroup();
    if (UpdateHPGain()) {
        Unknown140c3c740RegisterSink(this);
    } else {
        Unknown140c3c740UnregisterSink(this);
    }
    PipboyDataGroup_UnlockDataGroup();
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c3c740

// @f4 0x140c3e1c0
// TESObjectREFR::ForEachEquippedItem<<lambda_5cbc311f6db46cf0e1082df88d23c292> >   tesobjectrefr.h:1068
namespace f4m_140c3e1d0 {
// Under the lock of the object held at +0xF8, the item is handed to that object's list at +0x58.
struct Item;
struct ItemList;

void BSReadWriteLock_LockForRead(BSSpinLock* a_lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* a_lock);
void BSTArray_ForEach(ItemList* a_list, Item** a_item);

struct ScopedLock
{
	BSSpinLock* m_lock;

	explicit ScopedLock(BSSpinLock* a_lock) : m_lock(a_lock) { BSReadWriteLock_LockForRead(m_lock); }
	~ScopedLock()
	{
		if (m_lock)
			BSReadWriteLock_UnlockRead(m_lock);
	}
};

struct ItemList
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

struct Inner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	ItemList list;
	BSSpinLock lock;
};

struct Owner
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	Inner* inner;

	void TESObjectREFR_ForEachEquippedItem(Item* a_item);
};

void Owner::TESObjectREFR_ForEachEquippedItem(Item* a_item)
{
	Inner* held = inner;
	if (held)
	{
		Item* item = a_item;
		ScopedLock guard(&held->lock);
		BSTArray_ForEach(&held->list, &item);
	}
}
}   // namespace f4m_140c3e1d0

// @f4 0x140c3e6d0
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::EventSource<PerkPointIncreaseEvent>   bstglobalevent.h:112
namespace f4m_140c3e6e0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_5(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PerkPointIncreaseEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>* DAT_145a69a68;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PerkPointIncreaseEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PerkPointIncreaseEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a69a68 = static_cast<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink_5(manager, this);
}
}   // namespace f4m_140c3e6e0
