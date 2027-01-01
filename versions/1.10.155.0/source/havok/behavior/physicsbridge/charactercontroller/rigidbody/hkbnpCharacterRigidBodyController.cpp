#include "havok/behavior/physicsbridge/charactercontroller/hkbnpcharactercontroller.h"
#include "havok/behavior/physicsbridge/charactercontroller/rigidbody/hkbnpcharacterrigidbodycontroller.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/hkbbase.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"

void hkbnpCharacterRigidBodyController::applyVelocityModifiers(const hkbContext &arHkbContext,
                                                               const hkbGeneratorOutput &arHkbGeneratorOutput,
                                                               const hkVector4f &arVector4f, hkBinaryReal aBinaryReal, float afValue,
                                                               hkVector4f &arVector4f2) {
    hkbnpCharacterController::applyVelocityModifiers(arHkbContext, arHkbGeneratorOutput, arVector4f, aBinaryReal, afValue, arVector4f2);
}

bool hkbnpCharacterRigidBodyController::isIntegratedWithPhysics() const {
    return true;
}

void hkbnpCharacterRigidBodyController::setPosition(const hkVector4f &arVector4f) {
    m_characterRigidBody->setPosition(arVector4f);
}

hknpBodyId hkbnpCharacterRigidBodyController::getBodyId() const {
    return m_characterRigidBody->m_bodyId;
}

hknpWorld *hkbnpCharacterRigidBodyController::getWorld() const {
    return m_characterRigidBody->m_world;
}
