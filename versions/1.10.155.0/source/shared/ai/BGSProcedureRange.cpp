#include "bsmain/xinisetting.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/misc/xgamesetting.h"

namespace {

SettingT<INISettingCollection> bRangingDebugDraw("bRangingDebugDraw:Pathfinding", false);
SettingT<GameSettingCollection> fRangingSearchDistanceSC("fRangingSearchDistanceSC", 760.0f);
SettingT<GameSettingCollection> fRangingearchHeightSC("fRangingearchHeightSC", 64.0f);
SettingT<GameSettingCollection> fRangingGoalRadiusSC("fRangingGoalRadiusSC", 32.0f);
SettingT<GameSettingCollection> fRangingStickyHScaleSC("fRangingStickyHScaleSC", 2.0f);
SettingT<GameSettingCollection> fRangingComfortZoneNearHScaleSC("fRangingComfortZoneNearHScaleSC", 5.0f);
SettingT<GameSettingCollection> fRangingComfortZoneFarHScaleSC("fRangingComfortZoneFarHScaleSC", 2.0f);
SettingT<GameSettingCollection> fRangingLeaderLOSHScaleSC("fRangingLeaderLOSHScaleSC", 1.5f);
SettingT<GameSettingCollection> fRangingTargetInCameraFrustumHScaleSC("fRangingTargetInCameraFrustumHScaleSC", 2.5f);
SettingT<GameSettingCollection> fRangingTargetDirDoesNotCrossLeaderHScaleSC("fRangingTargetDirDoesNotCrossLeaderHScaleSC", 4.0f);
SettingT<GameSettingCollection> fRangingComfortZoneStartSC("fRangingComfortZoneStartSC", 256.0f);
SettingT<GameSettingCollection> fRangingComfortZoneEndSC("fRangingComfortZoneEndSC", 640.0f);
SettingT<GameSettingCollection> fRangingComfortZoneFalloffDistanceSC("fRangingComfortZoneFalloffDistanceSC", 64.0f);
SettingT<GameSettingCollection> uRangingCompanionFailsBeforeWarpAttempt("uRangingCompanionFailsBeforeWarpAttempt", 10u);
SettingT<GameSettingCollection> fRangingCompanionFailsAtDistanceRatio("fRangingCompanionFailsAtDistanceRatio", 5.0f);
SettingT<GameSettingCollection> fRangingRetainCurrentWaypointTimeoutSC("fRangingRetainCurrentWaypointTimeoutSC", 1.5f);
SettingT<INISettingCollection> fMinDistToRunC("fMinDistToRun:Pathing", 1400.0f);
SettingT<INISettingCollection> fMinDistToJogC("fMinDistToJog:Pathing", 1200.0f);
SettingT<INISettingCollection> fMinDistToWalkFastC("fMinDistToWalkFast:Pathing", 500.0f);

}  // namespace

BGSProcedureRange::~BGSProcedureRange() {}

SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);

void BGSProcedureRangeExecState::UpdateDebugRender() {}
