#include "bscore/memorycontexttracker.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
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
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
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
#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSActorBindings.cpp"
namespace GameScript { namespace { void mem_Actor_AddPerk(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *, bool); }}
namespace GameScript { namespace { bool mem_Actor_AddSpell(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *, bool); }}
namespace GameScript { namespace { void mem_Actor_AttachAshPile(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *); }}
namespace GameScript { namespace { void mem_Actor_ChangeHeadPart(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSHeadPart *, bool, bool); }}
namespace GameScript { namespace { void mem_Actor_ClearLookAt(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { void mem_Actor_Dismember(BSScript::IVirtualMachine *, unsigned int, Actor *, const BSFixedString &, bool, bool, bool); }}
namespace GameScript { namespace { bool mem_Actor_DispelSpell(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *); }}
namespace GameScript { namespace { void mem_Actor_EquipItem(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, bool, bool); }}
namespace GameScript { namespace { void mem_Actor_EvaluatePackage(BSScript::IVirtualMachine *, unsigned int, Actor *, bool); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<Actor *> mem_Actor_GetAllCombatTargets(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { Actor *mem_Actor_GetCombatTarget(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { Actor *mem_Actor_GetDialogueTarget(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { SpellItem *mem_Actor_GetEquippedSpell(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int); }}
namespace GameScript { namespace { TESObjectWEAP *mem_Actor_GetEquippedWeapon(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int); }}
namespace GameScript { namespace { int mem_Actor_GetEquippedItemType(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int); }}
namespace GameScript { namespace { int mem_Actor_GetFactionRank(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *); }}
namespace GameScript { namespace { unsigned int mem_Actor_GetFactionReaction(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { Actor *mem_Actor_GetKiller(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { TESObjectREFR *mem_Actor_GetForcedLandingMarker(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { int mem_Actor_GetRelationshipRank(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_HasAssociation(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSAssociationType *, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_HasFamilyRelationship(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_HasMagicEffect(BSScript::IVirtualMachine *, unsigned int, Actor *, EffectSetting *); }}
namespace GameScript { namespace { bool mem_Actor_HasMagicEffectWithKeyword(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSKeyword *); }}
namespace GameScript { namespace { bool mem_Actor_HasParentRelationship(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_HasPerk(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *); }}
namespace GameScript { namespace { bool mem_Actor_IsAlarmed(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_IsBleedingOut(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_IsEquipped(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *); }}
namespace GameScript { namespace { bool mem_Actor_IsPlayersLastRiddenHorse(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { void mem_Actor_MarkItemAsFavorite(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, int); }}
namespace GameScript { namespace { bool latentMem_Actor_MoveToPackageLocation(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { void mem_Actor_OpenInventory(BSScript::IVirtualMachine *, unsigned int, Actor *, bool); }}
namespace GameScript { namespace { bool latentMem_Actor_PathToReference(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, float); }}
namespace GameScript { namespace { void mem_Actor_PlaySubGraphAnimation(BSScript::IVirtualMachine *, unsigned int, Actor *, const BSFixedString &); }}
namespace GameScript { namespace { void mem_Actor_RemoveFromAllFactions(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { void mem_Actor_RemovePerk(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSPerk *); }}
namespace GameScript { namespace { bool mem_Actor_RemoveSpell(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *); }}
namespace GameScript { namespace { bool latentMem_Actor_Resurrect(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { void mem_Actor_SendTrespassAlarm(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { void mem_Actor_SetAlpha(BSScript::IVirtualMachine *, unsigned int, Actor *, float, bool); }}
namespace GameScript { namespace { void mem_Actor_SetCommandState(BSScript::IVirtualMachine *, unsigned int, Actor *, bool); }}
namespace GameScript { namespace { void mem_Actor_SetCriticalStage(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int); }}
namespace GameScript { namespace { void mem_Actor_SetEyeTexture(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSTextureSet *); }}
namespace GameScript { namespace { void mem_Actor_SetFactionRank(BSScript::IVirtualMachine *, unsigned int, Actor *, TESFaction *, int); }}
namespace GameScript { namespace { void mem_Actor_SetHeadTracking(BSScript::IVirtualMachine *, unsigned int, Actor *, bool); }}
namespace GameScript { namespace { void mem_Actor_SetLookAt(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *, bool); }}
namespace GameScript { namespace { void mem_Actor_SetOutfit(BSScript::IVirtualMachine *, unsigned int, Actor *, BGSOutfit *, bool); }}
namespace GameScript { namespace { void mem_Actor_SetRace(BSScript::IVirtualMachine *, unsigned int, Actor *, TESRace *); }}
namespace GameScript { namespace { void mem_Actor_SetRelationshipRank(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *, int); }}
namespace GameScript { namespace { bool mem_Actor_SetRestrained(BSScript::IVirtualMachine *, unsigned int, Actor *, bool); }}
namespace GameScript { namespace { void mem_Actor_SetSubGraphFloatVariable(BSScript::IVirtualMachine *, unsigned int, Actor *, const BSFixedString &, float); }}
namespace GameScript { namespace { bool mem_Actor_SetUnconscious(BSScript::IVirtualMachine *, unsigned int, Actor *, bool); }}
namespace GameScript { namespace { void mem_Actor_StartCannibal(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { void mem_Actor_StartCombat(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *, bool); }}
namespace GameScript { namespace { void mem_Actor_StartFrenzyAttack(BSScript::IVirtualMachine *, unsigned int, Actor *, float, float); }}
namespace GameScript { namespace { void mem_Actor_StartVampireFeed(BSScript::IVirtualMachine *, unsigned int, Actor *, Actor *); }}
namespace GameScript { namespace { void mem_Actor_SwitchToPowerArmor(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_Actor_UnequipItem(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *, bool, bool); }}
namespace GameScript { namespace { void mem_Actor_UnequipItemSlot(BSScript::IVirtualMachine *, unsigned int, Actor *, unsigned int); }}
namespace GameScript { namespace { void mem_Actor_UnequipSpell(BSScript::IVirtualMachine *, unsigned int, Actor *, SpellItem *, unsigned int); }}
namespace GameScript { namespace { void mem_Actor_UnlockOwnedDoorsInCell(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { bool mem_Actor_WouldBeStealing(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *); }}
namespace GameScript { namespace { unsigned int mem_Actor_WouldRefuseCommand(BSScript::IVirtualMachine *, unsigned int, Actor *, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_Actor_StartSneaking(BSScript::IVirtualMachine *, unsigned int, Actor *); }}
namespace GameScript { namespace { void mem_Actor_DogPlaceInMouth(BSScript::IVirtualMachine *, unsigned int, Actor *, TESForm *); }}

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

GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> sAttachAshPileFunctorFactory;

bool ResurrectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ResurrectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_RESURRECT;
}

GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20> sResurrectFunctorFactory;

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

GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> sMoveToPackLocFunctorFactory;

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

void BindActorToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 3250);

    BIND_MEM(2, Actor, Actor, AddPerk, void, BGSPerk *, bool);
    BIND_MEM(2, Actor, Actor, AddSpell, bool, SpellItem *, bool);
    BIND_INLINE_MEM_1(Actor, Actor, AllowBleedoutDialogue, void, bool, apSelf->SetEssentialDownSpeak(arg1));
    BIND_MEM(1, Actor, Actor, AllowPCDialogue, void, bool);
    BIND_MEM(1, Actor, Actor, AttachAshPile, void, TESForm *);
    BIND_MEM(0, Actor, Actor, AttemptAnimationSetSwitch, void);
    BIND_INLINE_MEM_0(Actor, Actor, CanFlyHere, bool, return apSelf->CanFlyHere());
    BIND_MEM(1, Actor, Actor, ChangeAnimArchetype, bool, BGSKeyword *);
    BIND_MEM(1, Actor, Actor, ChangeAnimFlavor, bool, BGSKeyword *);
    BIND_MEM(3, Actor, Actor, ChangeHeadPart, void, BGSHeadPart *, bool, bool);
    BIND_MEM(0, Actor, Actor, ClearArrested, void);
    BIND_MEM(0, Actor, Actor, ClearExpressionOverride, void);
    BIND_MEM(0, Actor, Actor, ClearExtraArrows, void);
    BIND_MEM(0, Actor, Actor, ClearLookAt, void);
    BIND_MEM(4, Actor, Actor, Dismember, void, const BSFixedString &, bool, bool, bool);
    BIND_INLINE_MEM_0(Actor, Actor, Dismount, bool, return apSelf->InitiateDismountPackage());
    BIND_INLINE_MEM_0(Actor, Actor, DispelAllSpells, void, apSelf->DispelAllSpells(false));
    BIND_MEM(1, Actor, Actor, DispelSpell, bool, SpellItem *);
    BIND_INLINE_MEM_2(Actor, Actor, DoCombatSpellApply, void, SpellItem &, TESObjectREFR *, apSelf->DoCombatSpellApply(arg1, arg2));
    BIND_INLINE_MEM_2(Actor, Actor, EnableAI, void, bool, bool, apSelf->SetProcessMe(arg1, arg2));
    BIND_MEM(0, Actor, Actor, EndDeferredKill, void);
    BIND_MEM(3, Actor, Actor, EquipItem, void, TESForm *, bool, bool);
    BIND_MEM(2, Actor, Actor, EquipSpell, void, SpellItem *, unsigned int);
    BIND_MEM(1, Actor, Actor, EvaluatePackage, void, bool);
    BIND_MEM(0, Actor, Actor, GetAllCombatTargets, BSScript::ArrayWrapper<Actor *>);
    BIND_INLINE_MEM_0(Actor, Actor, GetBribeAmount, unsigned int, return apSelf->CalculateBribeAmount());
    BIND_INLINE_MEM_0(Actor, Actor, GetCrimeFaction, TESFaction *, return apSelf->GetCrimeTrackingFaction());
    BIND_MEM(0, Actor, Actor, GetCombatState, unsigned int);
    BIND_MEM(0, Actor, Actor, GetCombatTarget, Actor *);
    BIND_MEM(0, Actor, Actor, GetCurrentPackage, TESPackage *);
    BIND_MEM(0, Actor, Actor, GetDialogueTarget, Actor *);
    BIND_MEM(1, Actor, Actor, GetEquippedSpell, SpellItem *, unsigned int);
    BIND_MEM(1, Actor, Actor, GetEquippedWeapon, TESObjectWEAP *, unsigned int);
    BIND_INLINE_MEM_0(Actor, Actor, GetEquippedShield, TESObjectARMO *, return apSelf->GetCurrentShield());
    BIND_MEM(1, Actor, Actor, GetEquippedItemType, int, unsigned int);
    BIND_MEM(1, Actor, Actor, GetFactionRank, int, TESFaction *);
    BIND_MEM(1, Actor, Actor, GetFactionReaction, unsigned int, Actor *);
    BIND_INLINE_MEM_0(Actor, Actor, GetFlyingState, unsigned int, return apSelf->GetFlyState());
    BIND_INLINE_MEM_0(Actor, Actor, GetGoldAmount, int, return apSelf->GetGoldAmount());
    BIND_MEM(0, Actor, Actor, GetHighestRelationshipRank, int);
    BIND_MEM(0, Actor, Actor, GetKiller, Actor *);
    BIND_MEM(0, Actor, Actor, GetForcedLandingMarker, TESObjectREFR *);
    BIND_INLINE_MEM_0(Actor, Actor, GetLevel, unsigned int, return apSelf->GetLevel());
    BIND_MEM(0, Actor, Actor, GetLeveledActorBase, TESNPC *);
    BIND_INLINE_MEM_0(Actor, Actor, GetLightLevel, float, return apSelf->CalculateNormalizedLightLevel());
    BIND_MEM(0, Actor, Actor, GetLowestRelationshipRank, int);
    BIND_INLINE_MEM_0(Actor, Actor, GetNoBleedoutRecovery, bool, return apSelf->QNoBleedoutRecovery());
    BIND_MEM(0, Actor, Actor, GetPlayerControls, bool);
    BIND_INLINE_MEM_0(Actor, Actor, GetRace, TESRace *, return apSelf->GetRace());
    BIND_MEM(1, Actor, Actor, GetRelationshipRank, int, Actor *);
    BIND_MEM(0, Actor, Actor, GetSitState, unsigned int);
    BIND_MEM(0, Actor, Actor, GetSleepState, unsigned int);
    BIND_MEM(2, Actor, Actor, HasAssociation, bool, BGSAssociationType *, Actor *);
    BIND_MEM(1, Actor, Actor, HasDetectionLOS, bool, TESObjectREFR *);
    BIND_MEM(1, Actor, Actor, HasFamilyRelationship, bool, Actor *);
    BIND_MEM(1, Actor, Actor, HasMagicEffect, bool, EffectSetting *);
    BIND_MEM(1, Actor, Actor, HasMagicEffectWithKeyword, bool, BGSKeyword *);
    BIND_MEM(1, Actor, Actor, HasParentRelationship, bool, Actor *);
    BIND_MEM(1, Actor, Actor, HasPerk, bool, BGSPerk *);
    BIND_MEM(1, Actor, Actor, HasSpell, bool, TESForm *);
    BIND_INLINE_MEM_0(Actor, Actor, IsAIEnabled, bool, return apSelf->GetProcessMe());
    BIND_MEM(0, Actor, Actor, IsAlarmed, bool);
    BIND_INLINE_MEM_0(Actor, Actor, IsAlerted, bool, return apSelf->GetAlert());
    BIND_MEM(0, Actor, Actor, IsAllowedToFly, bool);
    BIND_MEM(0, Actor, Actor, IsArrested, bool);
    BIND_INLINE_MEM_0(Actor, Actor, IsArrestingTarget, bool, return apSelf->IsArrestingActor());
    BIND_INLINE_MEM_0(Actor, Actor, IsBeingRidden, bool, return apSelf->IsBeingRidden());
    BIND_INLINE_MEM_1(Actor, Actor, IsBeingRiddenBy, bool, Actor *, return apSelf->IsBeingRiddenBy(arg1));
    BIND_MEM(0, Actor, Actor, IsBleedingOut, bool);
    BIND_INLINE_MEM_0(Actor, Actor, IsBribed, bool, return apSelf->GetBribedbyPlayer());
    BIND_INLINE_MEM_0(Actor, Actor, IsChild, bool, return apSelf->IsChild());
    BIND_INLINE_MEM_0(Actor, Actor, IsCommandedActor, bool, return apSelf->IsCommandedActor());
    BIND_MEM(0, Actor, Actor, IsDead, bool);
    BIND_MEM(1, Actor, Actor, IsDetectedBy, bool, Actor *);
    BIND_MEM(1, Actor, Actor, IsDismembered, bool, const BSFixedString &);
    BIND_INLINE_MEM_0(Actor, Actor, IsDoingFavor, bool, return apSelf->GetCommandState());
    BIND_MEM(1, Actor, Actor, IsEquipped, bool, TESForm *);
    BIND_INLINE_MEM_0(Actor, Actor, IsEssential, bool, return apSelf->QEssential());
    BIND_INLINE_MEM_0(Actor, Actor, IsFlying, bool, return apSelf->GetFlying());
    BIND_INLINE_MEM_0(Actor, Actor, IsGhost, bool, return apSelf->GetGhost());
    BIND_INLINE_MEM_0(Actor, Actor, IsGuard, bool, return apSelf->IsActoraGuard());
    BIND_INLINE_MEM_1(Actor, Actor, IsHostileToActor, bool, Actor *, return apSelf->GetHostileToActor(arg1));
    BIND_INLINE_MEM_0(Actor, Actor, IsInCombat, bool, return apSelf->IsInCombat());
    BIND_INLINE_MEM_1(Actor, Actor, IsInFaction, bool, TESFaction *, return apSelf->IsInFaction(arg1));
    BIND_INLINE_MEM_0(Actor, Actor, IsInIronSights, bool, return apSelf->GetInIronSights());
    BIND_INLINE_MEM_0(Actor, Actor, IsInKillMove, bool, return apSelf->InKillMove());
    BIND_INLINE_MEM_0(Actor, Actor, IsInScene, bool, return apSelf->GetHasSceneExtra());
    BIND_INLINE_MEM_0(Actor, Actor, IsIntimidated, bool, return apSelf->GetIntimidatedbyPlayer());
    BIND_INLINE_MEM_0(Actor, Actor, IsOnMount, bool, return apSelf->IsOnMount());
    BIND_INLINE_MEM_0(Actor, Actor, IsOverEncumbered, bool, return apSelf->IsOverEncumbered());
    BIND_MEM(0, Actor, Actor, IsPlayersLastRiddenHorse, bool);
    BIND_INLINE_MEM_0(Actor, Actor, IsPlayerTeammate, bool, return apSelf->IsPlayerTeammate());
    BIND_INLINE_MEM_0(Actor, Actor, IsRunning, bool, return apSelf->IsRunning());
    BIND_INLINE_MEM_1(Actor, Actor, IsSeatOccupied, bool, BGSKeyword *, return apSelf->IsSeatOccupied(arg1));
    BIND_INLINE_MEM_0(Actor, Actor, IsSneaking, bool, return apSelf->IsSneaking());
    BIND_INLINE_MEM_0(Actor, Actor, IsSprinting, bool, return apSelf->GetSprinting());
    BIND_INLINE_MEM_0(Actor, Actor, IsTalking, bool, return apSelf->IsTalking());
    BIND_INLINE_MEM_0(Actor, Actor, IsTrespassing, bool, return apSelf->IsTrespassing());
    BIND_INLINE_MEM_0(Actor, Actor, IsUnconscious, bool, return apSelf->IsUnconscious());
    BIND_INLINE_MEM_0(Actor, Actor, IsWeaponDrawn, bool, return apSelf->GetWeaponMagicDrawn());
    BIND_MEM(1, Actor, Actor, KillSilent, void, Actor *);
    BIND_MEM(1, Actor, Actor, Kill, void, Actor *);
    BIND_MEM(2, Actor, Actor, MarkItemAsFavorite, void, TESForm *, int);
    BIND_MEM(2, Actor, Actor, ModFactionRank, void, TESFaction *, int);
    BIND_LATENT_MEM(0, Actor, Actor, MoveToPackageLocation, void);
    BIND_MEM(1, Actor, Actor, OpenInventory, void, bool);
    BIND_LATENT_MEM(2, Actor, Actor, PathToReference, bool, TESObjectREFR *, float);
    BIND_MEM(1, Actor, Actor, PlayIdle, bool, TESIdleForm *);
    BIND_MEM(2, Actor, Actor, PlayIdleAction, bool, BGSAction *, TESObjectREFR *);
    BIND_MEM(2, Actor, Actor, PlayIdleWithTarget, bool, TESIdleForm *, TESObjectREFR *);
    BIND_MEM(1, Actor, Actor, PlaySubGraphAnimation, void, const BSFixedString &);
    BIND_INLINE_MEM_1(Actor, Actor, RemoveFromFaction, void, TESFaction *, apSelf->RemoveFaction(arg1));
    BIND_MEM(0, Actor, Actor, RemoveFromAllFactions, void);
    BIND_MEM(1, Actor, Actor, RemovePerk, void, BGSPerk *);
    BIND_MEM(1, Actor, Actor, RemoveSpell, bool, SpellItem *);
    BIND_INLINE_MEM_0(Actor, Actor, ResetHealthAndLimbs, void, apSelf->RestoreFullHealthAndConditions());
    BIND_LATENT_MEM(0, Actor, Actor, Resurrect, void);
    BIND_MEM(0, Actor, Actor, SendAssaultAlarm, void);
    BIND_MEM(1, Actor, Actor, SendTrespassAlarm, void, Actor *);
    BIND_INLINE_MEM_1(Actor, Actor, SetAlert, void, bool, apSelf->SetAlert(arg1));
    BIND_MEM(3, Actor, Actor, SetAllowFlying, void, bool, bool, bool);
    BIND_MEM(2, Actor, Actor, SetAlpha, void, float, bool);
    BIND_INLINE_MEM_1(Actor, Actor, SetAttackActorOnSight, void, bool, apSelf->SetAttackOnSight(arg1));
    BIND_MEM(1, Actor, Actor, SetAvoidPlayer, void, bool);
    BIND_INLINE_MEM_1(Actor, Actor, SetBribed, void, bool, apSelf->SetBribedbyPlayer(arg1));
    BIND_MEM(1, Actor, Actor, SetCommandState, void, bool);
    BIND_INLINE_MEM_1(Actor, Actor, SetCanDoCommand, void, bool, apSelf->SetCanDoFavor(arg1));
    BIND_INLINE_MEM_1(Actor, Actor, SetCombatStyle, void, TESCombatStyle *, apSelf->SetCombatStyle(arg1));
    BIND_INLINE_MEM_1(Actor, Actor, SetCrimeFaction, void, TESFaction *, apSelf->SetCrimeTrackingFaction(arg1));
    BIND_MEM(1, Actor, Actor, SetCriticalStage, void, unsigned int);
    BIND_INLINE_MEM_2(Actor, Actor, SetDoingFavor, void, bool, bool, apSelf->SetCommandState(arg1, arg2));
    BIND_MEM(1, Actor, Actor, ChangeAnimFaceArchetype, void, BGSKeyword *);
    BIND_MEM(1, Actor, Actor, SetEssential, void, bool);
    BIND_MEM(1, Actor, Actor, SetEyeTexture, void, BGSTextureSet *);
    BIND_MEM(2, Actor, Actor, SetFactionRank, void, TESFaction *, int);
    BIND_INLINE_MEM_1(Actor, Actor, SetGhost, void, bool, apSelf->SetGhost(arg1));
    BIND_INLINE_MEM_1(Actor, Actor, SetHasChargenSkeleton, void, bool, apSelf->SetHasChargenSkeleton(arg1, true));
    BIND_MEM(1, Actor, Actor, SetHeadTracking, void, bool);
    BIND_MEM(1, Actor, Actor, SetForcedLandingMarker, void, TESObjectREFR *);
    BIND_INLINE_MEM_1(Actor, Actor, SetIntimidated, void, bool, apSelf->SetIntimidatedbyPlayer(arg1));
    BIND_MEM(2, Actor, Actor, SetLookAt, void, TESObjectREFR *, bool);
    BIND_INLINE_MEM_1(Actor, Actor, SetNoBleedoutRecovery, void, bool, apSelf->SetNoBleedoutRecovery(arg1));
    BIND_INLINE_MEM_1(Actor, Actor, SetNotShowOnStealthMeter, void, bool, apSelf->SetNotShowOnStealthMeter(arg1));
    BIND_MEM(2, Actor, Actor, SetOutfit, void, BGSOutfit *, bool);
    BIND_MEM(1, Actor, Actor, SetOverrideVoiceType, void, BGSVoiceType *);
    BIND_MEM(1, Actor, Actor, SetPlayerControls, void, bool);
    BIND_MEM(0, Actor, Actor, SetPlayerResistingArrest, void);
    BIND_INLINE_MEM_3(Actor, Actor, SetPlayerTeammate, void, bool, bool, bool, apSelf->SetPlayerTeammate(arg1, arg2, arg3));
    BIND_MEM(1, Actor, Actor, SetProtected, void, bool);
    BIND_MEM(1, Actor, Actor, SetRace, void, TESRace *);
    BIND_MEM(2, Actor, Actor, SetRelationshipRank, void, Actor *, int);
    BIND_MEM(1, Actor, Actor, SetRestrained, bool, bool);
    BIND_MEM(2, Actor, Actor, SetSubGraphFloatVariable, void, const BSFixedString &, float);
    BIND_MEM(1, Actor, Actor, SetUnconscious, bool, bool);
    BIND_MEM(1, Actor, Actor, SetVehicle, void, Actor *);
    BIND_MEM(0, Actor, Actor, ShowBarterMenu, void);
    BIND_MEM(1, Actor, Actor, SnapIntoInteraction, bool, TESObjectREFR *);
    BIND_MEM(1, Actor, Actor, StartCannibal, void, Actor *);
    BIND_MEM(2, Actor, Actor, StartCombat, void, Actor *, bool);
    BIND_MEM(0, Actor, Actor, StartDeferredKill, void);
    BIND_MEM(2, Actor, Actor, StartFrenzyAttack, void, float, float);
    BIND_MEM(1, Actor, Actor, StartVampireFeed, void, Actor *);
    BIND_MEM(0, Actor, Actor, StopCombat, void);
    BIND_MEM(0, Actor, Actor, StopCombatAlarm, void);
    BIND_MEM(1, Actor, Actor, SwitchToPowerArmor, void, TESObjectREFR *);
    BIND_MEM(1, Actor, Actor, TrapSoul, bool, Actor *);
    BIND_MEM(0, Actor, Actor, UnequipAll, void);
    BIND_MEM(3, Actor, Actor, UnequipItem, void, TESForm *, bool, bool);
    BIND_MEM(1, Actor, Actor, UnequipItemSlot, void, unsigned int);
    BIND_MEM(2, Actor, Actor, UnequipSpell, void, SpellItem *, unsigned int);
    BIND_MEM(0, Actor, Actor, UnlockOwnedDoorsInCell, void);
    BIND_INLINE_MEM_0(Actor, Actor, WillIntimidateSucceed, bool, return apSelf->CalculateIntimidateSuccess());
    BIND_MEM(1, Actor, Actor, WornHasKeyword, bool, BGSKeyword *);
    BIND_MEM(1, Actor, Actor, WouldBeStealing, bool, TESObjectREFR *);
    BIND_MEM(1, Actor, Actor, WouldRefuseCommand, unsigned int, TESObjectREFR *);
    BIND_MEM(0, Actor, Actor, StartSneaking, void);
    BIND_MEM(0, Actor, Actor, DrawWeapon, void);
    BIND_MEM(1, Actor, Actor, DogPlaceInMouth, void, TESForm *);
    BIND_INLINE_MEM_0(Actor, Actor, DogDropItems, void, apSelf->DropDogItems());
}

}  // namespace GameScript
