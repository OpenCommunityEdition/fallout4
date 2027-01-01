#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifier.h"
#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifierutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbDampingModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbDampingModifier(*this);
}

void hkbDampingModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbDampingModifierUtils::modifyInternal(*this);
}
