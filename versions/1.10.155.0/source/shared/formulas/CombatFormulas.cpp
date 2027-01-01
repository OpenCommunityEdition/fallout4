#include <math.h>
#include "bscore/bsrandom.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/hitdata.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formulas/combatformulas.h"
#include "shared/formulas/combatformulas.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

extern SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold;
extern SettingT<GameSettingCollection> fActionPointsBlockBase;
extern SettingT<GameSettingCollection> fActionPointsBlockDmgMult;
extern SettingT<GameSettingCollection> fActionPointsBlockStaggerMult;
extern SettingT<GameSettingCollection> fArmorRatingBase;
extern SettingT<GameSettingCollection> fArmorRatingMax;
extern SettingT<GameSettingCollection> fBlockPowerAttackMult;
extern SettingT<GameSettingCollection> fBlockWeaponBase;
extern SettingT<GameSettingCollection> fBlockWeaponScaling;
extern SettingT<GameSettingCollection> fShieldBaseFactor;
extern SettingT<GameSettingCollection> fShieldScalingFactor;
extern SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult;
extern SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax;
extern SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin;
extern SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult;
extern SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec;
extern SettingT<GameSettingCollection> fDispRoFMult;
extern SettingT<GameSettingCollection> fBloodSplatterCountBase;
extern SettingT<GameSettingCollection> fBloodSplatterCountDamageBase;
extern SettingT<GameSettingCollection> fBloodSplatterCountDamageMult;
extern SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin;
extern SettingT<GameSettingCollection> iCombatDismemberPartChance;
extern SettingT<GameSettingCollection> iCombatExplodePartChance;
extern BGSDefaultObject IgnoreWeapAccBonusInUI;
extern SettingT<GameSettingCollection> fAIMeleeHandMult;
extern SettingT<GameSettingCollection> fAIMeleeWeaponMult;
extern SettingT<GameSettingCollection> fAIRangedWeaponMult;
extern SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult;
extern SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult;
extern SettingT<GameSettingCollection> fAIMagicSpellMult;
extern SettingT<GameSettingCollection> fDamagePCSkillMax;
extern SettingT<GameSettingCollection> fDamagePCSkillMin;
extern SettingT<GameSettingCollection> fDamageSkillMax;
extern SettingT<GameSettingCollection> fDamageSkillMin;
extern SettingT<GameSettingCollection> fArmorRatingPCMax;
extern SettingT<GameSettingCollection> fArmorRatingPCBase;
extern SettingT<GameSettingCollection> fCombatDistance;
extern SettingT<GameSettingCollection> fKnockbackAgilMult;
extern SettingT<GameSettingCollection> fKnockbackAgilBase;
extern SettingT<GameSettingCollection> fKnockbackDamageMult;
extern SettingT<GameSettingCollection> fKnockbackDamageBase;
extern SettingT<GameSettingCollection> fArrowGravityMult;
extern SettingT<GameSettingCollection> fArrowGravityBase;
extern SettingT<GameSettingCollection> fArrowWeakGravity;
extern SettingT<GameSettingCollection> fArrowMinPower;
extern SettingT<GameSettingCollection> fArrowMinVelocity;
extern SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax;
extern SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin;
extern SettingT<GameSettingCollection> fAIFleeHealthMult;
extern SettingT<GameSettingCollection> fAIFleeConfMult;
extern SettingT<GameSettingCollection> fAIFleeConfBase;

SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);
SettingT<GameSettingCollection> fDetectionEventExpireTime("fDetectionEventExpireTime", 2.5f);
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);
SettingT<GameSettingCollection> fCombatActiveCombatantLastSeenTime("fCombatActiveCombatantLastSeenTime", 5.0f);
SettingT<GameSettingCollection> fCombatActiveCombatantAttackRangeDistance("fCombatActiveCombatantAttackRangeDistance", 512.0f);
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);
SettingT<GameSettingCollection> fDangerousObjectExplosionDamage("fDangerousObjectExplosionDamage", 25.0f);
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);
SettingT<GameSettingCollection> fCombatAvoidThreatsChance("fCombatAvoidThreatsChance", 0.5f);
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);
SettingT<GameSettingCollection> fCombatFindBetterWeaponTime("fCombatFindBetterWeaponTime", 5.0f);
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponTime("fCombatDisarmedFindBetterWeaponTime", 2.5f);
SettingT<GameSettingCollection> fCombatDisarmedFindBetterWeaponInitialTime("fCombatDisarmedFindBetterWeaponInitialTime", 1.0f);
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);
SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult("fGrenadeHighArcSpeedPercentage", 0.67f);
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);
SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult("fMovementTargetAvoidRadiusMult", 1.25f);
SettingT<GameSettingCollection> fMovementTargetAvoidRadius("fMovementTargetAvoidRadius", 512.0f);
SettingT<GameSettingCollection> fMovementTargetAvoidCost("fMovementTargetAvoidCost", 25.0f);
SettingT<GameSettingCollection> fMovementNearTargetAvoidRadius("fMovementNearTargetAvoidRadius", 64.0f);
SettingT<GameSettingCollection> fMovementNearTargetAvoidCost("fMovementNearTargetAvoidCost", 25.0f);
SettingT<GameSettingCollection> fCombatIronSightsDistance("fCombatIronSightsDistance", 512.0f);
SettingT<GameSettingCollection> fCombatIronSightsRangeMult("fCombatIronSightsRangeMult", 5.0f);
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);
SettingT<GameSettingCollection> fLargeProjectileSize("fLargeProjectileSize", 5.0f);
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);
SettingT<GameSettingCollection> fLargeProjectilePickBufferSize("fLargeProjectilePickBufferSize", 4.0f);
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);
SettingT<GameSettingCollection> fMeleeMovementRestrictionsUpdateTime("fMeleeMovementRestrictionsUpdateTime", 1.0f);
SettingT<GameSettingCollection> fMeleeSweepViewAngleMult("fMeleeSweepViewAngleMult", 2.0f);
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);
SettingT<GameSettingCollection> fCombatCurrentWeaponAbsoluteMaxRangeMult("fCombatCurrentWeaponAbsoluteMaxRangeMult", 1.5f);
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);
SettingT<GameSettingCollection> fCombatMissileStickDepth("fCombatMissileStickDepth", 2.0f);
SettingT<GameSettingCollection> fCombatMissileImpaleDepth("fCombatMissileImpaleDepth", -4.0f);
SettingT<GameSettingCollection> fCombatMissileLimbOffset("fCombatMissileLimbOffset", 4.0f);
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);
SettingT<GameSettingCollection> fCombatFollowSneakFollowRadius("fCombatFollowSneakFollowRadius", 512.0f);
SettingT<GameSettingCollection> fCombatFollowRadiusMult("fCombatFollowRadiusMult", 3.0f);
SettingT<GameSettingCollection> fCombatFollowRadiusMin("fCombatFollowRadiusMin", 512.0f);
SettingT<GameSettingCollection> fCombatFollowRadiusBase("fCombatFollowRadiusBase", 512.0f);
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);
SettingT<GameSettingCollection> fCombatGuardRadiusMult("fCombatGuardRadiusMult", 1.5f);
SettingT<GameSettingCollection> fCombatGuardRadiusMin("fCombatGuardRadiusMin", 384.0f);
SettingT<GameSettingCollection> fCombatLocationTargetRadiusMin("fCombatLocationTargetRadiusMin", 10.0f);
SettingT<GameSettingCollection> fCombatGuardFollowBufferDistance("fCombatGuardFollowBufferDistance", 384.0f);
SettingT<GameSettingCollection> fCombatItemRestoreTimer("fCombatItemRestoreTimer", 30.0f);
SettingT<GameSettingCollection> fCombatItemBuffTimer("fCombatItemBuffTimer", 45.0f);
SettingT<GameSettingCollection> fCombatInventoryUpdateTimer("fCombatInventoryUpdateTimer", 5.0f);
SettingT<GameSettingCollection> fCombatFiringArcStationaryTurnMult("fCombatFiringArcStationaryTurnMult", 0.75f);
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);
SettingT<GameSettingCollection> fCombatMoveToActorBufferDistance("fCombatMoveToActorBufferDistance", 64.0f);
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDialogueTauntMinElapsedTime("fCombatDialogueTauntMinElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDialogueTauntMaxElapsedTime("fCombatDialogueTauntMaxElapsedTime", 10.0f);
SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime("fCombatDialogueTauntMinRetryTime", 0.25f);
SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime("fCombatDialogueTauntMaxRetryTime", 1.0f);
SettingT<GameSettingCollection> fCombatDialogueBleedOutMinElapsedTime("fCombatDialogueBleedOutMinElapsedTime", 1.0f);
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMinElapsedTime("fCombatDialogueAvoidThreatMinElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMaxElapsedTime("fCombatDialogueAvoidThreatMaxElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDialogueFleeMinElapsedTime("fCombatDialogueFleeMinElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDialogueFleeMaxElapsedTime("fCombatDialogueFleeMaxElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDialogueStandardMinElapsedTime("fCombatDialogueStandardMinElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDialogueStandardMaxElapsedTime("fCombatDialogueStandardMaxElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMinElapsedTime("fCombatDetectionDialogueIdleMinElapsedTime", 3.0f);
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMaxElapsedTime("fCombatDetectionDialogueIdleMaxElapsedTime", 10.0f);
SettingT<GameSettingCollection> fCombatDetectionDialogueGlobalElapsedTime("fCombatDetectionDialogueGlobalElapsedTime", 1.0f);
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);
SettingT<GameSettingCollection> fCombatDialogueAttackDistanceMult("fCombatDialogueAttackDistanceMult", 0.33f);
SettingT<GameSettingCollection> fCombatDialoguePowerAttackDistanceMult("fCombatDialoguePowerAttackDistanceMult", 0.5f);
SettingT<GameSettingCollection> fCombatDialogueBashDistanceMult("fCombatDialogueBashDistanceMult", 0.33f);
SettingT<GameSettingCollection> fCombatDialogueHitDistanceMult("fCombatDialogueHitDistanceMult", 0.5f);
SettingT<GameSettingCollection> fCombatDialogueFleeDistanceMult("fCombatDialogueFleeDistanceMult", 1.0f);
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);
SettingT<GameSettingCollection> fCombatDialogueBlockDistanceMult("fCombatDialogueBlockDistanceMult", 0.33f);
SettingT<GameSettingCollection> fCombatDialogueTauntDistanceMult("fCombatDialogueTauntDistanceMult", 0.75f);
SettingT<GameSettingCollection> fCombatDialogueAllyKilledDistanceMult("fCombatDialogueAllyKilledDistanceMult", 0.75f);
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);
BGSDefaultObject FailSafeCameraPath_DO("FailSafeCameraPath_DO", 100, "Dialogue CameraPath to use if all else fails");
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);
SettingT<GameSettingCollection> fCombatMusicPlayerTargetedThreatRatio("fCombatMusicPlayerTargetedThreatRatio", 2.0f);
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax("fCombatMusicGroupThreatRatioMax", 2.0f);
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTime("fCombatGroupCombatStrengthUpdateTime", 2.0f);
SettingT<GameSettingCollection> fCombatGroupCombatStrengthUpdateTimeLimit("fCombatGroupCombatStrengthUpdateTimeLimit", 0.05f);
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);
SettingT<GameSettingCollection> fCombatLowTargetHitPercent("fCombatLowTargetHitPercent", 0.5f);
SettingT<GameSettingCollection> fCombatLowFleeingTargetHitPercent("fCombatLowFleeingTargetHitPercent", 0.25f);
SettingT<GameSettingCollection> fCombatLowMaxAttackDistance("fCombatLowMaxAttackDistance", 2048.0f);
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);
SettingT<GameSettingCollection> fHomingTargetExpireSec("fHomingTargetExpireSec", 5.0f);
SettingT<GameSettingCollection> fIronSightsDOFMaxDist("fIronSightsDOFMaxDist", 4000.0f);
SettingT<GameSettingCollection> fIronSightsDOFStrength("fIronSightsDOFStrength", 0.5f);
SettingT<GameSettingCollection> fIronSightsDOFRange("fIronSightsDOFRange", 1200.0f);
SettingT<GameSettingCollection> fIronSightsDOFRateOfChange("fIronSightsDOFRateOfChange", 7000.0f);
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);
SettingT<GameSettingCollection> fIronSightsDOFMinMult("fIronSightsDOFMinMult", 0.125f);
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);
SettingT<GameSettingCollection> fIronSightsMotionBlur("fIronSightsMotionBlur", 0.15f);
SettingT<GameSettingCollection> fIronSightsGunMotionBlur("fIronSightsGunMotionBlur", 0.1f);
SettingT<GameSettingCollection> fMotionBlur("fMotionBlur", 0.0f);
SettingT<GameSettingCollection> fObjectMotionBlur("fObjectMotionBlur", 100.0f);
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);
BGSDefaultObject VATSStrangerChance("VATSStrangerChance", 11, "Global variable for odds of Mysterious Stranger");
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);
SettingT<GameSettingCollection> fCombatBashReach("fCombatBashReach", 128.0f);
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 20.0f);
SettingT<GameSettingCollection> fHandReachDefault("fHandReachDefault", 64.0f);
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax("fCombatAccuracyGroupMultMax", 1.0f);
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);
SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult("fCombatAccuracyTargetLostMult", 0.0f);
SettingT<GameSettingCollection> fCombatMinEngageDistance("fCombatMinEngageDistance", 64.0f);
SettingT<GameSettingCollection> fCombatHitConeAngle("fCombatHitConeAngle", 35.0f);
SettingT<GameSettingCollection> fCombatDeadActorHitConeMult("fCombatDeadActorHitConeMult", 2.0f);
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty("fCombatMeleeStrikeAngleDeadPenalty", 30.0f);
SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty("fCombatMeleeStrikeAngleNonHostilePenalty", 15.0f);
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
SettingT<GameSettingCollection> fCombatForwardAttackChance("fCombatForwardAttackChance", 0.25f);
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.0f);
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);
SettingT<GameSettingCollection> fGunShellRotateSpeed("fGunShellRotateSpeed", 300.0f);
SettingT<GameSettingCollection> fGunShellEjectSpeed("fGunShellEjectSpeed", 100.0f);
SettingT<GameSettingCollection> fGunShellLifetime("fGunShellLifetime", 5.0f);
SettingT<GameSettingCollection> fGunShellDirectionRandomize("fGunShellDirectionRandomize", 0.1f);
SettingT<GameSettingCollection> fGunShellRotateRandomize("fGunShellRotateRandomize", 0.1f);
SettingT<GameSettingCollection> fGunShellCameraDistance("fGunShellCameraDistance", 512.0f);
SettingT<GameSettingCollection> fGunDecalCameraDistance("fGunDecalCameraDistance", 2048.0f);
SettingT<GameSettingCollection> fGunParticleCameraDistance("fGunParticleCameraDistance", 1024.0f);
SettingT<GameSettingCollection> fGunReferenceSkill("fGunReferenceSkill", 0.0f);
SettingT<GameSettingCollection> fDebrisFadeTime("fDebrisFadeTime", 1.0f);
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);
SettingT<GameSettingCollection> fGrenadeInitialLinearDamping("fGrenadeInitialLinearDamping", 0.0f);
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);
SettingT<GameSettingCollection> fGrenadeLinearDamping("fGrenadeLinearDamping", 2.0f);
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);
SettingT<GameSettingCollection> fMineAgeMax("fMineAgeMax", 0.0f);
SettingT<GameSettingCollection> fMineLinearDamping("fMineLinearDamping", 0.75f);
SettingT<GameSettingCollection> fMineAngularDamping("fMineAngularDamping", 10.0f);
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);
SettingT<GameSettingCollection> fMineExteriorRadiusMult("fMineExteriorRadiusMult", 1.0f);
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);
SettingT<GameSettingCollection> fMinesBlinkMax("fMinesBlinkMax", 2.0f);
SettingT<GameSettingCollection> fMinesBlinkSlow("fMinesBlinkSlow", 0.25f);
SettingT<GameSettingCollection> fMinesBlinkFast("fMinesBlinkFast", 0.1f);
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);
SettingT<GameSettingCollection> fCombatMaxHoldScore("fCombatMaxHoldScore", 30.0f);
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
SettingT<GameSettingCollection> fDecapitateBloodTime("fDecapitateBloodTime", 5.0f);
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);
SettingT<GameSettingCollection> fCombatGiantCreatureReachMult("fCombatGiantCreatureReachMult", 2.0f);
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);
SettingT<GameSettingCollection> fCombatLineOfSightTimer("fCombatLineOfSightTimer", 0.25f);
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
SettingT<GameSettingCollection> fCombatMonitorBuffsTimer("fCombatMonitorBuffsTimer", 3.0f);
SettingT<GameSettingCollection> fCombatInTheWayTimer("fCombatInTheWayTimer", 1.0f);
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);
SettingT<GameSettingCollection> fExplodeLimbRemovalDelay("fExplodeLimbRemovalDelay", 0.25f);
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);
SettingT<GameSettingCollection> fBloodSplatterFadeStart("fBloodSplatterFadeStart", 0.8f);
SettingT<GameSettingCollection> fBloodSplatterMinSize("fBloodSplatterMinSize", 0.025f);
SettingT<GameSettingCollection> fBloodSplatterMaxSize("fBloodSplatterMaxSize", 0.125f);
SettingT<GameSettingCollection> fBloodSplatterMinOpacity("fBloodSplatterMinOpacity", 0.1f);
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity("fBloodSplatterMaxOpacity", 1.0f);
SettingT<GameSettingCollection> fBloodSplatterMinOpacity2("fBloodSplatterMinOpacity2", 0.1f);
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2("fBloodSplatterMaxOpacity2", 1.0f);
SettingT<GameSettingCollection> fBloodSplatterOpacityChance("fBloodSplatterOpacityChance", 0.8f);
SettingT<GameSettingCollection> fBloodSplatterFlareOffsetScale("fBloodSplatterFlareOffsetScale", 0.43f);
SettingT<GameSettingCollection> fBloodSplatterFlareSize("fBloodSplatterFlareSize", 0.065f);
SettingT<GameSettingCollection> fBloodSplatterFlareMult("fBloodSplatterFlareMult", 1.0f);
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);

SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename",
    "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");

SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename",
    "Textures\\Gore\\ScreenBloodColor01OPT.dds");

SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);
SettingT<GameSettingCollection> fCombatEnvironmentBloodChance("fCombatEnvironmentBloodChance", 0.75f);
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledSingleMult("fCombatDamageMeleeCrippledSingleMult", 0.67f);
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);
SettingT<GameSettingCollection> fCombatDismemberedLimbVelocity("fCombatDismemberedLimbVelocity", 150.0f);
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadVelocity("fCombatDismemberedHomeRunHeadVelocity", 750.0f);
SettingT<GameSettingCollection> fCombatDismemberedHomeRunHeadLift("fCombatDismemberedHomeRunHeadLift", 0.4f);
SettingT<GameSettingCollection> fCombatKillMoveDamageMult("fCombatKillMoveDamageMult", 10.0f);
SettingT<GameSettingCollection> fKillMoveMaxDuration("fKillMoveMaxDuration", 10.0f);
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
SettingT<GameSettingCollection> fCombatDistance("fCombatDistance", 128.0f);
SettingT<GameSettingCollection> fHitReactionTimer("fHitReactionTimer", 0.2f);
SettingT<GameSettingCollection> fKnockdownAgilBase("fKnockdownAgilBase", 0.0f);
SettingT<GameSettingCollection> fKnockdownAgilMult("fKnockdownAgilMult", 1.0f);
SettingT<GameSettingCollection> fKnockdownDamageBase("fKnockdownDamageBase", 0.0f);
SettingT<GameSettingCollection> fKnockdownDamageMult("fKnockdownDamageMult", 0.3f);
SettingT<GameSettingCollection> fKnockdownChance("fKnockdownChance", 0.25f);
SettingT<GameSettingCollection> fKnockbackAgilBase("fKnockbackAgilBase", 1.0f);
SettingT<GameSettingCollection> fKnockbackAgilMult("fKnockbackAgilMult", -0.008f);
SettingT<GameSettingCollection> fKnockbackDamageBase("fKnockbackDamageBase", 50.0f);
SettingT<GameSettingCollection> fKnockbackDamageMult("fKnockbackDamageMult", 10.0f);
SettingT<GameSettingCollection> fKnockbackForceMax("fKnockbackForceMax", 512.0f);
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);
SettingT<GameSettingCollection> fBowDrawTime("fBowDrawTime", 1.6667f);
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);
SettingT<GameSettingCollection> fMissileSeekStrength("fMissileSeekStrength", 0.00084f);
SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist("fMissileIgnoreNearCollisionDist", 300.0f);
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 50.0f);
SettingT<GameSettingCollection> fDeathForceRangedForceMin("fDeathForceRangedForceMin", 20.0f);
SettingT<GameSettingCollection> fDeathForceRangedForceMax("fDeathForceRangedForceMax", 40.0f);
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);
SettingT<GameSettingCollection> fDeathForceRangedDamageMax("fDeathForceRangedDamageMax", 10.0f);
SettingT<GameSettingCollection> fDeathForceSpellImpactMult("fDeathForceSpellImpactMult", 2.0f);
SettingT<GameSettingCollection> fDeathForceMassBase("fDeathForceMassBase", 3.0f);
SettingT<GameSettingCollection> fDeathForceMassMult("fDeathForceMassMult", 0.15f);
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);
SettingT<GameSettingCollection> fCombatDistanceMin("fCombatDistanceMin", 400.0f);
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);
SettingT<GameSettingCollection> fKnockdownBaseHealthThreshold("fKnockdownBaseHealthThreshold", 75.0f);
SettingT<GameSettingCollection> fKnockdownCurrentHealthThreshold("fKnockdownCurrentHealthThreshold", 25.0f);
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
SettingT<GameSettingCollection> fCombatBoundWeaponDPSBonus("fCombatBoundWeaponDPSBonus", 100000.0f);
SettingT<GameSettingCollection> fCombatAttacksPerSecondMin("fCombatAttacksPerSecondMin", 0.001f);
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeUp("fGunDownCombatUpdateTimeUp", 0.05f);
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);
SettingT<GameSettingCollection> fGunDownUpdateTimeUp("fGunDownUpdateTimeUp", 0.1f);
SettingT<GameSettingCollection> fGunDownUpdateTimeDown("fGunDownUpdateTimeDown", 1.5f);
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);
SettingT<GameSettingCollection> fGunDownCollisionRadiusDown("fGunDownCollisionRadiusDown", 10.0f);
SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset("fGunDownCollisionVerticalOffset", 4.0f);
SettingT<GameSettingCollection> fGunDownRetryTime("fGunDownRetryTime", 1.0f);
SettingT<GameSettingCollection> fGunRelaxedWaitTime("fGunRelaxedWaitTime", 2.5f);
SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime("fGunPlayerRelaxedWaitTime", 6.0f);
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);
BGSDefaultObject PlayerCoverSoundWeaponAIn("PlayerCoverSoundWeaponAIn", 132, "Sound played when entering cover with Weapon A");
BGSDefaultObject PlayerCoverSoundWeaponAOut("PlayerCoverSoundWeaponAOut", 132, "Sound played when exiting cover with Weapon A");

BGSDefaultObject PlayerCoverSoundWeaponDefaultIn("PlayerCoverSoundWeaponDefaultIn", 132,
    "Sound played when entering cover with default weapon");

BGSDefaultObject PlayerCoverSoundWeaponDefaultOut("PlayerCoverSoundWeaponDefaultOut", 132,
    "Sound played when exiting cover with default weapon");

BGSDefaultObject PlayerCoverSoundWeaponAKeyword("PlayerCoverSoundWeaponAKeyword", 4,
    "Keyword used to identify weapons that play cover sounds");

BGSDefaultObject PlayerGrenadeMineArmedSound_DO("PlayerGrenadeMineArmedSound_DO", 132,
    "Sound played when the player's grenade/mine is armed and ready to throw");

SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);
SettingT<GameSettingCollection> fCombatExplosionStaggerPowerThreshold("fCombatExplosionStaggerPowerThreshold", 0.25f);
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineThickness("fPerkGrenadeTrajectorySplineThickness", 2.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartHeightOffset("fPerkGrenadeTrajectoryStartHeightOffset", -65536.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryAimDistance("fPerkGrenadeTrajectoryAimDistance", 8192.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetX("fPerkGrenadeTrajectoryStartOffsetX", -44.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetY("fPerkGrenadeTrajectoryStartOffsetY", 12.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartOffsetZ("fPerkGrenadeTrajectoryStartOffsetZ", -16.0f);
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentStartLength("fPerkGrenadeTrajectoryStartTangentStartLength", 30.0f);
SettingT<GameSettingCollection> fPerkGrenadeTrajectoryStartTangentEndLength("fPerkGrenadeTrajectoryStartTangentEndLength", 50.0f);
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);
BGSDefaultObject AttackInjuredRight("AttackInjuredRight", 4, "Keyword applied to indicate actor's right attack condition has been injured");
BGSDefaultObject AttackInjuredLeft("AttackInjuredLeft", 4, "Keyword applied to indicate actor's left attack condition has been injured");
BGSDefaultObject AttackInjuredAlt1("AttackInjuredAlt1", 4, "Keyword applied to indicate actor's Alt1 attack condition has been injured");
BGSDefaultObject AttackInjuredAlt2("AttackInjuredAlt2", 4, "Keyword applied to indicate actor's Alt2 attack condition has been injured");

BGSDefaultObject MobilityInjuredRight("MobilityInjuredRight", 4,
    "Keyword applied to indicate actor's right mobility condition has been injured");

BGSDefaultObject MobilityInjuredLeft("MobilityInjuredLeft", 4,
    "Keyword applied to indicate actor's left mobility condition has been injured");

BGSDefaultObject ActionLegsCritical("ActionLegsCritical_DO", 6, "Action performed when an actor's legs hit critical condition");
BGSDefaultObject ActionLegsHeal("ActionLegsHeal_DO", 6, "Action performed when an actor's legs recover from critical condition");
BGSDefaultObject StumbleStartAction("ActionStumbleStart_DO", 6, "Action sent when the actor should attempt to stumble after being hit.");
BGSDefaultObject ActionAttackMissed("ActionAttackMissed_DO", 6, "Action sent when the actor performs an attack, but misses");

BGSDefaultObject DeathclawAOEAttackExplosion("DeathclawAOEAttackExplosion_DO", 90,
    "Explosion effect used by the deathclaw's area-of-effect attack");

BGSDefaultObject SubsegmentDefaultExplosion("SubsegmentDefaultExplosion_DO", 90,
    "Default explosion effect used when we remove a subsegment based on limb damage.");

BGSDefaultObject ActorPreventSubsegmentDamage_DO("ActorPreventSubsegmentDamage_DO", 4,
    "Actors with this keyword will not take subsegment damage.");

BGSDefaultObject ActorAllowSubsegmentDamage_DO("ActorAllowSubsegmentDamage_DO", 4,
    "Actors with this keyword will take subsegment damage even if they are the player's teammate.");

BGSDefaultObject KeywordCanBeThrownDO_SC("KeywordCanBeThrown_DO", 4,
    "Keyword used to denote movable statics that can be thrown by an actor using the 'charging' combat style.");

BGSDefaultObject OneHandBlockEquipSlot("OneHandBlockEquipSlot_DO", 124, "Equip slot used for blocking with one-handed weapons");

BGSDefaultObject IgnoreExplosionKnockdownAV_DO("IgnoreExplosionKnockdownAV_DO", 98,
    "if not zero for an actor, the actor will never be knocked down by explosions");

BGSDefaultObject FatManExplosionsFormList_DO("FatManExplosionsFormList_DO", 94,
    "The list of explosions which can spawn from a fatman shell.");

BGSDefaultObject KeywordDisableTunneling_DO("KeywordDisableTunneling_DO", 4, "Keyword used to disable tunneling for an actor");

BGSDefaultObject KeywordCanUnarmedBlock_DO("KeywordCanUnarmedBlock_DO", 4,
    "Keyword to indicate an unarmed weapon can be used for blocking");

BGSDefaultObject KeywordTeammateDontUseAmmo_DO("KeywordTeammateDontUseAmmo_DO", 4, "Keyword to indicate a teammate who shouldn't use ammo");

BGSDefaultObject KeywordCannotUsePowerArmor_DO("KeywordCannotUsePowerArmor_DO", 4,
    "Keyword for preventing an actor from being able to use power armor");

BGSDefaultObject IgnoreWeapAccBonusInUI("IgnoreWeapAccBonusInUI", 4,
    "If a weapon has this keyword, its accuracy bonus is ignored in the UI.  (Still used in combat accuracy formulas.)");

BGSDefaultObject CombatGunButtImageSpaceModifier_DO("CombatGunButtImageSpaceModifier_DO", 93,
    "Imagespace modifier applied when a gun butt attack is used.");

float CombatFormulas::ChooseMeleeWeapon(float afValue, int aiValue, bool abValue) {
    if (abValue)
        return fAIMeleeHandMult.Float() * afValue;
    return fAIMeleeWeaponMult.Float() * afValue;
}

float CombatFormulas::ChooseRangedWeapon(float afWeaponDamage) {
    return fAIRangedWeaponMult.Float() * afWeaponDamage;
}

SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);

float CombatFormulas::ChooseExplosiveWeapon(float afExplosionDamage, float afExplosionRadius) {
    return fAIExplosiveWeaponDamageMult.Float() * afExplosionDamage + fAIExplosiveWeaponRangeMult.Float() * afExplosionRadius;
}

float CombatFormulas::ChooseMeleeMagic(float afSpellCost) {
    return fAIMagicSpellMult.Float() * afSpellCost;
}

float CombatFormulas::ChooseRangedMagic(float afSpellCost) {
    return fAIMagicSpellMult.Float() * afSpellCost;
}

float CombatFormulas::ChooseFlee(float afHealthCur, float afHealthMax, int aiConfidence) {
    return static_cast<float>(aiConfidence) * fAIFleeConfMult.Float() + fAIFleeConfBase.Float() + (1.0f - (afHealthMax != 0.0f ?
        afHealthCur / afHealthMax : 0)) * fAIFleeHealthMult.Float();
}

float CombatFormulas::GetBaseChanceToHitFromSize(float afScreenPercentage) {
    return afScreenPercentage;
}

float CombatFormulas::CalcExplosionPower(float afExplosionInnerRadius, float afExplosionOuterRadius, float afDistance) {
    if (afExplosionInnerRadius >= afDistance)
        return 1.0f;
    if (afExplosionOuterRadius >= afDistance)
        return 1.0f - (afDistance - afExplosionInnerRadius) / (afExplosionOuterRadius - afExplosionInnerRadius) * ((afDistance - afExplosionInnerRadius) / (afExplosionOuterRadius - afExplosionInnerRadius));
    return 0.0f;
}

float CombatFormulas::CalcExplosionPowerDistance(float afExplosionInnerRadius, float afExplosionOuterRadius, float afPower) {
    float fresult = 1.0f - afPower;
    if (fresult < 0.0f)
        return 0.0f;
    return BSSqrt(fresult) * (afExplosionOuterRadius - afExplosionInnerRadius) + afExplosionInnerRadius;
}

float CombatFormulas::CalcExplosionDamageDistance(float afExplosionInnerRadius, float afExplosionOuterRadius,
    float afBaseExplosionDamage, float afActualDamage) {
    float fresult = afActualDamage / afBaseExplosionDamage;
    if (fresult > 1.0f)
        return 0.0f;
    float remaining = 1.0f - fresult;
    if (remaining < 0.0f)
        return 0.0f;
    return BSSqrt(remaining) * (afExplosionOuterRadius - afExplosionInnerRadius) + afExplosionInnerRadius;
}

SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMin("fCombatGrenadeBounceTimeMin", 0.5f);
SettingT<GameSettingCollection> fCombatGrenadeBounceTimeMax("fCombatGrenadeBounceTimeMax", 5.0f);

float CombatFormulas::GetGrenadeBounceTime(ActorValueOwner *apActorValueOwner) {
    return (fCombatGrenadeBounceTimeMax.Float() - fCombatGrenadeBounceTimeMin.Float()) * 0.5f + fCombatGrenadeBounceTimeMin.Float();
}

int CombatFormulas::GetScreenSplatterCount(float fDamage) {
    float fbase = fBloodSplatterCountRandomMargin.uValue.f;
    float fdamage = fBloodSplatterCountBase.uValue.f;
    float frandom = fBloodSplatterCountDamageMult.uValue.f * fDamage + fBloodSplatterCountDamageBase.uValue.f;
    float rnd = RandomFloat(-fbase, fbase);
    int iValue = static_cast<int>(frandom + fdamage + rnd);
    return iValue < 0 ? 0 : iValue;
}

float CombatFormulas::GetDamageSkillMultiplier(const ActorValueOwner *apActor, float afSkillValue) {
    if (apActor && apActor->GetIsPlayerOwner())
        return (fDamagePCSkillMax.Float() - fDamagePCSkillMin.Float()) * (afSkillValue * 0.01f) + fDamagePCSkillMin.Float();
    return (fDamageSkillMax.Float() - fDamageSkillMin.Float()) * (afSkillValue * 0.01f) + fDamageSkillMin.Float();
}

float CombatFormulas::CalcWeaponDamage(const TESForm *apActorForm, const TESObjectWEAP::InstanceData *apWeapon, float afCondition,
                                       float afDamageMultiplier) {
    return CalcWeaponDamage(apActorForm, apWeapon, 0, afCondition, afDamageMultiplier);
}

float CombatFormulas::CalcWeaponDamage(TESForm *apActorForm, TESForm *apWeapon, const BGSObjectInstanceT<TESObjectWEAP> &afCondition,
                                       const TESAmmo *afDamageMultiplier) {
    return HitData::PredictBaseDamage(static_cast<Actor *>(apActorForm), static_cast<Actor *>(apWeapon), afCondition, afDamageMultiplier);
}

float CombatFormulas::CalcWeaponDamagePerSecond(TESForm *apActorForm, TESForm *apTargetForm,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo) {
    float fattacksPerSecond = HitData::PredictBaseDamage(static_cast<Actor *>(apActorForm), static_cast<Actor *>(apTargetForm),
        arWeapon, apAmmo);
    float fdps = CalcWeaponAttacksPerSecond(apActorForm, arWeapon);
    return fdps * fattacksPerSecond;
}

SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);
SettingT<GameSettingCollection> fPhysicalDamageFactor("fPhysicalDamageFactor", 1.0f);
SettingT<GameSettingCollection> fPhysicalDamageBase("fPhysicalDamageBase", 0.0f);
SettingT<GameSettingCollection> fPhysicalArmorFactor("fPhysicalArmorFactor", 1.0f);
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);
SettingT<GameSettingCollection> fPhysicalArmorDmgReductionExp("fPhysicalArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fPhysicalMaxDamageReduction("fPhysicalMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fEnergyDamageFactor("fEnergyDamageFactor", 1.0f);
SettingT<GameSettingCollection> fEnergyDamageBase("fEnergyDamageBase", 0.0f);
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);
SettingT<GameSettingCollection> fEnergyArmorDmgReductionExp("fEnergyArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fEnergyMaxDamageReduction("fEnergyMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fEnergyMinDamageReduction("fEnergyMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);

namespace {

ResistanceFactors::ResistanceFactors() {
    fDamageFactor = 0.0f;
    fDamageBase = 0.0f;
    fResistanceFactor = 0.0f;
    fResistanceBase = 0.0f;
    fReductionExp = 0.0f;
    fMinDamageReduction = 0.0f;
    fMaxDamageReduction = 0.0f;
}

void ResistanceFactors::Set(const SettingT<GameSettingCollection> &arDamageFactor, const SettingT<GameSettingCollection> &arDamageBase,
                            const SettingT<GameSettingCollection> &arResistanceFactor,
                            const SettingT<GameSettingCollection> &arResistanceBase, const SettingT<GameSettingCollection> &arReductionExp,
                            const SettingT<GameSettingCollection> &arMinDamageReduction,
                            const SettingT<GameSettingCollection> &arMaxDamageReduction) {
    *reinterpret_cast<unsigned int *>(&fDamageFactor) = arDamageFactor.UInt();
    *reinterpret_cast<unsigned int *>(&fDamageBase) = arDamageBase.UInt();
    *reinterpret_cast<unsigned int *>(&fResistanceFactor) = arResistanceFactor.UInt();
    *reinterpret_cast<unsigned int *>(&fResistanceBase) = arResistanceBase.UInt();
    *reinterpret_cast<unsigned int *>(&fReductionExp) = arReductionExp.UInt();
    *reinterpret_cast<unsigned int *>(&fMinDamageReduction) = arMinDamageReduction.UInt();
    *reinterpret_cast<unsigned int *>(&fMaxDamageReduction) = arMaxDamageReduction.UInt();
}

}  // namespace

SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);

float CombatFormulas::CalcArmorSkillFactor(const ActorValueOwner *apActor, float afArmorSkill) {
    if (apActor && apActor->GetIsPlayerOwner())
        return (fArmorRatingPCMax.Float() - fArmorRatingPCBase.Float()) * (afArmorSkill * 0.01f) + fArmorRatingPCBase.Float();
    return (fArmorRatingMax.Float() - fArmorRatingBase.Float()) * (afArmorSkill * 0.01f) + fArmorRatingBase.Float();
}

SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);

float CombatFormulas::CalcBlock(float afRating, float afBlockSkill, float afShieldPerks, bool abUsingWeapon, bool abUsingHands,
    bool abIncomingPowerAttack) {
    float fblockSkillFactor = (fArmorRatingMax.uValue.f - fArmorRatingBase.uValue.f) * afBlockSkill * 0.01f + fArmorRatingBase.uValue.f;
    if (!abUsingHands && !abUsingWeapon)
        fblockSkillFactor = (fblockSkillFactor + afShieldPerks) * afRating * fShieldScalingFactor.uValue.f + fShieldBaseFactor.uValue.f;
    else
        fblockSkillFactor = fblockSkillFactor * afRating * fBlockWeaponScaling.uValue.f + fBlockWeaponBase.uValue.f;
    if (abIncomingPowerAttack)
        fblockSkillFactor *= fBlockPowerAttackMult.uValue.f;
    return fblockSkillFactor;
}

float CombatFormulas::CalcWeaponReach(float afReachMultiplier) {
    return fCombatDistance.Float() * afReachMultiplier;
}

STAGGER_MAGNITUDE CombatFormulas::CalcExplosionStagger(ActorValueOwner *apTarget, BGSExplosion *apExplosion, float afPower) {
    STAGGER_MAGNITUDE eValue = apExplosion->QStaggerValue();
    if (eValue) {
        float fValue = fCombatExplosionStaggerPowerThreshold.uValue.f;
        if (afPower > fValue)
            return CalcStagger(0, apTarget, eValue);
        return STAGGER_NONE;
    }
    return STAGGER_NONE;
}

float CombatFormulas::GetKnockbackSpeed(ActorValueOwner *apActorValueOwner, int aiValue) {
    return (static_cast<float>(aiValue) * fKnockbackDamageMult.Float() + fKnockbackDamageBase.Float()) * (fKnockbackAgilMult.Float() * 50.0f + fKnockbackAgilBase.Float());
}

float CombatFormulas::GetArrowGravity(float afValue, float afValue2, int aiValue) {
    if ((fArrowGravityBase.Float() - fArrowGravityMult.Float() * afValue2) * afValue + (1.0f - afValue) * fArrowWeakGravity.Float() >= 0.0f)
        return (fArrowGravityBase.Float() - fArrowGravityMult.Float() * afValue2) * afValue + (1.0f - afValue) * fArrowWeakGravity.Float();
    return 0.0f;
}

float CombatFormulas::GetArrowPowerSpeedMult(float afProjectilePower) {
    return (afProjectilePower - fArrowMinPower.Float()) / (1.0f - fArrowMinPower.Float()) * (1.0f - fArrowMinVelocity.Float()) + fArrowMinVelocity.Float();
}

void CombatFormulas::CheckDismemberOrExplode(Actor *apAttacker, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, int aiExplodeChance,
    int aiDismemberBonus, int aiExplodeBonus, bool abExplodeChanceAbsolute, float afDismemberExplodeChanceMult, bool &abDismember,
    bool &abExplode) {
    abDismember = false;
    abExplode = false;
    unsigned int roll = BSRandom::UnsignedInt(-1) % 100;
    int idismemberChance;
    if (abExplodeChanceAbsolute)
        idismemberChance = aiExplodeBonus + aiExplodeChance;
    else
        idismemberChance = static_cast<int>((aiExplodeBonus + iCombatExplodePartChance.uValue.i) * (aiExplodeChance * 0.01f));
    if (static_cast<int>(roll) < idismemberChance * afDismemberExplodeChanceMult) {
        abExplode = true;
    } else if (static_cast<int>(roll) < (iCombatDismemberPartChance.uValue.i + aiDismemberBonus) * afDismemberExplodeChanceMult)
        abDismember = true;
    if (arWeapon.IsValid() && (abExplode || abDismember)) {
        WEAPONHITBEHAVIOR mode = arWeapon.QObject()->GetHitBehavior(static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.QInstanceData()));
        switch (mode) {
        case WHB_DISMEMBER_ONLY:
            abExplode = false;
            abDismember = true;
            break;
        case WHB_EXPLODE_ONLY:
            abExplode = true;
            abDismember = false;
            break;
        case WHB_NO_DISMEMBER_OR_EXPLODE:
            abExplode = false;
            abDismember = false;
            break;
        }
    }
}

SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);

float CombatFormulas::CalcBlockActionPointsDrain(const HitData &arHitData) {
    float fblockedDamage = arHitData.QPercentBlocked() * arHitData.QTotalDamage();
    float fresult = arHitData.QStagger() * fActionPointsBlockStaggerMult.uValue.f + fActionPointsBlockBase.uValue.f;
    return fblockedDamage * fActionPointsBlockDmgMult.uValue.f + fresult;
}

SettingT<GameSettingCollection> fKillCamBaseOdds("fKillCamBaseOdds", 0.1f);
SettingT<GameSettingCollection> fKillCamLevelBias("fKillCamLevelBias", 0.01f);
SettingT<GameSettingCollection> fKillCamLevelMaxBias("fKillCamLevelMaxBias", 0.1f);
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);
SettingT<GameSettingCollection> fKillCamLevelFactor("fKillCamLevelFactor", 0.5f);
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
SettingT<GameSettingCollection> fLimbDamageFactor("fLimbDamageFactor", 0.25f);
SettingT<GameSettingCollection> fLimbDamageBase("fLimbDamageBase", 0.0f);
SettingT<GameSettingCollection> fLimbArmorFactor("fLimbArmorFactor", 1.0f);
SettingT<GameSettingCollection> fLimbArmorBase("fLimbArmorBase", 0.0f);
SettingT<GameSettingCollection> fLimbArmorDmgReductionExp("fLimbArmorDmgReductionExp", 0.5f);
SettingT<GameSettingCollection> fLimbMinDamageReduction("fLimbMinDamageReduction", 0.01f);
SettingT<GameSettingCollection> fLimbMaxDamageReduction("fLimbMaxDamageReduction", 0.85f);

float CombatFormulas::CalculateActorAccuracyMult(const Actor &arActor) {
    float faccuracyGroupMult = arActor.GetCombatStyle()->QAccuracyMult();
    faccuracyGroupMult *= CombatAIFormulas::Interpolate(CombatAIFormulas::CalcGroupOffensiveMult(&arActor),
        fCombatAccuracyGroupMultMin.uValue.f, fCombatAccuracyGroupMultMax.uValue.f);
    if (arActor.IsBlindFiring())
        faccuracyGroupMult *= fCombatAccuracyBlindFireMult.uValue.f;
    CombatController *sub = arActor.QCombatController();
    if (sub && sub->GetCombatState()->QTargetLost())
        faccuracyGroupMult *= fCombatAccuracyTargetLostMult.uValue.f;
    return faccuracyGroupMult;
}

float CombatFormulas::CalcWeaponRangeDamageMult(Actor *apShooter, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDistance) {
    float fpct = 1.0f;
    float ffixedPct = 0.0f;
    float fminRange = fpct;
    if (arWeapon.IsValid()) {
        if (arWeapon.QInstanceData())
            ffixedPct = arWeapon.QInstanceData()->fOutOfRangeDamageMult;
        else
            ffixedPct = arWeapon.QObject()->QWeaponData().fOutOfRangeDamageMult;
        float fmaxRange = fpct;
        if (apShooter)
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_GUN_RANGE_MULT, apShooter, &arWeapon, &fmaxRange);
        float frangeMult = arWeapon.QObject()->GetMinRange(static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.QInstanceData()));
        frangeMult *= fmaxRange;
        float high = arWeapon.QObject()->GetMaxRange(static_cast<const TESObjectWEAP::InstanceData *>(arWeapon.QInstanceData()));
        high *= fmaxRange;
        if (afDistance <= frangeMult) {
            fminRange = fpct;
        } else if (afDistance >= high) {
            fminRange = 0.0f;
        } else if (high == frangeMult)
            fminRange = fpct;
        else
            fminRange = (high - afDistance) / (high - frangeMult);
    }
    return (fpct - ffixedPct) * fminRange + ffixedPct;
}

float CombatFormulas::CalcScopeSteadyActionPointDrain(Actor &arActor, float afDeltaSec) {
    float fdrainMult = 1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SCOPE_HOLD_BREATH_AP_DRAIN_MULT, &arActor, &fdrainMult);
    return -(fScopeSteadyAPDrainPerSec.uValue.f * fdrainMult * afDeltaSec);
}

SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);
SettingT<GameSettingCollection> fDispRangeMaxRangeMult("fDispRangeMaxRangeMult", 0.0f);

float CombatFormulas::GetWeaponDisplayRateOfFire(const TESObjectWEAP &arWeapon, const TESObjectWEAP::InstanceData *apInstanceData) {
    float fshotsPerSec = arWeapon.GetShotsPerSecond(apInstanceData);
    float factor = fDispRoFMult.uValue.f;
    return fshotsPerSec * factor;
}

float CombatFormulas::GetWeaponDisplayAccuracy(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, Actor *apActor) {
    float fchance = CalcWeaponAccuracy(arWeapon, apActor);
    if (arWeapon.QInstanceData()) {
        BGSKeywordForm *pkeywords = arWeapon.QInstanceData()->GetKeywordData();
        if (pkeywords && pkeywords->HasKeyword(static_cast<const BGSKeyword *>(IgnoreWeapAccBonusInUI.QForm()), arWeapon.QInstanceData())) {
            unsigned char ucIndex = arWeapon.QInstanceData() ? arWeapon.QInstanceData()->cAccuracyBonus : arWeapon.QObject()->QWeaponData().cAccuracyBonus;
            fchance += ucIndex * -0.01f;
        }
    }
    fchance *= 100.0f;
    return fchance;
}
