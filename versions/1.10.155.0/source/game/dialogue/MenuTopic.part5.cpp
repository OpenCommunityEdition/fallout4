#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140ca3c20
// MenuTopicManager::SetSpeaker   menutopic.cpp:172
namespace f4m_140ca3c30 {
class BGSScene;
class AIProcess;
class Actor;
class PlayerCharacter;
class TESObjectREFR;
extern const unsigned BSUntypedPointerHandle_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& rhs) { iBits = rhs.iBits; return *this; }
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
struct ReferenceMethods {
    void* formAndReferenceMethods[92];
    BGSScene* (*GetCurrentScene)(const TESObjectREFR*);
    void* sceneAndModelMethods[47];
    void* (*Get3D)(const TESObjectREFR*);
    void* modelMethod;
    bool (*Is3rdPersonVisible)(const TESObjectREFR*);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const ReferenceMethods* methods() const { return *reinterpret_cast<const ReferenceMethods* const*>(this); }
    Actor* AsActor();
    ObjectHandle GetHandle();
};
class AIProcess {
public:
    void SetTalkingtoPC(bool);
    void ClearDialogHeadTrackTarget(Actor*, bool);
};
class Actor : public TESObjectREFR {
public:
    char actorComponents[0x2d0];
    AIProcess* pCurrentProcess;
};
inline Actor* TESObjectREFR::AsActor() {
    return cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
}
class PlayerCharacter : public Actor {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectHandle&, NiPointer<TESObjectREFR>&);
extern PlayerCharacter* pPlayer;
class PlayerCamera;
class BSInputEnableManager;
struct BSInputEnableLayer { unsigned uiLayerID; };
extern PlayerCamera* DAT_1458ceb28;
extern BSInputEnableManager* DAT_1458d0780;
extern const void* DAT_142d34880[];
extern bool PlayerCamera_QCameraEquals(const PlayerCamera*, unsigned);
extern bool Actor_Request360LOS(Actor*, Actor*, int);
extern bool BGSScene_DisplayPlayerSpeechChallenge(BGSScene*);
extern void DialogueMenuUtils_ShowButtons();
extern bool BSInputEnableManager_AllocateNewLayerImpl(BSInputEnableManager*, BSInputEnableLayer*&, const void*);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager*, unsigned, unsigned, bool, int);
extern bool PlayerCamera_GetDialogueCameraEnteredFrom1stP(PlayerCamera*);
extern void PlayerCharacter_StartDialogueRotation(PlayerCharacter*, TESObjectREFR*, bool);


class MenuTopicManager {
public:
    void* eventSinks[2];
    unsigned singletonState;
    ObjectHandle hSpeaker, hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart, fButtonShowTimer;
    NiPoint3 CenterPoint;
    unsigned uiNumRefsInScene;
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
    void ComputeCenterPoint();
    void SetSpeaker(TESObjectREFR* apRef);
    NiPointer<TESObjectREFR> GetSpeakerReference() {
        NiPointer<TESObjectREFR> speaker;
        BSPointerHandleManagerInterface_GetSmartPointer(hSpeaker, speaker);
        return speaker;
    }
};
inline Actor* AsSpeakerActor(const NiPointer<TESObjectREFR>& speaker) {
    return speaker.m_pObject ? speaker.m_pObject->AsActor() : 0;
}
struct SpeakerLayerName { TESObjectREFR*& speaker; };
// Q14: The input manager uses this vtable for the speaker name callback.
struct __declspec(novtable) SpeakerDebugNameFunctor {
    explicit SpeakerDebugNameFunctor(const SpeakerLayerName& name) : vtable(DAT_142d34880), callback(&name) {}
    const void* const* vtable;
    const SpeakerLayerName* callback;
};

// src: PC_PDB_2019 0x140ca3c30
void MenuTopicManager::SetSpeaker(TESObjectREFR* apRef) {
    if (apRef && apRef->AsActor() && !apRef->methods()->Get3D(apRef)) return;
    Actor* previous;
    if ((previous = AsSpeakerActor(GetSpeakerReference())) != 0) {
        if (previous->pCurrentProcess) {
            previous->pCurrentProcess->SetTalkingtoPC(false);
            previous->pCurrentProcess->ClearDialogHeadTrackTarget(previous, false);
        }
    }
    if (apRef) {
        fNotInMenuTimer = 0.0f;
        hSpeaker = apRef->GetHandle();
        if (!bNeedEnterDialogueAction && fButtonShowTimer <= 0.0f &&
            pPlayer->methods()->GetCurrentScene(pPlayer) && bShowhelpbutton &&
            (PlayerCamera_QCameraEquals(DAT_1458ceb28, 12) || !previous || Actor_Request360LOS(pPlayer, previous, 3)) &&
            !bAllowInput && BGSScene_DisplayPlayerSpeechChallenge(pPlayer->methods()->GetCurrentScene(pPlayer))) {
            DialogueMenuUtils_ShowButtons();
            bAllowInput = true;
        }
        if (!pInputLayer) {
            SpeakerLayerName name = { apRef };
            SpeakerDebugNameFunctor functor(name);
            BSInputEnableManager_AllocateNewLayerImpl(DAT_1458d0780, pInputLayer, &functor);
        }
        if (pInputLayer) BSInputEnableManager_EnableUserEvent(DAT_1458d0780, pInputLayer->uiLayerID, 3, false, 2);
        if (pPlayer->methods()->Is3rdPersonVisible(pPlayer) && !PlayerCamera_GetDialogueCameraEnteredFrom1stP(DAT_1458ceb28))
            PlayerCharacter_StartDialogueRotation(pPlayer, 0, false);
        ComputeCenterPoint();
    } else if (fNotInMenuTimer >= 0.0f) {
        hSpeaker.iBits = BSUntypedPointerHandle_hNull;
    }
}
}   // namespace f4m_140ca3c30
