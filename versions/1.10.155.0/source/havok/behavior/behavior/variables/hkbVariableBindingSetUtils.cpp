#include "havok/behavior/behavior/variables/hkbvariablebindingsetutils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbSyncVariableSetup::setRootBehavior(hkbBehaviorGraph &arHkbBehaviorGraph) {
    m_variableValues = arHkbBehaviorGraph.accessVariableValues();
    hkbBehaviorGraphData *pData = arHkbBehaviorGraph.getData();
    if (!pData) {
        m_variableBounds = 0;
        m_numMinMaxVariableValues = 0;
    } else {
        m_variableBounds = &pData->m_variableBounds[0];
        m_numMinMaxVariableValues = pData->m_variableBounds.getSize();
    }
}

void hkbSyncVariableSetup::setCurrentBehavior(hkbBehaviorGraph &arHkbBehaviorGraph) {
    m_variableIdMap = arHkbBehaviorGraph.getInternalToRootVariableIdMap();
    m_characterPropertyIdMap = arHkbBehaviorGraph.getInternalToCharacterCharacterPropertyIdMap();
    hkbBehaviorGraphData *pData = arHkbBehaviorGraph.getData();
    if (!pData) {
        m_variableInfos = 0;
        m_characterPropertyInfos = 0;
        m_numVariableInfos = 0;
        m_numCharacterPropertyInfos = 0;
    } else {
        m_variableInfos = &pData->m_variableInfos[0];
        m_characterPropertyInfos = &pData->m_characterPropertyInfos[0];
        m_numVariableInfos = pData->m_variableInfos.getSize();
        m_numCharacterPropertyInfos = pData->m_characterPropertyInfos.getSize();
    }
}
