#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bActorSelfShadowing("bActorSelfShadowing:Display", false);
SettingT<INISettingCollection> bDialogueDelayMenuExit("bDialogueDelayMenuExit:Dialogue", true);
SettingT<INISettingCollection> bUseCustomCCShapes("bUseCustomCCShapes:Havok", true);
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);

SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding",
    0.05f);

SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);
SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", true);
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
SettingT<INISettingCollection> bForceJumpingFromGraph("bForceJumpingFromGraph:HAVOK", false);
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
SettingT<INISettingCollection> bVATSSmartCameraCheckDebug("bVATSSmartCameraCheckDebug:VATS", false);
SettingT<INISettingCollection> bDismemberOneLimb("bDismemberOneLimb:Combat", true);
SettingT<INISettingCollection> bDismemberRedressLimb("bDismemberRedressLimb:GamePlay", false);
SettingT<INISettingCollection> bTrackAllDeaths("bTrackAllDeaths:General", false);
SettingT<INISettingCollection> iShowHitVector("iShowHitVector:Combat", 0);
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
SettingT<INISettingCollection> iMaxHiPerfCombatCount("iMaxHiPerfCombatCount:Combat", 4);
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
SettingT<INISettingCollection> iDetectionPicks("iDetectionPicks:GamePlay", 21);
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);
SettingT<INISettingCollection> iDetectionHighNumPicks("iDetectionHighNumPicks", 40);
SettingT<INISettingCollection> bPlayStaggers("bPlayStaggers:Combat", true);
SettingT<INISettingCollection> bPlayHitLocationIdles("bPlayHitLocationIdles:Combat", true);
SettingT<INISettingCollection> bDisableNPCAttacks("bDisableNPCAttacks:Combat", false);
SettingT<INISettingCollection> bDisableAllGore("bDisableAllGore:General", false);
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);
SettingT<INISettingCollection> bUseHitLocationAnim("bUseHitLocationAnim:Combat", true);
SettingT<INISettingCollection> bUseMovementBlockedPackage("bUseMovementBlockedPackage:General", false);
SettingT<INISettingCollection> bUseVelocityObstaclesSC("bUseVelocityObstacles:Pathfinding", true);
SettingT<INISettingCollection> bUseScreenSpaceControlsSC("bUseScreenSpaceMovement:Controls", true);
SettingT<INISettingCollection> bDisableHeadTracking("bDisableHeadTracking:HeadTracking", false);
SettingT<INISettingCollection> iUpdateActorsPerFrame("iUpdateActorsPerFrame:HeadTracking", 10);
SettingT<INISettingCollection> fUpdateDelaySecondsMin("fUpdateDelaySecondsMin:HeadTracking", 1.0f);
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);
SettingT<INISettingCollection> uiAnimationVariableCacheSizeS("uVariableCacheSize:Animation", 64u);

namespace {

SettingT<INISettingCollection> bAnimInterpEnableS("bAnimInterpEnable:Animation", true);
SettingT<INISettingCollection> bFeedbackToGraphFromCharacterControllerS("bFeedbackToGraphFromCharacterController:Animation", true);
SettingT<INISettingCollection> bHumanoidFootIKEnableS("bHumanoidFootIKEnable:Animation", true);
SettingT<INISettingCollection> bAllowGraphDrivenS("bAllowGraphDriven:Animation", true);

}  // namespace

SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);
SettingT<INISettingCollection> uAwakeSoundTransitionTimeMS("uAwakeSoundTransitionTimeMS:Audio", 500u);
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);

SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation",
    0.06666667f);

namespace {

SettingT<INISettingCollection> iMinBonesToGenerateWhileSittingS("iMinBonesToGenerateWhileSitting:Animation", 5);
SettingT<INISettingCollection> iMinBonesForForceMinimalBoneUpdateS("iMinBonesForForceMinimalBoneUpdate:Animation", 3);
SettingT<INISettingCollection> bAssertOnBadMovementAngleFromGraph("bAssertOnBadMovementAngle:Animation", false);
SettingT<INISettingCollection> bUseAnimationBoneLOD("bUseAnimationBoneLOD:Animation", true);
SettingT<INISettingCollection> fFollowerTeleportOffsetFudgeSC("fFollowerTeleportOffsetFudge:Pathfinding", 30.0f);

}  // namespace

namespace NavMeshMovement {

SettingT<INISettingCollection> bUseNavMeshForMovement("bUseNavMeshForMovement:Actor", true);
SettingT<INISettingCollection> fNotVisibleNavmeshMoveDist("fNotVisibleNavmeshMoveDist:Actor", 2048.0f);
SettingT<INISettingCollection> fVisibleNavmeshMoveDist("fVisibleNavmeshMoveDist:Actor", 4096.0f);

}  // namespace NavMeshMovement

namespace {

SettingT<INISettingCollection> fDecapInitialSpeed("fDecapInitialSpeed:Combat", 250.0f);

}  // namespace

SettingT<INISettingCollection> fFXPickMaxDistance("fFXPickMaxDistance:Display", 1000.0f);
