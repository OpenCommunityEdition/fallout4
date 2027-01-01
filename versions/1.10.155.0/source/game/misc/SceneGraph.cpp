#include "game/misc/scenegraph.h"

SceneGraph::~SceneGraph() {}

void SceneGraph::SetCustomNearDistance(const float &afDistance) {
    bCustomNearDistanceActive = true;
    fCustomNearDistance = afDistance;
}

void SceneGraph::RestoreDefaultNearDistance() {
    bCustomNearDistanceActive = false;
}

void SceneGraph::SetCustomFarDistance(float afDistance) {
    fCustomFarDistance = afDistance;
    bCustomFarDistanceActive = true;
}

void SceneGraph::RestoreDefaultFarDistance() {
    bCustomFarDistanceActive = false;
}
