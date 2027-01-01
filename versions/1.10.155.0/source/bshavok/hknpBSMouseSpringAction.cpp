#include <xmmintrin.h>
#include "bshavok/hknpbsmousespringaction.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

hknpAction::Result hknpBSMouseSpringAction::applyActionForPhysicsUpdate(hknpWorld *apWorld, float aDeltaTime) {
    applyAction(apWorld, aDeltaTime, false);
    return hknpAction::RESULT_OK;
}

hknpAction::Result hknpBSMouseSpringAction::applyAction(hknpWorld *world, float deltaTime) {
    applyAction(world, deltaTime, true);
    return hknpAction::RESULT_OK;
}

void hknpBSMouseSpringAction::setWorldPosition(const hkVector4f &worldPosition) {
    m_worldPosition = worldPosition;
}

const hkVector4f &hknpBSMouseSpringAction::getWorldPosition() const {
    return m_worldPosition;
}

const hkVector4f &hknpBSMouseSpringAction::getLocalPosition() const {
    return m_localPosition;
}
