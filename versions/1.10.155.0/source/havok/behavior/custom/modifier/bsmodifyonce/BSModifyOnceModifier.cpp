#include "havok/behavior/custom/modifier/bsmodifyonce/bsmodifyoncemodifier.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int BSModifyOnceModifier::getMaxNumChildren(int aiValue) {
    if (m_cloneState.val() != 2 && (static_cast<unsigned char>(aiValue) & 1) == 0)
        return 2;
    return 0;
}
