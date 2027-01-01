#include <float.h>
#include <math.h>
#include "bscore/bscoremath.inl"
#include "bscore/win32/bscoremath_win32.inl"
#include "bshavok/bhkcollisionfilter.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bspathinglocation.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/combatutilities.local.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formulas/combatformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"

bool CalculateAnticipatedPathLocation(Actor *apActor, float afTime, NiPoint3 &arLocation);
extern SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime;
bool CalculateLOSInternal(Actor *apActor, const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation, unsigned __int64 auiLayerFlags, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit, float *apDistanceFraction);
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage;
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius;
extern SettingT<GameSettingCollection> fCombatPathingHeightOffsetMult;
namespace ActorUtils { void ApplyActorRotation(const NiPoint3 &arActorRotation, NiPoint3 &arVector); }
namespace ActorUtils { void ApplyActorRotationInverse(const NiPoint3 &arActorRotation, NiPoint3 &arVector); }

SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);

float CombatUtilities::GetAttackerTargetExtents(const Actor *apAttacker, const Actor *apTarget) {
    float extra = apTarget ? const_cast<Actor *>(apTarget)->GetForwardLength() : 0.0f;
    return const_cast<Actor *>(apAttacker)->GetForwardLength() + extra;
}

float CombatUtilities::GetAttackerTargetCollisionExtents(TESObjectREFR *apAttacker, TESObjectREFR *apTarget) {
    float fextents;
    if (apAttacker)
        fextents = GetForwardCollisionExtent(*apAttacker);
    else
        fextents = 0.0f;
    float xmm = 0.0f;
    if (apTarget)
        xmm = GetForwardCollisionExtent(*apTarget);
    return xmm + fextents;
}

bool CombatUtilities::IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData,
    float afAngleMult, float *afDelta, bool abStriking) {
    NiPoint3 actorRotation;
    return IsTargetWithinStrikeAngle(apAttacker, apTarget, apAttacker->GetLocationOnReference(),
        apAttacker->GetActorRotation(actorRotation), apTarget->GetLocationOnReference(), apAttackData, afAngleMult, afDelta, abStriking);
}

unsigned __int64 CombatUtilities::GetMovementCollisionLayers() {
    return bhkCollisionFilter::QInstance().GetCollisionFlags(L_CHARCONTROLLER) & 0xFFFFFFFFFE2FAECF;
}

bool CombatUtilities::CalculateMovementLOS(Actor &arActor, const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation,
    NiPoint3 *apHitLocation, TESObjectREFR **apRefHit, float *apDistanceFraction) {
    return CalculateLOSInternal(&arActor, arStartLocation, arEndLocation,
        bhkCollisionFilter::QInstance().GetCollisionFlags(L_CHARCONTROLLER) & 0xFFFFFFFFFE2FAECF, apHitLocation, apRefHit,
        apDistanceFraction);
}

bool CombatUtilities::CalculateMovementLOS(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation,
    const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR **apRefHit, float *apDistanceFraction) {
    TESObjectREFR *phitRef = 0;
    return CalculateLOSInternal(&arActor, arStartLocation, arEndLocation,
        bhkCollisionFilter::QInstance().GetCollisionFlags(L_CHARCONTROLLER) & 0xFFFFFFFFFE2FAECF, apHitLocation,
        apRefHit ? apRefHit : &phitRef, apDistanceFraction) || (apRefHit ? *apRefHit == &arTargetRef : phitRef == &arTargetRef);
}

bool CombatUtilities::CalculateObstacleLOS(const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation,
    TESObjectREFR **apRefHit, float *apDistanceFraction) {
    return CalculateLOSInternal(0, arStartLocation, arEndLocation,
        bhkCollisionFilter::QInstance().GetCollisionFlags(L_CHARCONTROLLER) & 0xFFFFFFFFBE2FAECF, apHitLocation, apRefHit,
        apDistanceFraction);
}

bool CombatUtilities::CalculateProjectileTrajectory(const Projectile &arProjectile, const NiPoint3 &arLocation, float afHeading,
    NiPoint3 &arTrajectoryLocation) {
    NiPoint3 projectileVelocity;
    arProjectile.GetLinearVelocity(projectileVelocity);
    float scale = arProjectile.GetGravity();
    return CalculateProjectileTrajectory(arProjectile.GetLocationOnReference(), projectileVelocity, scale, arLocation, afHeading,
        arTrajectoryLocation);
}

float CombatUtilities::GetTargetRadius(TESObjectREFR *apTarget) {
    if (apTarget) {
        TESObjectREFR *pREFR = apTarget->GetFormTypeAsChar() == 65 ? apTarget : 0;
        if (pREFR)
            return static_cast<Actor *>(pREFR)->GetRadius();
        return apTarget->GetModelBoundSize();
    }
    return 0.0f;
}

CheckMagicFunctor::CheckMagicFunctor(CombatFlagsT<int> aFlags) : Flags(aFlags) {}

bool CheckMagicFunctor::QMagic() const {
    return (Flags.QFlags() & ~0x7FFFFFFF) != 0;
}

bool CombatUtilities::IsDangerousExplosion(BGSExplosion *apExplosion) {
    if (!apExplosion)
        return false;
    float fdamage = apExplosion->GetDamage();
    float fradius = fDangerousProjectileExplosionDamage.uValue.f;
    if (fdamage < fradius)
        return false;
    float distance = CombatFormulas::CalcExplosionDamageDistance(apExplosion->GetInnerRadius(), apExplosion->GetOuterRadius(), fdamage,
        fradius);
    if (distance < fDangerousProjectileExplosionRadius.uValue.f)
        return false;
    return true;
}

void CombatUtilities::CalculateAnticipatedLocation(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation) {
    if (afTime < fCombatAnticipatedLocationMinTime.uValue.f) {
        arLocation = apRef->GetLocationOnReference();
        return;
    }
    TESObjectREFR *rcx = 0;
    if (apRef->GetFormTypeAsChar() == ACHR_ID)
        rcx = apRef;
    if (!CalculateAnticipatedPathLocation(static_cast<Actor *>(rcx), afTime, arLocation))
        CalculateAnticipatedLocationSimple(apRef, afTime, arLocation);
}

namespace CombatNavmeshUtilities {

bool CheckNavmeshLineOfSightFilter::operator()(const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle,
                                             const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle2,
                                             EDGE_EXTRA_INFO_TYPE aeEDGE_EXTRA_INFO_TYPE) const {
    return static_cast<unsigned int>(aeEDGE_EXTRA_INFO_TYPE - 1) > 1;
}

bool CheckPathingLineOfSightFilter::operator()(const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle,
                                             const BSFastNavmeshEdgeHandle &arFastNavmeshEdgeHandle2,
                                             EDGE_EXTRA_INFO_TYPE aeEDGE_EXTRA_INFO_TYPE) const {
    return aeEDGE_EXTRA_INFO_TYPE != EIT_LEDGE_UP;
}

}  // namespace CombatNavmeshUtilities

CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter::CheckStraightPathLineOfSightFilter(TESObjectREFR *apRef) {
    TESObjectREFR *pass = apRef->GetFormTypeAsChar() == ACHR_ID ? apRef : 0;
    Setup(apRef->IsActor());
}

bool CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter::operator()(const BSFastNavmeshEdgeHandle &arStartEdge,
    const BSFastNavmeshEdgeHandle &arEndEdge, EDGE_EXTRA_INFO_TYPE aEdgeType) const {
    if (const_cast<CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter *>(this)->CanCrossEdge(arStartEdge, arEndEdge)
        && static_cast<unsigned int>(aEdgeType - 1) > 1)
        return true;
    return false;
}

bool CombatUtilities::CheckNavmeshLocation(const BSPathingLocation &arLocation, float afRadius, unsigned char aucTraversalFlags) {
    BSPathingLocation location = arLocation;
    return CheckNavmeshLocation(location, afRadius, aucTraversalFlags);
}

bool CombatUtilities::CheckStraightPath(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed,
    float afMinDistance) {
    bool bresult = false;
    if (CheckStraightPathNavmesh(apRef, arStartLocation, arEndLocation, afMinDistance)) {
        if (CheckStraightPathObstacles(apRef, arStartLocation, arEndLocation, afSpeed, afMinDistance))
            bresult = true;
    }
    return bresult;
}

bool CombatUtilities::CheckStraightPathFast(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation,
    float afSpeed, float afMinDistance) {
    bool bresult = false;
    if (CheckStraightPathNavmeshFast(apRef, arStartLocation, arEndLocation, afMinDistance)) {
        if (CheckStraightPathObstacles(apRef, arStartLocation, arEndLocation, afSpeed, afMinDistance))
            bresult = true;
    }
    return bresult;
}

float CombatUtilities::CalculatePathingHeightOffset(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2, float afLocationHeight1,
    float afLocationHeight2) {
    float fheightOffset = arLocation1.z;
    float bZ = arLocation2.z;
    float gap;
    if (fheightOffset + afLocationHeight1 < bZ) {
        gap = bZ - fheightOffset - afLocationHeight1;
    } else if (bZ + afLocationHeight2 < fheightOffset)
        gap = fheightOffset - bZ - afLocationHeight2;
    else
        gap = 0.0f;
    return fCombatPathingHeightOffsetMult.uValue.f * gap;
}

float CombatUtilities::CalculatePathingDistanceSquared(const Actor *apActor, const NiPoint3 &arLocation, float afLocationHeight) {
    return CalculatePathingDistanceSquared(apActor->GetLocationOnReference(), arLocation, const_cast<Actor *>(apActor)->GetHeight(),
        afLocationHeight);
}

float CombatUtilities::CalculatePathingDistanceSquared(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2,
    float afLocationHeight1, float afLocationHeight2) {
    float fheightOffset = arLocation1.x - arLocation2.x;
    float dy = arLocation1.y - arLocation2.y;
    float dz;
    if (arLocation1.z + afLocationHeight1 < arLocation2.z) {
        dz = arLocation2.z - arLocation1.z - afLocationHeight1;
    } else if (arLocation2.z + afLocationHeight2 < arLocation1.z)
        dz = arLocation1.z - arLocation2.z - afLocationHeight2;
    else
        dz = 0.0f;
    float scaled = fCombatPathingHeightOffsetMult.uValue.f * dz;
    return fheightOffset * fheightOffset + dy * dy + scaled * scaled;
}

float CombatUtilities::CalculateAnticipatedDistance(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime) {
    return BSSqrt(CalculateAnticipatedDistanceSquared(apRef1, apRef2, afTime));
}

float CombatUtilities::CalculateAnticipatedMeleeDistanceSquared(Actor *apAttacker, Actor *apTarget, float afTime) {
    NiPoint3 targetAnticipatedLocation;
    NiPoint3 attackerAnticipatedLocation;
    Actor *pActor;
    float fdistanceSquared;
    float t;
    unsigned char uiValue;
    unsigned __int64 r;
    float fValue;
    float otherT;
    unsigned char newT;
    unsigned __int64 otherR;
    float newR;
    if (apAttacker) {
        if (apTarget) {
            if (afTime < fCombatAnticipatedLocationMinTime.uValue.f) {
                fdistanceSquared = apAttacker->GetLocationOnReference().y;
                attackerAnticipatedLocation.x = apAttacker->GetLocationOnReference().x;
                t = apAttacker->GetLocationOnReference().z;
                attackerAnticipatedLocation.y = fdistanceSquared;
                attackerAnticipatedLocation.z = t;
            } else {
                uiValue = apAttacker->GetFormTypeAsChar();
                r = CalculateAnticipatedPathLocation(uiValue == 65 ? apAttacker : 0, afTime, attackerAnticipatedLocation);
                if (!r)
                    CalculateAnticipatedLocationSimple(apAttacker, afTime, attackerAnticipatedLocation);
            }
            if (afTime < fCombatAnticipatedLocationMinTime.uValue.f) {
                fValue = apTarget->GetLocationOnReference().y;
                targetAnticipatedLocation.x = apTarget->GetLocationOnReference().x;
                otherT = apTarget->GetLocationOnReference().z;
                targetAnticipatedLocation.y = fValue;
                targetAnticipatedLocation.z = otherT;
                pActor = 0;
            } else {
                newT = apTarget->GetFormTypeAsChar();
                otherR = CalculateAnticipatedPathLocation(newT == 65 ? apTarget : 0, afTime, targetAnticipatedLocation);
                if (!otherR)
                    CalculateAnticipatedLocationSimple(apTarget, afTime, targetAnticipatedLocation);
                pActor = newT == 65 ? apTarget : 0;
            }
            newR = CalculateMeleeDistanceSquared(apAttacker, attackerAnticipatedLocation, apTarget, targetAnticipatedLocation);
            return newR;
        }
        return 0.0f;
    }
    return 0.0f;
}

float CombatUtilities::CalculateDistanceSquared(const TESObjectREFR *apRef, const BGSWorldLocation &arWorldLoc) {
    BGSWorldLocation refWorldLoc = const_cast<TESObjectREFR *>(apRef)->GetWorldLocation();
    return refWorldLoc.GetDistanceSquared(arWorldLoc);
}

float CombatUtilities::CalculateDistanceSquared(const BGSWorldLocation &arWorldLoc1, const BGSWorldLocation &arWorldLoc2) {
    return arWorldLoc1.GetDistanceSquared(arWorldLoc2);
}

float CombatUtilities::CalculateMeleeDistanceSquared(const Actor *apAttacker, const Actor *apTarget) {
    return CalculateMeleeDistanceSquared(apAttacker, apAttacker->GetLocationOnReference(), apTarget, apTarget->GetLocationOnReference());
}

bool CombatUtilities::IsActorMovingAway(Actor *apActor, Actor *apTarget) {
    return IsActorMovingAway(apActor, apTarget->GetLocationOnReference());
}

bool CombatUtilities::IsActorMovingToward(Actor *apActor, Actor *apTarget) {
    return IsActorMovingToward(apActor, apTarget->GetLocationOnReference());
}

float CombatUtilities::CalculateVelocityAngle(TESObjectREFR *apRef, const NiPoint3 &arLocation) {
    float fangle = -FLT_MAX;
    if (apRef) {
        NiPoint3 velocity;
        NiPoint3 locationVec;
        apRef->GetLinearVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > 9.999999e-09f) {
            locationVec.x = arLocation.x - apRef->GetLocationOnReference().x;
            locationVec.y = arLocation.y - apRef->GetLocationOnReference().y;
            locationVec.z = arLocation.z - apRef->GetLocationOnReference().z;
            float fvelocityAngle = velocity.GetUnclampedZAngleFromVector();
            float flocationAngle = locationVec.x == 0.0f
                && locationVec.y == 0.0f ? fvelocityAngle : locationVec.GetUnclampedZAngleFromVector();
            float delta = GetAngleDelta(flocationAngle, fvelocityAngle);
            fangle = delta < 0.0f ? -delta : delta;
        }
    }
    return fangle;
}

NiPoint3 &CombatUtilities::CalculateHeadingVector(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector) {
    arHeadingVector.y = 1.0f;
    arHeadingVector.z = 0.0f;
    arHeadingVector.x = 0.0f;
    BSUtilities::RotateVector(arHeadingVector, -afLookingAngle, 0);
    BSUtilities::RotateVector(arHeadingVector, -afHeadingAngle, 2);
    return arHeadingVector;
}

NiPoint3 &CombatUtilities::CalculateHeadingVector(float afAimHeadingAngle, float afAimLookingAngle, const NiPoint3 &arActorRotation,
    NiPoint3 &arHeadingVector) {
    arHeadingVector.x = 0.0f;
    arHeadingVector.y = 1.0f;
    arHeadingVector.z = 0.0f;
    BSUtilities::RotateVector(arHeadingVector, -afAimLookingAngle, 0);
    BSUtilities::RotateVector(arHeadingVector, -afAimHeadingAngle, 2);
    ActorUtils::ApplyActorRotation(arActorRotation, arHeadingVector);
    return arHeadingVector;
}

bool CombatUtilities::IsPrimaryItem(const BGSObjectInstance &arItem) {
    if (arItem.QObject()->GetFormType() == WEAP_ID) {
        const TESObjectWEAP *pweapon = static_cast<const TESObjectWEAP *>(arItem.QObject());
        if (pweapon->IsThrownWeapon() || pweapon->QSecondaryWeapon(static_cast<const TESObjectWEAP::InstanceData *>(arItem.QInstanceData())))
            return false;
    }
    return true;
}

float CombatUtilities::CalculateMovementAngle(const NiPoint3 &arLocation, const NiPoint3 &arDestination,
    const NiPoint3 &arReferenceLocation) {
    NiPoint2 referenceVec(arReferenceLocation.x - arLocation.x, arReferenceLocation.y - arLocation.y);
    NiPoint2 directionVec(arDestination.x - arLocation.x, arDestination.y - arLocation.y);
    directionVec.Unitize();
    referenceVec.Unitize();
    float fdot = directionVec.Dot(referenceVec);
    float fRecip;
    if (fdot > 1.0f) {
        fRecip = 1.0f;
    } else if (fdot < -1.0f)
        fRecip = -1.0f;
    else
        fRecip = fdot;
    return acosf(fRecip);
}

void CombatUtilities::GetAimAnglesFromVector(const NiPoint3 &arVector, float &arfHorizontalAngle, float &arfVerticalAngle) {
    float fHorizontal = 0.0f;
    if (arVector.ValidZAngle())
        fHorizontal = arVector.GetUnclampedZAngleFromVector();
    arfHorizontalAngle = fHorizontal;
    float fZ = arVector.z;
    float fSin = fZ / arVector.Length();
    float fPitch;
    if (fSin > -1.0f) {
        if (fSin < 1.0f)
            fPitch = asinf(fSin);
        else
            fPitch = NI_HALF_PI;
    } else {
        fPitch = -NI_HALF_PI;
    }
    arfVerticalAngle = -fPitch;
    if (arfHorizontalAngle > 3.1415927f) {
        arfHorizontalAngle = fmodf(arfHorizontalAngle - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (arfHorizontalAngle < -3.1415927f)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - -3.1415927f, 6.2831855f) + 3.1415927f;
}

void CombatUtilities::GetAimAnglesFromVector(const NiPoint3 &arVector, const NiPoint3 &arActorRotation, float &arfHorizontalAngle,
    float &arfVerticalAngle) {
    NiPoint3 vector;
    vector = arVector;
    ActorUtils::ApplyActorRotationInverse(arActorRotation, vector);
    GetAimAnglesFromVector(vector, arfHorizontalAngle, arfVerticalAngle);
}
