#include "havok/behavior/behavior/modifier/list/hkbmodifierlist.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkbModifierList::getMaxNumChildren(int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 4) == 0 && m_enable)
        return m_modifiers.getSize();
    return 0;
}

hkbNode *hkbModifierList::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbModifierList(*this);
}

void hkbModifierList::addModifier(hkbModifier *apHkbModifier) {
    m_modifiers.pushBack(apHkbModifier);
    apHkbModifier->addReference();
}
