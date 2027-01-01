#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
SettingT<INISettingCollection> uVATSNumAutoShots("uVATSNumAutoShots:VATS", 3u);
SettingT<INISettingCollection> uVATSNumLongBurstShots("uVATSNumLongBurstShots:VATS", 10u);
SettingT<INISettingCollection> uVATSNumAutoMeleeHits("uVATSNumAutoMeleeHits:VATS", 7u);
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
SettingT<INISettingCollection> bVATSMovementEvents("bVATSMovementEvents:VATS", false);
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
SettingT<GameSettingCollection> fVATSAPCostWeaponThrown("fVATSAPCostWeaponThrown", 30.0f);
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);
