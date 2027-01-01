#include <xmmintrin.h>
#include "havok/behavior/custom/modifier/bscomputeaddboneanim/bscomputeaddboneanimmodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &arComputeAddBoneAnimModifier) :
                                                           hkbModifier(arComputeAddBoneAnimModifier),
                                                           m_boneIndex(arComputeAddBoneAnimModifier.m_boneIndex),
                                                           m_translationLSOut(arComputeAddBoneAnimModifier.m_translationLSOut),
                                                           m_rotationLSOut(arComputeAddBoneAnimModifier.m_rotationLSOut),
                                                           m_scaleLSOut(arComputeAddBoneAnimModifier.m_scaleLSOut) {
    m_userData |= FLAG_ACTIVE_ONLY;
    m_pSkeletonMemory = 0;
}

hkbNode *BSComputeAddBoneAnimModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSComputeAddBoneAnimModifier(*this);
}

bool BSComputeAddBoneAnimModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_boneIndex == -1) {
        arStringPtr.printf("The BSComputeAddBoneAnimModifier requires that targeted bone has a valid index.");
        return false;
    }
    return true;
}
