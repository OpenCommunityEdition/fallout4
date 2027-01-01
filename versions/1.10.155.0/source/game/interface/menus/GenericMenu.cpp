#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/genericmenu.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"

namespace InterfaceStrings { const BSFixedString &QGenericMenu(); }
extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QPipboyOpeningSequenceMenu(); }
namespace HUDMode { const HUDModeType &QPipboy(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }

GenericMenu::~GenericMenu() {
    if (!bSkipPipboyDefaultClose_S)
        SendHUDMessage::PopHudMode(HUDMode::QPipboy());
    ScriptCompiler *pCompiler2 = pCompiler;
    delete pCompiler2;
}

void GenericMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("HideMenu", 0);
    MapCodeMethodToASFunction("ExecuteCommand", 1);
    MapCodeMethodToASFunction("PlaySound", 3);
}

void GenericMenu::PreDisplay() {
    if (bRendersOnGeometry && !bInitGeometry)
        bInitGeometry = true;
}

void GenericMenu::ShowGenericMenu(const char *apFileName, const char *apAnimName) {
    ShowGenericMenu(apFileName, apAnimName, "", 1, 0, 0, 0, false, false);
}

void GenericMenu::ShowPipboyPlugin() {
    ShowGenericMenu("remoteaccess", 0, 0, 1, 0, 0, 0, true, false);
    uiOverrideFlags = 0x1300;
}

void GenericMenu::ShowPipboyBootSequence(const BSFixedString &astrAnimName) {
    ShowGenericMenu("pipboybootsequence", astrAnimName.QString(), "", 1, 0, 0, "PipboyOpeningSequenceMenu", true, true);
}

void GenericMenu::ProcessConsoleLog() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QGenericMenu(), UIMT_UPDATE);
}

void PipboyOpeningSequenceMenu::HideGenericMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyOpeningSequenceMenu(), UIMT_HIDE);
}

PipboyOpeningSequenceMenu::~PipboyOpeningSequenceMenu() {
    if (!TES::QLoadingMenuOpen())
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyMenu(), UIMT_SHOW);
}
