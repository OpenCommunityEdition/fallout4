#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorutils.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgenerator.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"

BSBoneSwitchGenerator::BSBoneSwitchGenerator() : hkbGenerator(static_cast<hkbNodeType>(17)), m_pDefaultGenerator(0) {
    m_userData |= FLAG_ACTIVE_ONLY;
}

BSBoneSwitchGenerator::~BSBoneSwitchGenerator() {
    if (getAllocatedSize()) {
        for (int i = 0; i < m_ChildrenA.getSize(); ++i) {
            if (m_ChildrenA[i]) {
                if (m_ChildrenA[i]->m_pGenerator)
                    m_ChildrenA[i]->m_pGenerator->removeReference();
                m_ChildrenA[i]->removeReference();
            }
        }
    }
}

void BSBoneSwitchGenerator::activate(const hkbContext &arHkbContext) {
    hkStringPtr kStringPtr;
    isValid(arHkbContext.m_character, kStringPtr);
}

int BSBoneSwitchGenerator::getMaxNumChildren(int aiValue) {
    return (m_pDefaultGenerator != 0) + m_ChildrenA.getSize();
}

hkbNode *BSBoneSwitchGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSBoneSwitchGenerator(*this);
}

void BSBoneSwitchGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                     hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
    BSBoneSwitchGeneratorUtils::generateInternal(*this, apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool BSBoneSwitchGenerator::canRecycleOutput() const {
    return false;
}
