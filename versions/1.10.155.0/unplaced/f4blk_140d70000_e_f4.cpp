#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x140d7e0e0
namespace f4m_140d7e0e0 {
class Actor;
class ActorState;
class BGSScene;
class TESTopic;
class TESObjectREFR;
class TESTopicInfo;

class TESForm {
public:
    void SetHasSpokenFlag(bool spoken);
};

class TESFurniture : public TESForm {
public:
    bool QMustExitToTalk();
};

class BSHandleRefObject {
    struct VirtualTable {
        void (*Destroy)(BSHandleRefObject*);
        void (*DeleteThis)(BSHandleRefObject*);
    };

    const VirtualTable* vtable;
    long refCount;

public:
    unsigned GetRefCount() const { return refCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            vtable->DeleteThis(this);
    }
};

enum SIT_SLEEP_STATE { kNormal };

class ActorState {
    struct VirtualTable {
        void (*beforeSitSleepState[0x24])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };

    const VirtualTable* vtable;
    uint32_t previousState;
    uint32_t stateFlags;

public:
    bool IsInFurniture() const
    {
        const unsigned state = (stateFlags >> 18) & 3;
        return state == 1 || state == 3;
    }
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }
};

class TESObjectREFR : public TESForm {
protected:
    struct VirtualTable {
        void (*beforeCanTalk[0x4e])();
        bool (*CanTalk)(TESObjectREFR*);
        void (*beforeGetCurrentScene[0xd])();
        BGSScene* (*GetCurrentScene)(TESObjectREFR*);
        void (*beforeStopCurrentDialogue[4])();
        void (*StopCurrentDialogue)(TESObjectREFR*, bool);
        void (*beforeInitiateGetUpPackage[0x97])();
        void (*InitiateGetUpPackage)(Actor*);
    };

    const VirtualTable* vtable;
    uint8_t formData[0x18];

public:
    BSHandleRefObject handleRef;

private:
    uint8_t referenceData[0xb0];

public:
    TESForm* baseObject;

private:
    uint8_t referenceTail[0x40];

public:
    TESTopicInfo* GetTopicInfoForPlayerGreeting();
    bool CanTalk() { return vtable->CanTalk(this); }
    BGSScene* GetCurrentScene() { return vtable->GetCurrentScene(this); }
    void StopCurrentDialogue(bool force) { vtable->StopCurrentDialogue(this, force); }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;

public:
    BSPointerHandle() : handle() {}
    const uint32_t* GetNativeHandle() const { return &handle.value; }
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

class ViewCasterBase {
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* pointer;

    SmartPtr_14000ac90() : pointer(nullptr) {}
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& reference);

class ResolvedReference {
public:
    TESObjectREFR* const pointer;

    explicit ResolvedReference(const uint32_t* handle) : pointer(Resolve(handle)) {}
    ~ResolvedReference()
    {
        if (pointer)
            pointer->handleRef.DecRefCount();
    }

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);

    static TESObjectREFR* Resolve(const uint32_t* handle)
    {
        SmartPtr_14000ac90 resolved;
        ResolveHandle_14000ac90(handle, resolved);
        return resolved.pointer;
    }
};
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* handle);
void SetFlagAndCopyValue_140e48680(void* process, unsigned char fromProximity, void* topicInfo);
bool HasOptionalByteAt10Offset570(const unsigned char* const* process);

class AIProcess {
public:
    bool QPlayerActivationQueued() const;
    void SetPlayerActivated(bool activated);
    void SetDialogHeadTrackTarget(Actor* actor, TESObjectREFR* target);
    bool ProcessGreet(Actor* speaker, TESTopic* topic, TESTopicInfo* info, bool force, bool replay,
                      bool useDialogueMenu, bool interrupt);
    void SetExclusiveTimer(float seconds);
    void CreateFollownoEscort(Actor* actor, bool follow, bool escort);
};

TESTopicInfo* FUN_140e3ceb0(AIProcess* process);
void FUN_140e3ced0(AIProcess* process, TESTopicInfo* info);
void FUN_140e3ce90(AIProcess* process, float seconds);
bool FUN_1402c21f0(const BGSScene* scene);

enum ACTOR_ACTION_TYPE { kGreeting = 2 };

class BGSScene {
    uint8_t sceneData[0x28];
    uint32_t sceneFlags;
    uint8_t actionData[0x84];
    const BGSScene* inheritedScene;
    uint32_t : 5;
    uint32_t interruptOnGreeting : 1;

public:
    bool AllowsGreeting() const { return static_cast<uint8_t>(sceneFlags >> 2) & 1; }
    bool InterruptsOnGreeting() const
    {
        if (inheritedScene)
            return FUN_1402c21f0(inheritedScene);
        return interruptOnGreeting;
    }

    void EvaluateOutsideActorAction(const TESObjectREFR* actor, ACTOR_ACTION_TYPE action, bool force);
};

class TESTopicInfo {
    uint8_t formData[0x20];

public:
    TESTopic* topic;

private:
    uint8_t responseData[0x1c];
    uint16_t responseFlags;

public:
    bool IgnoresSceneRestriction() const
    {
        return static_cast<uint8_t>(responseFlags >> 7) & 1;
    }

    bool AllowsMovement() const
    {
        return static_cast<bool>((responseFlags >> 10) & 1);
    }

    BGSScene* GetScene() const;
};

class Actor : public TESObjectREFR {
    ActorState actorState;
    uint8_t actorData[0x1c8];
    AIProcess* currentProcess;
    uint8_t dialogueData[0x74];
    BSPointerHandle<Actor> dialoguePartner;
    uint8_t movementData[0xc0];
    uint32_t greetingPlayer : 1;

    void InitiateGetUpPackage() { vtable->InitiateGetUpPackage(this); }

public:
    bool IsOnMount() const;
    bool CanMove() const;
    bool GetMoving() const;
    void StopMoving(float speedMultiplier);
    bool StartGreetingPlayer(TESTopicInfo* topicInfo, bool playerActivated);
};

extern Actor* DAT_145aa4388;
extern ViewCasterBase* DAT_1458e2b30;
extern bool DAT_1437926e8;

class ScopedMemoryContext {
    uint32_t savedContext;

public:
    explicit ScopedMemoryContext(uint32_t context) : savedContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = savedContext; }
};

inline BSPointerHandle<Actor> GetActorHandle(Actor* actor)
{
    if (actor && actor->handleRef.GetRefCount() == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(actor);
}

// src: pack symbol
bool Actor::StartGreetingPlayer(TESTopicInfo* topicInfo, bool playerActivated)
{
    ScopedMemoryContext context(0x72);
    bool handled = false;
    if (currentProcess) {
        uint32_t furnitureHandle;
        const ResolvedReference furniture(AIProcess_GetCurrentFurnitureHandle(currentProcess, &furnitureHandle));

        if (furniture.pointer && static_cast<TESFurniture*>(furniture.pointer->baseObject)->QMustExitToTalk() &&
            ((!IsOnMount() && !actorState.IsInFurniture() && actorState.GetSitSleepState() != kNormal) ||
             actorState.IsInFurniture())) {
            if (!actorState.IsInFurniture())
                InitiateGetUpPackage();
            if (!currentProcess->QPlayerActivationQueued())
                SetFlagAndCopyValue_140e48680(currentProcess, !playerActivated, topicInfo);
        } else {
            if (CanTalk() && (playerActivated || !greetingPlayer))
                StopCurrentDialogue(false);
            handled = true;
            if (greetingPlayer)
                topicInfo = FUN_140e3ceb0(currentProcess);
            if (!topicInfo) {
                currentProcess->SetPlayerActivated(playerActivated);
                topicInfo = GetTopicInfoForPlayerGreeting();
                currentProcess->SetPlayerActivated(false);
            }
            if (topicInfo && (playerActivated || !GetCurrentScene() || GetCurrentScene()->AllowsGreeting() ||
                              topicInfo->IgnoresSceneRestriction())) {
                FUN_140e3ced0(currentProcess, topicInfo);
                currentProcess->SetDialogHeadTrackTarget(this, DAT_145aa4388);
                DAT_145aa4388->dialoguePartner = GetActorHandle(this);
                dialoguePartner = GetActorHandle(DAT_145aa4388);

                bool proximityGreeting = !topicInfo->IgnoresSceneRestriction();
                bool useDialogueMenu = DAT_1437926e8;
                if (proximityGreeting)
                    proximityGreeting = !playerActivated;
                BGSScene* activeScene = GetCurrentScene();
                if (activeScene && topicInfo->GetScene() && topicInfo->GetScene()->InterruptsOnGreeting())
                    activeScene->EvaluateOutsideActorAction(this, kGreeting, false);

                if (proximityGreeting) {
                    const ResolvedReference pickedReference(DAT_1458e2b30->QActivatePickRef().GetNativeHandle());
                    if (pickedReference.pointer != this && DAT_145aa4388->GetCurrentScene())
                        DAT_145aa4388->GetCurrentScene();
                }

                currentProcess->ProcessGreet(this, topicInfo->topic, topicInfo, false, false, useDialogueMenu, false);
                greetingPlayer = true;
                if (HasOptionalByteAt10Offset570(reinterpret_cast<const unsigned char* const*>(currentProcess))) {
                    if (!topicInfo->GetScene())
                        SetHasSpokenFlag(true);
                    currentProcess->SetExclusiveTimer(2.0f);
                    FUN_140e3ce90(currentProcess, 20.0f);
                    if (actorState.GetSitSleepState() == kNormal && CanMove()) {
                        if (!topicInfo->AllowsMovement())
                            StopMoving(1.0f);
                        else if (GetMoving())
                            goto finished;
                        currentProcess->CreateFollownoEscort(this, true, false);
                    }
                }
            }
        }
    finished:;
    }
    return handled;
}
}   // namespace f4m_140d7e0e0
