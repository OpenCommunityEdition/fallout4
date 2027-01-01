#include "bscore/bscoremessage.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bslog.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/misc/main.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsdebugbindings.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BGSVersion { const char *GetConfigName(); }
namespace BGSVersion { const char *GetTargetFileName(); }
namespace BGSVersion { const char *GetVersionNumber(); }
namespace SendHUDMessage { void ShowHUDMessage(const char *, const char *, bool, bool); }
extern Main *appMain;

SettingT<INISettingCollection> bVMEnableTrace("bEnableTrace:Papyrus", false);

namespace GameScript { namespace {

LatentPlayerMover::LatentPlayerMover() {
    pVM = 0;
    uiStackID = 0;
    bMoving = false;
    BSPrecisionTimer::Initialize();
}

LatentPlayerMover::~LatentPlayerMover() {}

void st_Debug_CloseUserLog(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                           const BSFixedString &arFixedString) {
    GameVM::QInstance().CloseUserLog(arFixedString);
}

AliasDumpFunctor::AliasDumpFunctor(const TESQuest &arkParent, BSLog &arkLog) : rkParent(arkParent), rkLog(arkLog) {}

void st_Debug_EnableAI(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue) {
    ProcessLists::QInstance().EnableAI(abValue);
}

void st_Debug_EnableMenus(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue) {
    UI::QInstance().SetMenuSystemVisible(abValue);
}

BSFixedString st_Debug_GetConfigName(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSFixedString(BGSVersion::GetConfigName());
}

BSFixedString st_Debug_GetPlatformName(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSFixedString(BGSVersion::GetTargetFileName());
}

BSFixedString st_Debug_GetVersionNumber(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSFixedString(BGSVersion::GetVersionNumber());
}

void st_Debug_MessageBox(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                         const BSFixedString &arFixedString) {
    const char *pString = arFixedString.QString();
    MessageMenuManager::QInstance().CreateOKMessage("DEBUG", pString, 0, WARN_SCRIPTS, false);
}

void st_Debug_Notification(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                           const BSFixedString &arFixedString) {
    if (arFixedString.QLength() != 0)
        SendHUDMessage::ShowHUDMessage(arFixedString.QString(), 0, true, true);
}

bool st_Debug_OpenUserLog(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                          const BSFixedString &arFixedString) {
    return GameVM::QInstance().OpenUserLog(arFixedString);
}

void st_Debug_QuitGame(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    appMain->QuitGame();
}

void st_Debug_SetGodMode(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue) {
    PlayerCharacter::SetGodMode(abValue);
}

}}  // namespace GameScript

namespace GameScript {

void CreateRefIndicator(TESObjectREFR *apRef) {}

}  // namespace GameScript
