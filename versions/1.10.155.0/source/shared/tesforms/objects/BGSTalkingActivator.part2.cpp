#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1403060c0
// BGSTalkingActivator::Activate   bgstalkingactivator.cpp:156
namespace f4m_1403060d0 {
class Actor;
class AIProcess;
class BGSDialogueBranch;
class BGSKeyword;
class BGSStoryTeller;
class TESObjectREFR;
class TESBoundObject;
class BGSVoiceType;
struct TESQuest {
    char questData[0xf6];
    unsigned char priority;
};
class TESTopic {
public:
    char topicData[0x40];
    TESQuest* pOwnerQuest;
};
class TESTopicInfo {
public:
    char formData[0x20];
    TESTopic* pParentTopic;
};
struct RefHandle {
    unsigned handle;
    RefHandle() {}
    RefHandle(const RefHandle& other) : handle(other.handle) {}
};
struct ReferenceOps {
    void (*formOperations[0x52])();
    bool (*SetDialogueWithPlayer)(TESObjectREFR*, bool, bool, TESTopicInfo*);
    void (*dialogueOperations[14])();
    void (*StopCurrentDialogue)(TESObjectREFR*, bool);
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    ReferenceOps* ops;
    char formData[0x18];
    BSHandleRefObject handleRef;
    RefHandle TESObjectREFR_GetHandle();
};
class Actor : public TESObjectREFR {
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    char actorData[0x2d0];
    AIProcess* pCurrentProcess;
    char combatData[0x74];
    RefHandle hDialogueItemTarget;
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xa80];
    unsigned char dialogueFlags;
};
class MenuTopicManager {
public:
    char menuData[0x56];
    bool b3rdPersonCameraReady;
};
template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRefCount(); }
};

extern float AIProcess_GetGreetingTimer(AIProcess const *self);
extern bool BSPointerHandleManagerInterface_GetSmartPointer(void * aHandle, void * spSmartPointerOut);
extern class TESTopicInfo * BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype, class TESObjectREFR * apActor, class TESObjectREFR * apTarget, class TESTopic * apPrevTopic, class BGSDialogueBranch * apBranch, class BGSKeyword * apKeyword);
extern void AIProcess_SetGreetingTimer(AIProcess* self, float greetingTimer);
extern bool AIProcess_ProcessGreet(AIProcess *self, class Actor * apActor, int aeType, int aeSubtype, class TESObjectREFR * apTarget, class BGSDialogueBranch * apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);

extern void AIProcess_SetTarget(AIProcess* self, Actor* apActor, RefHandle ahRef);
extern PlayerCharacter* pPlayer;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern BGSStoryTeller* DAT_1458d0778;
extern MenuTopicManager* DAT_1458ceb30;
extern unsigned BSUntypedPointerHandle_hNull;

class BGSTalkingActivator {
public:
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    char activatorData[0x140];
    TESObjectREFR* pTempRef;
    BGSVoiceType* pVoiceType;
};

// src: PC_PDB_2019 0x1403060d0
bool BGSTalkingActivator::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int)
{
    bool activated = false;
    if (apItemActivated && !(AIProcess_GetGreetingTimer(pPlayer->GetCurrentProcess()) > 0.0f)) {
        apItemActivated->ops->StopCurrentDialogue(apItemActivated, false);
        unsigned handle = BSUntypedPointerHandle_hNull;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &spactor);
        int subtype = 0x58;
        TESTopicInfo* playerInfo = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, 7, 0x76, pPlayer, apItemActivated, 0, 0, 0);
        if (playerInfo) {
            subtype = 0x76;
            TESTopicInfo* itemInfo = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, 7, 0x76, apItemActivated, pPlayer, 0, 0, 0);
            if (itemInfo && itemInfo->pParentTopic->pOwnerQuest->priority > playerInfo->pParentTopic->pOwnerQuest->priority)
                subtype = 0x58;
        }
        AIProcess* process = pPlayer->GetCurrentProcess();
        PlayerCharacter* player = pPlayer;
        AIProcess_SetTarget(process, player, apItemActivated->TESObjectREFR_GetHandle());
        AIProcess_SetGreetingTimer(pPlayer->GetCurrentProcess(), 2.0f);
        DAT_1458ceb30->b3rdPersonCameraReady = true;
        if (apActionRef && apActionRef == TESObjectREFR_pPlayerRefr && !AIProcess_ProcessGreet(pPlayer->GetCurrentProcess(), pPlayer, 7, subtype, apItemActivated, 0, false, false, false, false)) {
            apItemActivated->ops->SetDialogueWithPlayer(apItemActivated, true, false, 0);
            activated = true;
        } else {
            PlayerCharacter* speaker = pPlayer;
            speaker->hDialogueItemTarget = apItemActivated->TESObjectREFR_GetHandle();
            apItemActivated->ops->StopCurrentDialogue(apItemActivated, false);
            pPlayer->dialogueFlags |= 0x40;
        }
    }
    return activated;
}
}   // namespace f4m_1403060d0

// @f4 0x142b637c0
// `anonymous namespace'::`dynamic atexit destructor for 'sTalkingActivatorFactory''
namespace f4m_142b637d0 {
// Destroys the global ConcreteFormFactory<BGSTalkingActivator, 28>: clears the factory slot of form type 28 (0x1c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_142b637d0 {
public:
    virtual ~FormFactoryBase_142b637d0() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class BGSTalkingActivator;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_142b637d0 {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSTalkingActivator (form type 28).
extern ConcreteFormFactory<BGSTalkingActivator, 28> sTalkingActivatorFactory_f;

// Destroys the global factory at shutdown.
void destroy_sTalkingActivatorFactory()
{
    sTalkingActivatorFactory_f.ConcreteFormFactory<BGSTalkingActivator, 28>::~ConcreteFormFactory();
}
}   // namespace f4m_142b637d0
