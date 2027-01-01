#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerarbiter.h"
#include "bspathfinding/movementplannerarbiter.local.h"

SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);
SettingT<INISettingCollection> bFacePathVectorSC("bFacePathVector:Pathfinding", true);
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);

void MovementPlannerArbiter::SetDataTracker(IMovementAgentDataTracker<IMovementPlannerAgent,
                                            MovementPlannerAgentReturnDataSmallDelta> &arTracker) {
    pDataTracker = &arTracker;
}

namespace {

VelocitySample::VelocitySample(float afHeading, float afSpeed, bool abCheckObstacles) : fHeading(afHeading), fSpeed(afSpeed),
                               bCheckObstacles(abCheckObstacles) {}

}  // namespace
