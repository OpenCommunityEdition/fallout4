#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/genericmenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_string.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptcompiler.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\GenericMenu.cpp"
namespace InterfaceStrings { const BSFixedString &QGenericMenu(); }
extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QPipboyOpeningSequenceMenu(); }
namespace HUDMode { const HUDModeType &QPipboy(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }

BSFixedString GenericMenu::strPath;
BSFixedString GenericMenu::strAnim;
BSFixedString GenericMenu::strAnimClose;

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

void GenericMenu::Call(const Scaleform::GFx::FunctionHandler::Params &params) {
    switch (static_cast<int>(reinterpret_cast<unsigned __int64>(params.pUserData))) {
    case 0:
        HideGenericMenu();
        break;
    case 1:
        ExecuteCommand(params.pArgs->ToString().ToCStr());
        break;
    case 3:
        if (params.ArgCount == 1 && params.pArgs->IsString())
            UIUtils::PlayMenuSound(params.pArgs->GetString());
        break;
    }
}

void GenericMenu::PreDisplay() {
    if (bRendersOnGeometry && !bInitGeometry)
        bInitGeometry = true;
}

void GenericMenu::ExecuteCommand(const char *apCommand) {
    Script command;
    command.SetTemporary();
    command.SetText(apCommand);
    TESQuest *rax = pScopeQuest;
    TESObjectREFR *r = spPickRef;
    ScriptCompiler *rdx = pCompiler;
    command.SetParentQuest(rax);
    command.CompileAndRun(rdx, SYSTEM_WINDOW_COMPILER, r);
}

void GenericMenu::HideGenericMenu() {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 200);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QGenericMenu(), UIMT_HIDE);
    if (operator!=(strAnimClose, BSFixedString::QEmptyString()))
        pPlayer->NotifyAnimationGraph(strAnimClose);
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
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 276);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyOpeningSequenceMenu(), UIMT_HIDE);
}

PipboyOpeningSequenceMenu::~PipboyOpeningSequenceMenu() {
    if (!TES::QLoadingMenuOpen())
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QPipboyMenu(), UIMT_SHOW);
}
