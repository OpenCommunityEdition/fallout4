// @f4 0x140839520
// DialogueCameraState::Update   dialoguecamerastate.cpp:224
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"

// Names and layouts: src: PC_PDB_2019

class TESCameraState;
class TESQuest;
class NiAVObject;
class NiNode;
class bhkWorld;
class ImageSpaceModifierInstanceForm;
class BGSCameraPath;
class DialogueItem;
class DialogueResponse;

template <class T, template <class> class RefCount>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut);
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut);
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        TESObjectREFR* pObj = 0;
        Manager::GetSmartPointer(arHandle, reinterpret_cast<NiPointer<TESObjectREFR>&>(pObj));
        m_pObject = pObj;
    }
};

class bhkCharacterController
{
public:
    struct CheckGoodType
    {
        CheckGoodType()
            : bCheckDangerous(true)
            , bCheckActors(true)
            , bCheckGround(true)
            , bCheckEnvironment(true)
            , bUseHitToleranceCheck(false)
        {}

        bool bCheckDangerous;       // 0x00
        bool bCheckActors;          // 0x01
        bool bCheckGround;          // 0x02
        bool bCheckEnvironment;     // 0x03
        bool bUseHitToleranceCheck; // 0x04
    };

    bool CheckGoodPos(const NiPoint3& arPos, const CheckGoodType& arType, bool abUnk);
};

class BGSCameraShot : public TESForm
{
public:
    enum CAM_ACTION
    {
        CA_SHOOT = 0,
        CA_FLY = 1,
        CA_HIT = 2,
        CA_ZOOM = 3,
        CA_COUNT = 4
    };

    enum CAM_USER
    {
        CAM_NONE = 0,
        CAM_VATS = 1,
        CAM_DIALOGUE = 2
    };

    struct CAMERA_SHOT_DATA
    {
        CAM_ACTION eCameraAction;      // 0x00
        int eLocation;                 // 0x04
        int eTarget;                   // 0x08
        unsigned int iFlags;           // 0x0c
        float fPlayerTimeMult;         // 0x10
        float fTargetTimeMult;         // 0x14
        float fGlobalTimeMult;         // 0x18
        float fMaxTime;                // 0x1c
        float fMinTime;                // 0x20
        float fTargetPercentBetweenActors; // 0x24
        float fNearTargetDistance;     // 0x28
        float fLocationSpring;         // 0x2c
        float fTargetSpring;           // 0x30
        float fRotationOffsetX;        // 0x34
        float fRotationOffsetY;        // 0x38
        float fRotationOffsetZ;        // 0x3c
    };

    void InitCamera(TESObjectREFR* apLocation, TESObjectREFR* apTarget, float afTime, CAM_USER aeUser, float afBorder, float afSpring);
    bool IsInitialized() const;
    void FreeCamera();
    void Update(float afTime, NiPoint3 aPos);
    NiAVObject* GetImagespaceTarget() const;

    unsigned char pad20[0x40];
    CAMERA_SHOT_DATA Data; // 0x60
};

class BGSScene;
extern "C" bool BGSScene_QPlayerDialogueScene(const BGSScene* apScene); // BGSScene::QPlayerDialogueScene

class BGSScene : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLastSpeaker();
    unsigned int GetReferencesSceneID(const TESObjectREFR* apRef) const;

    bool QScenePaused() const { return ((m_uFlags >> 2) & 1) != 0; }
    bool QFlagIsSet(unsigned int aeFlag) const { return ((uiFlags >> aeFlag) & 1) != 0; }
    bool QAllowDialogueCamera() const
    {
        bool bPlayerScene = pTemplateScene ? BGSScene_QPlayerDialogueScene(pTemplateScene) : QFlagIsSet(5);
        return bPlayerScene ? !QFlagIsSet(11) : QFlagIsSet(11);
    }

    unsigned char pad20[0x8];
    unsigned int m_uFlags;          // 0x28
    unsigned char pad2C[0x7c];
    TESQuest* pParentQuest;         // 0xa8
    BGSScene* pTemplateScene;       // 0xb0
    unsigned int uiFlags;           // 0xb8
};

class MenuTopicManager
{
public:
    void SetSpeaker(TESObjectREFR* apSpeaker);

    unsigned char pad00[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker; // 0x14
    unsigned char pad18[0x34];
    bool bMenuOpen; // 0x4c
};

class DialogueItem
{
public:
    DialogueResponse* GetCurrentResponse() const;
};

class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();
};

class TESObjectCELL : public TESForm
{
public:
    bhkWorld* GetbhkWorld() const;
};

class BGSSynchronizedAnimationManager;

class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool GetMotionDriven() const;
};

class MovementControllerNPC
{
public:
    void SetControlsDriven();

    unsigned char pad00[0x128];
    IMovementMotionDrivenControl MotionDriven; // 0x128
};

class PlayerControls
{
public:
    unsigned char pad00[0x4c];
    NiPoint2 LookInputVec;      // 0x4c
    unsigned char pad54[0x36];
    bool bTogglePOV;            // 0x8a
};

class TESCamera
{
public:
    virtual ~TESCamera();
};

class PlayerCamera : public TESCamera
{
public:
    void UpdateTargetLooking();
};

class PlayerCharacter : public Actor
{
public:
    void StartDialogueRotation(TESObjectREFR* apTarget, bool abInstant);
    void StopDialogueCamera(bool abUnk1, bool abUnk2);

    unsigned char pad490[0x5d0];
    unsigned int uiDialogueCameraLastSceneID; // 0xa60
    unsigned char padA64[0x12c];
    float fEyeHeight;                         // 0xb90
    unsigned char padB94[0x1dc];
    BGSScene* pAllowDialogueCameraScene;      // 0xd70
};

namespace CameraCaster
{
    bool Pick(bhkWorld* apWorld, const NiPoint3& arStart, NiPoint3& arEnd, Actor*& arpCollided, float afRadius);
}

namespace VATSUtils
{
    void ApplyPathStraightLine(const NiPointer<Actor>& arActor, const NiPointer<TESObjectREFR>& arTarget, float afDist);
}

extern "C" void DrawWorld_ClearMotionBlur(); // ?ClearMotionBlur@DrawWorld@@YAXXZ
extern "C" void DrawWorld_InvalidatePreviousFrameCameraData(); // ?InvalidatePreviousFrameCameraData@DrawWorld@@SAXXZ
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int auiID); // TESForm::GetFormByNumericID
extern "C" unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* apRef, unsigned int* apOut); // TESObjectREFR::GetHandle
extern "C" bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const BGSSynchronizedAnimationManager* apMgr, const unsigned int* aphRef); // BGSSynchronizedAnimationManager::IsReferenceInSynchronizedScene
extern "C" const NiPoint3& Actor_GetLocationOnActor(const Actor* apActor); // Actor::GetLocationOnActor
extern "C" void Actor_SetHeading(Actor* apActor, TESObjectREFR* apTarget); // Actor::SetHeading
extern "C" bhkCharacterController* Actor_GetCharController(const Actor* apActor); // Actor::GetCharController
extern "C" bool Actor_IsInSittingSleepingState(const Actor* apActor, bool abUnk); // Actor::IsInSittingSleepingState
extern "C" bool Actor_SettleActorAtLocation(Actor* apActor); // Actor::SettleActorAtLocation
extern "C" const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& Actor_QMovementControllerNPC(const Actor* apActor);
extern "C" void Actor_ClearPath(Actor* apActor); // Actor::ClearPath

static __forceinline bool Player_Is3rdPersonVisible(PlayerCharacter* apPlayer)
{
    typedef bool (*Fn)(PlayerCharacter*);
    return (*reinterpret_cast<Fn**>(apPlayer))[0x470 / 8](apPlayer);
}
static __forceinline BGSScene* Player_GetCurrentScene(PlayerCharacter* apPlayer)
{
    typedef BGSScene* (*Fn)(PlayerCharacter*);
    return (*reinterpret_cast<Fn**>(apPlayer))[0x2e0 / 8](apPlayer);
}
static __forceinline void Player_Update3DPosition(PlayerCharacter* apPlayer, bool abWarp)
{
    typedef void (*Fn)(PlayerCharacter*, bool);
    (*reinterpret_cast<Fn**>(apPlayer))[0x280 / 8](apPlayer, abWarp);
}
static __forceinline void Player_SetPosition(PlayerCharacter* apPlayer, const NiPoint3& arPos, bool abUnk)
{
    typedef void (*Fn)(PlayerCharacter*, const NiPoint3&, bool);
    (*reinterpret_cast<Fn**>(apPlayer))[0x650 / 8](apPlayer, arPos, abUnk);
}

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();

    bool bInputEventHandlingEnabled; // 0x08
};

class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
public:
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arNextState);
    virtual void GetRotation(void* apRot);
    virtual void GetTranslation(NiPoint3& arTrans);
    virtual void SaveGame(void* apBuf);
    virtual void LoadGame(void* apBuf);
    virtual void Revert(void* apBuf);

    TESCamera& rCamera;  // 0x18
    unsigned int uiID;   // 0x20
};

class ThirdPersonState : public TESCameraState
{
public:
    virtual void ProcessWeaponDrawnChange(bool abDrawn);
    virtual bool GetFreeRotationMode() const;
    virtual void SetFreeRotationMode(bool abFree, bool abReset);
    virtual void UpdateRotation();
    virtual void HandleLookInput(const NiPoint2& arInput);

    unsigned char pad28[0x98];
    NiPoint2 FreeRotation;     // 0xc0
    unsigned char padC8[0x64];
    bool bAnimatorMode;        // 0x12c
    unsigned char pad12D[0xb]; // -> 0x138
};

class DialogueCameraState : public ThirdPersonState
{
public:
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arNextState);

    void SetCameraTarget(const NiPointer<TESObjectREFR>& arTarget);

protected:
    void SetCameraLocationAndTarget(BGSCameraShot* apCamera, TESObjectREFR* apLoc, TESObjectREFR* apTarget);
    bool UseNextCamera();
    bool FindNewCameraList();
    void UpdateCamera();
    void StartCameraImagespaceMod(NiAVObject* apTarget);
    void UpdateActorsAndAction(BGSScene* apScene);

public:
    float fCameraTimer;                               // 0x138
    float fCameraMinTimer;                            // 0x13c
    BSSimpleList<BGSCameraShot*>* pCameraList;        // 0x140
    BGSCameraShot* pCamera;                           // 0x148
    BGSCameraShot* pLastCameraA[4];                   // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;   // 0x170
    NiPointer<Actor> spDialoguePlayer;                // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;        // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;       // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;      // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;       // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;   // 0x1a0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef; // 0x1a8
    NiPointer<NiNode> spDialogueMidLookAt;            // 0x1b0
    NiPointer<NiNode> spDialogueMidGround;            // 0x1b8
    float fPlaybackTimer;                             // 0x1c0
    float fNextSceneTimer;                            // 0x1c4
    BGSCameraPath* pCameraPath;                       // 0x1c8
    int eDialogueCameraAction;                        // 0x1d0
    int eDialogueNewCameraAction;                     // 0x1d4
    float fDialoguePathMaxTime;                       // 0x1d8
    BGSCameraPath* pForceCameraPath;                  // 0x1e0
    int eCameraZoom;                                  // 0x1e8
    unsigned int uiShootActionsAvailable;             // 0x1ec
    unsigned int uiShootActionsPlayed;                // 0x1f0
    NiPoint3 CamRotation;                             // 0x1f4
    NiPoint3 CamTranslation;                          // 0x200
    NiPoint3 PlayerStartingPos;                       // 0x20c
    bool bPlayerControlsReenabled;                    // 0x218
    bool bPlayOpening;                                // 0x219
    bool bChangedSpeakerAndListener;                  // 0x21a
    bool bEnteredFrom1stP;                            // 0x21b
    bool bAllow1stP;                                  // 0x21c
    bool bPlayingEventCam;                            // 0x21d
};

// Globals
extern PlayerCharacter* pPlayer_f;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern MenuTopicManager* DAT_1458ceb30;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern PlayerControls* DAT_1459da218;
extern float DAT_145b5b6d4; // delta time

extern bool DAT_145a59160;  // bPlayerInputThisFrame
extern float DAT_145a59164; // fPlayerControlsTimer
extern float DAT_145a59168; // fBlendOutRotationCurrentTime
extern float DAT_145a5916c; // fSkipShortLineCameraTime
extern DialogueResponse* pcurrentResponse_f; // pcurrentResponse

extern float DAT_14374d1a8; // fDialogueCameraNextSceneDelay
extern float DAT_14374d1c0; // fDialogueCameraCutVoiceLength
extern float DAT_14374d1d8; // fDialogueCameraSkipShortLineCameraTimer
extern bool  DAT_14374d1f0; // bDialogueCameraSkipShortLineResetTimer
extern float DAT_14374d280; // fDialogueCameraPlayerControlsDelay
extern float DAT_14374d2c8; // fDialogueCameraOffscreenBorder
extern float DAT_14374d2e0; // fDialogueCameraOffscreenSpring
extern float DAT_14374d2f8; // fDialogueCameraPlayerTooCloseDist
extern float DAT_14374d310; // fDialogueCameraPlayerDesiredDist
extern bool  DAT_14374d328; // bDialogueCameraPlayerTooClose2ndWay
extern float DAT_14374d340; // fDialogueCameraPlayerDesiredDist2ndWay
extern bool  DAT_14374d370; // bDialgoueCameraPlayShootCameras
extern float DAT_14374d388; // fDialogueCameraPlayerRotBlendOutTime

extern NiPoint3 NiPoint3_INFINITY_POINT3; // NiPoint3::INFINITY_POINT3
extern NiPoint2 NiPoint2_ZERO; // NiPoint2::ZERO

static __forceinline Actor* GetAsActor(TESObjectREFR* apRef)
{
    return (apRef->cFormType == 65) ? static_cast<Actor*>(apRef) : 0;
}

static __forceinline float LerpFloat(float afStart, float afEnd, float afAlpha)
{
    return (afEnd - afStart) * afAlpha + afStart;
}

// src: PC_PDB_2019 0x140839530
void DialogueCameraState::Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>& arNextState)
{
    (void)arNextState;

    if (!Player_Is3rdPersonVisible(pPlayer_f))
        return;

    float fDelta = DAT_145b5b6d4;
    if (!DAT_145a59160 && DAT_145a59164 > 0.0f)
        DAT_145a59164 = 0.0f;
    DAT_145a59160 = false;
    fPlaybackTimer += fDelta;

    PlayerCharacter* pPlayer = pPlayer_f;
    BGSScene* pScene = Player_GetCurrentScene(pPlayer)
        ? Player_GetCurrentScene(pPlayer)
        : pPlayer->pAllowDialogueCameraScene;

    bool bStopCamera = false;
    if (!pScene)
    {
        if (fNextSceneTimer == 0.0f)
            fNextSceneTimer = DAT_14374d1a8 + fPlaybackTimer;
        else if (fNextSceneTimer < fPlaybackTimer)
            bStopCamera = true;
    }
    else if (pScene->QScenePaused())
    {
        bStopCamera = true;
    }
    else
    {
        MenuTopicManager* pTopicMgr = DAT_1458ceb30;
        unsigned int uiMenuSpeaker = 0;
        if (pTopicMgr->bMenuOpen &&
            (uiMenuSpeaker = pTopicMgr->hSpeaker.iBits) != 0 &&
            uiMenuSpeaker != pScene->GetLastSpeaker().iBits &&
            pScene->GetLastSpeaker().iBits != hPlayer.iBits)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spNewSpeaker(
                pScene->GetLastSpeaker());
            if (spNewSpeaker)
                DAT_1458ceb30->SetSpeaker(spNewSpeaker);
        }
        else
        {
            if (DAT_145a5916c > 0.0f)
            {
                if (DAT_145a5916c - fDelta > 0.0f)
                    DAT_145a5916c -= fDelta;
                else
                    DAT_145a5916c = 0.0f;
            }

            unsigned int uiSceneID = pScene->iFormID;
            unsigned int uiLastSceneID = pPlayer_f->uiDialogueCameraLastSceneID;
            if (uiSceneID != uiLastSceneID)
            {
                BGSScene* pLastScene = static_cast<BGSScene*>(TESForm_GetFormByNumericID(uiLastSceneID));
                if (pLastScene && pScene->pParentQuest != pLastScene->pParentQuest)
                {
                    bStopCamera = true;
                    if (spDialogueSpeaker &&
                        (spDialogueSpeaker == TESObjectREFR_pPlayerRefr || pScene->GetReferencesSceneID(spDialogueSpeaker) != 0xFFFFFFFFu) &&
                        spDialogueListener &&
                        (spDialogueListener == TESObjectREFR_pPlayerRefr || pScene->GetReferencesSceneID(spDialogueListener) != 0xFFFFFFFFu))
                    {
                        bStopCamera = false;
                    }
                }
                pPlayer_f->uiDialogueCameraLastSceneID = uiSceneID;
            }
            UpdateActorsAndAction(pScene);
        }
    }

    if (!spDialogueTarget && spDialogueSpeaker != spDialogueListener)
    {
        if (spDialoguePrimary == spDialogueListener && spDialogueSpeaker)
            SetCameraTarget(spDialogueSpeaker);
        else if (spDialoguePrimary == spDialogueSpeaker && spDialogueListener)
            SetCameraTarget(spDialogueListener);
    }

    bool bNeedNewCamera = false;
    if (pCamera && pCamera->IsInitialized())
    {
        if (fCameraTimer > 0.0f)
        {
            fCameraTimer -= fDelta;
            if (fCameraTimer < 0.0f)
            {
                fCameraTimer = 0.0f;
                if (spDialogueEventCamRef)
                {
                    if (pCamera)
                        pCamera->FreeCamera();
                    pCamera = 0;
                    fCameraTimer = 0.0f;
                    fCameraMinTimer = 0.0f;
                    pCameraPath = 0;
                    pCameraList = 0;
                    bPlayingEventCam = false;
                    spDialogueEventCamRef = 0;
                    spDialogueEventCamTargetRef = 0;
                    bNeedNewCamera = true;
                }
            }
        }

        if (fCameraMinTimer > 0.0f)
        {
            fCameraMinTimer -= fDelta;
            if (fCameraMinTimer < 0.0f)
                fCameraMinTimer = 0.0f;
        }

        if (fCameraMinTimer == 0.0f)
        {
            if (spDialogueSpeaker)
            {
                Actor* pSpeakerActor = GetAsActor(spDialogueSpeaker);
                if (pSpeakerActor && pSpeakerActor != TESObjectREFR_pPlayerRefr)
                {
                    AIProcess* pProc = pSpeakerActor->pCurrentProcess;
                    if (pProc)
                    {
                        DialogueItem* pGreet = pProc->GetGreetingInfo();
                        if (pGreet)
                        {
                            DialogueResponse* pResp = pGreet->GetCurrentResponse();
                            if (pcurrentResponse_f != pResp)
                            {
                                if (bPlayingEventCam)
                                {
                                    bChangedSpeakerAndListener = false;
                                }
                                else if (pcurrentResponse_f)
                                {
                                    if (DAT_145a5916c == 0.0f)
                                    {
                                        bNeedNewCamera = true;
                                    }
                                    else if (DAT_14374d1f0)
                                    {
                                        DAT_145a5916c = DAT_14374d1d8;
                                    }
                                }
                                pcurrentResponse_f = pResp;
                            }
                        }
                        else
                        {
                            pcurrentResponse_f = 0;
                        }
                    }
                }
            }

            if (bChangedSpeakerAndListener)
            {
                if (pCamera)
                    pCamera->FreeCamera();
                pCamera = 0;
                fCameraTimer = 0.0f;
                fCameraMinTimer = 0.0f;
                pCameraPath = 0;
                pCameraList = 0;
                bNeedNewCamera = true;
                if (DAT_14374d370)
                    bPlayOpening = false;
                bChangedSpeakerAndListener = false;
            }
            else if (eDialogueCameraAction != eDialogueNewCameraAction)
            {
                if (eDialogueNewCameraAction < eDialogueCameraAction)
                {
                    if (pCamera)
                        pCamera->FreeCamera();
                    pCamera = 0;
                    fCameraTimer = 0.0f;
                    fCameraMinTimer = 0.0f;
                }
                bNeedNewCamera = true;
                if (DAT_14374d370)
                    bPlayOpening = false;
                fCameraTimer = 0.0f;
            }
            else if (fCameraTimer == 0.0f)
            {
                Actor* pSpeaker = spDialogueSpeaker ? GetAsActor(spDialogueSpeaker) : 0;
                if (!pSpeaker || bPlayOpening || DAT_14374d1c0 < pSpeaker->fVoiceTimer)
                {
                    if ((eDialogueCameraAction == 0 && bPlayOpening) ||
                        static_cast<unsigned int>(eDialogueCameraAction) > 0)
                    {
                        bNeedNewCamera = true;
                    }
                }
            }

            if (bNeedNewCamera && bPlayingEventCam)
            {
                SetCameraTarget(spDialogueEventCamTargetRef);
                bPlayingEventCam = false;
                spDialogueEventCamRef = 0;
                spDialogueEventCamTargetRef = 0;
            }
        }
    }

    if (!spDialogueEventCamRef && (!pCameraList || bNeedNewCamera))
    {
        if (spDialogueListener != spDialogueSpeaker)
        {
            const NiPointer<TESObjectREFR>& rNewTarget =
                (spDialoguePrimary == spDialogueSpeaker) ? spDialogueListener : spDialogueSpeaker;
            if (rNewTarget != spDialogueTarget)
                spDialogueTarget = NiPointer<TESObjectREFR>(rNewTarget);
        }

        if (spDialogueSpeaker && spDialogueTarget &&
            (pPlayer_f != spDialogueSpeaker || pPlayer_f != spDialogueTarget) &&
            !Actor_IsInSittingSleepingState(pPlayer_f, true))
        {
            unsigned int hSpeaker;
            BGSSynchronizedAnimationManager* pSyncMgr1 = DAT_1459d7608;
            if (!BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(pSyncMgr1, TESObjectREFR_GetHandle(spDialogueSpeaker, &hSpeaker)))
            {
                unsigned int hTarget;
                BGSSynchronizedAnimationManager* pSyncMgr2 = DAT_1459d7608;
                if (!BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(pSyncMgr2, TESObjectREFR_GetHandle(spDialogueTarget, &hTarget)))
                {
                    bool bPlayerIsSpeaker = true;
                    if (pPlayer_f != spDialogueSpeaker)
                        bPlayerIsSpeaker = false;

                    NiPoint3 playerLoc = Actor_GetLocationOnActor(pPlayer_f);
                    TESObjectREFR* pOther = bPlayerIsSpeaker
                        ? static_cast<TESObjectREFR*>(spDialogueTarget)
                        : static_cast<TESObjectREFR*>(spDialogueSpeaker);
                    playerLoc.y -= pOther->data.Location.y; // Q14: y-first subtraction order matches xmm0/xmm1 allocation
                    playerLoc.x -= pOther->data.Location.x;
                    playerLoc.z -= pOther->data.Location.z;
                    NiPoint3 deltaPos = playerLoc;

                    if (deltaPos.SqrXYLength() <= DAT_14374d2f8 * DAT_14374d2f8)
                    {
                        PlayerCharacter* pPlayer2 = pPlayer_f;
                        NiPoint3 pos = pPlayer2->data.Location;
                        deltaPos.z = 0.0f;
                        float px = pos.x, py = pos.y, pz = pos.z; // Q14: preserve scalar z across UnitizeGetLength for addss xmm8, xmm1
                        pz += pPlayer_f->fEyeHeight;
                        pos.z = pz;
                        float fDist = DAT_14374d310 - deltaPos.UnitizeGetLength();
                        NiPoint3 d = deltaPos * fDist;
                        pz += d.z;
                        NiPoint3 newPos(d.x + px, d.y + py, pz);
                        NiPoint3 collisionPoint(d.x + px, d.y + py, pz);
                        Actor* pCollidedActor = 0;
                        TESObjectCELL* pCell = pPlayer2->pParentCell;
                        if (pCell)
                        {
                            bhkWorld* pWorld = pCell->GetbhkWorld();
                            if (pWorld)
                            {
                                bhkCharacterController* pCharCtrl = Actor_GetCharController(pPlayer_f);
                                bool bHit = CameraCaster::Pick(pWorld, pos, collisionPoint, pCollidedActor, 5.0f);
                                newPos.z -= pPlayer_f->fEyeHeight;
                                collisionPoint.z -= pPlayer_f->fEyeHeight;

                                if ((!bHit || newPos == collisionPoint) && pCharCtrl)
                                {
                                    bhkCharacterController::CheckGoodType checkGoodType;
                                    checkGoodType.bCheckDangerous = false;
                                    if (!pCharCtrl->CheckGoodPos(newPos, checkGoodType, false))
                                    {
                                        bHit = true;
                                        collisionPoint = NiPoint3::ZERO;
                                    }
                                }

                                if (bHit && newPos != collisionPoint)
                                {
                                    if (DAT_14374d328)
                                    {
                                        NiPointer<Actor> spPlayer;
                                        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hPlayer, spPlayer);
                                        VATSUtils::ApplyPathStraightLine(
                                            spPlayer,
                                            bPlayerIsSpeaker ? spDialogueTarget : spDialogueSpeaker,
                                            DAT_14374d340);
                                        pPlayer_f->StartDialogueRotation(
                                            bPlayerIsSpeaker ? spDialogueTarget : spDialogueSpeaker,
                                            true);
                                    }
                                }
                                else
                                {
                                    Player_SetPosition(pPlayer_f, newPos, true);
                                    Actor_SetHeading(pPlayer_f, bPlayerIsSpeaker ? spDialogueTarget : spDialogueSpeaker);
                                }

                                if (newPos == collisionPoint || DAT_14374d328)
                                {
                                    Actor_SettleActorAtLocation(pPlayer_f);
                                    Player_Update3DPosition(pPlayer_f, true);
                                    PlayerStartingPos = Actor_GetLocationOnActor(pPlayer_f);
                                }
                            }
                        }
                    }
                }
            }
        }

        if (pCameraList || FindNewCameraList())
        {
            bChangedSpeakerAndListener = false;
            bool bGotCamera;
            if (bNeedNewCamera)
            {
                if (eDialogueNewCameraAction == 0)
                {
                    bGotCamera = UseNextCamera();
                }
                else
                {
                    if (!pCamera)
                    {
                        pCamera = 0;
                        fCameraTimer = 0.0f;
                        fCameraMinTimer = 0.0f;
                        UseNextCamera();
                    }

                    if (eDialogueCameraAction != eDialogueNewCameraAction)
                    {
                        bGotCamera = true;
                    }
                    else
                    {
                        bGotCamera = UseNextCamera();
                        if (!bGotCamera)
                        {
                            if (pCamera)
                                pCamera->FreeCamera();
                            pCamera = 0;
                            fCameraTimer = 0.0f;
                            fCameraMinTimer = 0.0f;
                            bGotCamera = UseNextCamera();
                        }
                    }

                    while (bGotCamera && (!pCamera || pCamera->Data.eCameraAction != eDialogueNewCameraAction))
                        bGotCamera = UseNextCamera();
                }
            }
            else
            {
                bGotCamera = UseNextCamera();
                fCameraMinTimer = pCamera ? pCamera->Data.fMinTime : 0.0f;
                while (bGotCamera && (!pCamera || pCamera->Data.eCameraAction != eDialogueNewCameraAction))
                    bGotCamera = UseNextCamera();

                if (bPlayOpening)
                {
                    uiShootActionsAvailable = 0;
                    for (BSSimpleList<BGSCameraShot*>* pNode = pCameraList; pNode; pNode = pNode->m_pkNext)
                    {
                        if (!pNode->m_pkNext && !pNode->m_item)
                            break;
                        if (pNode->m_item->Data.eCameraAction == BGSCameraShot::CA_SHOOT)
                            ++uiShootActionsAvailable;
                    }
                }
            }

            if (bGotCamera)
                eDialogueCameraAction = eDialogueNewCameraAction;
        }
    }

    if (pCamera)
    {
        if (!pCamera->IsInitialized())
        {
            FreeRotation = NiPoint2_ZERO;
            DAT_145a5916c = DAT_14374d1d8;
            if (eDialogueCameraAction == pCamera->Data.eCameraAction ||
                pCamera->Data.eCameraAction == BGSCameraShot::CA_ZOOM ||
                (spDialogueEventCamRef && spDialogueEventCamTargetRef))
            {
                if (spDialogueEventCamRef && spDialogueEventCamTargetRef)
                {
                    fCameraTimer = pCamera->Data.fMaxTime;
                    fCameraMinTimer = pCamera->Data.fMinTime;
                    pCamera->InitCamera(
                        spDialogueEventCamRef,
                        spDialogueEventCamTargetRef,
                        fPlaybackTimer,
                        BGSCameraShot::CAM_DIALOGUE,
                        DAT_14374d2c8,
                        DAT_14374d2e0);
                    spDialogueTarget = 0;
                    bPlayingEventCam = true;
                    SetCameraLocationAndTarget(pCamera, spDialogueEventCamRef, spDialogueEventCamTargetRef);
                }
                else
                {
                    fCameraTimer = pCamera->Data.fMaxTime;
                    pCamera->InitCamera(
                        spDialoguePrimary,
                        spDialogueTarget,
                        fPlaybackTimer,
                        BGSCameraShot::CAM_DIALOGUE,
                        DAT_14374d2c8,
                        DAT_14374d2e0);
                    SetCameraLocationAndTarget(pCamera, spDialoguePrimary, spDialogueTarget);
                }

                StartCameraImagespaceMod(pCamera->GetImagespaceTarget());
                if (eDialogueCameraAction == 0 &&
                    ++uiShootActionsPlayed >= uiShootActionsAvailable &&
                    DAT_14374d370)
                {
                    bPlayOpening = false;
                }
            }

            if (pCamera && !pCamera->IsInitialized())
                UseNextCamera();
            DrawWorld_InvalidatePreviousFrameCameraData();
            DrawWorld_ClearMotionBlur();
        }

        if (bPlayerControlsReenabled)
        {
            if (!DAT_1459da218->bTogglePOV && !bAnimatorMode)
            {
                static_cast<PlayerCamera&>(rCamera).UpdateTargetLooking();
                HandleLookInput(DAT_1459da218->LookInputVec);
            }

            if (pScene)
            {
                fNextSceneTimer = 0.0f;
            }
            else if (spDialogueSpeaker && spDialogueSpeaker != TESObjectREFR_pPlayerRefr)
            {
                if (fNextSceneTimer == 0.0f)
                    fNextSceneTimer = DAT_14374d1a8 + fPlaybackTimer;
                else
                    bStopCamera = fNextSceneTimer < fPlaybackTimer;
            }
        }
        else
        {
            if (Actor_QMovementControllerNPC(pPlayer_f).pPtr &&
                Actor_QMovementControllerNPC(pPlayer_f).pPtr->MotionDriven.GetMotionDriven() &&
                DAT_14374d280 < fPlaybackTimer)
            {
                Actor_ClearPath(pPlayer_f);
                *reinterpret_cast<unsigned int*>(pPlayer_f->m_uFlags) &= ~0x400000u;
                Actor_QMovementControllerNPC(pPlayer_f).pPtr->SetControlsDriven();
                bPlayerControlsReenabled = true;
            }
        }

        if (!bStopCamera && pCamera && pCamera->IsInitialized() && (pCamera->Data.iFlags & 1) != 0)
        {
            pCamera->Update(fPlaybackTimer, NiPoint3_INFINITY_POINT3);
        }
    }

    bool bEndDialogue = bStopCamera;
    if (pScene)
    {
        if (!pScene->QAllowDialogueCamera())
            bEndDialogue = true;
    }

    if (bEndDialogue)
        pPlayer_f->StopDialogueCamera(false, false);
    else
        UpdateCamera();

    if (DAT_145a59168 != 0.0f)
    {
        DAT_145a59168 -= fDelta;
        if (DAT_145a59168 > DAT_14374d388)
            DAT_145a59168 = DAT_14374d388;
        else if (DAT_145a59168 < 0.0f)
            DAT_145a59168 = 0.0f;
        float fBlend = 1.0f - (DAT_145a59168 / DAT_14374d388);
        FreeRotation.x = LerpFloat(FreeRotation.x, 0.0f, fBlend);
        FreeRotation.y = LerpFloat(FreeRotation.y, 0.0f, fBlend);
    }
}
