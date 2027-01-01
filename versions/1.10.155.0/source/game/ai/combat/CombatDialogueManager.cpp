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

// @f4 0x141022c50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141022c60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141022c60

// @f4 0x141022ca0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141022cb0 {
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
}   // namespace f4m_141022cb0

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

// @f4 0x141022e70
// CombatDialogueManager::StartDialogue   combatdialoguemanager.cpp:178
namespace f4m_141022e80 {
bool CombatDialogueManager_StartDialogue(void*, void*, void*, int, int, void*, float);  // CombatDialogueManager::StartDialogue (src: PDB 1.10.155)
void* CombatDialogueManager_FindDialogue(void*, void*, void*, int, int, bool, float);  // CombatDialogueManager::FindDialogue (src: PDB 1.10.155)

bool CombatDialogueManager_StartDialogue_2(void* object, void* entry, void* node, int value, int count, bool flag, float amount)
{
    bool found;
    void* item;

    item = CombatDialogueManager_FindDialogue(object, entry, node, value, count, flag, amount);
    found = CombatDialogueManager_StartDialogue(object, entry, node, value, count, item, -1.0);
    return found;
}
}   // namespace f4m_141022e80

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

// @f4 0x1410233a0
// CombatDialogueManager::CheckDialogueTimer   combatdialoguemanager.cpp:374
namespace f4m_1410233b0 {
// src: PC_PDB_2019 0x1410233b0
class CombatController;
struct CombatDialogueTopicData { uint8_t data[0x38]; };
extern CombatDialogueTopicData DAT_1437b7c40[];
extern CombatDialogueTopicData DAT_1437b80e0[];
class CombatDialogueManager {
protected:
    bool CheckDialogueTimer(CombatController* apCombatController, const CombatDialogueTopicData* apTopic, float afOverrideTimer) const;
public:
    bool CheckDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const;
};
bool CombatDialogueManager::CheckDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const
{
    const CombatDialogueTopicData* pTopic = 0;
    switch (aiDialogueType) {
    case 3:
        if ((uint32_t)(aiDialogueTopic - 0x19) <= 0x14)
            pTopic = &DAT_1437b7c40[aiDialogueTopic - 0x19];
        break;
    case 5:
        if ((uint32_t)(aiDialogueTopic - 0x3f) <= 0xb)
            pTopic = &DAT_1437b80e0[aiDialogueTopic - 0x3f];
        break;
    }
    return CheckDialogueTimer(apCombatController, pTopic, afOverrideTimer);
}
}   // namespace f4m_1410233b0

// @f4 0x141023400
// CombatDialogueManager::SetDialogueTimer   combatdialoguemanager.cpp:410
namespace f4m_141023410 {
struct EffectTarget;

struct EffectData
{
	uint8_t unk00[0x38];
};

extern EffectData DAT_1437b7c40[];  // type 3 entries (ids 0x19..0x2D)
extern EffectData DAT_1437b80e0[];  // type 5 entries (ids 0x3F..0x4A)

class EffectApplier
{
public:
	void CombatDialogueManager_SetDialogueTimer(EffectTarget* a_target, EffectData* a_data, bool a_useA, float a_value);
	void CombatDialogueManager_SetDialogueTimer_2(EffectTarget* a_target, int32_t a_type, int32_t a_id, bool a_useA, float a_value);
};

void EffectApplier::CombatDialogueManager_SetDialogueTimer_2(EffectTarget* a_target, int32_t a_type, int32_t a_id, bool a_useA, float a_value)
{
	EffectData* data = 0;
	switch (a_type) {
	case 3:
		if (a_id >= 0x19 && a_id <= 0x2D)
			data = &DAT_1437b7c40[a_id - 0x19];
		break;
	case 5:
		if (a_id >= 0x3F && a_id <= 0x4A)
			data = &DAT_1437b80e0[a_id - 0x3F];
		break;
	}
	CombatDialogueManager_SetDialogueTimer(a_target, data, a_useA, a_value);
}
}   // namespace f4m_141023410

// @f4 0x141023470
// CombatDialogueManager::SetDialogueTimer   combatdialoguemanager.cpp:420
namespace f4m_141023480 {
extern "C" char DAT_1437b7c40;
extern "C" char DAT_1437b80e0;
extern "C" float AITimer_fTimer;

class AITimer {
public:
    float initial;
    float duration;
};

template <class T> class CombatBlackboardKey {};

class CombatBlackboard {
public:
    uint64_t pad00;
    void* key;
    void* p10;
    void* p18;
    template <class T> void Set(const CombatBlackboardKey<T>& key, const T& value);
};

namespace BSRandom {
float Float(float min, float max);
}

class CombatDialogueManager {
public:
    void SetDialogueTimer(CombatBlackboard* blackboard, int type, int index, float duration) const;
};

namespace {
struct TimerEntry141023480 {
    uint64_t f00;
    void* key;
    void* p10;
    void* p18;
    uint8_t rest[0x20];
};
}

// src: PC_PDB_2019 0x141023480
void CombatDialogueManager::SetDialogueTimer(CombatBlackboard* blackboard, int type, int index, float duration) const
{
    TimerEntry141023480* entry = 0;
    switch (type)
    {
    case 5:
    {
        if ((unsigned int)(index - 0x3f) <= 0xb)
            entry = (TimerEntry141023480*)((char*)&DAT_1437b80e0 + (int64_t)(int)(index - 0x3f) * 0x38);
        break;
    }
    case 3:
    {
        if ((unsigned int)(index - 0x19) <= 0x14)
            entry = (TimerEntry141023480*)((char*)&DAT_1437b7c40 + (int64_t)(int)(index - 0x19) * 0x38);
        break;
    }
    }
    if (!blackboard || !entry || !entry->key)
        return;
    float t = duration;
    if (!(t >= 0.0f))
        t = BSRandom::Float(*(float*)((char*)entry->p10 + 8), *(float*)((char*)entry->p18 + 8));
    AITimer timer;
    timer.duration = t;
    timer.initial = AITimer_fTimer;
    blackboard->Set(*(CombatBlackboardKey<AITimer>*)entry->key, timer);
}
}   // namespace f4m_141023480

// @f4 0x141023540
// CombatDialogueManager::CheckCanSpeak   combatdialoguemanager.cpp:339
namespace f4m_141023550 {
extern uint8_t DAT_1437b83c0;

int Actor_GetProcessLevel(void* obj);

struct GameObject_141023550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual bool unk270();

    char pad08[0x434];    
    uint32_t flags;       
};

bool CombatDialogueManager_CheckCanSpeak(void* self, GameObject_141023550* target, bool arg3)
{
    return DAT_1437b83c0 == 0
        && target != 0
        && (((uint8_t)(target->flags >> 13) & 1) != 0)
        && Actor_GetProcessLevel(target) == 0
        && (arg3 || !target->unk270());
}
}   // namespace f4m_141023550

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

// @f4 0x141023a20
// <lambda_2a26f4292debdf18da2bc1d2a6e195f8>::operator()   aiprocess.h:1380
namespace f4m_141023a30 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2a26f429_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141023a30

// @f4 0x141023a50
// <lambda_94712ee4e0ab64c34141b7b93316a9cd>::operator()   aiprocess.h:1395
namespace f4m_141023a60 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_94712ee4_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141023a60

// @f4 0x141023a80
// <lambda_f54280efb604a13d561961da93fb8ea3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141023a90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f54280ef_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141023a90

// @f4 0x141023b00
// <lambda_95b386d4c87309b039a87f7b5ef3e2a0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141023b10 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_95b386d4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141023b10

// @f4 0x141023bb0
// <lambda_e593f824b7d649e1017de67f366cc813>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141023bc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e593f824_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141023bc0

// @f4 0x141023bd0
// <lambda_e593f824b7d649e1017de67f366cc813>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141023be0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_e593f824(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141023be0

// @f4 0x141023c20
// <lambda_b2c10b9d764c503d63d1c21f444fb710>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141023c30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141023c30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141023c30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141023c30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry141023c30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_b2c10b9d_op_call(void* context, Entry141023c30** item)
{
    EntryManager141023c30* manager = DAT_1438ccfd0;
    Entry141023c30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141023c30

// @f4 0x141023c70
// <lambda_b2c10b9d764c503d63d1c21f444fb710>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141023c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b2c10b9d(ManagedObject* const& object)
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
}   // namespace f4m_141023c80

// @f4 0x141023cf0
// <lambda_5a6e49cf549d0e135249e9df946d7034>::operator()   aiprocess.h:1441
namespace f4m_141023d00 {
struct EntryFilter141023d00 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_5a6e49cf_op_call(const EntryFilter141023d00* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141023d00

// @f4 0x141023d30
// <lambda_163d60cfd35a9da4030517a42be80333>::operator()   aiprocess.h:1453
namespace f4m_141023d40 {
void BSTArray_Add_2(void* apArg1);

int lambda_163d60cf_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141023d40

// @f4 0x141023d70
// <lambda_187b0f5d73f37689bf5a4d653998df48>::operator()   aiprocess.h:1441
namespace f4m_141023d80 {
struct Form_141023d80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141023d80
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141023d80** form);

struct Functor_141023d80
{
    const uint8_t* formType;
    Collector_141023d80** collector;

    uint32_t operator()(Form_141023d80** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_187b0f5d_op_call(Functor_141023d80* self, Form_141023d80** form)
{
    return (*self)(form);
}
}   // namespace f4m_141023d80

// @f4 0x141023da0
// AutoCombatDialogueWriteLock::AutoCombatDialogueWriteLock   combatdialoguemanager.cpp:86
namespace f4m_141023db0 {
extern "C" {
    void BSReadWriteLock_LockForWrite(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* AutoCombatDialogueWriteLock_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        BSReadWriteLock_LockForWrite(value);
    }
    return self;
}
}   // namespace f4m_141023db0

// @f4 0x142ab83e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab83f0 {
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
}   // namespace f4m_142ab83f0

// @f4 0x142ab8410
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab8420 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab8420

// @f4 0x142ab8420
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab8430 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab8430

// @f4 0x142ab8430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab8440 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab8440

// @f4 0x142ab8440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab8450 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab8450

// @f4 0x142ab8450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab8460 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab8460

// @f4 0x142ab8460
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueAllyKilledTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab8470 {
extern char DAT_142d5b890;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7610;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueAllyKilledTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueAllyKilledTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7610, &DAT_142d5b890);
    DAT_145ad7610.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7610);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueAllyKilledTimerKey);
}
}   // namespace f4m_142ab8470

// @f4 0x142ab84e0
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueAttackTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab84f0 {
extern char DAT_142d5b810;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75c0;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueAttackTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueAttackTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad75c0, &DAT_142d5b810);
    DAT_145ad75c0.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad75c0);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueAttackTimerKey);
}
}   // namespace f4m_142ab84f0

// @f4 0x142ab8560
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueAvoidThreatTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab8570 {
extern char DAT_142d5b858;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75f0;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueAvoidThreatTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueAvoidThreatTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad75f0, &DAT_142d5b858);
    DAT_145ad75f0.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad75f0);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueAvoidThreatTimerKey);
}
}   // namespace f4m_142ab8570

// @f4 0x142ab85e0
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueBleedoutTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab85f0 {
extern char DAT_142d5b840;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75e0;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueBleedoutTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueBleedoutTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad75e0, &DAT_142d5b840);
    DAT_145ad75e0.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad75e0);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueBleedoutTimerKey);
}
}   // namespace f4m_142ab85f0

// @f4 0x142ab8660
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueFleeTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab8670 {
extern char DAT_142d5b828;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad75d0;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueFleeTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueFleeTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad75d0, &DAT_142d5b828);
    DAT_145ad75d0.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad75d0);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueFleeTimerKey);
}
}   // namespace f4m_142ab8670

// @f4 0x142ab86e0
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueOrderTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab86f0 {
extern char DAT_142d5b8a8;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7620;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueOrderTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueOrderTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7620, &DAT_142d5b8a8);
    DAT_145ad7620.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7620);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueOrderTimerKey);
}
}   // namespace f4m_142ab86f0

// @f4 0x142ab8760
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueProvideSupportTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab8770 {
extern char DAT_142d5b8e0;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7640;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueProvideSupportTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueProvideSupportTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7640, &DAT_142d5b8e0);
    DAT_145ad7640.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7640);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueProvideSupportTimerKey);
}
}   // namespace f4m_142ab8770

// @f4 0x142ab87e0
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueRequestSupportTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab87f0 {
class AITimer;

// Named key into a combat blackboard holding a value of type T.
template <class T>
class CombatBlackboardKey {
public: // members
    virtual ~CombatBlackboardKey();

    const char* name;
};

class CombatBlackboardKeyRegistry;

extern __declspec(thread) uint32_t etMemContextS;   // per-thread allocation context
extern uint8_t DAT_145ad7630[];                     // the DialogueRequestSupportTimer key
void CombatBlackboardMemberBase_ctor(void* key, const char* name);    // initializes the key's name
CombatBlackboardKeyRegistry* BSTSingletonImplicit_QInstance();       // returns the key registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, void* key);
void destroy_CombatDialogueRequestSupportTimerKey();                               // destroys the key at exit
int atexit_f(void (*func)());

// src: STRING "DialogueRequestSupportTimer" (dynamic initializer of the combat blackboard key)
int InitDialogueRequestSupportTimerKey()
{
    CombatBlackboardMemberBase_ctor(DAT_145ad7630, "DialogueRequestSupportTimer");
    new (DAT_145ad7630) CombatBlackboardKey<AITimer>;
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_QInstance(), DAT_145ad7630);
    etMemContextS = savedContext;
    return atexit_f(destroy_CombatDialogueRequestSupportTimerKey);
}
}   // namespace f4m_142ab87f0

// @f4 0x142ab8860
// `anonymous namespace'::`dynamic initializer for 'CombatDialogueTauntTimerKey''   combatdialoguemanager.cpp:95
namespace f4m_142ab8870 {
extern char DAT_142d5b878;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7600;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatDialogueTauntTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDialogueTauntTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7600, &DAT_142d5b878);
    DAT_145ad7600.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7600);
    etMemContextS = saved;
    return atexit_f(destroy_CombatDialogueTauntTimerKey);
}
}   // namespace f4m_142ab8870

// @f4 0x142ab88e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab88f0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab88f0

// @f4 0x142ab8900
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab8910 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab8910

// @f4 0x142ab8920
// `anonymous namespace'::`dynamic initializer for 'DetectionDialogueEndTimerKey''   combatdialoguemanager.cpp:96
namespace f4m_142ab8930 {
extern char DAT_142d5b968;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7680;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_DetectionDialogueEndTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueEndTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7680, &DAT_142d5b968);
    DAT_145ad7680.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7680);
    etMemContextS = saved;
    return atexit_f(destroy_DetectionDialogueEndTimerKey);
}
}   // namespace f4m_142ab8930

// @f4 0x142ab89a0
// `anonymous namespace'::`dynamic initializer for 'DetectionDialogueIdleTimerKey''   combatdialoguemanager.cpp:96
namespace f4m_142ab89b0 {
extern char DAT_142d5b900;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7650;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_DetectionDialogueIdleTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueIdleTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7650, &DAT_142d5b900);
    DAT_145ad7650.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7650);
    etMemContextS = saved;
    return atexit_f(destroy_DetectionDialogueIdleTimerKey);
}
}   // namespace f4m_142ab89b0

// @f4 0x142ab8a20
// `anonymous namespace'::`dynamic initializer for 'DetectionDialogueStartTimerKey''   combatdialoguemanager.cpp:96
namespace f4m_142ab8a30 {
extern char DAT_142d5b920;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7660;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_DetectionDialogueStartTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueStartTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7660, &DAT_142d5b920);
    DAT_145ad7660.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7660);
    etMemContextS = saved;
    return atexit_f(destroy_DetectionDialogueStartTimerKey);
}
}   // namespace f4m_142ab8a30

// @f4 0x142ab8aa0
// `anonymous namespace'::`dynamic initializer for 'DetectionDialogueTransitionTimerKey''   combatdialoguemanager.cpp:96
namespace f4m_142ab8ab0 {
extern char DAT_142d5b940;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7670;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_DetectionDialogueTransitionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_DetectionDialogueTransitionTimerKey() {
    CombatBlackboardMemberBase_ctor(&DAT_145ad7670, &DAT_142d5b940);
    DAT_145ad7670.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance();
    CombatBlackboardManager_AddMember(manager, &DAT_145ad7670);
    etMemContextS = saved;
    return atexit_f(destroy_DetectionDialogueTransitionTimerKey);
}
}   // namespace f4m_142ab8ab0

// @f4 0x142ab8b20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab8b30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab8b30

// @f4 0x142ab8bf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab8c00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab8c00

// @f4 0x142ab8c10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab8c20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab8c20

// @f4 0x142ab8c30
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab8c40 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab8c40

// @f4 0x142ab8c50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab8c60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab8c60

// @f4 0x142ab8c70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab8c80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab8c80

// @f4 0x142ab8c90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab8ca0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad76a4;
extern float DAT_145ad76a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad76a4 = fBS2HkScaleSC_f;
	DAT_145ad76a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab8ca0

// @f4 0x142ab8cc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab8cd0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad7694;
extern float DAT_145ad7698;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad7694 = fHk2BSScaleSC;
	DAT_145ad7698 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab8cd0

// @f4 0x142bea250
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bea260 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bea260

// @f4 0x142bea2b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bea2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bea2c0

// @f4 0x142bea2c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bea2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bea2d0

// @f4 0x142bea2d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bea2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bea2e0

// @f4 0x142bea2e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bea2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bea2f0

// @f4 0x142bea2f0
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueAllyKilledTimerKey''
namespace f4m_142bea300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7610;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueAllyKilledTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7610); }
}   // namespace f4m_142bea300

// @f4 0x142bea300
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueAttackTimerKey''
namespace f4m_142bea310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75c0;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueAttackTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad75c0); }
}   // namespace f4m_142bea310

// @f4 0x142bea310
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueAvoidThreatTimerKey''
namespace f4m_142bea320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75f0;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueAvoidThreatTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad75f0); }
}   // namespace f4m_142bea320

// @f4 0x142bea320
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueBleedoutTimerKey''
namespace f4m_142bea330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75e0;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueBleedoutTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad75e0); }
}   // namespace f4m_142bea330

// @f4 0x142bea330
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueFleeTimerKey''
namespace f4m_142bea340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad75d0;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueFleeTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad75d0); }
}   // namespace f4m_142bea340

// @f4 0x142bea340
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueOrderTimerKey''
namespace f4m_142bea350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7620;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueOrderTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7620); }
}   // namespace f4m_142bea350

// @f4 0x142bea350
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueProvideSupportTimerKey''
namespace f4m_142bea360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7640;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueProvideSupportTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7640); }
}   // namespace f4m_142bea360

// @f4 0x142bea360
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueRequestSupportTimerKey''
namespace f4m_142bea370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7630;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueRequestSupportTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7630); }
}   // namespace f4m_142bea370

// @f4 0x142bea370
// `anonymous namespace'::`dynamic atexit destructor for 'CombatDialogueTauntTimerKey''
namespace f4m_142bea380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7600;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatDialogueTauntTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7600); }
}   // namespace f4m_142bea380

// @f4 0x142bea380
// `anonymous namespace'::`dynamic atexit destructor for 'DetectionDialogueEndTimerKey''
namespace f4m_142bea390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7680;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_DetectionDialogueEndTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7680); }
}   // namespace f4m_142bea390

// @f4 0x142bea390
// `anonymous namespace'::`dynamic atexit destructor for 'DetectionDialogueIdleTimerKey''
namespace f4m_142bea3a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7650;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_DetectionDialogueIdleTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7650); }
}   // namespace f4m_142bea3a0

// @f4 0x142bea3a0
// `anonymous namespace'::`dynamic atexit destructor for 'DetectionDialogueStartTimerKey''
namespace f4m_142bea3b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7660;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_DetectionDialogueStartTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7660); }
}   // namespace f4m_142bea3b0

// @f4 0x142bea3b0
// `anonymous namespace'::`dynamic atexit destructor for 'DetectionDialogueTransitionTimerKey''
namespace f4m_142bea3c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad7670;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_DetectionDialogueTransitionTimerKey() { CombatBlackboardMemberBase_dtor(&DAT_145ad7670); }
}   // namespace f4m_142bea3c0
