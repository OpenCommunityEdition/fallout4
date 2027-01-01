#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/camera/camerashake.local.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> sCameraShakeFilename_G("sCameraShakeFilename_G", "%s\\Actors\\Character\\CameraShake.nif");

namespace {

const NiPointer<NiNode> &ShakeData::QShakeNode() const {
    return spShakeNode;
}

}  // namespace
