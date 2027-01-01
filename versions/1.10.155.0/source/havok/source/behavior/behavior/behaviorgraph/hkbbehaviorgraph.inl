#pragma once
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/common/base/container/string/hkstring.h"

template <class T>
inline void hkbBehaviorGraph::setVariableValueWord(int externalVariableId, T value, bool enforceBounds) {
    int variableId = m_variableIdMap->getInternal(externalVariableId);

    if (enforceBounds && m_data->m_variableBounds.getSize()) {
        const hkbVariableBounds & bounds = m_data->m_variableBounds[variableId];
        T minValue = bounds.m_min.get<T>();
        T maxValue = bounds.m_max.get<T>();

        if (value < minValue)
            value = minValue;
        else if (value > maxValue)
            value = maxValue;
    }

    if (variableId != -1)
        m_variableValueSet->setWord<T>(variableId, value);
}

template <class T>
inline void hkbBehaviorGraph::setVariableValueQuad(int externalVariableId, const T & value) {
    m_variableValueSet->setQuad<T>(m_variableIdMap->getInternal(externalVariableId), value);
}

inline bool hkbBehaviorGraph::isActive(const hkbNode * nodeTemplate) const {
    const hkbNode * nodeClone = getNodeClone(const_cast<hkbNode *>(nodeTemplate));
    return nodeClone && nodeClone->hasNodeInfo() && nodeClone->getNodeInfo().hasActivateBeenCalled();
}

inline int hkbBehaviorGraph::getInternalEventId(int externalEventId) const {
    if (!m_eventIdMap)
        return externalEventId;
    return m_eventIdMap->getInternal(externalEventId);
}

inline int hkbBehaviorGraph::getExternalEventId(int internalEventId) const {
    if (!m_eventIdMap)
        return internalEventId;
    return m_eventIdMap->getExternal(internalEventId);
}

template <bool IS_CLONE>
inline hkbNodeInfo & hkbBehaviorGraph::accessNodeInfo(const hkbNode * node) {
    hkbNode * nodeClone = IS_CLONE ? const_cast<hkbNode *>(node) : getNodeClone(const_cast<hkbNode *>(node));
    return nodeClone->accessNodeInfo();
}

template <bool IS_CLONE>
inline const hkbNodeInfo & hkbBehaviorGraph::getNodeInfo(const hkbNode * node) const {
    const hkbNode * nodeClone = IS_CLONE ? node : getNodeClone(const_cast<hkbNode *>(node));
    return nodeClone->getNodeInfo();
}

template <bool IS_CLONE>
inline hkbGeneratorSyncInfo & hkbBehaviorGraph::accessSyncInfo(const hkbGenerator * generator) {
    hkbGenerator * generatorClone = static_cast<hkbGenerator *>(IS_CLONE ? const_cast<hkbGenerator *>(generator) : getNodeClone(const_cast<hkbGenerator *>(generator)));
    return generatorClone->accessSyncInfo();
}

template <bool IS_CLONE>
inline const hkbGeneratorSyncInfo & hkbBehaviorGraph::getSyncInfo(const hkbGenerator * generator) const {
    const hkbGenerator * generatorClone = static_cast<const hkbGenerator *>(IS_CLONE ? generator : getNodeClone(const_cast<hkbGenerator *>(generator)));
    return generatorClone->getSyncInfo();
}

inline const hkbGeneratorSyncInfo & hkbBehaviorGraph::getSyncInfoIsCloneIffIsTransitionEffect(const hkbGenerator * generator) const {
    if (generator->isTransitionEffect())
        return getSyncInfo<true>(generator);
    return getSyncInfo<false>(generator);
}

template <bool IS_FROM_CLONE, bool IS_TO_CLONE>
inline void hkbBehaviorGraph::copySyncInfo(const hkbGenerator * from, const hkbGenerator * to) {
    const hkbGeneratorSyncInfo & fromInfo = getSyncInfo<IS_FROM_CLONE>(from);
    hkbGeneratorSyncInfo & toInfo = accessSyncInfo<IS_TO_CLONE>(to);
    toInfo = fromInfo;
}

inline hkbStateMachine * hkbBehaviorGraph::getStateMachineTemplateFromId(unsigned short id) const {
    return m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(id, 0);
}

inline hkbBehaviorGraph * hkbBehaviorGraph::getBehaviorTemplateFromStateMachineTemplate(hkbStateMachine * stateMachineTemplate) const {
    int index = m_globalTransitionData->m_stateMachineTemplateToIndexMap.getWithDefault(stateMachineTemplate, -1);
    return m_globalTransitionData->m_stateMachineInfos[index].m_behaviorTemplate;
}

inline void hkbBehaviorGraph::requestUpdateActiveNodesForEnable(bool updateActiveNodes) {
    m_updateActiveNodesForEnable = m_updateActiveNodesForEnable || updateActiveNodes;
    m_updateActiveNodes = m_updateActiveNodes || m_updateActiveNodesForEnable;
}

inline void hkbBehaviorGraph::relinquishUniqueIdForTransitionEffect(unsigned short id) {
    m_uniqueIdPool.pushBack(id);
}
