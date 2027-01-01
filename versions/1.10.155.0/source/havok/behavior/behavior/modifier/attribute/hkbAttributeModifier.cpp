#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifier.h"
#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifierutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbAttributeModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbAttributeModifier(*this);
}

void hkbAttributeModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbAttributeModifierUtils::modifyInternal(*this, arHkbContext.m_behavior->getInternalToRootAttributeIdMap(), arHkbGeneratorOutput);
}
