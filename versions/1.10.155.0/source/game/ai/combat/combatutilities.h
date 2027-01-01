#pragma once
#include "bscore/bscoremath.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class Actor;
class BGSAttackData;
class BGSEncounterZone;
class BGSExplosion;
class BGSObjectInstance;
class BGSProjectile;
class BGSWorldLocation;
class BSPathingLocation;
class CombatRange;
class NiAVObject;
class NiColorA;
class NiPoint2;
class Projectile;
class TESForm;
class TESObjectREFR;
class bhkPickData;
struct BSFastNavmeshEdgeHandle;
template <class T> class BGSObjectInstanceT;

class CombatUtilities {
public:
    // The square of a distance, to compare with a distance. The offset is the part of the distance that lies in the two objects.
    class CheckDistanceProxy {
    public:
        CheckDistanceProxy(float afDistanceSquared, float afOffsetDistance)
            : fDistanceSquared(afDistanceSquared), fOffsetDistance(afOffsetDistance) {}
        bool operator>(float afDistance) const { return fDistanceSquared > SquareDistance(afDistance); }
        bool operator>=(float afDistance) const { return fDistanceSquared >= SquareDistance(afDistance); }
        bool operator<(float afDistance) const { return fDistanceSquared < SquareDistance(afDistance); }
        bool operator<=(float afDistance) const { return fDistanceSquared <= SquareDistance(afDistance); }
    protected:
        float SquareDistance(float afDistance) const { return (afDistance + fOffsetDistance) * (afDistance + fOffsetDistance); }
        float fDistanceSquared;
        float fOffsetDistance;
    };
    static void Init();
    static float GetWorldGravity() { return fWorldGravity; }
    static Actor *GetFacingTarget(Actor *apAttacker, float afRadius, BGSAttackData *apAttackData);
    static bool CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget);
    static float GetForwardExtent(const TESObjectREFR &arRef);
    static float GetForwardCollisionExtent(const TESObjectREFR &arRef);
    static float GetAttackerTargetExtents(const Actor *apAttacker, const Actor *apTarget);
    static float GetAttackerTargetExtents(const TESObjectREFR *apAttacker, const TESObjectREFR *apTarget);
    static float GetAttackerTargetCollisionExtents(TESObjectREFR *apAttacker, TESObjectREFR *apTarget);
    static float GetWeaponReach(Actor *apAttacker, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
    static float GetAngleToTarget(Actor *apAttacker, Actor *apTarget, float &afDeltaX);
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR *apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR *apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
    static float GetTargetRadius(TESObjectREFR *apTarget);
    static NiPoint3 GetAngleToProjectedTarget(NiPoint3 aStartLocation, TESObjectREFR *apTarget, float afSpeed, float afGravity,
                                              ACTOR_LOS_LOCATION aeLOSLocation);
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 apTarget, NiPoint3 afProjectileSpeed,
                                               float afProjectileGravity, float aeLOSLocation, bool abHighArc);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartLocation, TESObjectREFR *apTarget, float afProjectileSpeed,
                                               float afProjectileGravity, ACTOR_LOS_LOCATION aeLOSLocation, bool abHighArc);
    static float CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem);
    static float FindAngleOfProjectile(NiPoint3 akToTarget, float afSpeed, float afProjectileGravity, bool abHighArc);
    static float FindAngleOfProjectile(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot);
    static float ComputeProjectileTime(BGSProjectile *apProjectile, NiPoint3 aStartPoint, NiPoint3 aTargetedPoint, bool abHighArc,
                                       float afSpeed);
    static float ComputeProjectileTime(Projectile *afDeltaXY, NiPoint3 afAngle, bool afSpeed);
    static float ComputeProjectileTime(float afDeltaXY, float afAngle, float afSpeed);
    static float GetProjectileMaximumRange(BGSProjectile *apProjectile, float afProjectileSpeed);
    static bool CalculateProjectileTrajectory(const NiPoint3 &arProjectileLocation, const NiPoint3 &arProjectileVelocity,
                                              float afProjectileGravity, const NiPoint3 &arLocation, float afHeading, NiPoint3 &arTrajectoryLocation);
    static bool CalculateProjectileTrajectory(const Projectile &arProjectile, const NiPoint3 &arLocation, float afHeading,
                                              NiPoint3 &arTrajectoryLocation);
    static void CalculateProjectileTrajectory(const NiPoint3 &arProjectileLocation, const NiPoint3 &arProjectileVelocity,
                                              float afProjectileGravity, float afTime, NiPoint3 &arTrajectoryLocation);
    static void CalculateProjectileTrajectory(const Projectile &arProjectile, float afTime, NiPoint3 &arTrajectoryLocation);
    static void CalculateClosestProjectileLocation(const Projectile &arProjectile, const NiPoint3 &arLocation, float afTime,
                                                   NiPoint3 &arProjectileLocation);
    static bool IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, const NiPoint3 &arAttackerLocation,
                                          const NiPoint3 &arAttackerRotation, const NiPoint3 &arTargetLocation, BGSAttackData *apAttackData, float afAngleMult, float *afDelta, bool abStriking);
    static bool IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData, float afAngleMult,
                                          float *afDelta, bool abStriking);
    static bool IsTargetWithinFiringArc(Actor *apAttacker, const NiPoint3 &arReleaseLocation, const NiPoint3 &arTargetLocation,
                                        float afArcAngle, float afLookingAngle);
    static bool CalculateProjectileLOS(Actor *apActor, BGSProjectile *apProjectile, float afProjectileSpeed,
                                       const NiPoint3 &arStartLocation, const NiPoint3 &arTargetedPoint, NiPoint3 *apHitLocation, TESObjectREFR ** apRefHit, float *apDistanceFraction);
    static NiAVObject *CalculateProjectileLOS(Actor *apActor, BGSProjectile *apProjectile, bhkPickData &arPickData);
    static unsigned __int64 GetMovementCollisionLayers();
    static bool CalculateMovementLOS(Actor &arActor, const TESObjectREFR &arTargetRef, const NiPoint3 &arStartLocation,
                                     const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation, TESObjectREFR ** apRefHit, float *apDistanceFraction);
    static bool CalculateMovementLOS(Actor &arActor, const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation,
                                     NiPoint3 *apHitLocation, TESObjectREFR ** apRefHit, float *apDistanceFraction);
    static bool CalculateObstacleLOS(const NiPoint3 &arStartLocation, const NiPoint3 &arEndLocation, NiPoint3 *apHitLocation,
                                     TESObjectREFR ** apRefHit, float *apDistanceFraction);
    static bool CalculateLOS(Actor *apAttacker, TESObjectREFR *apTarget, const NiPoint3 &arAttackerLocation,
                             const NiPoint3 &arTargetLocation, int aiCollisionLayer);
    static bool CalculateExactLOS(Actor *apAttacker, TESObjectREFR *apTarget, const NiPoint3 &arAttackerLOSLocation,
                                  const NiPoint3 &arTargetLOSLocation, int aiCollisionLayer);
    static bool CheckLOS(Actor &arActor, Actor &arTarget);
    static bool IsActorUsingUnarmed(Actor *apActor);
    static bool IsActorUsingMelee(Actor *apActor);
    static bool IsActorUsingMagic(Actor *apActor);
    static bool IsActorUsingRanged(Actor *apActor);
    static bool IsActorFightingTarget(Actor *apActor, Actor *apTarget);
    static bool IsActorEngagingTarget(Actor *apActor, Actor *apTarget);
    static bool IsActorThreateningTarget(Actor *apActor, Actor *apTarget);
    static bool CanActorExistInTargetSpace(Actor *apActor, Actor *apTarget);
    static bool CanActorExistInSpace(Actor *apActor, const BGSWorldLocation &arWorldLocation);
    static bool IsDangerousExplosion(BGSExplosion *apExplosion);
    static void AddLOSDebugGeometry(bhkPickData &arPickData, float afRadius, NiColorA *apLOSColor, NiColorA *apHitColor);
    static void CalculateAnticipatedLocationSimple(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
    static void CalculateAnticipatedLocation(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
    static float CalculateAnticipatedLocationAndHeading(Actor *apActor, float afTime, NiPoint3 &arLocation);
    static void CalculateAnticipatedLocationAndAim(Actor *apActor, float afTime, NiPoint3 &arLocation, NiPoint3 &arRotation,
                                                   NiPoint2 &arAimAngles);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle &arEdge, unsigned char aucTraversalFlags,
                                BSFastNavmeshEdgeHandle &arMatchingEdge);
    static bool CanTraverseEdge(const BSFastNavmeshEdgeHandle &arEdge, unsigned char aucTraversalFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation &arLocation, float afRadius, unsigned char aucTraversalFlags);
    static bool CheckNavmeshLocation(BSPathingLocation &arLocation, float afRadius, unsigned char aucTraversalFlags);
    static bool FindValidNavmeshLocation(BSPathingLocation &arLocation, float afRadius, unsigned char aucTraversalFlags,
                                         BSPathingLocation &arValidLocation);
    static bool FindValidNavmeshLocation(BSPathingLocation &arLocation, float afRadius, unsigned char aucTraversalFlags) {
        return FindValidNavmeshLocation(arLocation, afRadius, aucTraversalFlags, arLocation);
    }
    static bool CheckNavmeshLineOfSight(BSPathingLocation &arStartLocation, const NiPoint3 &arEndLocation,
                                        BSPathingLocation &arIntersection);
    static bool CheckNavmeshLineOfSight(BSPathingLocation &arStartLocation, const NiPoint3 &arEndLocation);
    static bool CheckPathingLineOfSight(BSPathingLocation &arStartLocation, const NiPoint3 &arEndLocation,
                                        BSPathingLocation &arIntersection);
    static bool CheckStraightPath(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed,
                                  float afMinDistance);
    static bool CheckStraightPathFast(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed,
                                      float afMinDistance);
    static bool CheckStraightPathNavmesh(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation,
                                         float afMinDistance);
    static bool CheckStraightPathNavmeshFast(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation,
                                             float afMinDistance);
    static bool CheckStraightPathObstacles(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed,
                                           float afMinDistance);
    static float CalculatePathingHeightOffset(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2, float afLocationHeight1,
                                              float afLocationHeight2);
    static float CalculatePathingDistanceSquared(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2, float afLocationHeight1,
                                                 float afLocationHeight2);
    static float CalculatePathingDistanceSquared(const Actor *apActor, const NiPoint3 &arLocation, float afLocationHeight);
    static float CalculateAnticipatedDistance(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR *apRef1, TESObjectREFR *apRef2, float afTime);
    static float CalculateAnticipatedMeleeDistanceSquared(Actor *apAttacker, Actor *apTarget, float afTime);
    static float CalculateDistanceSquared(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2) {
        return (arLocation1 - arLocation2).SqrLength();
    }
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const NiPoint3 &apRef2);
    static float CalculateDistanceSquared(const BGSWorldLocation &apRef1, const BGSWorldLocation &apRef2);
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const BGSWorldLocation &apRef2);
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
    static float CalculateXYDistanceSquared(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2) {
        float fdeltaX = arLocation1.x - arLocation2.x;
        float fdeltaY = arLocation1.y - arLocation2.y;
        return fdeltaX * fdeltaX + fdeltaY * fdeltaY;
    }
    template <class T, class U>
    static float CalculateDistance(const T &arArg1, const U &arArg2) {
        return BSSqrt(CalculateDistanceSquared(arArg1, arArg2));
    }
    template <class T, class U>
    static float CalculateXYDistance(const T &arArg1, const U &arArg2) {
        return BSSqrt(CalculateXYDistanceSquared(arArg1, arArg2));
    }
    static float CalculateMeleeDistanceSquared(const Actor *apAttacker, const NiPoint3 &arAttackerLocation, const Actor *apTarget,
                                               const NiPoint3 &arTargetLocation);
    static float CalculateMeleeDistanceSquared(const Actor *apAttacker, const Actor *apTarget);
    static float CalculateMeleeRange(const Actor *apAttacker, const Actor *apTarget) {
        return BSMAX(BSSqrt(CalculateMeleeDistanceSquared(apAttacker, apTarget) - GetAttackerTargetExtents(apAttacker, apTarget)), 0.0f);
    }
    static float CalculateBoundDistanceSquared(const TESObjectREFR &arRef1, const NiPoint3 &arRef2);
    static float CalculateBoundDistanceSquared(const TESObjectREFR &arRef1, const TESObjectREFR &arRef2);
    static bool IsActorMovingAway(Actor *apActor, const NiPoint3 &apTarget);
    static bool IsActorMovingAway(Actor *apActor, Actor *apTarget);
    static bool IsActorMovingToward(Actor *apActor, const NiPoint3 &apTarget);
    static bool IsActorMovingToward(Actor *apActor, Actor *apTarget);
    static bool IsTargetIncapacitated(Actor *apTarget);
    static float CalculateRelativeVelocity(TESObjectREFR *apRef, const NiPoint3 &arLocation);
    static float CalculateVelocityAngle(TESObjectREFR *apRef, const NiPoint3 &arLocation);
    static float CalculateRelativeDistance(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2, const NiPoint3 &arReferenceLocation);
    static NiPoint3 &CalculateHeadingVector(float afAimHeadingAngle, float afAimLookingAngle, const NiPoint3 &arActorRotation,
                                            NiPoint3 &arHeadingVector);
    static NiPoint3 &CalculateHeadingVector(float afHeadingAngle, float afLookingAngle, NiPoint3 &arHeadingVector);
    static NiPoint3 &CalculateHeadingVector(float afHeadingAngle, NiPoint3 &arHeadingVector);
    static bool CheckEncounterZoneBoundary(BGSEncounterZone *apActor, BGSEncounterZone *apDestinationZone);
    static bool CheckEncounterZoneBoundary(Actor *apActor, BGSEncounterZone *apDestinationZone);
    static void CalculateItemRanges(Actor *apAttacker, const BGSObjectInstance &arItem, CombatRange &arRange, TESForm *apSecondaryItem);
    static float CalculateItemMaxRange(Actor *apAttacker, const BGSObjectInstance &arItem, TESForm *apSecondaryItem);
    static float CalculateItemAccurateRange(Actor &arAttacker, TESObjectREFR *apTarget, const BGSObjectInstance &arItem,
                                            TESForm *apSecondaryItem);
    static float CalculateItemDPS(Actor *apAttacker, const BGSObjectInstance &arItem, TESForm *apSecondaryItem, Actor *apTarget);
    static bool IsOffensiveItem(const BGSObjectInstance &arItem);
    static bool IsPrimaryItem(const BGSObjectInstance &arItem);
    static bool IsSecondaryItem(const BGSObjectInstance &arItem);
    static float CalculateAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
    static float CalculateAccurateAttackRange(Actor &arAttacker, TESObjectREFR *apTarget);
    static float CalculateMeleeAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
    static float CalculatePhysicalAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
    static float CalculatePrimaryAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
    static float CalculateItemAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
    static bool IsInAttackRange(Actor *apAttacker, TESObjectREFR *apTarget, float afAdditionalRange);
    static float CalculateDesiredAttackRange(Actor *apAttacker, TESObjectREFR *apTarget);
    static float CalculateMovementAngle(const NiPoint3 &arLocation, const NiPoint3 &arDestination, const NiPoint3 &arReferenceLocation);
    static bool CheckMovementAngle(float afMovementAngle, float afMaxAngle);
    static bool CheckMovementAngle(const NiPoint3 &arLocation, const NiPoint3 &arDestination, const NiPoint3 &arReferenceLocation,
                                   float afMaxAngle);
    static bool CheckLocationBetween(const NiPoint3 &arLocation, const NiPoint3 &arStart, const NiPoint3 &arEnd);
    static bool CheckLocationSide(const NiPoint3 &arStartLocation, const NiPoint3 &arVector, const NiPoint3 &arLocation);
    static COMBAT_DIRECTION GetCombatDirection(float afDirection);
    static void GetAimAnglesFromVector(const NiPoint3 &arVector, const NiPoint3 &arActorRotation, float &arfHorizontalAngle,
                                       float &arfVerticalAngle);
    static void GetAimAnglesFromVector(const NiPoint3 &arVector, float &arfHorizontalAngle, float &arfVerticalAngle);
    static bool CheckFiringArc(const NiPoint3 &arFireLocation, const NiPoint3 &arTargetLocation, float afHeading,
                               float afMaxHorizontalAngle);

    template <class T, class U>
    static CheckDistanceProxy CheckDistance(const T &arArg1, const U &arArg2) {
        return CheckDistanceProxy(CalculateDistanceSquared(arArg1, arArg2), 0.0f);
    }
    // In spite of its name with the height too
    template <class T, class U>
    static CheckDistanceProxy CheckXYDistance(const T &arArg1, const U &arArg2) {
        return CheckDistanceProxy(CalculateDistanceSquared(arArg1, arArg2), 0.0f);
    }
    template <class T, class U>
    static bool CheckDistanceBetween(const T &arArg1, const U &arArg2, float afMinDistance, float afMaxDistance) {
        float fdistanceSquared = CalculateDistanceSquared(arArg1, arArg2);
        return fdistanceSquared >= afMinDistance * afMinDistance && fdistanceSquared <= afMaxDistance * afMaxDistance;
    }
    template <class T, class U>
    static CheckDistanceProxy CheckBoundDistance(const T &arArg1, const U &arArg2) {
        return CheckDistanceProxy(CalculateBoundDistanceSquared(arArg1, arArg2), 0.0f);
    }
    // Is the first closer to the third than the second?
    template <class T, class U, class V>
    static bool CheckDistanceCloser(const T &arArg1, const U &arArg2, const V &arArg3) {
        return CalculateDistanceSquared(arArg1, arArg3) < CalculateDistanceSquared(arArg2, arArg3);
    }
    static CheckDistanceProxy CheckRange(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2) {
        return CheckDistanceProxy(CalculateDistanceSquared(apRef1, apRef2), GetAttackerTargetExtents(apRef1, apRef2));
    }
    static CombatUtilities::CheckDistanceProxy CheckMeleeDistance(const Actor *apAttacker, const NiPoint3 &arAttackerLocation,
                                                                  const Actor *apTarget, const NiPoint3 &arTargetLocation);
    static CheckDistanceProxy CheckMeleeDistance(const Actor *apAttacker, const Actor *apTarget) {
        return CheckDistanceProxy(CalculateMeleeDistanceSquared(apAttacker, apTarget), 0.0f);
    }
    static CheckDistanceProxy CheckMeleeRange(const Actor *apAttacker, const Actor *apTarget) {
        return CheckDistanceProxy(CalculateMeleeDistanceSquared(apAttacker, apTarget), GetAttackerTargetExtents(apAttacker, apTarget));
    }
    static CheckDistanceProxy CheckPathingDistance(const NiPoint3 &arLocation1, const NiPoint3 &arLocation2, float afLocationHeight1,
                                                   float afLocationHeight2) {
        return CheckDistanceProxy(CalculatePathingDistanceSquared(arLocation1, arLocation2, afLocationHeight1, afLocationHeight2), 0.0f);
    }
    static CombatUtilities::CheckDistanceProxy CheckPathingDistance(const Actor *, const NiPoint3 &, float);
protected:
    static float fWorldGravity;
};
