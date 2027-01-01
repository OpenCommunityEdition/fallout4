#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbModifierWrapper::hkbModifierWrapper(hkbNodeType aeHkbNodeType) : hkbModifier(aeHkbNodeType) {}

bool hkbModifierWrapper::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_modifier) {
        arStringPtr = "You must provide a child modifier.";
        return false;
    }
    return true;
}

hkbNode *hkbModifierWrapper::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return 0;
}

void hkbModifierWrapper::setModifier(hkbModifier *apHkbModifier) {
    m_modifier = apHkbModifier;
}
