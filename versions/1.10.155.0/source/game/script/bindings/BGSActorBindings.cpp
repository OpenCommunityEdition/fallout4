#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/menus/bartermenu.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgsactorbindings.local.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace GameScript { void LogFormError(const TESForm *, const char *, BSScript::IVirtualMachine *, unsigned int, BSScript::ErrorLogger::Severity); }
namespace ActorUtils { bool ChangeAnimArchetype(Actor &, const BGSKeyword *); }
namespace ActorUtils { bool ChangeAnimFlavor(Actor &, const BGSKeyword *); }
namespace GameScript { bool CheckDetectionLOSValid(Actor *, TESObjectREFR *, BSScript::IVirtualMachine *, unsigned int); }
namespace GameScript { bool DetectionLOSToTarget(Actor *, TESObjectREFR *, bool &); }
namespace GameScript { namespace { void KillHelper(Actor *, Actor *, bool, BSScript::IVirtualMachine *, unsigned int); } }
namespace GameScript { namespace { bool PlayIdle(Actor *, TESIdleForm *, TESObjectREFR *, BSScript::IVirtualMachine *, unsigned int); } }
namespace GameScript { namespace { bool PlayIdleAction(Actor *, BGSAction *, TESObjectREFR *, BSScript::IVirtualMachine *, unsigned int); } }
extern NiPointer<PlayerCharacter> pPlayer;

namespace GameScript { namespace {

bool AttachAshPileFunctor::IsLatent() const {
    return false;
}

DelayFunctor::FunctorType AttachAshPileFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ATTACH_ASH_PILE;
}

bool ResurrectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ResurrectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_RESURRECT;
}

void mem_Actor_AttemptAnimationSetSwitch(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->HandleDefaultAnimationsSwitch();
    apSelf->HandleItemEquip(true);
}

bool mem_Actor_ChangeAnimArchetype(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSKeyword *arg1) {
    if (arg1 && BGSKeyword::GetIndexForTypedKeyword(arg1, BGSKeyword::AnimArchetype) == 0xFFFF) {
        LogFormError(arg1, "Is not a valid anim archetype", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        return false;
    }
    return ActorUtils::ChangeAnimArchetype(*apSelf, arg1);
}

bool mem_Actor_ChangeAnimFlavor(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSKeyword *arg1) {
    if (arg1 && BGSKeyword::GetIndexForTypedKeyword(arg1, BGSKeyword::AnimFlavor) == 0xFFFF) {
        LogFormError(arg1, "Is not a valid anim flavor", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        return false;
    }
    return ActorUtils::ChangeAnimFlavor(*apSelf, arg1);
}

void mem_Actor_ClearArrested(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    AIProcess *pCurrentAIProcess = apSelf->GetCurrentAIProcess();
    if (pCurrentAIProcess && pCurrentAIProcess->GetArrested()) {
        pCurrentAIProcess->SetArrested(false);
        apSelf->EvaluatePackage(false, false);
        ProcessLists::QInstance().StopCombatandAlarmonActor(apSelf, true);
    }
}

void mem_Actor_ClearExpressionOverride(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    if (apSelf->GetCurrentAIProcess() && apSelf->GetCurrentAIProcess()->GetFaceAnimationData(*apSelf))
        apSelf->SetFaceToArchetypeExpression();
    else
        LogFormError(apSelf, "Does not have face animation data, and therefore cannot have their expression override cleared", apVM,
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_Actor_ClearExtraArrows(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->RemoveExtraArrows3D();
}

unsigned int mem_Actor_GetCombatState(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    return apSelf->GetCombatState();
}

int mem_Actor_GetHighestRelationshipRank(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    const BGSRelationship *pBestRelationship = static_cast<TESNPC *>(apSelf->GetActorBase())->GetBestRelationship();
    if (pBestRelationship)
        return BGSRelationship::iNumericValueForRelationShip[pBestRelationship->GetRelationshipLevel()];
    return 0;
}

TESNPC *mem_Actor_GetLeveledActorBase(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    if (apSelf->GetObjectReference())
        return static_cast<TESNPC *>(apSelf->GetObjectReference()->GetFormTypeAsChar() == 45 ? apSelf->GetObjectReference() : 0);
    return 0;
}

int mem_Actor_GetLowestRelationshipRank(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    const BGSRelationship *pWorstRelationship = static_cast<TESNPC *>(apSelf->GetActorBase())->GetWorstRelationship();
    if (pWorstRelationship)
        return BGSRelationship::iNumericValueForRelationShip[pWorstRelationship->GetRelationshipLevel()];
    return 0;
}

bool mem_Actor_GetPlayerControls(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    if (&*apSelf->QMovementControllerNPC())
        return apSelf->QMovementControllerNPC()->GetControlsDriven();
    return false;
}

bool mem_Actor_HasDetectionLOS(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESObjectREFR *arg1) {
    if (CheckDetectionLOSValid(apSelf, arg1, apVM, auiStackID)) {
        bool bResult = false;
        return DetectionLOSToTarget(apSelf, arg1, bResult);
    }
    return false;
}

bool mem_Actor_IsAllowedToFly(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    return apSelf->CanFly();
}

bool mem_Actor_IsArrested(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    return apSelf->GetCurrentAIProcess() && apSelf->GetCurrentAIProcess()->GetArrested();
}

bool mem_Actor_IsDead(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    return apSelf->IsDead(true);
}

void mem_Actor_KillSilent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    KillHelper(apSelf, arg1, false, apVM, auiStackID);
}

void mem_Actor_Kill(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    KillHelper(apSelf, arg1, true, apVM, auiStackID);
}

bool MoveToPackLocFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType MoveToPackLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_PACK_LOC;
}

bool mem_Actor_PlayIdle(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESIdleForm *arg1) {
    return PlayIdle(apSelf, arg1, 0, apVM, auiStackID);
}

bool mem_Actor_PlayIdleWithTarget(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESIdleForm *arg1,
                                  TESObjectREFR *arg2) {
    return PlayIdle(apSelf, arg1, arg2, apVM, auiStackID);
}

bool mem_Actor_PlayIdleAction(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSAction *arg1,
                              TESObjectREFR *arg2) {
    return PlayIdleAction(apSelf, arg1, arg2, apVM, auiStackID);
}

void mem_Actor_SendAssaultAlarm(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->AttackAlarm(pPlayer, false);
    if (!apSelf->IsActoraGuard() && apSelf->GetCurrentAIProcess())
        apSelf->GetCurrentAIProcess()->EnterCombat(apSelf, pPlayer, 0);
}

void mem_Actor_ChangeAnimFaceArchetype(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSKeyword *arg1) {
    if (arg1 && BGSKeyword::GetIndexForTypedKeyword(arg1, BGSKeyword::AnimFaceArchetype) == 0xFFFF)
        LogFormError(arg1, "Is not a valid anim face archetype", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    else
        apSelf->ChangeFaceArchetypeExpression(arg1);
}

void mem_Actor_SetPlayerControls(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1) {
    if (&*apSelf->QMovementControllerNPC()) {
        apSelf->SetProcessMe(!arg1, false);
        const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &kMovementControllerNPC =
            apSelf->QMovementControllerNPC();
        if (arg1)
            kMovementControllerNPC->SetControlsDriven();
        else
            kMovementControllerNPC->SetAIDriven();
    }
}

void mem_Actor_SetPlayerResistingArrest(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->SetPlayerResistingArrest(true, apSelf->GetCrimeTrackingFaction());
}

void mem_Actor_SetAvoidPlayer(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1) {
    if (apSelf->GetCurrentAIProcess())
        apSelf->GetCurrentAIProcess()->SetAvoidPlayer(arg1);
    else
        LogFormError(apSelf, "has no AI process, so cannot SetAvoidPlayer on it.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_Actor_ShowBarterMenu(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    BarterMenu::OpenBarterMenu(*apSelf);
}

void mem_Actor_StopCombatAlarm(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    ProcessLists::QInstance().StopCombatandAlarmonActor(apSelf, false);
    apSelf->StopCombat();
    apSelf->SetAngryAtPlayer(false);
}

bool mem_Actor_TrapSoul(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    return apSelf->TrapSoul(arg1);
}

void mem_Actor_UnequipAll(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->UnequipAll();
}

void mem_Actor_DrawWeapon(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->DrawWeaponMagicHands(true);
}

void mem_Actor_StartDeferredKill(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->StartDeferredKill(true);
}

void mem_Actor_EndDeferredKill(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    apSelf->EndDeferredKill(true);
}

}}  // namespace GameScript

namespace GameScript {

void BindActorTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(Actor::uiTypeID, "Actor");
}

}  // namespace GameScript
