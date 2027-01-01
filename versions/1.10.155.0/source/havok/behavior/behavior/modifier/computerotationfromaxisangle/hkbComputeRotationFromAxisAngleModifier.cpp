#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbcomputerotationfromaxisanglemodifier.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbComputeRotationFromAxisAngleModifier::hkbComputeRotationFromAxisAngleModifier(const hkbComputeRotationFromAxisAngleModifier &arHkbComputeRotationFromAxisAngleModifier) : hkbModifier(arHkbComputeRotationFromAxisAngleModifier), m_rotationOut(arHkbComputeRotationFromAxisAngleModifier.m_rotationOut), m_axis(arHkbComputeRotationFromAxisAngleModifier.m_axis), m_angleDegrees(arHkbComputeRotationFromAxisAngleModifier.m_angleDegrees) {}

hkbNode *hkbComputeRotationFromAxisAngleModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbComputeRotationFromAxisAngleModifier(*this);
}
