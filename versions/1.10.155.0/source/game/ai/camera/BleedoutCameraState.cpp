#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/bleedoutcamerastate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/vats.h"
#include "game/interface/hud/hudmodes.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace HUDMode { const HUDModeType &QVATSPlayback(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }

SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");

void BleedoutCameraState::End() {
    spAnimatedBone = 0;
    if (&VATS::QInstance())
        VATS::QInstance().SetMagicTimeSlowdown(0.0f, 0.0f);
    ActiveSound.Stop();
    SendHUDMessage::PopHudMode(HUDMode::QVATSPlayback());
}

void BleedoutCameraState::GetTargetPos(NiPoint3 &arTargetPos) const {
    NiPointer<Actor> spTarget;
    if (reinterpret_cast<PlayerCamera *>(&rCamera)->GetCameraTarget(spTarget)) {
        NiAVObject *override = spAnimatedBone;
        if (override) {
            arTargetPos = override->GetWorldTransform().m_Translate;
        } else {
            arTargetPos = spTarget->Get3D(false)->GetWorldTransform().m_Translate;
            arTargetPos.z += spTarget->GetEyeLevel();
        }
    }
}
