#include "bsmain/xinisetting.h"
#include "game/ai/aitimer.h"
#include "game/ai/camera/playercamera.h"
#include "game/dialogue/menutopic.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedurerange.h"
#include "shared/ai/bgsprocesscontext.h"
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

bool IsPlayerInDialogue() {
    MenuTopicManager *pMenuTopicManager = &MenuTopicManager::QInstance();
    if (pMenuTopicManager->QDialogueMenuOpen() || PlayerCamera::QInstance().QIsInDialogueMode())
        return true;
    return false;
}

}  // namespace

BGSProcedureRange::~BGSProcedureRange() {}

bool BGSProcedureRange::GetCanSucceed() const {
    return true;
}

unsigned int BGSProcedureRange::GetNumParamsExpected() const {
    return 15;
}

SettingT<INISettingCollection> bUseNavmeshRaycastRange("bUseNavmeshRaycastRange:Pathfinding", true);

void BGSProcedureRange::ProcessHigh(BGSProcessContext &arContext) const {
    const_cast<BGSProcedureRange *>(this)->UpdateLeader(arContext);
    const_cast<BGSProcedureRange *>(this)->UpdateStartIdlingCooldown(arContext);
    if (!const_cast<BGSProcedureRange *>(this)->DoGuidedRanging(arContext))
        const_cast<BGSProcedureRange *>(this)->DoDynamicRanging(arContext);
}

void BGSProcedureRangeExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
}

void BGSProcedureRangeExecState::UpdateDebugRender() {}

void RangeFollowerInfo::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    fExpiration.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&iGroup, 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fRelativeRowSpacing), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fAbsoluteRowSpacing), 4);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fNormalizedSideOffset), 4);
}
