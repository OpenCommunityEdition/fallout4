#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbManualSelectorGenerator::~hkbManualSelectorGenerator() {
    for (int i = 0; i < m_generators.getSize(); ++i) {
        hkbGenerator *g = m_generators[i];
        if (g)
            g->removeReference();
    }
    if (m_generatorChangedTransitionEffect)
        m_generatorChangedTransitionEffect->removeReference();
}

void hkbManualSelectorGenerator::activate(const hkbContext &arHkbContext) {
    short sSelectedGeneratorIndex = getSelectedGeneratorIndex(arHkbContext);
    m_currentGeneratorIndex = sSelectedGeneratorIndex;
    m_generatorIndexAtActivate = sSelectedGeneratorIndex;
}

int hkbManualSelectorGenerator::getMaxNumChildren(int flags) {
    if (flags & 1)
        return 1;
    return m_generators.getSize();
}

bool hkbManualSelectorGenerator::isValid(const hkbCharacter *character, hkStringPtr &errorString) const {
    int n = m_generators.getSize();
    if (!n) {
        errorString = "You must have at least one child generator.";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        if (!m_generators[i]) {
            errorString = "At least one of the child generators is null.";
            return false;
        }
    }
    if (m_selectedGeneratorIndex < 0 || m_selectedGeneratorIndex >= n) {
        errorString = "The selected generator is out of range.";
        return false;
    }
    return true;
}

hkbNode *hkbManualSelectorGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbManualSelectorGenerator(*this);
}

void hkbManualSelectorGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                          hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool hkbManualSelectorGenerator::canRecycleOutput() const {
    return true;
}
