#pragma once
#include "game/ai/camera/thirdpersonstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/handlemanager.h"

class Actor;
class BGSCameraPath;
class BGSCameraShot;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class ButtonEvent;
class ImageSpaceModifierInstanceForm;
class InputEvent;
class MouseMoveEvent;
class NiAVObject;
class NiNode;
class NiQuaternion;
class TESCamera;
class TESCameraState;
class TESObjectREFR;
class ThumbstickEvent;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSPointerHandleSmartPointer;
template <class T> class BSSimpleList;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class DialogueCameraState : public ThirdPersonState {
public:
    DialogueCameraState(TESCamera & arCamera, unsigned int auiID);
    virtual ~DialogueCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    int QCameraAction() const { return eDialogueCameraAction; }
    BGSCameraPath * QCameraPath() const { return pCameraPath; }
    virtual void GetRotation(NiQuaternion & arRotation) const;
    virtual void GetTranslation(NiPoint3 & arTranslation) const;
    void SetCameraRotation(float afXRot, float afYRot, float afZRot);
    void SetCameraTranslation(const NiPoint3 & arTranslation);
    void SetCameraTarget(const NiPointer<TESObjectREFR> & arpTarget);
    void SetPlayOpening(bool abPlayOpening);
    void SetEnteredFrom1stP(bool abEnteredFrom1stP);
    void SetAllow1stP(bool abAllow1stP);
    BSSimpleList<BGSCameraShot *> * GetCameraList() const { return pCameraList; }
    BGSCameraShot * GetCurrentCamera() const { return pCamera; }
    float GetCurrentCameraTimer() const { return fCameraTimer; }
    float GetCurrentCameraMinTimer() const { return fCameraMinTimer; }
    float GetCurrentPlaybackTimer() const { return fPlaybackTimer; }
    float GetNextSceneTimer() const { return fNextSceneTimer; }
    const NiPointer<Actor> & QAttacker() const;
    const NiPointer<TESObjectREFR> & QTarget() const { return spDialogueTarget; }
    const NiPointer<TESObjectREFR> & QSpeaker() const { return spDialogueSpeaker; }
    const NiPointer<TESObjectREFR> & QListener() const { return spDialogueListener; }
    const NiPointer<TESObjectREFR> & QPrimary() const { return spDialoguePrimary; }
    const NiPointer<TESObjectREFR> & QEventCamRef() const { return spDialogueEventCamRef; }
    const NiPointer<TESObjectREFR> & QEventCamTargetRef() const { return spDialogueEventCamTargetRef; }
    bool QEnteredFrom1stP() const { return bEnteredFrom1stP; }
    bool QAllow1stP() const { return bAllow1stP; }
    void PlayEventCamera(BGSCameraShot * apCameraList, TESObjectREFR * apLocationRef, TESObjectREFR * apTargetRef);
    void PlayEventCamera(BSSimpleList<BGSCameraShot *> * apCameraList, TESObjectREFR * apLocationRef, TESObjectREFR * apTargetRef);
    bool QPlayingEventCam() const;
    void CheckClearData();
    void ForceBackToLastSpeaker(unsigned int aiFormID);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void SetCameraLocationAndTarget(BGSCameraShot * apCamera, TESObjectREFR * apLocationRef, TESObjectREFR * apTargetRef);
    bool UseNextCamera();
    bool FindNewCameraList();
    void UpdateCamera();
    void ClearCurrentCamera(bool abAlsoClearPath);
    void ClearData();
    void StartCameraImagespaceMod(NiAVObject * apTarget);
    void UpdateNumCameraShootActions();
    void SetSpeaker(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & arpSpeaker);
    void SetListener(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & arpListener);
    void SetPrimary(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > & arpPrimary);
    void ClearSpeaker();
    void ClearListener();
    void ClearPrimary();
    void UpdatePlayerInput();
    void UpdateActorsAndAction(BGSScene * apScene);
    float fCameraTimer;  // 0x138
    float fCameraMinTimer;  // 0x13c
    BSSimpleList<BGSCameraShot *> * pCameraList;  // 0x140
    BGSCameraShot * pCamera;  // 0x148
    BGSCameraShot * pLastCameraA[4];  // 0x150
    ImageSpaceModifierInstanceForm * pImagespaceMod;  // 0x170
    NiPointer<Actor> spDialoguePlayer;  // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;  // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;  // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;  // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;  // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;  // 0x1a0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;  // 0x1a8
    NiPointer<NiNode> spDialogueMidLookAt;  // 0x1b0
    NiPointer<NiNode> spDialogueMidGround;  // 0x1b8
    float fPlaybackTimer;  // 0x1c0
    float fNextSceneTimer;  // 0x1c4
    BGSCameraPath * pCameraPath;  // 0x1c8
    int eDialogueCameraAction;  // 0x1d0
    int eDialogueNewCameraAction;  // 0x1d4
    float fDialoguePathMaxTime;  // 0x1d8
    BGSCameraPath * pForceCameraPath;  // 0x1e0
    int eCameraZoom;  // 0x1e8
    unsigned int uiShootActionsAvailable;  // 0x1ec
    unsigned int uiShootActionsPlayed;  // 0x1f0
    NiPoint3 CamRotation;  // 0x1f4
    NiPoint3 CamTranslation;  // 0x200
    NiPoint3 PlayerStartingPos;  // 0x20c
    bool bPlayerControlsReenabled;  // 0x218
    bool bPlayOpening;  // 0x219
    bool bChangedSpeakerAndListener;  // 0x21a
    bool bEnteredFrom1stP;  // 0x21b
    bool bAllow1stP;  // 0x21c
    bool bPlayingEventCam;  // 0x21d
};
