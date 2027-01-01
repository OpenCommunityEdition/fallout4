#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmanager.h"
#include "game/ai/playercharacter.h"
#include "game/ai/playercharacter_combat.local.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bipedanim.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { float CalculatePickHitFraction(const NiPoint3 &, const NiPoint3 &, bool); }

#ifdef BETAVERSION
namespace PlayerMagnetismUtil { extern float fDebugMagnetismStrength; }
#endif

SettingT<INISettingCollection> bIronSightsZoomEnable("bIronSightsZoomEnable:Combat", true);
SettingT<INISettingCollection> fIronSightsZoomDefault("fIronSightsZoomDefault:Combat", 50.0f);
SettingT<INISettingCollection> bShowGunTarget("bShowGunTarget:General", false);
SettingT<INISettingCollection> fPlayerBulletAutoAimControllerOffset("fPlayerBulletAutoAimControllerOffset:General", 200.0f);
SettingT<INISettingCollection> fTeammateAutoAimScreenMult("fTeammateAutoAimScreenMult:Combat", 4.0f);

int PlayerCharacter::GetNumberActorsInCombat() {
    return pCombatGroup ? pCombatGroup->GetTargetCount() : 0;
}

void PlayerCharacter::RemoveActorFromPlayercombatList(Actor *apActor) {
    if (pCombatGroup)
        pCombatGroup->RemoveTarget(apActor);
}

void PlayerCharacter::AddActorToPlayerCombatList(Actor *apActor) {
    bool bcreateCombatGroup = !pCombatGroup;
    if (bcreateCombatGroup) {
        pCombatGroup = CombatManager::QInstance().CreateCombatGroup();
        pCombatGroup->AddMember(this);
    }
    pCombatGroup->AddTarget(apActor);
    if (bcreateCombatGroup)
        NotifyCombatStateChanged(ACTOR_COMBAT_STATE_COMBAT);
}

PlayerEvaluateCombatFunctor::PlayerEvaluateCombatFunctor() : uiActiveCombatantCount(0), uiTotalCombatantCount(0) {}

bool PlayerEvaluateCombatFunctor::operator()(CombatGroup *apCombatGroup) {
    bool bresult = false;
    if (apCombatGroup->IsTarget(pPlayer)) {
        uiTotalCombatantCount += apCombatGroup->GetMemberCount();
        bresult = !apCombatGroup->IsSearching();
    }
    return bresult;
}

void PlayerCharacter::StopPlayerCombat() {
    if (pCombatGroup) {
        pCombatGroup->RemoveMember(this);
        pCombatGroup = nullptr;
        NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
    }
}

bool PlayerCharacter::CheckValidTarget(TESObjectREFR &) const {
    return true;
}

namespace {

bool CheckLineOfFire(const NiPoint3 &arLocation, const NiPoint3 &arVector) {
    return CalculatePickHitFraction(arLocation, arVector, true) >= 1.0f;
}

}  // namespace

void PlayerCharacter::StopIronSightsImageSpace() {
    if (spIronsightsDOFInstance) {
        ImageSpaceModifierInstance::Stop(spIronsightsDOFInstance);
        spIronsightsDOFInstance = nullptr;
    }
}

float PlayerCharacter::GetAutoAimDistance() const {
    return NiPoint3A(BulletAutoAim - GetLocationOnReference()).Length();
}

SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec("fMagnetismZeroInputFalloffSec:Combat", 0.33f);
SettingT<INISettingCollection> fMagnetismMinActorWidth("fMagnetismMinActorWidth:Combat", 60.0f);
SettingT<INISettingCollection> fMagnetismMaxActorDistance("fMagnetismMaxActorDistance:Combat", 6000.0f);
SettingT<INISettingCollection> fMagnetismTargetScoreAngleWeight("fMagnetismTargetScoreAngleWeight:Combat", 6000.0f);
SettingT<INISettingCollection> fMagnetismFalloffBorderWidth("fMagnetismFalloffBorderWidth:Combat", 100.0f);
SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth("fMagnetismSightsFalloffBorderWidth:Combat", 100.0f);
SettingT<INISettingCollection> fMagnetismFalloffBorderHeight("fMagnetismFalloffBorderHeight:Combat", 50.0f);
SettingT<INISettingCollection> fMagnetismFalloffBorderMinRange("fMagnetismFalloffBorderMinRange:Combat", 0.01f);
SettingT<INISettingCollection> fMagnetismFalloffBorderMinMult("fMagnetismFalloffBorderMinMult:Combat", 0.05f);
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxRange("fMagnetismFalloffBorderMaxRange:Combat", 6000.0f);
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxMult("fMagnetismFalloffBorderMaxMult:Combat", 15.0f);
SettingT<INISettingCollection> fMagnetismFalloffExponent("fMagnetismFalloffExponent:Combat", 0.7f);
SettingT<INISettingCollection> fMagnetismTargetSpeedMax("fMagnetismTargetSpeedMax:Combat", 300.0f);
SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit("fMagnetismInputRotationPitchLimit:Combat", 0.3f);
SettingT<INISettingCollection> fMagnetismInputRotationYawLimit("fMagnetismInputRotationYawLimit:Combat", 0.6f);
SettingT<INISettingCollection> fMagnetismInputMovementLimit("fMagnetismInputMovementLimit:Combat", 0.45f);
SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit("fMagnetismSightsRotationPitchLimit:Combat", 0.45f);
SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit("fMagnetismSightsRotationYawLimit:Combat", 0.6f);
SettingT<INISettingCollection> fMagnetismSightsMovementLimit("fMagnetismSightsMovementLimit:Combat", 0.45f);
SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit("fMagnetismMeleeRotationPitchLimit:Combat", 0.3f);
SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit("fMagnetismMeleeRotationYawLimit:Combat", 0.6f);
SettingT<INISettingCollection> fMagnetismMeleeMovementLimit("fMagnetismMeleeMovementLimit:Combat", 0.45f);
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw("fMagnetismInputRotationTargetMoveYaw:Combat", 0.4f);
SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw("fMagnetismSightsInputRotationTargetMoveYaw:Combat", 0.4f);
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit("fMagnetismInputRotationTargetMoveYawLimit:Combat", 0.1f);
SettingT<INISettingCollection> fMagnetismStrafeMinDistance("fMagnetismStrafeMinDistance:Combat", 200.0f);
SettingT<INISettingCollection> fMagnetismObjLookingMult("fMagnetismObjLookingMult:Combat", 0.0f);
SettingT<INISettingCollection> fMagnetismObjHeadingMult("fMagnetismObjHeadingMult:Combat", 0.3f);
SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit("fDialogueMagnetismInputMovementLimit:Dialogue", 0.5f);
SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit("fDialogueMagnetismInputRotationLimit:Dialogue", 0.5f);
SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder("fDialogueMagnetismFalloffBorder:Dialogue", 135.0f);

namespace PlayerMagnetismUtil {

#ifdef BETAVERSION
float QDebugMagnetismStrength() {
    return fDebugMagnetismStrength;
}
#endif

bool ActorTargetFinder::QIsValid() const {
    return bIsValid;
}

NiPointer<Actor> &ActorTargetFinder::QActorTarget() {
    return spActorTarget;
}

const NiPoint3 &ActorTargetFinder::QAimingPos() const {
    return AimingPos;
}

}  // namespace PlayerMagnetismUtil

void PlayerCharacter::AttachArrow(const BSTSmartPointer<BipedAnim> &, BGSEquipIndex aEquipIndex) {
    Actor::AttachArrow(GetBiped(false), aEquipIndex);
    Actor::AttachArrow(GetBiped(true), aEquipIndex);
}

void PlayerCharacter::DetachArrow(const BSTSmartPointer<BipedAnim> &, BGSEquipIndex aEquipIndex) {
    Actor::DetachArrow(GetBiped(false), aEquipIndex);
    Actor::DetachArrow(GetBiped(true), aEquipIndex);
}

void PlayerCharacter::ClearLastOneHandItems() {
    LastOneHandItemArray.Clear(true);
}

void PlayerCharacter::AddLastOneHandItem(const EquippedItem &arEquippedItem) {
    if (arEquippedItem.QEquipSlot()->QParentCount() < 2)
        LastOneHandItemArray.Add(arEquippedItem);
}

const EquippedItem &PlayerCharacter::GetLastOneHandItem(unsigned int auiIndex) const {
    return LastOneHandItemArray.GetAt(auiIndex);
}
