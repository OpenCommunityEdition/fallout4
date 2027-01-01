#include "havok/behavior/physicsbridge/charactercontroller/hkbnpcharactercontroller.h"
#include "havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpcharacterproxycontroller.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/hkbbase.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

hkbnpCharacterProxyController::~hkbnpCharacterProxyController() {}

void hkbnpCharacterProxyController::applyVelocityModifiers(const hkbContext &arHkbContext, const hkbGeneratorOutput &arHkbGeneratorOutput,
                                                           const hkVector4f &arVector4f, hkBinaryReal aBinaryReal, float afValue,
                                                           hkVector4f &arVector4f2) {
    hkbnpCharacterController::applyVelocityModifiers(arHkbContext, arHkbGeneratorOutput, arVector4f, aBinaryReal, afValue, arVector4f2);
}

bool hkbnpCharacterProxyController::isIntegratedWithPhysics() const {
    return false;
}

void hkbnpCharacterProxyController::setPosition(const hkVector4f &arVector4f) {
    m_characterProxy->setPosition(arVector4f);
}

hknpWorld *hkbnpCharacterProxyController::getWorld() const {
    return const_cast<hknpWorld *>(m_characterProxy->getWorld());
}
