#include "bsmain/bsscenegraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderutil.h"
#include "game/misc/scenegraph.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/tes.h"
#include "shared/sky/sky.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<INISettingCollection> fDefaultFOV;

const NiRTTI SceneGraph::ms_RTTI("SceneGraph", &BSSceneGraph::ms_RTTI);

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

float SceneGraph::GetFarDistance() {
    float ffar;
    if (bCustomFarDistanceActive) {
        ffar = fCustomFarDistance;
    } else if (bMenuSceneGraph) {
        ffar = 20480.0f;
    } else {
        bool buseLODDist;
        if (tes && tes->GetWorldSpace() && !tes->GetWorldSpace()->GetTerrainManager(false)->GetHasLOD()) {
            ffar = fNoLODFarDistanceMax.uValue.f;
            buseLODDist = false;
        } else {
            ffar = 353840.0f;
            buseLODDist = true;
        }
        if (tes && tes->GetInterior() && tes->GetSky()->GetMode() == Sky::SM_INTERIOR) {
            float finteriorDist = tes->GetInterior()->GetDataClipDist();
            if (finteriorDist > 0.0f && finteriorDist < ffar)
                ffar = finteriorDist;
        }
        if (!buseLODDist)
            ffar = (ffar - fNoLODFarDistanceMin.uValue.f) * fNoLODFarDistancePct.uValue.f + fNoLODFarDistanceMin.uValue.f;
    }
    return ffar;
}
