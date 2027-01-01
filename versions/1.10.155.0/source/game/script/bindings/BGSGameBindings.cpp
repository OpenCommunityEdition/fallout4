#include "bsdevices/bsinputenablemanager.h"
#include "bsmenu/ui.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgsgamebindings.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace SendUIMessage { void ShowFaderMenu(bool, bool, float, bool, float, IFadeDoneCallback *, bool, unsigned int); }
namespace GamePlayFormulas { float GetRequiredExperiencePoints(unsigned int); }
extern BGSSaveLoadManager *pSaveLoadManager;
extern Main *appMain;
namespace InterfaceStrings { const BSFixedString &QPlayBinkMenu(); }
extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript { namespace {

bool PlayBinkFunctor::WantsRequeue() const {
    return UI::QInstance().GetMenuOpen(InterfaceStrings::QPlayBinkMenu());
}

bool PlayBinkFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType PlayBinkFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_PLAY_BINK;
}

void st_Game_FadeOutGame(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, bool abValue, bool abValue2,
                         float afValue, float afValue2, bool abValue3) {
    SendUIMessage::ShowFaderMenu(abValue, abValue2, afValue2, abValue3, afValue, 0, true, 0);
}

Actor *st_Game_GetPlayer(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return pPlayer;
}

unsigned int st_Game_GetXPForLevel(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer,
                                   unsigned int auiValue2) {
    if (auiValue2 != 0)
        return static_cast<unsigned int>(static_cast<__int64>(GamePlayFormulas::GetRequiredExperiencePoints(auiValue2)));
    return 0;
}

bool st_Game_IsActivateControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(2);
}

bool st_Game_IsVATSControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(16);
}

bool st_Game_IsCamSwitchControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return PlayerControls::QInstance().QAllowChangePOV();
}

bool st_Game_IsFastTravelControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(4);
}

bool st_Game_IsFavoritesControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(32);
}

bool st_Game_IsFightingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(64);
}

bool st_Game_IsJournalControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().OtherEventEnabled(1);
}

bool st_Game_IsJumpingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(1024);
}

bool st_Game_IsLookingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(2);
}

bool st_Game_IsMenuControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(256);
}

bool st_Game_IsMovementControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(1) && BSInputEnableManager::QInstance().UserEventEnabled(1024);
}

bool st_Game_IsSneakingControlsEnabled(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    return BSInputEnableManager::QInstance().UserEventEnabled(128);
}

void st_Game_PassTime(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, unsigned int auiValue2) {
    TaskQueueInterface::GetInstance()->QueuePlayerPassTime(auiValue2, false);
}

FadeThenMainMenuCallback::FadeThenMainMenuCallback() {}

void FadeThenMainMenuCallback::OnFadeComplete() {
    appMain->ResetGame();
}

void st_Game_RequestAutosave(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_AUTO_SAVE);
}

void st_Game_RequestSave(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_FORCE_SAVE);
}

void st_Game_RewardPlayerXP(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer, unsigned int auiValue2,
                            bool abValue) {
    pPlayer->RewardExperience(static_cast<float>(auiValue2), abValue, 0, 0);
}

}}  // namespace GameScript
