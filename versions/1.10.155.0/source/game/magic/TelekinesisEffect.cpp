#include "game/magic/telekinesiseffect.local.h"

TelekinesisEffect::CheckRigidBodyFunctor::CheckRigidBodyFunctor() : bFoundRigidBody(false) {}

bool TelekinesisEffect::CheckRigidBodyFunctor::QFoundRigidBody() const {
    return bFoundRigidBody;
}

TelekinesisEffect::RemoveSpringFunctor::RemoveSpringFunctor(TelekinesisEffect &arEffect) : rEffect(arEffect) {}
