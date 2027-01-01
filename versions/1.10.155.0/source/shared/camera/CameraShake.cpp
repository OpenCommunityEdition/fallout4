#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/camera/camerashake.local.h"
#include "shared/misc/xgamesetting.h"

namespace { extern float fCameraShakeMult; }
namespace { extern float fCameraShakeCurrentTime; }

SettingT<GameSettingCollection> sCameraShakeFilename_G("sCameraShakeFilename_G", "%s\\Actors\\Character\\CameraShake.nif");

namespace {

const NiPointer<NiNode> &ShakeData::QShakeNode() const {
    return spShakeNode;
}

}  // namespace

float GetCameraShakeMult() {
    return fCameraShakeMult;
}

float GetCameraShakeCurrentTime() {
    return fCameraShakeCurrentTime;
}

void SetCameraShakeData(float afMult, float afCurrentTime) {
    fCameraShakeMult = afMult;
    fCameraShakeCurrentTime = afCurrentTime;
}
