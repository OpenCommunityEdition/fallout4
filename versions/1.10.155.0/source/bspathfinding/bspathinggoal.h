#pragma once
#include "bspathfinding/bspathinglocation.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingGoal;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSPathingFaceTarget;
struct FindTriangleForLocationFilter;

class BSPathingGoal {
public:
    enum GOAL_RADIUS_TYPE {
        GOAL_RADIUS_NONE,
        GOAL_RADIUS_SOFT,
        GOAL_RADIUS_HARD,
        GOAL_RADIUS_MASK,
    };
    enum FACE_TARGET_TYPE {
        FACE_TARGET_NONE,
        FACE_TARGET_ANGLE = 4,
        FACE_TARGET_POINT = 8,
        FACE_TARGET_POINT_HEADING = 12,
        FACE_TARGET_MASK = 12,
    };
    enum GOAL_HEIGHT_TYPE {
        GOAL_HEIGHT_NONE,
        GOAL_HEIGHT_FIXED = 16,
        GOAL_HEIGHT_MASK = 16,
    };
    BSPathingGoal(const BSPathingGoal & arGoal) :
        TargetPoint(arGoal.TargetPoint),
        fTargetAngleTolerance(arGoal.fTargetAngleTolerance),
        Location(arGoal.Location),
        fZDelta(arGoal.fZDelta),
        fGoalRadius(arGoal.fGoalRadius),
        fNormalizedSpeedAtGoal(arGoal.fNormalizedSpeedAtGoal) {
    }
    BSPathingGoal();
    ~BSPathingGoal() {}
    const BSPathingGoal & operator=(const BSPathingGoal & arGoal) {
        Location = arGoal.Location;
        fZDelta = arGoal.fZDelta;
        fGoalRadius = arGoal.fGoalRadius;
        TargetPoint.x = arGoal.TargetPoint.x;
        TargetPoint.y = arGoal.TargetPoint.y;
        TargetPoint.z = arGoal.TargetPoint.z;
        fTargetAngleTolerance = arGoal.fTargetAngleTolerance;
        fNormalizedSpeedAtGoal = arGoal.fNormalizedSpeedAtGoal;
        return *this;
    }
    BSPathingGoal::GOAL_RADIUS_TYPE QRadiusType() const { return static_cast<BSPathingGoal::GOAL_RADIUS_TYPE>(Location.QClientByte() & 3); }
    void SetRadiusType(BSPathingGoal::GOAL_RADIUS_TYPE aeType) { Location.SetClientByteMasked(aeType, GOAL_RADIUS_MASK); }
    void SetGoalRadius(float afRadius, BSPathingGoal::GOAL_RADIUS_TYPE aeType);
    void SetGoalRadius(float afRadius) { fGoalRadius = afRadius <= 0.0f ? FLT_MAX : afRadius; }
    float QGoalRadius() const { return fGoalRadius; }
    BSPathingGoal::GOAL_HEIGHT_TYPE QHeightType() const {
        return static_cast<BSPathingGoal::GOAL_HEIGHT_TYPE>(Location.QClientByte() & 0x10);
    }
    void SetHeightType(BSPathingGoal::GOAL_HEIGHT_TYPE aeType);
    BSPathingGoal::FACE_TARGET_TYPE QTargetType() const {
        return static_cast<BSPathingGoal::FACE_TARGET_TYPE>(Location.QClientByte() & 0xC);
    }
    void SetTargetType(BSPathingGoal::FACE_TARGET_TYPE aeType) { Location.SetClientByteMasked(aeType, 0xC); }
    bool HasFaceTarget() const { return (Location.QClientByte() & 0xC) != 0; }
    bool HasGoalAngle() const { return (Location.QClientByte() & 0xC) == 4; }
    void ClearFaceTarget() { Location.SetClientByteMasked(0, 0xC); }
    float GetGoalAngleToFace(float afOnFailureValue) const { return GetZAngle(Location.GetLocation(), afOnFailureValue); }
    void SetFaceTarget(const BSPathingFaceTarget & arTarget);
    float GetZAngle(const NiPoint3 & arLocation, float afOnFailureValue) const;
    void ComputeTargetAngle(const NiPoint3 & arLocation, const NiPoint3 & arEuler, float afLookingHeight, NiPoint3 & arRetAngle) const;
    void SetFacingTargetAngle(float);
    void ExtractFaceTarget(BSPathingFaceTarget & arOutFaceTarget) const;
    void SetLocation(const BSPathingLocation & aDestination) {
        unsigned char ucClientByte = Location.QClientByte();
        Location = aDestination;
        Location.SetClientByte(ucClientByte);
    }
    void SetLocationUnused();
    BSPathingLocation & QLocation() { return Location; }
    const BSPathingLocation & QLocation() const { return Location; }
    void ClearLocationTriangleData() { Location.ClearTriangleData(); }
    bool ResolveNavMeshInfo();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter & arFilter) { return Location.ResolveNavMeshInfo(arFilter); }
    bool ResolveToClosestNavmeshAndTriangle();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter & arFilter) {
        return Location.ResolveToClosestNavmeshAndTriangle(arFilter);
    }
    float QZDelta() const { return fZDelta; }
    void SetZDelta(float azDelta) { fZDelta = azDelta; }
    void SetAngleToFace(float afTargetAngle, float afTolerance) {
        SetTargetType(FACE_TARGET_ANGLE);
        TargetPoint.x = afTargetAngle;
        if (afTolerance != FLT_MIN)
            fTargetAngleTolerance = afTolerance;
    }
    void SetPointToFace(const NiPoint3 & arPoint, float afTolerance);
    float QNormalizedSpeedAtGoal() const { return fNormalizedSpeedAtGoal; }
    void SetNormalizedSpeedAtGoal(float afSpeed) { fNormalizedSpeedAtGoal = afSpeed; }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    NiPoint3 TargetPoint;  // 0x0
    float fTargetAngleTolerance;  // 0xc
private:
    BSPathingLocation Location;  // 0x10
    float fZDelta;  // 0x40
    float fGoalRadius;  // 0x44
    float fNormalizedSpeedAtGoal;  // 0x48
};
