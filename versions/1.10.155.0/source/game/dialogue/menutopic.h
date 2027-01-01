#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/character/bgsscenedefs.h"
#include "shared/tesforms/character/testopicdef.h"

extern BSTimer appTimer;

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class BSInputEnableLayer;
class MenuOpenCloseEvent;
class MenuTopicManager;
class TESObjectREFR;
class TESTopicInfo;
struct PositionPlayerEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<MenuOpenCloseEvent>,
        public BSTEventSink<PositionPlayerEvent> {
public:
    MenuTopicManager();
    virtual ~MenuTopicManager();
    void SayPrevLine();
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
private:
    void ClearData();
public:
    bool Initialize(TESObjectREFR *apSpeaker, bool abForceGreet, TESTopicInfo *apGreetingInfo, bool abSkipSpeakGreeting);
    bool IsCraftingMenuOpen();
    bool QCanSkip() const { return bCanSkip; }
    void SetCanSkip(bool abSkip);
    void TryToSkip();
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE esubtype);
    bool QShuttingDown() const { return bShuttingDown; }
    void SetShuttingDown(bool);
    bool QDialogueMenuOpen() const { return bMenuOpen; }
    void SetDialogueMenuOpen(bool abflag) { bMenuOpen = abflag; }
    bool QDialogueMenuSlowDown() const { return bMenuOpen && bMenuSlow; }
    void SetDialogueMenuSlow(bool abflag) { bMenuSlow = abflag; }
    bool QDialogueMenuFOVDone() const { return bDoneFOV; }
    void SetDialogueMenuFOVDone(bool abflag) { bDoneFOV = abflag; }
    void ResetLookTimer();
    float QLookTimer() const;
    bool StopRotation();
    float QOutofDialogueMenuTimer() const { return fNotInMenuTimer; }
    void SetOutofDialogueMenuTimer(float afTime);
    float QRestartMenuOnFocus() const { return fRestartMenuOnFocus; }
    void SetRestartMenuOnFocus(float afTime) { fRestartMenuOnFocus = afTime; }
    void UpdateOutofDialogueMenuTimer();
    void UpdateRestartMenuOnFocus() { fRestartMenuOnFocus -= appTimer.QRealTimeDeltaSeconds(); }
    void StartCamera();
    void StopCamera();
    bool QShutMenu() const { return bShutMenu; }
    void SetShutMenu(bool abFlag) { bShutMenu = abFlag; }
    TESObjectREFR *GetActorIsInDialogue();
    void SetDialogueHelpButton(bool abValue) { bShowhelpbutton = abValue; }
    bool GetAcceptDialogueInput() const { return bAllowInput; }
    void SetAcceptDialogueInput(bool abValue) { bAllowInput = abValue; }
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType);
    void UpdateSpeaker();
    void SetSpeaker(TESObjectREFR *apRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QSpeaker() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastSpeaker() const;
    void SetLastSpeaker(Actor *apActor);
    bool GetSpeakerAsActor(Actor *&arpActor);
    void SpeakerShutMenu(TESObjectREFR *apRef, BGSScene *apCurrentScene, bool abShutMenu);
    void ComputeCenterPoint();
    NiPoint3 QCenterPoint() { return CenterPoint; }
    unsigned int QNumberOfRefsInScene();
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void SetLeaveOpen(bool abOpen) { bLeaveMenuOpen = abOpen; }
    bool QLeaveOpen() { return bLeaveMenuOpen; }
    void ResetInputLayer();
    bool QReady3rdPersonCamera() { return b3rdPersonCameraReady; }
    void SetReady3rdPersonCamera(bool abReady) { b3rdPersonCameraReady = abReady; }
    bool QSpeechChallengeAlwaysSucceed() const { return bSpeechChallengeAlwaysSucceed; }

    void SetSpeechChallengeAlwaysSucceed(bool abSucceed) {
        bSpeechChallengeAlwaysSucceed = abSucceed;
        if (abSucceed)
            bSpeechChallengeAlwaysFail = false;
    }

    bool QSpeechChallengeAlwaysFail() const { return bSpeechChallengeAlwaysFail; }

    void SetSpeechChallengeAlwaysFail(bool abSucceed) {
        bSpeechChallengeAlwaysFail = abSucceed;
        if (abSucceed)
            bSpeechChallengeAlwaysSucceed = false;
    }

    void SetForceCameraRotation(bool abFlag) { bForceCameraRotationonStart = abFlag; }
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastSpeaker;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputLayer;
    float fReLookTimer;
    float fNotInMenuTimer;
    float fRestartMenuOnFocus;
    float fMenuStart;
    float fButtonShowTimer;
    NiPoint3 CenterPoint;
    unsigned int uiNumRefsInScene;
    bool bMenuOpen;
    bool bShutMenu;
    bool bCanSkip;
    bool bShuttingDown;
    bool bMenuSlow;
    bool bDoneFOV;
    bool bLeaveMenuOpen;
    bool bShowhelpbutton;
    bool bNeedEnterDialogueAction;
    bool bAllowInput;
    bool b3rdPersonCameraReady;
    bool bSpeechChallengeAlwaysSucceed;
    bool bSpeechChallengeAlwaysFail;
    bool overSceneActor;
    bool bForceCameraRotationonStart;
};
