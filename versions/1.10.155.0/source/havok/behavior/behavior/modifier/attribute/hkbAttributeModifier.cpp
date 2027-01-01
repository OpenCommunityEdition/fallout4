#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifier.h"
#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifierutils.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbNode *hkbAttributeModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbAttributeModifier(*this);
}

bool hkbAttributeModifier::isValid(const hkbCharacter *unused, hkStringPtr &context) const {
    __int64 count = m_assignments.getSize();
    __int64 i = 0;
    if (count > 0) {
        const Assignment *index = m_assignments.begin();
        do {
            if (index->m_attributeIndex == -1) {
                context = "One of the assignment index is unspecified.";
                return false;
            }
            ++i;
            index = &index[1];
        } while (i < count);
    }
    return true;
}

void hkbAttributeModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbAttributeModifierUtils::modifyInternal(*this, arHkbContext.m_behavior->getInternalToRootAttributeIdMap(), arHkbGeneratorOutput);
}
