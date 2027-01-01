#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/ui.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bindings/bgsgamebindings.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace MiscStatManager { bool QueryStat(const BSFixedString &astrID, int &val); }
namespace MiscStatManager { int ModVal(const BSFixedString &astrID, int aiVal, bool abShouldSendStatUpdateEvent); }
void ShakeCamera(float afMult, const NiPoint3 &arPos, float afDuration, float afDistanceMult);
namespace SendUIMessage { void ShowFaderMenu(bool, bool, float, bool, float, IFadeDoneCallback *, bool, unsigned int); }
namespace GamePlayFormulas { float GetRequiredExperiencePoints(unsigned int); }
extern BGSSaveLoadManager *pSaveLoadManager;
extern Main *appMain;
namespace InterfaceStrings { const BSFixedString &QPlayBinkMenu(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace SendUIMessage { void StartLoadingScreenFade(bool, float, IFadeDoneCallback *, float); }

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

void st_Game_FastTravel(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESObjectREFR *arg1) {
    if (arg1) {
        pPlayer->QueueFastTravel(arg1->GetHandle(), false);
        return;
    }
    apVM->PostErrorToLogger("Cannot fast-travel to a None object's location", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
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

void st_Game_IncrementStat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, int arg2) {
    if (operator==(arg1, BSFixedString("Game Difficulty")) || operator==(arg1, BSFixedString("Survival Denied")))
        apVM->PostErrorToLogger("Nope.", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    int iunused;
    if (!MiscStatManager::QueryStat(arg1, iunused)) {
        char smessageBuffer[256];
        BSsprintf(smessageBuffer, 256, "Misc stat \"%s\" is not a stat.", arg1.QString());
        apVM->PostErrorToLogger(smessageBuffer, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        MiscStatManager::ModVal(arg1, arg2, true);
    }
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

bool latentST_Game_PlayBink(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, const BSFixedString &arg1, bool arg2,
    bool arg3, bool arg4, bool arg5, bool arg6) {
    PlayBinkFunctor *functor;
    functor = new PlayBinkFunctor(arg1, arg2, arg3, arg4, arg5, arg6, apVM, auiStackID);
    BSTSmartPointer<GameScript::DelayFunctor> spFunctor(functor);
    return GameVM::QInstance().QueuePostRenderCall(spFunctor);
}

FadeThenMainMenuCallback::FadeThenMainMenuCallback() {}

void FadeThenMainMenuCallback::OnFadeComplete() {
    appMain->ResetGame();
}

void st_Game_QuitToMainMenu(BSScript::IVirtualMachine *apIVirtualMachine, unsigned int auiValue, void *apBuffer) {
    SendUIMessage::StartLoadingScreenFade(true, 1.0f, new FadeThenMainMenuCallback, 0.0f);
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

void st_Game_ShakeCamera(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, TESObjectREFR *arg1, float arg2, float arg3) {
    float fullIntensity = 1.0f;
    float strength = arg2;
    if (strength > 0.0f) {
        if (strength > fullIntensity)
            strength = fullIntensity;
    } else {
        strength = 0.0f;
    }
    NiPoint3 kshakePos;
    if (arg1)
        kshakePos = arg1->GetLocationOnReference();
    else
        kshakePos = pPlayer->GetLocationOnReference();
    ShakeCamera(strength, kshakePos, arg3, 1.0f);
}

void st_Game_SetSittingRotation(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *, float arg1) {
    PlayerCamera::QInstance().SetSittingRotation(DEG_TO_RAD * arg1);
}

const ActorValueInfo *st_Game_GetAggressionAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QAGGRESSION();
}

const ActorValueInfo *st_Game_GetConfidenceAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QCONFIDENCE();
}

const ActorValueInfo *st_Game_GetSuspiciousAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QSUSPICIOUS();
}

const ActorValueInfo *st_Game_GetHealthAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QHEALTH();
}

const ActorValueInfo *st_Game_GetStrengthAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QSTRENGTH();
}

const ActorValueInfo *st_Game_GetPerceptionAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QPERCEPTION();
}

const ActorValueInfo *st_Game_GetEnduranceAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QENDURANCE();
}

const ActorValueInfo *st_Game_GetCharismaAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QCHARISMA();
}

const ActorValueInfo *st_Game_GetIntelligenceAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QINTELLIGENCE();
}

const ActorValueInfo *st_Game_GetAgilityAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QAGILITY();
}

const ActorValueInfo *st_Game_GetLuckAV(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, void *) {
    return &ActorValue::QLUCK();
}

}}  // namespace GameScript
