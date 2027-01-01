#include "havok/behavior/custom/modifier/bscomputeaddboneanim/bscomputeaddboneanimmodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

bool BSComputeAddBoneAnimModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (m_boneIndex == -1) {
        arStringPtr.printf("The BSComputeAddBoneAnimModifier requires that targeted bone has a valid index.");
        return false;
    }
    return true;
}
