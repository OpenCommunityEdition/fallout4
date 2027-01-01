#include "havok/behavior/utilities/physics/hkbragdollutils.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbRagdollUtils::getApproxCurrentPoseWorldSpace(hkbPhysicsInterface *physics, hkbRagdollInterface *ragdoll, hkQsTransformf *out,
    int outSize, float t) {
    const hkaSkeleton *sk = ragdoll->getSkeleton();
    short n = sk->m_bones.getSize();
    for (int i = 0; i < n; ++i)
        getApproxCurrentPoseWorldSpaceInternal(physics, ragdoll, i, out[i], t);
}
