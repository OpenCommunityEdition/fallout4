#pragma once
#include "bscore/bstsingleton.h"
#include "game/ai/camera/worldcamera.h"

namespace {

struct NullWorldCameraCallbacks : public IWorldCameraCallbacks, public BSTSingletonImplicit<NullWorldCameraCallbacks> {
    virtual void OnWorldStateEnter();
    virtual void OnExitStateEnter();
};

}  // namespace
