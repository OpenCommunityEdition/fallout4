#include "bsmain/bsscenegraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderutil.h"
#include "game/misc/scenegraph.h"
#include "gamebryo/corelibs/nimain/nicamera.h"

extern SettingT<INISettingCollection> fDefaultFOV;

SceneGraph::SceneGraph(const char *apSceneGraphName, bool abMenuSceneGraph, NiCamera *apCamera) : BSSceneGraph(apSceneGraphName,
                       abMenuSceneGraph, apCamera), fCustomNearDistance(0.0f), fCustomFarDistance(0.0f), bCustomNearDistanceActive(false),
                       bCustomFarDistanceActive(false) {
    BSShaderUtil::SetCameraFOV(this, fDefaultFOV.Float(), true, 0, false);
}

SceneGraph::~SceneGraph() {}

void SceneGraph::SetCustomNearDistance(const float &afDistance) {
    bCustomNearDistanceActive = true;
    fCustomNearDistance = afDistance;
}

void SceneGraph::RestoreDefaultNearDistance() {
    bCustomNearDistanceActive = false;
}

float SceneGraph::GetNearDistance() {
    if (bCustomNearDistanceActive)
        return fCustomNearDistance;
    return BSSceneGraph::GetNearDistance();
}

void SceneGraph::SetCustomFarDistance(float afDistance) {
    fCustomFarDistance = afDistance;
    bCustomFarDistanceActive = true;
}

void SceneGraph::RestoreDefaultFarDistance() {
    bCustomFarDistanceActive = false;
}
