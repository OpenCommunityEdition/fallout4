#include "bsmain/xinisetting.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementmanager.h"
#include "bspathfinding/movementselectidleutils.local.h"
#include "bssystem/bsfixedstring.h"

extern const float DEG_5;
extern const float DEG_45;
extern const float DEG_15;

namespace {

SettingT<INISettingCollection> fPathToAnimLengthMaxMultiplierSC("fPathToAnimLengthMaxMultiplier:Pathfinding", 2.0f);
const float fPathSelectRotationAngleEpsilonSC = DEG_15;
const float fIdleSelectMovementAngleMaxDifferenceSC = DEG_45;
const float fIdleSelectMaxAngleDifferenceInPathSC = DEG_5;
SettingT<INISettingCollection> fMaxOffsetFromPathToIgnoreSqrSC("fMaxOffsetFromPathToIgnoreSqr:Pathfinding", 400.0f);
SettingT<INISettingCollection> fMaxPercentDesiredOrientationAngleToTweenS("fMaxPercentDesiredOrientationAngleToTween:Pathfinding", 1.0f);
SettingT<INISettingCollection> fMaxAcceptablePercentDesiredSpeedS("fMaxAcceptablePercentDesiredSpeed:Pathfinding", 2.0f);
SettingT<INISettingCollection> fMaxAcceptablePercentStartSpeedS("fMaxAcceptablePercentStartSpeed:Pathfinding", 2.0f);
SettingT<INISettingCollection> fWeightOfOrientationPercentageToTiesS("fWeightOfOrientationPercentageToTies:Pathfinding", 0.5f);
SettingT<INISettingCollection> fWeightOfMovementAnglePercentageToTiesS("fWeightOfMovementAnglePercentageToTies:Pathfinding", 0.3f);
SettingT<INISettingCollection> fWeightOfSpeedPercentageToTiesS("fWeightOfSpeedPercentageToTies:Pathfinding", 0.2f);
SettingT<INISettingCollection> fWrongRotationalDirectionAdditiveToTiesS("fWrongRotationalDirectionAdditiveToTies:Pathfinding", 0.2f);

}  // namespace

IMovementPlayIdleResult::~IMovementPlayIdleResult() {}

void IMovementPlayIdleResult::SelectIdleResultIncRef() {}

unsigned int IMovementPlayIdleResult::SelectIdleResultDecRef() {
    return 1;
}

void IMovementSelectIdle::PlayIdle(unsigned int aIdleFormIDC, const BSFixedString &arDynamicIdleNameC,
    const MovementCorrection &arCorrectionC) {
    PlayIdle(aIdleFormIDC, arDynamicIdleNameC, arCorrectionC, MovementManager::QInstance().spNullPlayIdleResult);
}

ISelectIdleFilter::~ISelectIdleFilter() {}

MovementSelectIdleUtils::PathEventIdleSelector::PathEventIdleSelector(const IMovementState &arState,
    const IMovementQueryPathFollowing &arPathFollowing) : rState(arState), rPathFollowing(arPathFollowing) {
    arState.GetLocation(Location);
    rState.GetEulerAngles(Orientation);
}

namespace MovementSelectIdleUtils {

SelectClosestIdleToPath::SelectClosestIdleToPath(const IMovementState &arState,
                                                 const IMovementQueryPathFollowing &arPathFollowingInterface, float afDeceleration,
                                                 float afDistanceToGoal, float afSpeedAtGoal, bool abIdleRequired,
                                                 bool abTweenabilityRequired) : rState(arState),
                                                 rPathFollowingInterface(arPathFollowingInterface), fDeceleration(afDeceleration),
                                                 fDistanceToGoal(afDistanceToGoal), fSpeedAtGoal(afSpeedAtGoal),
                                                 bIdleRequired(abIdleRequired), bTweenabilityRequired(abTweenabilityRequired) {}

bool SelectClosestIdleToPath::QTweenabilityRequired() const {
    return bTweenabilityRequired;
}

SelectClosestIdleToMovementSelectionData::SelectClosestIdleToMovementSelectionData(const IdleSelectionMovementData &arMovementDataC,
                                                                                   const IMovementState &arStateC,
                                                                                   const IMovementQueryPathFollowing *apPathFollowingInterfaceC, float afDistanceToGoalC, bool abCheckFinalHeadingC, bool abCheckFinalMovementRotationC) : rIdleSelectionMovementDataC(arMovementDataC), rStateC(arStateC), pPathFollowingInterfaceC(apPathFollowingInterfaceC), fDistanceToGoalC(afDistanceToGoalC), bCheckFinalHeadingC(abCheckFinalHeadingC), bCheckFinalMovementRotationC(abCheckFinalMovementRotationC) {}

}  // namespace MovementSelectIdleUtils
