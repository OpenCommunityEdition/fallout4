#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"

bool hkbBehaviorGraph::canRecycleOutput() const {
    return true;
}

void hkbBehaviorGraph::setRootGenerator(hkbGenerator *apHkbGenerator) {
    m_rootGenerator = apHkbGenerator;
}

void hkbBehaviorGraph::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

void hkbBehaviorGraph::setData(hkbBehaviorGraphData *apHkbBehaviorGraphData) {
    m_data = apHkbBehaviorGraphData;
}

void hkbBehaviorGraph::initVariablesBeforeActivate() {
    if (m_data && m_data->m_variableInfos.getSize() > 0 && !m_variableValueSet) {
        hkbVariableValueSet *pHkbVariableValueSet = new hkbVariableValueSet;
        m_variableValueSet = pHkbVariableValueSet;
        *pHkbVariableValueSet = *m_data->m_variableInitialValues;
    }
}

void hkbBehaviorGraph::setEventIdMap(hkbSymbolIdMap *apHkbSymbolIdMap) {
    m_eventIdMap = apHkbSymbolIdMap;
}

void hkbBehaviorGraph::setAttributeIdMap(hkbSymbolIdMap *apHkbSymbolIdMap) {
    m_attributeIdMap = apHkbSymbolIdMap;
}

void hkbBehaviorGraph::setVariableIdMap(hkbSymbolIdMap *apHkbSymbolIdMap) {
    m_variableIdMap = apHkbSymbolIdMap;
}

void hkbBehaviorGraph::setCharacterPropertyIdMap(hkbSymbolIdMap *apHkbSymbolIdMap) {
    m_characterPropertyIdMap = apHkbSymbolIdMap;
}

void hkbBehaviorGraph::setGlobalTransitionData(hkbBehaviorGraph::GlobalTransitionData *apGlobalTransitionData) {
    m_globalTransitionData = apGlobalTransitionData;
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
