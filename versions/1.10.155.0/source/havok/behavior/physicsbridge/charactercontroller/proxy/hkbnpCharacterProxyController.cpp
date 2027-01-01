#include "havok/behavior/physicsbridge/charactercontroller/hkbnpcharactercontroller.h"
#include "havok/behavior/physicsbridge/charactercontroller/proxy/hkbnpcharacterproxycontroller.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/hkbbase.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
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

void hkbnpCharacterProxyController::getPosition(hkVector4f &out) const {
    hknpCharacterProxy *inner = m_characterProxy.val();
    out.m_quad = inner->getTransform().getColumn<3>().m_quad;
}

void hkbnpCharacterProxyController::setPosition(const hkVector4f &arVector4f) {
    m_characterProxy->setPosition(arVector4f);
}

void hkbnpCharacterProxyController::getLinearVelocity(hkVector4f &out) const {
    out.m_quad = m_characterProxy->getLinearVelocity().m_quad;
}

hknpBodyId hkbnpCharacterProxyController::getBodyId() const {
    hknpBodyId kBodyId;
    return kBodyId = m_characterProxy->getPhantom();
}

hknpWorld *hkbnpCharacterProxyController::getWorld() const {
    return const_cast<hknpWorld *>(m_characterProxy->getWorld());
}
