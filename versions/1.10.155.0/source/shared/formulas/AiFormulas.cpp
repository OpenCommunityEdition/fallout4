#include <float.h>
#include <math.h>
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/detection/detectiondefs.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formulas/aiformulas.h"
#include "shared/formulas/aiformulas.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

extern SettingT<GameSettingCollection> fFollowSlowdownZoneWidth;
extern SettingT<GameSettingCollection> fFollowStopZoneMinMult;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakFlyingDistanceMult;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;
extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult;
extern SettingT<GameSettingCollection> iSoundLevelLoud;
extern SettingT<GameSettingCollection> iSoundLevelNormal;
extern SettingT<GameSettingCollection> iSoundLevelQuiet;
extern SettingT<GameSettingCollection> iSoundLevelSilent;
extern SettingT<GameSettingCollection> iSoundLevelVeryLoud;
extern SettingT<GameSettingCollection> fWaterKnockdownSizeLarge;
extern SettingT<GameSettingCollection> fWaterKnockdownSizeNormal;
extern SettingT<GameSettingCollection> fWaterKnockdownSizeSmall;
extern SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge;
extern SettingT<GameSettingCollection> fDetectEventMaxDistanceMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakCombatMod;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fBleedoutRate;
extern SettingT<GameSettingCollection> fSpeechcraftFavorMin;
extern SettingT<GameSettingCollection> fSpeechcraftFavorMax;
extern SettingT<GameSettingCollection> fCrimeAlarmRespMult;
namespace BSRandom { float Float(float, float); }
extern SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth;
extern SettingT<GameSettingCollection> fFollowWalkZoneMult;
extern SettingT<GameSettingCollection> fAIMaxWanderTime;
extern SettingT<GameSettingCollection> fAIEnergyLevelMult;
extern SettingT<GameSettingCollection> fAIEnergyLevelBase;
extern SettingT<GameSettingCollection> fAIIdleWaitTime;
extern SettingT<GameSettingCollection> fVoiceRateBase;
extern SettingT<GameSettingCollection> fDefaultBowSpeedBonus;

SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);
SettingT<GameSettingCollection> iLightLevelInteriorMod("iLightLevelInteriorMod", 50);
SettingT<GameSettingCollection> iLightLevelExteriorMod("iLightLevelExteriorMod", 0);
SettingT<GameSettingCollection> iLightLevelMax("iLightLevelMax", 300);
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);
SettingT<GameSettingCollection> fAvoidPlayerDistance("fAvoidPlayerDistance", 100.0f);
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);
SettingT<GameSettingCollection> fActorAlertSoundTimer("fActorAlertSoundTimer", 2.0f);
SettingT<GameSettingCollection> iSoundLevelSilent("iSoundLevelSilent", 10);
SettingT<GameSettingCollection> iSoundLevelQuiet("iSoundLevelQuiet", 25);
SettingT<GameSettingCollection> iSoundLevelNormal("iSoundLevelNormal", 50);
SettingT<GameSettingCollection> iSoundLevelLoud("iSoundLevelLoud", 100);
SettingT<GameSettingCollection> iSoundLevelVeryLoud("iSoundLevelVeryLoud", 200);
SettingT<GameSettingCollection> fBigBumpSpeed("fBigBumpSpeed", 600.0f);
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);
SettingT<GameSettingCollection> iDetectEventLightLevelExterior("iDetectEventLightLevelExterior", 100);
SettingT<GameSettingCollection> iDetectEventLightLevelInterior("iDetectEventLightLevelInterior", 100);
SettingT<GameSettingCollection> fDetectProjectileDistancePlayer("fDetectProjectileDistancePlayer", 512.0f);
SettingT<GameSettingCollection> fDetectProjectileDistanceNPC("fDetectProjectileDistanceNPC", 256.0f);
SettingT<GameSettingCollection> fDetectProjectileTime("fDetectProjectileTime", 0.33f);
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);
SettingT<GameSettingCollection> fDetectionCheckShouldHelpDeadAllyTime("fDetectionCheckShouldHelpDeadAllyTime", 5.0f);
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);
SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior("fDetectionVisualDistanceMultExterior", 0.33f);
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);
SettingT<GameSettingCollection> fDetectionLOSDistanceAngle("fDetectionLOSDistanceAngle", 45.0f);
SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior("fDetectionLOSDistanceMultExterior", 0.5f);
SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior("fDetectionLOSDistanceMultInterior", 0.5f);
SettingT<GameSettingCollection> fDetectionCoverOffset("fDetectionCoverOffset", 12.0f);
SettingT<GameSettingCollection> fDetectionCoverVerticalOffset("fDetectionCoverVerticalOffset", 18.0f);
SettingT<GameSettingCollection> fDetectionCoverDistance("fDetectionCoverDistance", 192.0f);
SettingT<GameSettingCollection> fDetectionCoverVerticalHeight("fDetectionCoverVerticalHeight", 256.0f);
SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult("fDetectionCoverVerticalDistanceMult", 2.0f);
SettingT<GameSettingCollection> fDetectionForceDetectTime("fDetectionForceDetectTime", 1.0f);
SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult("fDetectionCombatNonTargetDistanceMult", 0.75f);
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);
SettingT<GameSettingCollection> iDetectionObjectVisibilityMax("iDetectionObjectVisibilityMax", 3);
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
SettingT<GameSettingCollection> iCrimeCommentNumber("iCrimeCommentNumber", 2);
SettingT<GameSettingCollection> iCrimeStealDontCareValue("iCrimeStealDontCareValue", 3);
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);
SettingT<GameSettingCollection> fActorAlphaFadeSeconds("fActorAlphaFadeSeconds", 1.0f);
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);
SettingT<GameSettingCollection> iRelationshipLoverValue("iRelationshipLoverValue", 400);
SettingT<GameSettingCollection> iRelationshipAllyValue("iRelationshipAllyValue", 300);
SettingT<GameSettingCollection> iRelationshipConfidantValue("iRelationshipConfidantValue", 200);
SettingT<GameSettingCollection> iRelationshipFriendValue("iRelationshipFriendValue", 100);
SettingT<GameSettingCollection> iRelationshipAcquaintanceValue("iRelationshipAcquaintanceValue", 0);
SettingT<GameSettingCollection> iRelationshipRivalValue("iRelationshipRivalValue", -100);
SettingT<GameSettingCollection> iRelationshipFoeValue("iRelationshipFoeValue", -200);
SettingT<GameSettingCollection> iRelationshipEnemyValue("iRelationshipEnemyValue", -300);
SettingT<GameSettingCollection> iRelationshipArchnemesisValue("iRelationshipArchnemesisValue", -400);
SettingT<GameSettingCollection> iFavorLoverValue("iFavorLoverValue", 400);
SettingT<GameSettingCollection> iFavorAllyValue("iFavorAllyValue", 300);
SettingT<GameSettingCollection> iFavorConfidantValue("iFavorConfidantValue", 200);
SettingT<GameSettingCollection> iFavorFriendValue("iFavorFriendValue", 100);
SettingT<GameSettingCollection> iFavorAcquaintanceValue("iFavorAcquaintanceValue", 0);
SettingT<GameSettingCollection> iFavorRivalValue("iFavorRivalValue", 0);
SettingT<GameSettingCollection> iFavorFoeValue("iFavorFoeValue", 0);
SettingT<GameSettingCollection> iFavorEnemyValue("iFavorEnemyValue", 0);
SettingT<GameSettingCollection> iFavorArchnemesisValue("iFavorArchnemesisValue", 0);
SettingT<GameSettingCollection> iCrimeFavorBaseValue("iCrimeFavorBaseValue", 0);
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);
SettingT<GameSettingCollection> iCrimeRegardBaseValue("iCrimeRegardBaseValue", 0);
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);
SettingT<GameSettingCollection> iFavorPointsRestore("iFavorPointsRestore", 4);
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);
SettingT<GameSettingCollection> fAVDCharismaBaseEasy("fAVDCharismaBaseEasy", 50.0f);
SettingT<GameSettingCollection> fAVDCharismaBaseMedium("fAVDCharismaBaseMedium", 25.0f);
SettingT<GameSettingCollection> fAVDCharismaBaseHard("fAVDCharismaBaseHard", 0.0f);
SettingT<GameSettingCollection> fAVDCharismaMultEasy("fAVDCharismaMultEasy", 5.0f);
SettingT<GameSettingCollection> fAVDCharismaMultMedium("fAVDCharismaMultMedium", 4.0f);
SettingT<GameSettingCollection> fAVDCharismaMultHard("fAVDCharismaMultHard", 3.0f);
SettingT<GameSettingCollection> fAVDCharismaMin("fAVDCharismaMin", 5.0f);
SettingT<GameSettingCollection> fAVDCharismaMax("fAVDCharismaMax", 95.0f);
SettingT<GameSettingCollection> fAVDCharismaXPEasy("fAVDCharismaXPEasy", 5.0f);
SettingT<GameSettingCollection> fAVDCharismaXPMedium("fAVDCharismaXPMedium", 10.0f);
SettingT<GameSettingCollection> fAVDCharismaXPHard("fAVDCharismaXPHard", 15.0f);
SettingT<GameSettingCollection> fBarterMax("fBarterMax", 2.5f);
SettingT<GameSettingCollection> fBarterMin("fBarterMin", 1.5f);
SettingT<GameSettingCollection> fBarterBuyMax("fBarterBuyMax", 1.05f);
SettingT<GameSettingCollection> fBarterSellMax("fBarterSellMax", 0.95f);
SettingT<GameSettingCollection> fAiAcquireStealBase("fAiAcquireStealBase", 0.0f);
SettingT<GameSettingCollection> fAiAcquireStealMult("fAiAcquireStealMult", -1.0f);
SettingT<GameSettingCollection> fAiAcquirePickBase("fAiAcquirePickBase", 0.0f);
SettingT<GameSettingCollection> fAiAcquirePickMult("fAiAcquirePickMult", -1.0f);
SettingT<GameSettingCollection> fAiAcquireKillBase("fAiAcquireKillBase", 50.0f);
SettingT<GameSettingCollection> fAiAcquireKillMult("fAiAcquireKillMult", -1.0f);
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);
SettingT<GameSettingCollection> iFriendHitCombatAllowed("iFriendHitCombatAllowed", 3);
SettingT<GameSettingCollection> iFriendHitNonCombatAllowed("iFriendHitNonCombatAllowed", 0);
SettingT<GameSettingCollection> iAllyHitCombatAllowed("iAllyHitCombatAllowed", 1000);
SettingT<GameSettingCollection> iAllyHitNonCombatAllowed("iAllyHitNonCombatAllowed", 3);
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 60.0f);
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);
SettingT<GameSettingCollection> fAISocialTimerToWaitForEvent("fAISocialTimerToWaitForEvent", 20.0f);
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax("fAISwitchHeadtrackTargetTimerMax", 10.0f);
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin("fAISwitchHeadtrackTargetTimerMin", 2.0f);
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
SettingT<GameSettingCollection> fAIFurnitureDestinationRadius("fAIFurnitureDestinationRadius", 25.0f);
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);
SettingT<GameSettingCollection> fAISpectatorRememberThreatTimer("fAISpectatorRememberThreatTimer", 20.0f);
SettingT<GameSettingCollection> fAISpectatorShutdownDistance("fAISpectatorShutdownDistance", 1000.0f);
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 20.0f);
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);
SettingT<GameSettingCollection> fAttractionObjectRememberVisible("fAttractionObjectRememberVisible", 10.0f);
SettingT<GameSettingCollection> fAttractionObjectRememberOccluded("fAttractionObjectRememberOccluded", 1.0f);
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
SettingT<GameSettingCollection> fAIWanderDefaultMinDist("fAIWanderDefaultMinDist", 200.0f);
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 4000);
SettingT<GameSettingCollection> iCrimeAlarmLowRecDistance("iCrimeAlarmLowRecDistance", 2000);
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
SettingT<GameSettingCollection> fAITeammateKeepWeaponDrawnAfterCombatTimer("fAITeammateKeepWeaponDrawnAfterCombatTimer", 20.0f);
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 120.0f);
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 60.0f);
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax("fAIHeadTrackStayInOffsetMax", 6.0f);
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 600.0f);
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
SettingT<GameSettingCollection> fAISpectatorThreatDistMelee("fAISpectatorThreatDistMelee", 512.0f);
SettingT<GameSettingCollection> fAISpectatorThreatDistRanged("fAISpectatorThreatDistRanged", 256.0f);
SettingT<GameSettingCollection> fAISpectatorThreatDistExplosion("fAISpectatorThreatDistExplosion", 512.0f);
SettingT<GameSettingCollection> fAISpectatorThreatDistMine("fAISpectatorThreatDistMine", 256.0f);
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 10.0f);
SettingT<GameSettingCollection> fAIWaitingforScriptCallback("fAIWaitingforScriptCallback", 5.0f);
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
SettingT<GameSettingCollection> fAISpeechChallengeRewardDelay("fAISpeechChallengeRewardDelay", 1.0f);
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
SettingT<GameSettingCollection> fAIInDialogueModewithPlayerTimer("fAIInDialogueModewithPlayerTimer", 30.0f);
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance("fAIInDialogueModeWithPlayerDistance", 250.0f);
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);
SettingT<GameSettingCollection> fFlyingActorDefaultTurningSpeed("fFlyingActorDefaultTurningSpeed", 0.0f);
SettingT<GameSettingCollection> fActorDefaultTurningSpeed("fActorDefaultTurningSpeed", 6.2831855f);
SettingT<GameSettingCollection> iActorTorsoMaxRotation("iActorTorsoMaxRotation", 45);
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);
SettingT<GameSettingCollection> fAIUseWeaponDistance("fAIUseWeaponDistance", 5000.0f);
SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees("fAIUseWeaponToleranceDegrees", 20.0f);
SettingT<GameSettingCollection> fAIUseMagicToleranceDegrees("fAIUseMagicToleranceDegrees", 5.0f);
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);
SettingT<GameSettingCollection> iDispKaramMax("iDispKaramMax", 20);
SettingT<GameSettingCollection> iStealWarnings("iStealWarnings", 2);
SettingT<GameSettingCollection> iPickPocketWarnings("iPickPocketWarnings", 2);
SettingT<GameSettingCollection> iGuardWarnings("iGuardWarnings", 2);
SettingT<GameSettingCollection> iTrespassWarnings("iTrespassWarnings", 2);
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);
SettingT<GameSettingCollection> iArrestOnSightNonViolent("iArrestOnSightNonViolent", 1000);
SettingT<GameSettingCollection> iArrestOnSightViolent("iArrestOnSightViolent", 999);
SettingT<GameSettingCollection> iAttackOnSightNonViolent("iAttackOnSightNonViolent", 0);
SettingT<GameSettingCollection> iAttackOnSightViolent("iAttackOnSightViolent", 2999);
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);
SettingT<GameSettingCollection> iCrimeEnemyCoolDownTimer("iCrimeEnemyCoolDownTimer", 24);
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileDistance("fAggroRadiusViolatedCheckProjectileDistance", 384.0f);
SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult("fAggroRadiusViolatedWarnAttackRadiusMult", 0.33f);
SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult("fAggroRadiusViolatedAttackRadiusMult", 0.67f);
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);
SettingT<GameSettingCollection> fAmbushOverRideRadiusforPlayerDetection("fAmbushOverRideRadiusforPlayerDetection", 1000.0f);
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);

SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition",
    2.0f);

SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);
SettingT<GameSettingCollection> fAIStayAwayHysteresis("fAIStayAwayHysteresis", 25.0f);
SettingT<GameSettingCollection> iSkillPointsTagSkillMult("iSkillPointsTagSkillMult", 1);
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);
SettingT<GameSettingCollection> iKarmaMin("iKarmaMin", -1000);
SettingT<GameSettingCollection> iKarmaMax("iKarmaMax", 1000);
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);
SettingT<GameSettingCollection> iSecondsToSleepPerUpdate("iSecondsToSleepPerUpdate", 900);
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);
SettingT<GameSettingCollection> iMoodFaceValue("iMoodFaceValue", 50);
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
SettingT<GameSettingCollection> fAIStayonScriptHeadtrack("fAIStayonScriptHeadtrack", 20.0f);
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
SettingT<GameSettingCollection> fActorLookingHeightMult("fActorLookingHeightMult", 0.75f);

BGSDefaultObject CommandModeTravelPackageDO_SC("CommandModeTravelPackage_DO", 82,
    "Package used when the player gives a companion the command to travel to somewhere.");

BGSDefaultObject CommandModeActivatePackageDO_SC("CommandModeActivatePackage_DO", 82,
    "Package used when the player gives a companion the command to activate something.");

BGSDefaultObject LeaveWorkstationPackageDO_SC("LeaveWorkstationPackage_DO", 82,
    "Package used when the player activates a crafting station or terminal that is in use.");

BGSDefaultObject LinkedRefBroadcastSpeaker_DO("LinkedRefBroadcastSpeakerKeyword", 4,
    "Keyword used to have a linked ref say the same line of as its linked Ref");

PerActivitySettings::PerActivitySettings(SettingT<GameSettingCollection> &apStartMin, SettingT<GameSettingCollection> &apStartMax,
                                         SettingT<GameSettingCollection> &apDurMin, SettingT<GameSettingCollection> &apDurMax) :
                                         StartMin(apStartMin), StartMax(apStartMax), DurMin(apDurMin), DurMax(apDurMax) {}

float AiFormulas::RandomHour(float afMin, float afMax) {
    float fFloat = BSRandom::Float(afMin, afMin > afMax ? afMax + 24.0f : afMax);
    if (fFloat - 24.0f < 0.0f)
        return fFloat;
    return fFloat - 24.0f;
}

SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);

int AiFormulas::GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult) {
    int isoundLevel = 0;
    switch (aeSoundLevel) {
    case SOUND_LEVEL_LOUD:
        isoundLevel = iSoundLevelLoud.Int();
        break;
    case SOUND_LEVEL_NORMAL:
        isoundLevel = iSoundLevelNormal.Int();
        break;
    case SOUND_LEVEL_SILENT:
        isoundLevel = iSoundLevelSilent.Int();
        break;
    case SOUND_LEVEL_VERY_LOUD:
        isoundLevel = iSoundLevelVeryLoud.Int();
        break;
    case SOUND_LEVEL_QUIET:
        isoundLevel = iSoundLevelQuiet.Int();
        break;
    }
    return static_cast<int>(isoundLevel * afSoundLevelMult);
}

float AiFormulas::GetWaterKnockdownMult(RACE_SIZE aeSize) {
    float fMult = 1.0f;
    switch (aeSize) {
    case RACE_SIZE_SMALL:
        fMult = fWaterKnockdownSizeSmall.uValue.f;
        break;
    case RACE_SIZE_MEDIUM:
        fMult = fWaterKnockdownSizeNormal.uValue.f;
        break;
    case RACE_SIZE_LARGE:
        fMult = fWaterKnockdownSizeLarge.uValue.f;
        break;
    case RACE_SIZE_EXTRA_LARGE:
        fMult = fWaterKnockdownSizeVeryLarge.uValue.f;
        break;
    }
    return fMult;
}

float AiFormulas::GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved) {
    float fdistance = fSneakMaxDistance.uValue.f;
    if (abExterior)
        fdistance *= fSneakExteriorDistanceMult.uValue.f;
    fdistance *= abTargetObserved ? fSneakTargetObservedDistanceMult.uValue.f : 1.0f;
    fdistance *= abFlying ? fSneakFlyingDistanceMult.uValue.f : 1.0f;
    float fvalue;
    switch (aeTargetSize) {
    case RACE_SIZE_SMALL:
        fvalue = fSneakDetectionSizeSmall.uValue.f;
        break;
    case RACE_SIZE_MEDIUM:
        fvalue = fSneakDetectionSizeNormal.uValue.f;
        break;
    case RACE_SIZE_LARGE:
        fvalue = fSneakDetectionSizeLarge.uValue.f;
        break;
    case RACE_SIZE_EXTRA_LARGE:
        fvalue = fSneakDetectionSizeVeryLarge.uValue.f;
        break;
    default:
        return fdistance;
    }
    if (fvalue > 1.0f)
        fdistance *= fSneakLargeActorDistanceMult.uValue.f * fvalue;
    return fdistance;
}

void AiFormulas::CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData) {
    arDetectionData.fBasePerception = fSneakPerceptionSkillMin.uValue.f + (fSneakPerceptionSkillMax.uValue.f - fSneakPerceptionSkillMin.uValue.f) * (arDetectionData.fPerception * 0.1f);
    float fmodPerception = arDetectionData.bAlert ? fSneakAlertMod.uValue.f : 0.0f;
    float ftargetActionValue = arDetectionData.bSleeping ? fSneakSleepMod.uValue.f : 0.0f;
    float fdetectionDistance = arDetectionData.bAlert && !arDetectionData.bCombatTarget ? fSneakCombatMod.uValue.f : 0.0f;
    float fsoundDistanceAttenuation = (1.0f + fmodPerception + ftargetActionValue + fdetectionDistance) * arDetectionData.fBasePerception;
    float fdeaf = arDetectionData.bExterior ? fSneakExteriorDistanceMult.uValue.f : 1.0f;
    float factorVisualSkill = arDetectionData.fSoundDetectionDistance * fDetectEventMaxDistanceMult.uValue.f;
    factorVisualSkill = BSMIN(factorVisualSkill, fSneakMaxDistance.uValue.f);
    float fbaseVisual = factorVisualSkill * fdeaf;
    float flightMult = (fbaseVisual - arDetectionData.fTargetDistance) / fbaseVisual;
    float fblind = powf(BSMAX(flightMult, 0.0f), fSneakDistanceAttenuationExponent.uValue.f);
    float flight = arDetectionData.iTargetActionSound * fSneakActionMult.uValue.f;
    arDetectionData.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
    if (arDetectionData.fDeafness < 100.0f) {
        float fdistanceAttenuation = (100.0f - arDetectionData.fDeafness) / 100.0f;
        float los = arDetectionData.b360LOS ? 1.0f : fSneakSoundLosMult.uValue.f;
        float sound = los * fblind * fSneakSoundsMult.uValue.f * flight * fdistanceAttenuation;
        arDetectionData.fSoundDetectionLevel += BSMAX(sound, 0.0f);
    }
    arDetectionData.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
    if (arDetectionData.bLOS && !arDetectionData.bSleeping) {
        float lightMult = arDetectionData.bExterior ? fSneakLightExteriorMult.uValue.f : fSneakLightMult.uValue.f;
        float visibility = arDetectionData.fModifiedLightLevel * lightMult + fDetectionSneakLightMod.uValue.f;
        float vision = (100.0f - arDetectionData.fBlindness) / 100.0f;
        arDetectionData.fVisualDetectionLevel += fblind * fsoundDistanceAttenuation * fSneakSkillMult.uValue.f + fblind * visibility * vision;
    }
}

float AiFormulas::CalculateDetectionRange(const DetectionFormulaData &arDetectionData, float afDesiredDetectionLevel) {
    float fresult = fSneakVisualBaseValue.uValue.f;
    float fdesiredOffset = arDetectionData.fVisualDetectionLevel;
    if (fdesiredOffset > fresult) {
        float fbaseOffset = arDetectionData.fTargetStealth;
        float adjusted = afDesiredDetectionLevel - fresult + fbaseOffset;
        if (adjusted > 0.0f) {
            float maxValue = arDetectionData.fVisualDetectionDistance;
            float fValue = maxValue - powf(adjusted / (fdesiredOffset - fresult + fbaseOffset),
                1.0f / fSneakDistanceAttenuationExponent.uValue.f) * (maxValue - arDetectionData.fTargetDistance);
            if (fValue < maxValue)
                return fValue;
            return maxValue;
        }
        return arDetectionData.fVisualDetectionDistance;
    }
    return -FLT_MAX;
}

float AiFormulas::CalculateSoundDetectionRange(const DetectionFormulaData &arDetectionData, float afDesiredDetectionLevel) {
    float fresult = arDetectionData.fSoundDetectionLevel;
    float fdesiredOffset = fSneakSoundBaseValue.uValue.f;
    if (fresult > fdesiredOffset) {
        float fbaseOffset = afDesiredDetectionLevel - fdesiredOffset;
        if (fbaseOffset > 0.0f) {
            float range = fresult - fdesiredOffset;
            float exponent = 1.0f / fSneakDistanceAttenuationExponent.uValue.f;
            float base = arDetectionData.fSoundDetectionDistance;
            float fValue = base - powf(fbaseOffset / range, exponent) * (base - arDetectionData.fTargetDistance);
            if (fValue < base)
                return fValue;
            return base;
        }
        return arDetectionData.fSoundDetectionDistance;
    }
    return -FLT_MAX;
}

SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);

bool AiFormulas::ComputeShouldSendAlarm(int aiDispostiontotarget, int aiResponsiblity) {
    return static_cast<float>(aiDispostiontotarget) < static_cast<float>(aiResponsiblity) * fCrimeAlarmRespMult.Float();
}

float AiFormulas::ComputeTimeTillNextWander(int aiEngergyLevel) {
    return BSRandom::Float(0.0f,
        (fAIMaxWanderTime.Float() - (static_cast<float>(aiEngergyLevel) * fAIEnergyLevelMult.Float() + fAIEnergyLevelBase.Float())) * 0.5f);
}

float AiFormulas::ComputeTimeTillNextIdle(int aiEngergyLevel) {
    float fFloat = fAIEnergyLevelMult.Float();
    float fFloat2 = fAIEnergyLevelBase.Float();
    float fFloat3 = fAIIdleWaitTime.Float();
    if (fabsf((100.0f - (static_cast<float>(aiEngergyLevel) * fFloat + fFloat2 + fFloat3)) * 0.01f) > 0.0f &&
        60.0f - fabsf((100.0f - (static_cast<float>(aiEngergyLevel) * fFloat + fFloat2 + fFloat3)) * 0.01f) * 40.0f >= 0.0f)
        return 60.0f - fabsf((100.0f - (static_cast<float>(aiEngergyLevel) * fFloat + fFloat2 + fFloat3)) * 0.01f) * 40.0f;
    return 0.0f;
}

SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);
SettingT<GameSettingCollection> fAVDMeleeDamageMult("fAVDMeleeDamageMult", 0.01f);
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);

float AiFormulas::AVDeriveVoiceRate(const ActorValueOwner *apActor, const ActorValueInfo &arInfo) {
    return fVoiceRateBase.Float();
}

float AiFormulas::GetFollowRadiusStop(float afbasePackRadius) {
    float half = fFollowStopZoneMinMult.uValue.f;
    float diff = afbasePackRadius - fFollowSlowdownZoneWidth.uValue.f;
    float product = half * afbasePackRadius;
    if (product > diff)
        return product;
    return diff;
}

float AiFormulas::GetFollowRadiusWalk(float afbasePackRadius) {
    return fFollowWalkZoneMult.Float() * afbasePackRadius;
}

float AiFormulas::GetFollowRadiusSlow(float afbasePackRadius) {
    return afbasePackRadius;
}

float AiFormulas::GetFollowRadiusStartMoving(float afbasePackRadius) {
    return fFollowMatchSpeedZoneWidth.Float() * 0.5f + afbasePackRadius;
}

float AiFormulas::GetFollowRadiusMatchSpeed(float afbasePackRadius) {
    return fFollowMatchSpeedZoneWidth.Float() + afbasePackRadius;
}

bool FollowerDist::operator>(const FollowerDist &aFollowerDist) const {
    if (fPackDesiredDist == aFollowerDist.fPackDesiredDist)
        return aFollowerDist.fActualDistSqr < fActualDistSqr;
    return fPackDesiredDist > aFollowerDist.fPackDesiredDist;
}

SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);
SettingT<GameSettingCollection> fActionPointsRegenDelayMax("fActionPointsRegenDelayMax", 5.0f);
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);
SettingT<INISettingCollection> bHealthRegenFromRacePlayerOnly("bHealthRegenFromRacePlayerOnly:General", true);
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);
SettingT<GameSettingCollection> fBleedoutDefault("fBleedoutDefault", 0.2f);
SettingT<GameSettingCollection> fBleedoutRate("fBleedoutRate", 15.0f);
SettingT<GameSettingCollection> fBleedoutMin("fBleedoutMin", 5.0f);
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);

float AiFormulas::CalcBleedoutTimer(float afCurrentHealth, float afBleedoutHealth) {
    if (afBleedoutHealth > 0.0f && (afBleedoutHealth - afCurrentHealth) / afBleedoutHealth * fBleedoutRate.Float() > 0.0f)
        return (afBleedoutHealth - afCurrentHealth) / afBleedoutHealth * fBleedoutRate.Float();
    return 0.0f;
}

SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);

float AiFormulas::AVDeriveBowSpeedBonus(const ActorValueOwner *apActor, const ActorValueInfo &arInfo) {
    return fDefaultBowSpeedBonus.Float();
}

SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);

float AiFormulas::ApplySpeechCraftFavorModifier(float afBaseCost, float afSpeechCraft) {
    return ((fSpeechcraftFavorMin.Float() - fSpeechcraftFavorMax.Float()) * (afSpeechCraft * 0.01f) + fSpeechcraftFavorMax.Float()) * afBaseCost;
}

float AiFormulas::ApplySpeechCraftFavorModifierToTotalPoints(float afBaseCost, float afSpeechCraft) {
    return afBaseCost / ((fSpeechcraftFavorMin.Float() - fSpeechcraftFavorMax.Float()) * (afSpeechCraft * 0.01f) + fSpeechcraftFavorMax.Float());
}

SettingT<GameSettingCollection> fAVDActionPointsMult("fAVDActionPointsMult", 2.0f);
SettingT<GameSettingCollection> fAVDActionPointsBase("fAVDActionPointsBase", 65.0f);
SettingT<GameSettingCollection> fAVDCarryWeightMult("fAVDCarryWeightMult", 25.0f);
SettingT<GameSettingCollection> fAVDCarryWeightBase("fAVDCarryWeightBase", 150.0f);
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);
SettingT<GameSettingCollection> fAVDHealthStartEndMult("fAVDHealthStartEndMult", 10.0f);
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);
