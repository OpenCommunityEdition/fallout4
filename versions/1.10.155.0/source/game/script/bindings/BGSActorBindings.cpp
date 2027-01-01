#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/interface/menus/bartermenu.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsactorbindings.local.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/package.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

extern const char *pLimbEnumNames[26];
namespace ActorUtils { bool SnapIntoInteraction(Actor &arActor, TESObjectREFR &arTarget); }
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

bool PlayIdle(Actor *apActor, TESIdleForm *apIdle, TESObjectREFR *apTarget, BSScript::IVirtualMachine *apVM, unsigned int auiStackID) {
    if (apActor) {
        if (apIdle) {
            if (apActor->GetCurrentAIProcess())
                return apActor->GetCurrentAIProcess()->SetupSpecialIdle(*apActor, DO_ACTION_IDLE, apIdle, true, apTarget);
            GameScript::LogFormError(apActor, "has no AI process, so no idle can be played.", apVM, auiStackID,
                BSScript::ErrorLogger::ERR_ERROR);
            return false;
        }
        apVM->PostErrorToLogger("Cannot play a None idle on an actor", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        return false;
    }
    apVM->PostErrorToLogger("Cannot play an idle on a None actor", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return false;
}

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

bool mem_Actor_HasSpell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESForm *arg1) {
    bool bResult = false;
    if (arg1) {
        if (arg1->GetFormTypeAsChar() != SPEL_ID)
            GameScript::LogFormError(arg1, "Invalid parameter passed to HasSpell", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        else
            bResult = apSelf->HasSpell(static_cast<SpellItem *>(arg1));
    } else {
        apVM->PostErrorToLogger("No Spell passed to HasSpell", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return bResult;
}

void mem_Actor_AllowPCDialogue(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1) {
    apSelf->QExtra().SetTalkToPlayer(arg1);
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

void mem_Actor_EquipSpell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, SpellItem *arg1, unsigned int arg2) {
    if (arg1) {
        if (arg2 >= 3)
            apVM->PostErrorToLogger("Casting source is invalid", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        else
            ActorEquipManager::QInstance().EquipSpell(apSelf, arg1, static_cast<MagicSystem::CastingSource>(arg2));
    } else {
        apVM->PostErrorToLogger("Cannot equip a None spell", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

unsigned int mem_Actor_GetCombatState(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    return apSelf->GetCombatState();
}

TESPackage *mem_Actor_GetCurrentPackage(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    bool bResult;
    TESPackage *pretVal;
    TESPackage *pPackage;
    pretVal = apSelf->GetPackageSetAsPcurrent();
    TESPackage *pOtherPackage = pretVal;
    if (!(!pretVal || (bResult = pretVal->GetIsCreated(), !bResult) || (pPackage = apSelf->QExtra().GetPackageExtra(), !pPackage))) {
        pretVal = apSelf->QExtra().GetPackageExtra();
        pOtherPackage = pretVal;
    }
    return pOtherPackage;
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

bool mem_Actor_IsDetectedBy(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    if (arg1) {
        bool bretVal = apSelf->GetCurrentAIProcess() && arg1->GetCurrentAIProcess();
        if (bretVal)
            return arg1->RequestDetectionLevel(apSelf, DETECTION_PRIORITY_NORMAL) > 0;
    } else {
        apVM->PostErrorToLogger("Cannot be detected by a None actor", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return false;
}

bool mem_Actor_IsDismembered(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, const BSFixedString &arg1) {
    bool bretVal = false;
    int i;
    for (i = 0; !bretVal && i < 26; ++i) {
        if (pLimbEnumNames[i] == arg1 || arg1.QEmpty()) {
            if (apSelf->GetDismembered(static_cast<BGSBodyPartDefs::LIMB_ENUM>(i)))
                bretVal = true;
        }
    }
    bool bResult = arg1.QLength() && i == 26;
    if (bResult) {
        char smessageBuffer[256];
        BSsprintf(smessageBuffer, 256, "Cannot find limb '%s' in IsDismembered function.", arg1.QString());
        GameScript::LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    return bretVal;
}

unsigned int mem_Actor_GetSitState(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    SIT_SLEEP_STATE sitState = apSelf->GetSitSleepState();
    unsigned int uiValue = 0;
    switch (sitState) {
    case SIT_SLEEP_WANT_TO_SIT:
        uiValue = 1;
        break;
    case SIT_SLEEP_WAITING_FOR_SIT_ANIM:
        uiValue = 2;
        break;
    case SIT_SLEEP_IS_SITTING:
        uiValue = 3;
        break;
    case SIT_SLEEP_WANT_TO_STAND:
        uiValue = 4;
        break;
    default:
        break;
    }
    return uiValue;
}

unsigned int mem_Actor_GetSleepState(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    switch (apSelf->GetSitSleepState()) {
    case SIT_SLEEP_WANT_TO_SLEEP:
    case SIT_SLEEP_WAITING_FOR_SLEEP_ANIM:
        return 2;
    case SIT_SLEEP_IS_SLEEPING:
        return 3;
    case SIT_SLEEP_WANT_TO_WAKE:
        return 4;
    default:
        return 0;
    }
}

bool mem_Actor_IsInCell(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESObjectCELL *arg1) {
    bool binCell = false;
    if (arg1)
        binCell = apSelf->GetParentCell() == arg1;
    else
        apVM->PostErrorToLogger("Actor can not be inside a None cell", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return binCell;
}

void mem_Actor_KillSilent(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    KillHelper(apSelf, arg1, false, apVM, auiStackID);
}

void mem_Actor_Kill(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    KillHelper(apSelf, arg1, true, apVM, auiStackID);
}

void mem_Actor_ModFactionRank(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESFaction *arg1, int arg2) {
    if (arg1)
        apSelf->ModFactionRank(arg1, arg2, apSelf->QIsPlayer());
    else
        apVM->PostErrorToLogger("Cannot modify the faction rank with a None faction", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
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

void mem_Actor_SetAllowFlying(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1, bool arg2, bool arg3) {
    if (arg1) {
        apSelf->SetAllowedToFly(true);
        return;
    }
    if (apSelf->GetFlying() && !apSelf->CheckFormFlags(0x800) && !apSelf->IsInActiveCombat()) {
        TESWorldSpace *pworldspace = apSelf->GetWorldSpace();
        if (pworldspace && pworldspace == pPlayer->GetWorldSpace()) {
            TESObjectREFR *pclosestLandingZone = apSelf->FindClosestLandingZone(pPlayer->GetLocationOnReference(), true, arg2);
            if (pclosestLandingZone || arg3)
                apSelf->InitiateLandingPackage(pclosestLandingZone, arg3, false, false, false);
        }
    }
    apSelf->SetAllowedToFly(false);
}

void mem_Actor_ChangeAnimFaceArchetype(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSKeyword *arg1) {
    if (arg1 && BGSKeyword::GetIndexForTypedKeyword(arg1, BGSKeyword::AnimFaceArchetype) == 0xFFFF)
        LogFormError(arg1, "Is not a valid anim face archetype", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    else
        apSelf->ChangeFaceArchetypeExpression(arg1);
}

void mem_Actor_SetEssential(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1) {
    apSelf->QExtra().OverrideEssential(arg1);
    apSelf->CalculateEssentialProtected();
}

void mem_Actor_SetForcedLandingMarker(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESObjectREFR *arg1) {
    BSPointerHandle<TESObjectREFR> hmarker = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(arg1);
    apSelf->QExtra().SetForcedLandingMarker(hmarker);
    apSelf->AddChange(-2147483648);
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

void mem_Actor_SetProtected(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1) {
    apSelf->QExtra().OverrideProtected(arg1);
    apSelf->CalculateEssentialProtected();
}

void mem_Actor_SetAvoidPlayer(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, bool arg1) {
    if (apSelf->GetCurrentAIProcess())
        apSelf->GetCurrentAIProcess()->SetAvoidPlayer(arg1);
    else
        LogFormError(apSelf, "has no AI process, so cannot SetAvoidPlayer on it.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

void mem_Actor_SetVehicle(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, Actor *arg1) {
    if (arg1)
        apSelf->QExtra().SetHorse(arg1->GetHandle());
}

void mem_Actor_SetOverrideVoiceType(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSVoiceType *arg1) {
    apSelf->QExtra().SetOverrideVoiceType(arg1);
    apSelf->AddChange(-2147483648);
}

void mem_Actor_ShowBarterMenu(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    BarterMenu::OpenBarterMenu(*apSelf);
}

bool mem_Actor_SnapIntoInteraction(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, TESObjectREFR *arg1) {
    if (!apSelf->Get3D())
        GameScript::LogFormError(apSelf, "Cannot call SnapIntoInteraction on actors without 3D", apVM, auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
    bool bresult = false;
    if (apSelf->ShouldBeRagdolled()) {
        GameScript::LogFormError(apSelf, "An actor that wants to be ragdolled should not SnapIntoInteraction", apVM, auiStackID,
            BSScript::ErrorLogger::ERR_ERROR);
    } else if (arg1) {
        if (!arg1->Get3D())
            GameScript::LogFormError(arg1, "Cannot SnapIntoInteraction into an object without 3D", apVM, auiStackID,
                BSScript::ErrorLogger::ERR_ERROR);
        else
            bresult = ActorUtils::SnapIntoInteraction(*apSelf, *arg1);
    }
    return bresult;
}

void mem_Actor_StopCombat(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf) {
    CombatController *pCombatController = apSelf->QCombatController();
    if (pCombatController) {
        pCombatController->ForceStopCombat();
    } else if (apSelf->QIsPlayer())
        apSelf->StopCombat();
    apSelf->QExtra().RemovePlayerCrimeListExtra(apSelf);
    apSelf->SetAngryAtPlayer(false);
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

bool mem_Actor_WornHasKeyword(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, BGSKeyword *arg1) {
    bool hasKeyword = false;
    if (arg1)
        hasKeyword = apSelf->WornHasKeyword(arg1);
    else
        apVM->PostErrorToLogger("Cannot check worn items against a None keyword", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    return hasKeyword;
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

#ifdef BETAVERSION
void mem_Actor_ForceMovementRotationSpeed(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, float arg1, float arg2,
                                          float arg3) {
    NiPoint3 kPoint3(arg1, arg2, arg3);
    apSelf->ForceMovementRotationSpeed(kPoint3);
}

void mem_Actor_ForceMovementRotationSpeedRamp(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, Actor *apSelf, float arg1,
                                              float arg2, float arg3, float arg4) {
    NiPoint3 kPoint3(arg1, arg2, arg3);
    apSelf->ForceMovementRotationSpeedRamp(kPoint3, arg4);
}
#endif

}}  // namespace GameScript

namespace GameScript {

void BindActorTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(Actor::uiTypeID, "Actor");
}

}  // namespace GameScript
