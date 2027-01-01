#include "havok/behavior/behavior/modifier/computedirection/hkbcomputedirectionmodifier.h"
#include "havok/behavior/behavior/modifier/computedirection/hkbcomputedirectionmodifierutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbComputeDirectionModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbComputeDirectionModifier(*this);
}

void hkbComputeDirectionModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbComputeDirectionModifierUtils::modifyInternal(arHkbContext.m_character->getSetup()->getData()->m_modelUpMS,
        arHkbContext.m_character->getSetup()->getData()->m_modelForwardMS, arHkbContext.m_character->getSetup()->getData()->m_modelRightMS,
        arHkbGeneratorOutput, *this);
}
