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
    BSPathingGoal(const BSPathingGoal & arGoal);
    BSPathingGoal();
    ~BSPathingGoal();
    const BSPathingGoal & operator=(const BSPathingGoal & arGoal);
    BSPathingGoal::GOAL_RADIUS_TYPE QRadiusType() const;
    void SetRadiusType(BSPathingGoal::GOAL_RADIUS_TYPE aeType);
    void SetGoalRadius(float afRadius, BSPathingGoal::GOAL_RADIUS_TYPE aeType);
    void SetGoalRadius(float afRadius);
    float QGoalRadius() const { return fGoalRadius; }
    BSPathingGoal::GOAL_HEIGHT_TYPE QHeightType() const;
    void SetHeightType(BSPathingGoal::GOAL_HEIGHT_TYPE aeType);
    BSPathingGoal::FACE_TARGET_TYPE QTargetType() const;
    void SetTargetType(BSPathingGoal::FACE_TARGET_TYPE aeType);
    bool HasFaceTarget() const;
    bool HasGoalAngle() const;
    void ClearFaceTarget();
    float GetGoalAngleToFace(float afOnFailureValue) const;
    void SetFaceTarget(const BSPathingFaceTarget & arTarget);
    float GetZAngle(const NiPoint3 & arLocation, float afOnFailureValue) const;
    void ComputeTargetAngle(const NiPoint3 & arLocation, const NiPoint3 & arEuler, float afLookingHeight, NiPoint3 & arRetAngle) const;
    void SetFacingTargetAngle(float);
    void ExtractFaceTarget(BSPathingFaceTarget & arOutFaceTarget) const;
    void SetLocation(const BSPathingLocation & aDestination);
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
    void SetAngleToFace(float afTargetAngle, float afTolerance);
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
