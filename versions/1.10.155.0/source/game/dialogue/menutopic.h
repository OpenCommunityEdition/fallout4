#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/character/bgsscenedefs.h"
#include "shared/tesforms/character/testopicdef.h"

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

class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    MenuTopicManager();
    virtual ~MenuTopicManager();
    void SayPrevLine();
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
private:
    void ClearData();
public:
    bool Initialize(TESObjectREFR * apSpeaker, bool abForceGreet, TESTopicInfo * apGreetingInfo, bool abSkipSpeakGreeting);
    bool IsCraftingMenuOpen();
    bool QCanSkip() const;
    void SetCanSkip(bool abSkip);
    void TryToSkip();
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE esubtype);
    bool QShuttingDown() const;
    void SetShuttingDown(bool);
    bool QDialogueMenuOpen() const;
    void SetDialogueMenuOpen(bool abflag);
    bool QDialogueMenuSlowDown() const;
    void SetDialogueMenuSlow(bool abflag);
    bool QDialogueMenuFOVDone() const;
    void SetDialogueMenuFOVDone(bool abflag);
    void ResetLookTimer();
    float QLookTimer() const;
    bool StopRotation();
    float QOutofDialogueMenuTimer() const;
    void SetOutofDialogueMenuTimer(float afTime);
    float QRestartMenuOnFocus() const;
    void SetRestartMenuOnFocus(float afTime);
    void UpdateOutofDialogueMenuTimer();
    void UpdateRestartMenuOnFocus();
    void StartCamera();
    void StopCamera();
    bool QShutMenu() const;
    void SetShutMenu(bool abFlag);
    TESObjectREFR * GetActorIsInDialogue();
    void SetDialogueHelpButton(bool abValue);
    bool GetAcceptDialogueInput() const;
    void SetAcceptDialogueInput(bool abValue);
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType);
    void UpdateSpeaker();
    void SetSpeaker(TESObjectREFR * apRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QSpeaker() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastSpeaker() const;
    void SetLastSpeaker(Actor * apActor);
    bool GetSpeakerAsActor(Actor *& arpActor);
    void SpeakerShutMenu(TESObjectREFR * apRef, BGSScene * apCurrentScene, bool abShutMenu);
    void ComputeCenterPoint();
    NiPoint3 QCenterPoint();
    unsigned int QNumberOfRefsInScene();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void SetLeaveOpen(bool abOpen);
    bool QLeaveOpen();
    void ResetInputLayer();
    bool QReady3rdPersonCamera();
    void SetReady3rdPersonCamera(bool abReady);
    bool QSpeechChallengeAlwaysSucceed() const;
    void SetSpeechChallengeAlwaysSucceed(bool abSucceed);
    bool QSpeechChallengeAlwaysFail() const;
    void SetSpeechChallengeAlwaysFail(bool abSucceed);
    void SetForceCameraRotation(bool abFlag);
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;  // 0x14
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastSpeaker;  // 0x18
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pInputLayer;  // 0x20
    float fReLookTimer;  // 0x28
    float fNotInMenuTimer;  // 0x2c
    float fRestartMenuOnFocus;  // 0x30
    float fMenuStart;  // 0x34
    float fButtonShowTimer;  // 0x38
    NiPoint3 CenterPoint;  // 0x3c
    unsigned int uiNumRefsInScene;  // 0x48
    bool bMenuOpen;  // 0x4c
    bool bShutMenu;  // 0x4d
    bool bCanSkip;  // 0x4e
    bool bShuttingDown;  // 0x4f
    bool bMenuSlow;  // 0x50
    bool bDoneFOV;  // 0x51
    bool bLeaveMenuOpen;  // 0x52
    bool bShowhelpbutton;  // 0x53
    bool bNeedEnterDialogueAction;  // 0x54
    bool bAllowInput;  // 0x55
    bool b3rdPersonCameraReady;  // 0x56
    bool bSpeechChallengeAlwaysSucceed;  // 0x57
    bool bSpeechChallengeAlwaysFail;  // 0x58
    bool overSceneActor;  // 0x59
    bool bForceCameraRotationonStart;  // 0x5a
};
