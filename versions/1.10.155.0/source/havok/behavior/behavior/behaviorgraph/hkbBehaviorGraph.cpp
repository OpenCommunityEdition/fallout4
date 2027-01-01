#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/common/base/container/array/hkarray.h"

bool hkbBehaviorGraph::canRecycleOutput() const {
    return true;
}

void hkbBehaviorGraph::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

const hkbBehaviorGraph::GlobalTransitionData *hkbBehaviorGraph::getGlobalTransitionData() const {
    return m_globalTransitionData;
}

int hkbBehaviorGraph::getNumAttributes() const {
    if (!m_data)
        return 0;
    return m_data->m_attributeDefaults.getSize();
}

int hkbBehaviorGraph::getNumVariables() const {
    if (!m_data)
        return 0;
    return m_data->m_variableInfos.getSize();
}

int hkbBehaviorGraph::getNumCharacterProperties() const {
    if (!m_data)
        return 0;
    return m_data->m_characterPropertyInfos.getSize();
}
