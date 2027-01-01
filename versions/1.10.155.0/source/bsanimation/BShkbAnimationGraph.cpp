#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bAlwaysSaveAllInfoS("bAlwaysSaveAllInfo:Animation", true);

namespace {

SettingT<INISettingCollection> fBoneLODDistanceScaleS("fBoneLODDistanceScale:Animation", 1.0f);
SettingT<INISettingCollection> fAnimInterpMinTimeS("fAnimInterpMinTime:Animation", 0.08f);
SettingT<INISettingCollection> fAnimInterpMaxTimeS("fAnimInterpMaxTime:Animation", 0.2f);
SettingT<INISettingCollection> fAnimInterpNearDistS("fAnimInterpNearDist:Animation", 1400.0f);
SettingT<INISettingCollection> fAnimInterpFarDistS("fAnimInterpFarDist:Animation", 1800.0f);
SettingT<INISettingCollection> fAnimInterpSlopS("fAnimInterpSlop:Animation", 0.25f);
SettingT<INISettingCollection> bFootIKS("bFootIK:Animation", true);
SettingT<INISettingCollection> bHandIKS("bHandIK:Animation", true);
SettingT<INISettingCollection> bDriveRagdollWithGraphS("bDriveRagdollWithGraph:Animation", true);
SettingT<INISettingCollection> bDrawAnimPoseInVDB("bDrawAnimPoseInVDB:Animation", false);
SettingT<INISettingCollection> bDrawRagdollPoseInVDB("bDrawRagdollPoseInVDB:Animation", false);

}  // namespace
