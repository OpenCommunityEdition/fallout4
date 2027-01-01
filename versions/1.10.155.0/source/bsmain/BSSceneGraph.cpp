#include "bsmain/bsscenegraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> BSSceneGraph::fNoLODFarDistanceMin("fNoLODFarDistanceMin:Display", 100.0f);
SettingT<INISettingCollection> BSSceneGraph::fNoLODFarDistanceMax("fNoLODFarDistanceMax:Display", 10240.0f);
SettingT<INISettingCollection> BSSceneGraph::fNoLODFarDistancePct("fNoLODFarDistancePct:Display", 1.0f);
SettingT<INISettingCollection> BSSceneGraph::fNearDistance("fNearDistance:Display", 15.0f);
SettingT<INISettingCollection> BSSceneGraph::fNear1stPersonDistance("fNear1stPersonDistance:Display", 1.0f);
SettingT<INISettingCollection> BSSceneGraph::fDefaultWorldFOV("fDefaultWorldFOV:Display", 70.0f);
SettingT<INISettingCollection> BSSceneGraph::fDefault1stPersonFOV("fDefault1stPersonFOV:Display", 80.0f);

float BSSceneGraph::GetFarDistance() {
    if (bMenuSceneGraph)
        return 20480.0f;
    return (fNoLODFarDistanceMax.uValue.f - fNoLODFarDistanceMin.uValue.f) * fNoLODFarDistancePct.uValue.f + fNoLODFarDistanceMin.uValue.f;
}

float BSSceneGraph::GetNearDistance() {
    return fNearDistance.uValue.f;
}

SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
