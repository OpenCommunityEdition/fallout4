#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarrayalg.inl"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/bleedoutcamerastate.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmodes.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/camera/tescamera.h"
#include "shared/camera/tescamerastate.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> sDeathCameraEffect;
namespace ActorUtils { NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst, bool abTarget); }
namespace HUDMode { const HUDModeType &QVATSPlayback(); }
namespace SendHUDMessage { void PushHudMode(const HUDModeType &arHUDMode); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }

SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");

void BleedoutCameraState::Begin() {
    RotationMtx = NiMatrix3::IDENTITY;
    unsigned int uiRand = BSRandom::UnsignedInt(0xFFFFFFFF);
    fRandHeading = uiRand * DEG_45 * 0.00003051851f;
    SendHUDMessage::PushHudMode(HUDMode::QVATSPlayback());
    VATS::QInstance().SetMagicTimeSlowdown(0.8f, 0.8f);
    BSAudioManager::QInstance().GetSoundHandleByName(ActiveSound, sDeathCameraEffect.uValue.str, 0.0f, 2050, 0);
    ActiveSound.Play();
    pPlayer->Show1stPerson(false);
    BGSBodyPartDefs::LIMB_ENUM part = BGSBodyPartDefs::LIMB_BEGIN;
    spAnimatedBone = ActorUtils::GetBodyPart3D(*pPlayer, part, false, false);
}

void BleedoutCameraState::End() {
    spAnimatedBone = 0;
    if (&VATS::QInstance())
        VATS::QInstance().SetMagicTimeSlowdown(0.0f, 0.0f);
    ActiveSound.Stop();
    SendHUDMessage::PopHudMode(HUDMode::QVATSPlayback());
}

void BleedoutCameraState::GetRotationMtx(NiMatrix3 &arRotation) const {
    arRotation = RotationMtx;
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
