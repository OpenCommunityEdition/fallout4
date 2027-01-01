#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxDisplayObject;
class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class ButtonBarMenuUpdateEvent;
class ButtonHintBar;
class ButtonHintData;
class ButtonHintDataVector;
class ButtonHintDataWithClone;
class InputEvent;
class SaveLoadMessageStringEvent;
class UIMessage;
template <class T> class BSTEventSource;
namespace Scaleform { namespace GFx { class Movie; class Value; }}

class ButtonBarMenuUpdateEvent {
public:
    enum EventType {
        Set,
        Hide,
    };

    ButtonBarMenuUpdateEvent(const ButtonHintBar &arSourceButtonBar, ButtonBarMenuUpdateEvent::EventType aeEventType)
        : pSourceButtonBar(&arSourceButtonBar), eEventType(aeEventType) {}

    const ButtonHintBar &QSourceButtonBar() const { return *pSourceButtonBar; }
    ButtonBarMenuUpdateEvent::EventType QEventType() const { return eEventType; }
private:
    const ButtonHintBar *pSourceButtonBar;
    ButtonBarMenuUpdateEvent::EventType eEventType;
};

class ButtonHintData : public BSGFxObject {
protected:
    void ReadValues();
public:
    ButtonHintData(const ButtonHintData &arValue);
    ButtonHintData(const Scaleform::GFx::Value &arValue);
    void ImportValues(const ButtonHintData &arRHS);
    void SetButtonText(const BSFixedStringCS &arButtonText);
    void SetButtonDisabled(bool abDisabled);
    void SetSecondaryButtonDisabled(bool abDisabled);
    void SetButtonVisible(bool abVisible);
    void SetButtonFlashing(bool abFlashing);
    void SetButtonIcons(const BSFixedStringCS &arPCKey, const BSFixedStringCS &arPSNButton, const BSFixedStringCS &arXenonButton);
    ButtonHintData &operator=(const ButtonHintData &);
protected:
    BSFixedStringCS PCKey;
    BSFixedStringCS ButtonText;
    BSFixedStringCS XenonButton;
    BSFixedStringCS PSNButton;
    BSFixedStringCS SecondaryPCKey;
    BSFixedStringCS SecondaryXenonButton;
    BSFixedStringCS SecondaryPSNButton;
    unsigned int Justification;
    BSFixedStringCS CallbackFunction;
    BSFixedStringCS SecondaryCallbackFunction;
    BSFixedStringCS DynamicMovieClipName;
    bool HasSecondaryButton;
    bool bButtonDisabled;
    bool bSecondaryButtonDisabled;
    bool bButtonVisible;
    bool bButtonFlashing;
};

class ButtonHintDataWithClone : public ButtonHintData {
    ButtonHintDataWithClone(const ButtonHintDataWithClone &);
public:
    ButtonHintDataWithClone(const Scaleform::GFx::Value &arValue, Scaleform::GFx::Movie &arParentMovie);
    const ButtonHintData &GetClonedButton() const { return ClonedButton; }
private:
    void onAnnounceDataChange(const Scaleform::GFx::FunctionHandler::Params &);
    void onTextClick(const Scaleform::GFx::FunctionHandler::Params &);
    Scaleform::GFx::Value CreateClone(Scaleform::GFx::Movie &arParentMovie);
    ButtonHintDataWithClone &operator=(const ButtonHintDataWithClone &);
    ButtonHintData ClonedButton;
};

class ButtonHintDataVector : public BSGFxObject {
public:
    ButtonHintDataVector(Scaleform::GFx::Movie &arParentMovie);
    void SetSourceButtons(const Scaleform::GFx::Value &arSourceButtons);
    void ClearSourceButtons();
    void onButtonHintDataDirtyEvent();
    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone> >, BSTArrayHeapAllocator> LocalButtonA;
};

class ButtonBarMenu : public GameMenuBase, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu(const UIMessage &);
    virtual ~ButtonBarMenu();
    void SetButtonHintData(const ButtonHintBar &arSourceButtonBar);
    void HideButtons(const ButtonHintBar &arSourceButtonBar);
private:
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual BSEventNotifyControl ProcessEvent(const ButtonBarMenuUpdateEvent &, BSTEventSource<ButtonBarMenuUpdateEvent> *);
    void SetColor();
    std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector> > spButtonHintDataVector;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > spMessageHolder_mc;
    std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject> > spMessage_tf;
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;
    bool QueueCollectGarbage;
};
