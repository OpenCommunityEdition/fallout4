#pragma once
#include "game/ai/camera/vatscamerastates.h"

namespace VATSCamera {

class CameraData {
public:
    VATSCamera::LookAtCameraState LookAtState;  // 0x0
    VATSCamera::StationaryCameraState StayAtState;  // 0x140
    VATSCamera::ActorLookCameraState ActorLookState;  // 0x1b0
};

}  // namespace VATSCamera
