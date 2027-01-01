#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/audio/tesaudio.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/holotapemenu.local.h"
#include "scaleform/gfx/gfx_player.h"

namespace TESAudio { void DisableCategoryDucking(CategoryDuckingType); }
namespace HUDMode { const HUDModeType &QHolotape(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }
namespace InterfaceStrings { const BSFixedString &QPipboyHolotapeMenu(); }
namespace InterfaceStrings { const BSFixedString &QTerminalHolotapeMenu(); }
namespace UIUtils { void PlayMenuSound(const char *); }
namespace TerminalMenuUtils { void StopHolotapeMovie(Scaleform::GFx::Movie &); }

HolotapeDataManager::~HolotapeDataManager() {}

void HolotapeMenu::ShowHolotapeInPipboy(const BSFixedString &astrHolotapePath) {
    strHolotapePath = astrHolotapePath;
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyHolotapeMenu(), UIMT_SHOW);
}

void HolotapeMenu::ShowHolotapeInTerminal(const BSFixedString &astrHolotapePath) {
    strHolotapePath = astrHolotapePath;
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalHolotapeMenu(), UIMT_SHOW);
}

PipboyHolotapeMenu::~PipboyHolotapeMenu() {
    TESAudio::DisableCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
    SendHUDMessage::PopHudMode(HUDMode::QHolotape());
}

void PipboyHolotapeMenu::ProcessCancel() {
    if (!bWasPipboyActive)
        BSUIMessageData::SendUIBoolMessage(InterfaceStrings::QPipboyMenu(), UIMT_SHOW, true);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyHolotapeMenu(), UIMT_HIDE);
}

TerminalHolotapeMenu::~TerminalHolotapeMenu() {
    TESAudio::DisableCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
}

void TerminalHolotapeMenu::ProcessCancel() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTerminalHolotapeMenu(), UIMT_HIDE);
    UIUtils::PlayMenuSound("UITerminalHolotapeProgramQuit");
    TerminalMenuUtils::StopHolotapeMovie(*pUIMovie);
}
