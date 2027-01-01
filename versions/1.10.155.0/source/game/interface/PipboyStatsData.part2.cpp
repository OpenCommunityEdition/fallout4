#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x140c40680
// PipboyStatsData::Populate   pipboystatsdata.cpp:161
namespace f4m_140c40690 {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void MemoryManager_UpdateInitState(void* apManager, int32_t* apInitState);
void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

// Allocates from the engine's memory manager.
inline void* HeapAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, auiSize, 0, false);
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace PlayerActiveEffectChanged
{
    struct Event;
}
class ConditionBoyEvent;
namespace ActorItemEquipped
{
    struct Event;
}
namespace BGSInventoryItemEvent
{
    struct Event;
}

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock Lock;            // 00
    void* pSinks;               // 08
    uint32_t uiSinksCapacity;   // 10
    uint32_t uiSinksSize;       // 14
    void* pPendingRegisters;    // 18
    uint32_t uiRegCapacity;     // 20
    uint32_t uiRegSize;         // 24
    void* pPendingUnregisters;  // 28
    uint32_t uiUnregCapacity;   // 30
    uint32_t uiUnregSize;       // 34
    bool bNotifying;            // 38
};

void BSTEventSource_RegisterSink(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* apSource,
                   BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* apSink);
void BSTEventSource_RegisterSink_2(BSTEventSource<ConditionBoyEvent>* apSource, BSTEventSink<ConditionBoyEvent>* apSink);
void PlayerActiveEffectChanged_RegisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* apSink);
void ActorItemEquipped_RegisterSink(BSTEventSink<ActorItemEquipped::Event>* apSink);
void BGSInventoryItemEvent_RegisterSink(BSTEventSink<BGSInventoryItemEvent::Event>* apSink);

class TESBoundObject;

// The player reference, as far as this needs it.
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();

    void* pSourceFiles;                    // 08
    uint32_t uiFormFlags;                  // 10
    uint32_t uiFormID;                     // 14
    uint16_t sInGameFormFlags;             // 18
    uint8_t cFormType;                     // 1a
    void* pHandleRefObjectVtable;          // 20
    uint32_t uiHandleRefCount;             // 28
    void* pAnimationEventSinkVtable;       // 30
    void* pGraphManagerHolderVtable;       // 38
    void* pKeywordFormBaseVtable;          // 40
    void* pActorValueOwnerVtable;          // 48
    void* pActorValueStorage;              // 50
    void* pActorValueInfoTable;            // 58
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> ActorValueChangedSource;  // 60
};

extern PlayerCharacter* pPlayer;
void TESObjectREFR_RegisterInventoryEventSink(PlayerCharacter* apRef, BSTEventSink<BGSInventoryListEvent::Event>* apSink);
uint32_t TESObjectREFR_GetInventoryObjectCount(const PlayerCharacter* apRef, const TESBoundObject* apObject);
extern TESBoundObject* DAT_1459dcbb0;
extern TESBoundObject* DAT_1459dcc20;

// The global source of condition-boy events, created on first use.
struct ConditionBoyEventSource
{
    void* pVtable;                                 // 00
    void* pGlobalEventList;                        // 08
    BSTEventSource<ConditionBoyEvent> Source;      // 10
};

struct GlobalEventManager
{
    void* pVtable;            // 00
    void* pReserved;          // 08
    void* pEventSourceList;   // 10
};

extern ConditionBoyEventSource* DAT_145a64378;
extern ConditionBoyEventSource DAT_145a64b00;
extern GlobalEventManager* DAT_1458cec18;
ConditionBoyEventSource* BSTGlobalEvent_EventSource_ctor(ConditionBoyEventSource* apStorage, void* apEventSourceList);

inline ConditionBoyEventSource* GetConditionBoyEventSource()
{
    if (!DAT_145a64378)
    {
        DAT_145a64378 = BSTGlobalEvent_EventSource_ctor(&DAT_145a64b00, &DAT_1458cec18->pEventSourceList);
    }
    return DAT_145a64378;
}

class PipboyValue
{
public:
    PipboyValue(unsigned __int64 auiParent);
    virtual ~PipboyValue();

    static void* operator new(size_t auiSize) { return HeapAllocate(auiSize); }
    static void operator delete(void* apMemory);

    uint32_t uiSerializationID;   // 08
    bool bNew;                    // 0c
    PipboyValue* pParentValue;    // 10
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent)
        : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aValue)
    {
    }
    virtual ~PipboyPrimitiveValue();

    T Value;   // 18
};

class PipboyObject : public PipboyValue
{
    friend class PipboyStatsData;

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

extern BSFixedString PipboyStatsData_BodyFlagKeySC;
extern BSFixedString PipboyStatsData_HeadFlagKeySC;
extern BSFixedString PipboyStatsData_StimpakCountKeySC;
extern BSFixedString PipboyStatsData_RadawayCountKeySC;

class ActorValueInfo;

struct ActorValue
{
    ActorValueInfo* pIndexedAVs[78];   // 000
};

ActorValue& BSTSingletonImplicit_QInstance();

template <class T>
struct PipboyThrottleSettings
{
    PipboyThrottleSettings(T aThreshold) : Threshold(aThreshold) {}

    T Threshold;                                         // 00
    std::function<bool(const T&, const T&)> Compare;     // 08
};

namespace nsStatsMenuUtils
{
    class ConditionBoyFunctor
    {
    public:
        ConditionBoyFunctor();

        uint32_t uiHeadCondition;   // 00
        uint32_t uiBodyCondition;   // 04
    };
}

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool abUpdateUI);

    BSTEventSource<void> ValueChangedSource;   // 08
    void* pThrottleManager;                    // 48
    PipboyValue* pRootValue;                   // 50
    BSSpinLock DataLock;                       // 58
    void* pRebuildCallbacks;                   // 60
    uint32_t uiCallbacksCapacity;              // 68
    uint32_t uiCallbacksSize;                  // 6c
    void* pThrottledValues;                    // 70
    uint32_t uiThrottledCapacity;              // 78
    uint32_t uiThrottledSize;                  // 7c
    float fLastUpdate;                         // 80
    bool bPopulated;                           // 84
    void* pUserData;                           // 88
    void* pReserved;                           // 90
};

class PipboyStatsData : public PipboyDataGroup,
                        public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                        public BSTEventSink<BGSInventoryListEvent::Event>,
                        public BSTEventSink<PlayerActiveEffectChanged::Event>,
                        public BSTEventSink<ConditionBoyEvent>,
                        public BSTEventSink<ActorItemEquipped::Event>,
                        public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    virtual void Populate(bool abUpdateUI);

private:
    void CreateEntry(const ActorValueInfo& arInfo, PipboyThrottleSettings<float>& arThrottleSettings);
    void PopulateActiveEffects();

public:
    PipboyObject& rPlayerStatsObject;   // c8
    void* pActiveEffectsArray;          // d0
};

// src: PC_PDB_2019 0x140c40690
void PipboyStatsData::Populate(bool abUpdateUI)
{
    BSTEventSource_RegisterSink(&pPlayer->ActorValueChangedSource, this);
    TESObjectREFR_RegisterInventoryEventSink(pPlayer, this);
    PlayerActiveEffectChanged_RegisterSink(this);
    BSTEventSink<ConditionBoyEvent>* pConditionBoySink = this;
    BSTEventSource_RegisterSink_2(&GetConditionBoyEventSource()->Source, pConditionBoySink);
    ActorItemEquipped_RegisterSink(this);
    BGSInventoryItemEvent_RegisterSink(this);

    PipboyThrottleSettings<float> conditionThrottleSettings(500.0f);
    CreateEntry(*BSTSingletonImplicit_QInstance().pIndexedAVs[0x178 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_QInstance().pIndexedAVs[0xc8 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_QInstance().pIndexedAVs[0x118 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_QInstance().pIndexedAVs[0x1f8 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_QInstance().pIndexedAVs[0x128 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_QInstance().pIndexedAVs[0x208 / 8], conditionThrottleSettings);

    nsStatsMenuUtils::ConditionBoyFunctor conditionBoy;
    {
        const uint32_t uiValue = conditionBoy.uiHeadCondition;
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_BodyFlagKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = conditionBoy.uiBodyCondition;
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_HeadFlagKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = TESObjectREFR_GetInventoryObjectCount(pPlayer, DAT_1459dcbb0);
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_StimpakCountKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = TESObjectREFR_GetInventoryObjectCount(pPlayer, DAT_1459dcc20);
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_RadawayCountKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    PopulateActiveEffects();
}
}   // namespace f4m_140c40690

// @f4 0x140c41210
// PipboyStatsData::CreateEntry   pipboystatsdata.cpp:358
namespace f4m_140c41220 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

// The player: only its actor value owner, which sits 0x58 bytes into the object.
class PlayerCharacterBase {
public:
    virtual ~PlayerCharacterBase();

    uint64_t uiData[10];
};

class PlayerCharacter : public PlayerCharacterBase, public ActorValueOwner {};

extern PlayerCharacter* pPlayer;

class PipboyThrottleManager;

class PipboyValue {
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~PipboyValue();

    uint64_t uiValueData[3];
};

class PipboyObject : public PipboyValue {
    friend class PipboyStatsData;

    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

template <class T>
struct PipboyThrottleSettings {
    float DelayMs;
    uint64_t Predicate[4];
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyValue {
public:
    PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent,
                                  const PipboyThrottleSettings<T>& arSettings);

    uint64_t uiThrottleData[10];
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t uiGroupData[16];
    PipboyThrottleManager& rThrottleManager;
    uint64_t uiGroupData90;
};

class PipboyStatsData : public PipboyDataGroup {
    void CreateEntry(const ActorValueInfo& arActorValue, PipboyThrottleSettings<float>& arThrottleSettings);
    const BSFixedString& GetKeyByActorValue(const ActorValueInfo& arActorValue);

    void* pEventSinks[6];
    PipboyObject& rPlayerStatsObject;
};

// Adds a throttled member for one of the player's actor values to the stats object.
// src: PC_PDB_2019 0x140c41220
void PipboyStatsData::CreateEntry(const ActorValueInfo& arActorValue, PipboyThrottleSettings<float>& arThrottleSettings) {
    float fValue = pPlayer->GetActorValue(arActorValue);
    PipboyThrottleManager& rManager = rThrottleManager;
    const BSFixedString& rKey = GetKeyByActorValue(arActorValue);
    PipboyObject& rObject = rPlayerStatsObject;
    rObject.AddMember(rKey, new PipboyPrimitiveThrottledValue<float>(rManager, fValue, &rObject, arThrottleSettings));
}
}   // namespace f4m_140c41220
