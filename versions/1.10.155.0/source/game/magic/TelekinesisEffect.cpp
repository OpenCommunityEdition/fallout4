#include "bsmain/setting.h"
#include "game/magic/magictarget.h"
#include "game/magic/telekinesiseffect.local.h"
#include "shared/magic/effectarchetype.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fMagicTelekinesisThrowMax;
extern SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate;
extern SettingT<GameSettingCollection> fMagicTelekinesisMoveBase;
extern SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate;
extern SettingT<GameSettingCollection> fMagicTelekinesisMoveMax;
extern SettingT<GameSettingCollection> sMagicTelekinesisNoRecast;

TelekinesisEffect::CheckRigidBodyFunctor::CheckRigidBodyFunctor() : bFoundRigidBody(false) {}

bool TelekinesisEffect::CheckRigidBodyFunctor::QFoundRigidBody() const {
    return bFoundRigidBody;
}

void TelekinesisEffect::Finish() {
    RemoveSpring();
}

TelekinesisEffect::RemoveSpringFunctor::RemoveSpringFunctor(TelekinesisEffect &arEffect) : rEffect(arEffect) {}

void TelekinesisEffect::AdjustMoveVelocity(float afSecondsElapsed) {
    switch (eState) {
    case HOLD:
        fMoveVelocity = eState - 1;
        if (fThrowVelocity < fMagicTelekinesisThrowMax.Float()) {
            fThrowVelocity = fMagicTelekinesisThrowAccelerate.Float() * afSecondsElapsed + fThrowVelocity;
            if (bThrow == static_cast<unsigned char>(fMoveVelocity))
                bThrow = fThrowVelocity > 0.0f;
        }
        break;
    case DRAW:
        if (fMagicTelekinesisMoveBase.Float() > fMoveVelocity)
            fMoveVelocity = fMagicTelekinesisMoveBase.Float();
        fMoveVelocity = fMagicTelekinesisMoveAccelerate.Float() * afSecondsElapsed + fMoveVelocity;
        if (fMoveVelocity > fMagicTelekinesisMoveMax.Float())
            fMoveVelocity = fMagicTelekinesisMoveMax.Float();
        break;
    }
}

const char *TelekinesisEffect::GetNoRecastString() {
    return sMagicTelekinesisNoRecast.String();
}

namespace {

ActiveEffectFactory::AutoAERegistrar telekinesisRegistrar(EffectArchetypes::TELEKINESIS, TelekinesisEffect::Instantiate,
    TelekinesisEffect::CheckCastFunction, 0);

}  // namespace
