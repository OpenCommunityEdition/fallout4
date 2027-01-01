#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/computerotationtotarget/hkbcomputerotationtotargetmodifier.h"
#include "havok/behavior/behavior/modifier/computerotationtotarget/hkbcomputerotationtotargetmodifierutils.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbComputeRotationToTargetModifier::hkbComputeRotationToTargetModifier(const hkbComputeRotationToTargetModifier &arHkbComputeRotationToTargetModifier) : hkbModifier(arHkbComputeRotationToTargetModifier), m_rotationOut(arHkbComputeRotationToTargetModifier.m_rotationOut), m_targetPosition(arHkbComputeRotationToTargetModifier.m_targetPosition), m_currentPosition(arHkbComputeRotationToTargetModifier.m_currentPosition), m_currentRotation(arHkbComputeRotationToTargetModifier.m_currentRotation), m_localAxisOfRotation(arHkbComputeRotationToTargetModifier.m_localAxisOfRotation), m_localFacingDirection(arHkbComputeRotationToTargetModifier.m_localFacingDirection), m_resultIsDelta(arHkbComputeRotationToTargetModifier.m_resultIsDelta) {}

hkbNode *hkbComputeRotationToTargetModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbComputeRotationToTargetModifier(*this);
}

void hkbComputeRotationToTargetModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbComputeRotationToTargetModifierUtils::modifyInternal(*this);
}
