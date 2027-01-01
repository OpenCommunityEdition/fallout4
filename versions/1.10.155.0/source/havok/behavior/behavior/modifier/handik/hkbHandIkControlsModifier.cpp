#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifierutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbHandIkControlsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbHandIkControlsModifier(*this);
}

void hkbHandIkControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbHandIkControlsModifierUtils::modifyInternal(*this, arHkbGeneratorOutput);
}
