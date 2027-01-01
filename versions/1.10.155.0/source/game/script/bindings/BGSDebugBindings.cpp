#include "bscore/bsautolock.h"
#include "bscore/bscoremessage.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bslog.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/misc/main.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsdebugbindings.local.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Script\\Bindings\\BGSDebugBindings.cpp"
static BSLog *pAliasDumpLog = 0;
static BSSpinLock kAliasDumpLogLock;
namespace BGSVersion { const char *GetConfigName(); }
namespace BGSVersion { const char *GetTargetFileName(); }
namespace BGSVersion { const char *GetVersionNumber(); }
namespace SendHUDMessage { void ShowHUDMessage(const char *, const char *, bool, bool); }
extern Main *appMain;

SettingT<INISettingCollection> bVMEnableTrace("bEnableTrace:Papyrus", false);

namespace GameScript { namespace {

LatentPlayerMover::LatentPlayerMover() : uiStackID(0), bMoving(false) {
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

void st_Debug_EnableCollisions(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, bool arg1) {
    TES::SetCollisionDisableFlag(!arg1);
    tes->SetCollisionState(TES::QCollisionDisableFlag());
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

void st_Debug_StopScriptProfiling(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1) {
    GameScript::Profiler *pprofiler = GameVM::QInstance().GetProfiler();
    if (pprofiler)
        pprofiler->UnregisterScriptForProfile(arg1);
    else
        apVM->PostErrorToLogger("Script profiling is disabled - profiling request ignored", auiStackID, BSScript::ErrorLogger::ERR_WARNING);
}

}}  // namespace GameScript

namespace GameScript {

void CreateRefIndicator(TESObjectREFR *apRef) {}

void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine> &) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 884);
    BSAutoLock<BSSpinLock> klock(kAliasDumpLogLock);
    delete pAliasDumpLog;
}

}  // namespace GameScript
