#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/hknptypes.h"

void hknpCharacterRigidBody::setTransform(const hkTransformf &arTransformf) {
    m_world->setBodyTransform(m_bodyId, arTransformf, hknpActivationBehavior::ACTIVATE);
}
