#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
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
    ButtonBarMenuUpdateEvent(const ButtonHintBar & arSourceButtonBar, ButtonBarMenuUpdateEvent::EventType aeEventType);
    const ButtonHintBar & QSourceButtonBar() const;
    ButtonBarMenuUpdateEvent::EventType QEventType() const;
private:
    const ButtonHintBar * pSourceButtonBar;  // 0x0
    ButtonBarMenuUpdateEvent::EventType eEventType;  // 0x8
};

class ButtonHintData : public BSGFxObject {
protected:
    void ReadValues();
public:
    ButtonHintData(const ButtonHintData & arValue);
    ButtonHintData(const Scaleform::GFx::Value & arValue);
    void ImportValues(const ButtonHintData & arRHS);
    void SetButtonText(const BSFixedStringCS & arButtonText);
    void SetButtonDisabled(bool abDisabled);
    void SetSecondaryButtonDisabled(bool abDisabled);
    void SetButtonVisible(bool abVisible);
    void SetButtonFlashing(bool abFlashing);
    void SetButtonIcons(const BSFixedStringCS & arPCKey, const BSFixedStringCS & arPSNButton, const BSFixedStringCS & arXenonButton);
    ButtonHintData & operator=(const ButtonHintData &);
protected:
    BSFixedStringCS PCKey;  // 0x38
    BSFixedStringCS ButtonText;  // 0x40
    BSFixedStringCS XenonButton;  // 0x48
    BSFixedStringCS PSNButton;  // 0x50
    BSFixedStringCS SecondaryPCKey;  // 0x58
    BSFixedStringCS SecondaryXenonButton;  // 0x60
    BSFixedStringCS SecondaryPSNButton;  // 0x68
    unsigned int Justification;  // 0x70
    BSFixedStringCS CallbackFunction;  // 0x78
    BSFixedStringCS SecondaryCallbackFunction;  // 0x80
    BSFixedStringCS DynamicMovieClipName;  // 0x88
    bool HasSecondaryButton;  // 0x90
    bool bButtonDisabled;  // 0x91
    bool bSecondaryButtonDisabled;  // 0x92
    bool bButtonVisible;  // 0x93
    bool bButtonFlashing;  // 0x94
};

class ButtonHintDataWithClone : public ButtonHintData {
    ButtonHintDataWithClone(const ButtonHintDataWithClone &);
public:
    ButtonHintDataWithClone(const Scaleform::GFx::Value & arValue, Scaleform::GFx::Movie & arParentMovie);
    const ButtonHintData & GetClonedButton() const;
private:
    void onAnnounceDataChange(const Scaleform::GFx::FunctionHandler::Params &);
    void onTextClick(const Scaleform::GFx::FunctionHandler::Params &);
    Scaleform::GFx::Value CreateClone(Scaleform::GFx::Movie & arParentMovie);
    ButtonHintDataWithClone & operator=(const ButtonHintDataWithClone &);
    ButtonHintData ClonedButton;  // 0x98
};

class ButtonHintDataVector : public BSGFxObject {
public:
    ButtonHintDataVector(Scaleform::GFx::Movie & arParentMovie);
    void SetSourceButtons(const Scaleform::GFx::Value & arSourceButtons);
    void ClearSourceButtons();
    void onButtonHintDataDirtyEvent();
    Scaleform::GFx::Value SourceButtons;  // 0x38
    BSTArray<std::unique_ptr<ButtonHintDataWithClone, std::default_delete<ButtonHintDataWithClone> >, BSTArrayHeapAllocator> LocalButtonA;  // 0x58
};

class ButtonBarMenu : public GameMenuBase, public BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    ButtonBarMenu(const UIMessage &);
    virtual ~ButtonBarMenu();
    void SetButtonHintData(const ButtonHintBar & arSourceButtonBar);
    void HideButtons(const ButtonHintBar & arSourceButtonBar);
private:
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual BSEventNotifyControl ProcessEvent(const ButtonBarMenuUpdateEvent &, BSTEventSource<ButtonBarMenuUpdateEvent> *);
    void SetColor();
    std::unique_ptr<ButtonHintDataVector, std::default_delete<ButtonHintDataVector> > spButtonHintDataVector;  // 0xe8
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > spMessageHolder_mc;  // 0xf0
    std::unique_ptr<BSGFxDisplayObject, std::default_delete<BSGFxDisplayObject> > spMessage_tf;  // 0xf8
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;  // 0x100
    bool QueueCollectGarbage;  // 0x130
};
