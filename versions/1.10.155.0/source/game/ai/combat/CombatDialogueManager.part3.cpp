#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <atomic>
#include <new>

// @f4 0x141022cf0
// CombatDialogueManager::StartDialogue   combatdialoguemanager.cpp:162
namespace f4m_141022d00 {
// src: modding community
class TESFile;
class TESForm {
public:
    virtual ~TESForm();

private:
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t loadOrder;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}

    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}

    operator bool() const { return this->handle != 0; }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw();
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(T* pointer, BSPointerHandle<T> handle)
        : pointer(pointer), handle(pointer ? BSUntypedPointerHandle_hNull : handle)
    {}

    T* pointer;
    BSPointerHandle<T> handle;
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& source)
    {
        if (source.handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(source.handle, smartPointer);
            pointer = smartPointer.get();
        } else {
            pointer = source.pointer;
        }
    }

    operator T*() const { return pointer; }

private:
    NiPointer<T> smartPointer;
    T* pointer;
};

// src: reasoned names for the combat event delegate table
class CombatDelegateBase;
template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint64_t generation;
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

class CombatEventSource {
    BSTHashMap<unsigned, CombatDelegateBase*> delegateMap;
    BSSpinLock eventLock;
    unsigned dispatchDepth;
    bool delegatesChanged;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class BSFixedString;
class CombatBehaviorTree;

enum COMBAT_STANCE : int;
struct AITimer {
    float startTime;
    float duration;
};

// src: PC_PDB_2019 0x141022d00
class CombatController : public CombatEventSource {
public:
    CombatHandlePtr<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(spCachedAttacker.get(), hAttacker);
    }

    CombatHandlePtr<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(spCachedTarget.get(), hTarget);
    }

private:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    bool bFirstUpdate;
    bool bStopCombat;
    bool bStoppingCombat;
    bool bPaused;
    bool bInactive;
};

class CombatDialogueManager {
public:
    bool StartDialogue(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic,
                       bool abInterrupt, float afOverrideTimer) const throw();
    bool StartDialogue(Actor* apAttacker, TESObjectREFR* apTarget, int aiDialogueType,
                       int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const throw();
};

// src: PC_PDB_2019 0x141022d00
bool CombatDialogueManager::StartDialogue(CombatController* apCombatController, int aiDialogueType,
                                          int aiDialogueTopic, bool abInterrupt,
                                          float afOverrideTimer) const throw()
{
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttacker());
    CombatHandlePtrProxy<Actor> sptarget(apCombatController->GetTarget());
    return StartDialogue(spattacker, sptarget, aiDialogueType, aiDialogueTopic, abInterrupt,
                         afOverrideTimer);
}
}   // namespace f4m_141022d00

// @f4 0x1410231a0
// CombatDialogueManager::FindDialogue   combatdialoguemanager.cpp:256
namespace f4m_1410231b0 {
class BGSDialogueBranch;
class BSAudioManager;
class TESTopic;
class TESTopicInfo;

extern float AITimer_fTimer; // src: reasoned as the clock for dialogue timers

// src: PC_PDB_2019 0x1409baf30
template <class T>
class CombatBlackboardKey;

class CombatBlackboard;

// src: PC_PDB_2019 0x1409baf30 (CombatBlackboard::GetValue<AITimer>)
// The call writes the timer to the supplied buffer and returns a reference to it.
const AITimer& CombatBlackboard_GetValue(const CombatBlackboard* apBlackboard, AITimer& arResult,
                            const CombatBlackboardKey<AITimer>& arKey);

// src: PC_PDB_2019 (name); the fields are the two dialogue topic tables of the executable (56 bytes per entry).
struct CombatDialogueTopicData
{
    const char* pName;                                 // 0x00
    const CombatBlackboardKey<AITimer>* pTimerKey;     // 0x08
    Setting* pMinElapsedTime;                          // 0x10
    Setting* pMaxElapsedTime;                          // 0x18
    Setting* pGlobalMaxElapsedTime;                    // 0x20
    Setting* pDistanceMult;                            // 0x28
    int eSpeakerTimerMode;                             // 0x30
    int eListenerTimerMode;                            // 0x34
};

class CombatGroup;

// src: modding community (Gamebryo array layout) and RTTI (template class names).
template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usEffectiveSize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

// src: reasoned prefix layout from the combat group array and global dialogue timer access.
class CombatManager
{
public:
    const CombatBlackboard& GetBlackboard() const { return *pBlackboard; }

    BSReadWriteLock groupLock;
    NiTPrimitiveArray<CombatGroup*> combatGroups;
    CombatGroup* pPlayerCombatGroup;
    CombatBlackboard* pBlackboard;
};

// src: RTTI (class and its nested class, vtables 0x142c92538 and 0x142c92568)
class BSISoundOutputModel
{
public:
    class BSIAttenuationCharacteristics
    {
    public:
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const;
    };

    virtual ~BSISoundOutputModel();

    BSIAttenuationCharacteristics* pAttenuation;   // 0x08 of the model
};

// src: RTTI (vtables 0x142c92618 and 0x142c92878): a form with the sound output model at +0x20
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
};

// src: RTTI (class name) and dialogue output selection (object table prefix).
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    TESForm* defaultObjects[193];
    enum { kDialogueSoundOutput = 192 }; // src: reasoned from the dialogue attenuation lookup
};

// src: PC_PDB_2019 0x1407fa8e0 (type names) and topic table selection (values).
enum DIALOGUE_TYPE : int
{
    DIALOGUE_TYPE_COMBAT = 3,
    DIALOGUE_TYPE_DETECTION = 5
};

enum DIALOGUE_SUBTYPE : int;

// src: PC_PDB_2019 0x1407fa8e0
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(
        DIALOGUE_TYPE aeDialogueType,
        DIALOGUE_SUBTYPE aeDialogueSubtype,
        TESObjectREFR* apSpeaker,
        TESObjectREFR* apListener,
        TESTopic* apTopic,
        BGSDialogueBranch* apBranch,
        BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x1410b6b10
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apObject, const NiPoint3& arPoint);
};

// src: reasoned from the flag tested before the combat dialogue search.
// Q14: Express the flag as a bit index.
inline bool ActorHasCombatFlag(const Actor* apActor)
{
    return (apActor->uiFlags >> 13) & 1;
}

// src: PC_PDB_2019 (reference methods) and reasoned from the dialogue interrupt check.
// This view supplies the additional reference virtuals needed to query the speaker.
class ActorVTableSlots : public Actor
{
public:
    virtual void Predestroy();
    virtual void ReservedReferenceSlot();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool HasActiveDialogue();            // slot 78 (+0x270)
};

// src: PC_PDB_2019 0x1410231b0
class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESTopicInfo* FindDialogue(Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const;

protected:
    bool CheckDialogueTimer(CombatController* apCombat, const CombatDialogueTopicData* apTopicData, float afOverrideTimer) const;

    BSReadWriteLock Lock;   // 0x04
};

// src: PC_PDB_2019 0x140db8920 (Actor::GetProcessLevel)
int Actor_GetProcessLevel(const Actor* apActor);

BSAudioManager* BSAudioManager_QInstance(); // src: PC_PDB_2019 (BSAudioManager::QPlatformInstance)
const NiPoint3& BSAudioManager_GetListenerPosition(BSAudioManager* apManager); // src: PC_PDB_2019 (BSAudioManager::GetListenerFront)

extern SettingT<INISettingCollection> bDisableCombatDialogue; // src: PC_PDB_2019
// src: reasoned ranges from the two dialogue subtype tables.
enum
{
    kFirstCombatTopic = 25,
    kLastCombatTopic = 45,
    kFirstDetectionTopic = 63,
    kLastDetectionTopic = 74
};

extern const CombatDialogueTopicData DAT_1437b7c40[kLastCombatTopic - kFirstCombatTopic + 1];
extern const CombatDialogueTopicData DAT_1437b80e0[kLastDetectionTopic - kFirstDetectionTopic + 1];
extern CombatManager* DAT_1459d9dc8;
extern BGSStoryTeller* DAT_1458d0778;

// src: reasoned from the timer's start and target times.
inline bool IsDialogueTimerFinished(const AITimer& timer)
{
    return AITimer_fTimer - timer.fStartTime >= timer.fTargetTime;
}

// src: PC_PDB_2019 0x1410231b0
TESTopicInfo* CombatDialogueManager::FindDialogue(
    Actor* apSpeaker,
    TESObjectREFR* apTarget,
    int aiDialogueType,
    int aiDialogueTopic,
    bool abInterrupt,
    float afOverrideTimer) const
{
    Actor* const speaker = apSpeaker;
    TESTopicInfo* result = nullptr;

    if (!bDisableCombatDialogue.uValue.b && speaker && ActorHasCombatFlag(speaker) &&
        Actor_GetProcessLevel(speaker) == 0 && (abInterrupt || !static_cast<ActorVTableSlots*>(speaker)->HasActiveDialogue()))
    {
        const CombatDialogueTopicData* topicData = nullptr;

        if (aiDialogueType != DIALOGUE_TYPE_COMBAT)
        {
            if (aiDialogueType == DIALOGUE_TYPE_DETECTION &&
                static_cast<unsigned int>(aiDialogueTopic) - kFirstDetectionTopic <= kLastDetectionTopic - kFirstDetectionTopic)
                topicData = &DAT_1437b80e0[aiDialogueTopic - kFirstDetectionTopic];
        }
        else if (static_cast<unsigned int>(aiDialogueTopic) - kFirstCombatTopic <= kLastCombatTopic - kFirstCombatTopic)
        {
            topicData = &DAT_1437b7c40[aiDialogueTopic - kFirstCombatTopic];
        }

        if (CheckDialogueTimer(speaker->pCombatController, topicData, afOverrideTimer))
        {
            AITimer timerBuffer;
            if (!topicData || !topicData->pGlobalMaxElapsedTime ||
                IsDialogueTimerFinished(CombatBlackboard_GetValue(
                    &DAT_1459d9dc8->GetBlackboard(), timerBuffer, *topicData->pTimerKey)))
            {
                const float distanceMult = topicData && topicData->pDistanceMult ? topicData->pDistanceMult->uValue.f : 1.0f;
                const BGSSoundOutput* soundOutput = static_cast<BGSSoundOutput*>(
                    BGSDefaultObjectManager::QInstance().defaultObjects[BGSDefaultObjectManager::kDialogueSoundOutput]);
                const float baseDistance = soundOutput && soundOutput->pAttenuation
                    ? soundOutput->pAttenuation->GetMaxDistance()
                    : FLT_MAX;
                const float distanceSquared = CombatUtilities::CalculateDistanceSquared(speaker, BSAudioManager_GetListenerPosition(BSAudioManager_QInstance()));
                BGSStoryTeller* pStoryTeller = DAT_1458d0778;
                const float maxDistance = baseDistance * distanceMult;

                result = distanceSquared > maxDistance * maxDistance
                    ? nullptr
                    : pStoryTeller->GetRunningQuestTopicInfo(
                        static_cast<DIALOGUE_TYPE>(aiDialogueType),
                        static_cast<DIALOGUE_SUBTYPE>(aiDialogueTopic),
                        speaker,
                        apTarget,
                        nullptr,
                        nullptr,
                        nullptr);
            }
        }
    }

    return result;
}
}   // namespace f4m_1410231b0

// @f4 0x1410237b0
// CombatDialogueManager::CheckDialogueTimer   combatdialoguemanager.cpp:384
namespace f4m_1410237c0 {
extern float AITimer_fTimer; // Current AI time.

class AITimeStamp
{
public:
    float GetElapsedTime() const { return AITimer_fTimer - time; }

private:
    float time;
};

class AITimer
{
public:
    bool IsExpired() const { return IsExpired(duration); }
    bool IsExpired(float interval) const { return startTime.GetElapsedTime() >= interval; }

private:
    AITimeStamp startTime;
    float duration;
};

template <class T> class CombatBlackboardKey;
class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& key) const;
};

class CombatGroup
{
public:
    CombatBlackboard* GetBlackboard() const { return blackboard; }

private:
    char groupData[0x78];
    CombatBlackboard* blackboard;
};

class CombatState;
class CombatPathController;
class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return group; }
    CombatBlackboard* GetBlackboard() const { return blackboard; }

private:
    char controllerData[0x40];
    CombatGroup* group;
    CombatState* state;
    CombatPathController* pathController;
    CombatBlackboard* blackboard;
};

struct CombatDialogueTopicData
{
    enum TIMER_SCOPE { kNoTimer, kControllerTimer, kGroupTimer, kControllerAndGroupTimers };

    char topicData[8];
    const CombatBlackboardKey<AITimer>* timerKey;
    char additionalTopicData[0x20];
    TIMER_SCOPE timerScope;
};

class CombatDialogueManager
{
protected:
    bool CheckDialogueTimer(CombatController* controller, const CombatDialogueTopicData* topic, float interval) const;
};

// src: PC_PDB_2019 0x1410237c0
bool CombatDialogueManager::CheckDialogueTimer(CombatController* controller, const CombatDialogueTopicData* topic,
                                                float interval) const
{
    bool expired = true;
    if (controller && topic && topic->timerKey && topic->timerScope != CombatDialogueTopicData::kNoTimer) {
        if (topic->timerScope == CombatDialogueTopicData::kControllerTimer ||
            topic->timerScope == CombatDialogueTopicData::kControllerAndGroupTimers) {
            const CombatBlackboard* board = controller->GetBlackboard();
            expired = !(interval >= 0.0f) ? board->GetValue(*topic->timerKey).IsExpired()
                                          : board->GetValue(*topic->timerKey).IsExpired(interval);
        }
        if (expired && (topic->timerScope == CombatDialogueTopicData::kGroupTimer ||
                        topic->timerScope == CombatDialogueTopicData::kControllerAndGroupTimers)) {
            const CombatBlackboard* board = controller->GetCombatGroup()->GetBlackboard();
            expired = !(interval >= 0.0f) ? board->GetValue(*topic->timerKey).IsExpired()
                                          : board->GetValue(*topic->timerKey).IsExpired(interval);
        }
    }
    return expired;
}
}   // namespace f4m_1410237c0

// @f4 0x1410238e0
// CombatDialogueManager::SetDialogueTimer   combatdialoguemanager.cpp:437
namespace f4m_1410238f0 {
// Stand-ins for the game's types that the shared headers do not define yet; the layouts are the ones the
// 2019-10-20 PC development build has.

// src: the start time a new timer takes (a global the symbol map does not name)
extern float AITimer_fTimer;

// src: BSRandom::Float, the map's name of 0x141b12e50
namespace BSRandom
{
    float Float(float afMin, float afMax);
}

// src: PC_PDB_2019: the type of the two timer fields of a dialogue topic; which blackboard the timer goes on
enum TIMER
{
    TIMER_NONE = 0,
    TIMER_CONTROLLER = 1,             // the combat controller's own blackboard
    TIMER_GROUP = 2,                  // its combat group's blackboard
    TIMER_CONTROLLER_AND_GROUP = 3
};

// src: one entry of a combat blackboard (the key of CombatBlackboard::Set, 0x1409bb070)
template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// src: a timer on a combat blackboard (the map's CombatBlackboard::Set<AITimer> takes it by class), 8 bytes:
// when it started and how long it runs
class AITimer
{
public:
    AITimer(float afDuration) : fStart(AITimer_fTimer), fDuration(afDuration) {}

    float fStart;                     // +0x00
    float fDuration;                  // +0x04
};

// src: PC_PDB_2019 layout of CombatGroup (296 bytes, no vtable) as far as this function reads it.  The three element
// arrays and the smart pointer before the blackboard are declared by offset.
class CombatGroup
{
public:
    unsigned int uiGroupID;           // +0x00
    unsigned int uiGroupNum;          // +0x04
    void* m08;                        // +0x08: TargetArray, a BSTArray<CombatTarget, BSTArrayHeapAllocator>
    void* m10;                        // +0x10
    void* m18;                        // +0x18
    void* m20;                        // +0x20: MemberArray, a BSTArray<CombatMember, BSTArrayHeapAllocator>
    void* m28;                        // +0x28
    void* m30;                        // +0x30
    void* m38;                        // +0x38: spDetectionListener, a NiPointer<CombatGroupDetectionListener>
    void* m40;                        // +0x40: ClusterArray, a BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>
    void* m48;                        // +0x48
    void* m50;                        // +0x50
    AITimer CombatStrengthTimer;      // +0x58
    AITimer UpdateTimer;              // +0x60
    AITimer CombatMusicUpdateTimer;   // +0x68
    AITimer StealthPointUpdateTimer;  // +0x70
    CombatBlackboard* pCombatBlackboard;   // +0x78
};

// src: PC_PDB_2019 layout of CombatController (400 bytes, no vtable) as far as this function reads it.  Its first 64
// bytes are the base CombatEventSource, declared by offset: none of its members is read here.
class CombatController
{
public:
    void* m00;                        // +0x00
    void* m08;                        // +0x08
    void* m10;                        // +0x10
    void* m18;                        // +0x18
    void* m20;                        // +0x20
    void* m28;                        // +0x28
    void* m30;                        // +0x30
    void* m38;                        // +0x38
    CombatGroup* pCombatGroup;        // +0x40
    void* pCombatState;               // +0x48: CombatState*, not read here
    void* pCombatInventory;           // +0x50: CombatInventory*, not read here
    CombatBlackboard* pCombatBlackboard;   // +0x58
};

// src: PC_PDB_2019 layout of CombatDialogueTopicData (56 bytes)
struct CombatDialogueTopicData
{
    const char* pName;                              // +0x00
    CombatBlackboardKey<AITimer>* pTimerKey;        // +0x08
    SettingT<GameSettingCollection>* pTimeMinSetting;     // +0x10
    SettingT<GameSettingCollection>* pTimeMaxSetting;     // +0x18
    SettingT<GameSettingCollection>* pGlobalTimeSetting;  // +0x20
    SettingT<GameSettingCollection>* pDistanceMultSetting;   // +0x28
    TIMER eTimer;                                   // +0x30
    TIMER eFailureTimer;                            // +0x34
};

class CombatDialogueManager
{
protected:
    void SetDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData, bool abResult, float afTime) const;
};

// src: the inlined helper both Set calls of SetDialogueTimer go through (reasoned from the code)
inline void StartBlackboardTimer(CombatBlackboard* apBlackboard, const CombatBlackboardKey<AITimer>& arKey, float afDuration)
{
    apBlackboard->Set(arKey, AITimer(afDuration));
}

// src: PC_PDB_2019 0x1410238f0
void CombatDialogueManager::SetDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopicData, bool abResult, float afTime) const
{
    if (apCombatController && apTopicData && apTopicData->pTimerKey)
    {
        const TIMER eTimer = abResult ? apTopicData->eTimer : apTopicData->eFailureTimer;
        if (eTimer != TIMER_NONE)
        {
            // a time that is not positive asks for a random one between the topic's limits
            const float fTime = !(afTime >= 0.0f) ? BSRandom::Float(apTopicData->pTimeMinSetting->uValue.f, apTopicData->pTimeMaxSetting->uValue.f) : afTime;

            if (eTimer == TIMER_CONTROLLER || eTimer == TIMER_CONTROLLER_AND_GROUP)
            {
                StartBlackboardTimer(apCombatController->pCombatBlackboard, *apTopicData->pTimerKey, fTime);
            }

            if (eTimer == TIMER_GROUP || eTimer == TIMER_CONTROLLER_AND_GROUP)
            {
                StartBlackboardTimer(apCombatController->pCombatGroup->pCombatBlackboard, *apTopicData->pTimerKey, fTime);
            }
        }
    }
}
}   // namespace f4m_1410238f0
