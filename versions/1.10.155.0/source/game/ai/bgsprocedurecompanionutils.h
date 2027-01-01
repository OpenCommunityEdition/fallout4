#pragma once

class Actor;
class NiPoint3A;

class CompanionWarpUtil {
public:
    CompanionWarpUtil();
    void Initialize(unsigned int aFailCountThreshold, float aPathToStraightLineRatio, unsigned int aFramesToWaitAfterWarp, bool aClearCount);
    void ClearFailCount();
    bool UpdateTrackerAndCheckIfReadyToRun();
    void SetFailThreshold(unsigned int);
    void SetPathToStraightLineFailRatio(float);
    bool ProcessPathFailureWarpRequest(const Actor & aWarpSubject, const Actor & aWarpToTarget, NiPoint3A & aDistanceBehindTarget, bool aCheckLOS);
    bool ProcessPathFailureWarpRequest(const Actor & aWarpSubject, const Actor & aWarpToTarget, float aDistanceBehindTarget, bool aCheckLOS);
    bool CheckDistancesWarpRequest(const Actor & aWarpSubject, const Actor & aWarpToTarget, bool aCheckLOS);
    float GetDistanceToCurrentGoal(const Actor & aActor);
    float CalculatePathToStraightLineRatio(const Actor & aActor, const NiPoint3A & aGoalPoint, float * apDistanceToGoal, float * apDirectDistanceToGoal);
private:
    bool IsInAirCheck(const Actor & aWarpSubject, const Actor & aWarpToTarget) const;
    bool CheckTargetCellForFollowerWarping(const Actor & aWarpToSubject, const Actor & aWarpToTarget);
    bool ProcessWarpRequestInternal(const Actor & aWarpSubject, const Actor & aWarpToTarget, NiPoint3A & aOffsetVector, bool aCheckLOS);
    bool ProcessWarpRequestUsingPathInternal(const Actor & aWarpSubject, const Actor & aWarpToTarget, const float aDistanceRemainingOnPath, bool aCheckLOS);
    bool CheckIsOutOfLos(const Actor & aLOSTarget);
    bool CheckSphereOutOfLos(const NiPoint3A & arPoint, float aRadius);
    float PathToStraightLineFailRatio;  // 0x0
    unsigned short FailCount;  // 0x4
    unsigned short FailThreshold;  // 0x6
    unsigned short FramesToSkip;  // 0x8
    unsigned short FramesToWaitAfterWarp;  // 0xa
};
