#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementstaticavoider.h"

namespace {

SettingT<INISettingCollection> bStaticAvoidanceTriggerMovementBlockedSC("bStaticAvoidanceTriggerMovementBlocked:Pathfinding", false);
SettingT<INISettingCollection> fTotalTimeThresholdC("fTotalTimeThreshold:Pathfinding", 1.0f);
SettingT<INISettingCollection> fTotalTimePaddingC("fTotalTimePadding:Pathfinding", 0.5f);
SettingT<INISettingCollection> fTotalDisplacementThresholdRadiusMultC("fTotalDisplacementThresholdRadiusMult:Pathfinding", 0.66f);
SettingT<INISettingCollection> fAcceptableErrorRatioC("fAcceptableErrorRatio:Pathfinding", 0.9f);
SettingT<INISettingCollection> fDefaultAvoidNodeCostC("fDefaultAvoidNodeCost:Pathfinding", 32.0f);
SettingT<INISettingCollection> fDefaultStaticAvoidNodeRadiusSC("fDefaultStaticAvoidNodeRadius:Pathfinding", 32.0f);

}  // namespace

IMovementSetStaticAvoider::~IMovementSetStaticAvoider() {}

IMovementQueryStaticAvoider::~IMovementQueryStaticAvoider() {}
