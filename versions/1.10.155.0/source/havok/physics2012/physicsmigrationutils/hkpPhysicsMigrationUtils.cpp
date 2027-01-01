#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpkeyframedrigidmotion.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

namespace {

void _processDynamicMotionCinfo(const hkpRigidBody &arRigidBody, hknpBodyCinfo &arHknpBodyCinfo,
                                hknpMotionPropertiesId aHknpMotionPropertiesId, hknpMotionCinfo &arHknpMotionCinfo) {
    arHknpMotionCinfo.initializeWithMass(&arHknpBodyCinfo, 1, arRigidBody.m_motion.getMass());
    arHknpMotionCinfo.m_motionPropertiesId = aHknpMotionPropertiesId;
    arHknpMotionCinfo.m_linearVelocity = arRigidBody.m_motion.m_linearVelocity;
    arHknpMotionCinfo.m_angularVelocity = arRigidBody.m_motion.m_angularVelocity;
}

}  // namespace
