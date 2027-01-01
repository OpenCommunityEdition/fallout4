#pragma once
#include "game/audio/tesaudio.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"

class HolotapeMenu;
class UIMessage;

namespace nsHolotapeMenu {

enum SWF_CODE_FUNCS {
    SCF_EXECUTE_COMMAND,
    SCF_NOTIFY_SCRIPTS,
    SCF_CLOSE_HOLOTAPE,
    SCF_PLAY_SOUND,
    SCF_REGISTER_SOUND,
    SCF_PLAY_REGISTERED_SOUND,
    SCF_PAUSE_REGISTERED_SOUND,
    SCF_STOP_REGISTERED_SOUND,
    SCF_GET_TEXT_REPLACE_ID,
    SCF_GET_TEXT_REPLACE_VALUE,
    SCF_GET_HIGHSCORE,
    SCF_SET_HIGHSCORE,
    SCF_GET_SAVEDATA,
    SCF_SET_SAVEDATA,
    SCF_PLAY_ACTION_ANIM,
    SCF_PLAY_LEFT_ANIM,
    SCF_PLAY_RIGHT_ANIM,
};

class MinigameQuitCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
    HolotapeMenu *pCallingMenu;
};

}  // namespace nsHolotapeMenu

extern char g_pPipboyHolotapeMenuNameA[];

class PipboyHolotapeMenu : public HolotapeMenu {
public:
    PipboyHolotapeMenu(const UIMessage &arMessage);
    virtual ~PipboyHolotapeMenu();
    virtual void ProcessCancel();
private:
    bool bWasPipboyActive;
};

namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }
namespace TerminalMenuUtils { void PlayHolotapeMovie(Scaleform::GFx::Movie &); }

extern char g_pTerminalHolotapeMenuNameA[];

class TerminalHolotapeMenu : public HolotapeMenu {
public:

    TerminalHolotapeMenu(const UIMessage &arMessage) : HolotapeMenu(arMessage) {
        Set3DRendererName(InterfaceStrings::QTerminalMenu());
        TESAudio::ActivateCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
        TerminalMenuUtils::PlayHolotapeMovie(*pUIMovie);
    }

    virtual ~TerminalHolotapeMenu();
    virtual void ProcessCancel();
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params &arParams) const;
};
