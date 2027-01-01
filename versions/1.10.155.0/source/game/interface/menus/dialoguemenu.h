#pragma once
#include <memory>
#include "bscore/bstvalueevent.h"
#include "bsdevices/usereventdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxShaderFXTarget;
class BSInputEnableLayer;
class ButtonEvent;
class CursorMoveEvent;
class HUDPerkVaultBoySwfDisplayEvent;
class InputEvent;
class ShowingDialogueSpeechChallengeAnim;
class UIMessage;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class DialogueMenu : public GameMenuBase {
public:
    DialogueMenu(const UIMessage &);
    virtual ~DialogueMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const CursorMoveEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
protected:
    void SetIsLookingAtSpeaker(bool aIsLookingAtPlayer);
    void SetButtonText();
    void OnButtonPress(unsigned char);
    void SetClipColorByDifficulty(BSGFxShaderFXTarget &arClip, unsigned char aDifficulty, bool aAlreadySaid);
    void UpdateInputContext();
    void OnSpeechChallengeAnimComplete();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    static const unsigned char NumButtonsSC;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > DialogueButtonObjs[4];
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > SpeechChallengeAnimObj;
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;
    UserEvents::INPUT_CONTEXT_ID CurrentContext;
    bool IsLookingAtPlayer;
    bool AreButtonsShown;
};
