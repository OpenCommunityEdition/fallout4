#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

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

bool hkbBehaviorGraph::startEchoOnSubStateMachines(float echoDuration, hkbGenerator *rootGenerator, hkbGenerator *excludedGenerator) {
    hkLocalArray<hkbNodeInfo *> touchedNodes(m_activeNodes->getSize());
    hkbNode *excludedClone = getNodeClone(excludedGenerator);
    if (excludedClone)
        setNodeTouchedInternal(excludedClone, touchedNodes);
    bool started = startEchoOnSubgraphInternal(echoDuration, getNodeClone(rootGenerator), touchedNodes, true);
    __int64 numTouchedNodes = touchedNodes.getSize();
    for (__int64 i = 0; i < numTouchedNodes; ++i)
        touchedNodes.begin()[i]->m_flags.andWith(~0x20);
    return started;
}

hkbStateListener *hkbBehaviorGraph::getOrCreateStateListenerClone(hkbStateListener *stateListenerTemplate) {
    hkbStateListener *clone = m_stateListenerTemplateToCloneMap ? m_stateListenerTemplateToCloneMap->getWithDefault(stateListenerTemplate, 0) : 0;
    if (!clone) {
        clone = stateListenerTemplate->clone();
        if (!clone)
            return 0;
        if (!m_stateListenerTemplateToCloneMap)
            m_stateListenerTemplateToCloneMap = new hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>;
        m_stateListenerTemplateToCloneMap->insert(stateListenerTemplate, clone);
    }
    clone->addReference();
    return clone;
}

void hkbBehaviorGraph::processEventlessGlobalTransitions(const hkbContext &context) {
    GlobalTransitionData *globalData = m_globalTransitionData.val();
    if (globalData) {
        for (int i = 0; i < globalData->m_eventlessGlobalTransitionStateMachineIndices.getSize(); ++i) {
            StateMachineInfo *info = &m_globalTransitionData->m_stateMachineInfos[globalData->m_eventlessGlobalTransitionStateMachineIndices[i]];
            hkArray<short, hkContainerHeapAllocator> *transitions = info->m_eventlessGlobalTransitions;
            for (int j = 0; j < transitions->getSize(); ++j) {
                if (processGlobalTransition(context, info, (*transitions)[j]))
                    break;
            }
        }
    }
}

int hkbBehaviorGraph::getMirroredExternalEventId(int externalEventId) const {
    hkbBehaviorGraph *graph = m_template.val() ? m_template.val() : const_cast<hkbBehaviorGraph *>(this);
    if (graph->m_mirroredExternalIdMap.getSize())
        return graph->m_mirroredExternalIdMap[externalEventId];
    return externalEventId;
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

void hkbBehaviorGraph::initializeGlobalTransitionData() {
    hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator> visited;
    hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator> generatorToStateMachineIndex;
    if (!m_globalTransitionData.val())
        m_globalTransitionData.setAndDontIncrementRefCount(new hkbBehaviorGraph::GlobalTransitionData);
    bool hasNestedTransitions = false;
    collectStateMachinesRootFirstInternal(m_rootGenerator.val(), 0, -1, 0, visited, hasNestedTransitions, generatorToStateMachineIndex,
        true);
}

void hkbBehaviorGraph::initializeGlobalTransitionDataFromGenerator(hkbGenerator &generator, hkbBehaviorGraph &behavior,
    int parentStateMachineInfoIndex, int childIndex, bool abLinkGlobalTransitions) {
    if (m_globalTransitionData.val()) {
        hkLocalPointerMap<hkbGenerator *, int, hkContainerHeapAllocator> generatorToIndexMap(1024);
        hkLocalPointerMap<hkbGenerator *, int, hkContainerHeapAllocator> generatorToNestedStateMachineInfoIndexMap(1024);
        bool foundNestedTransitions = false;
        collectStateMachinesRootFirstInternal(&generator, &behavior != this ? &behavior : 0, parentStateMachineInfoIndex, childIndex,
            generatorToIndexMap, foundNestedTransitions, generatorToNestedStateMachineInfoIndexMap, abLinkGlobalTransitions);
    }
}

void hkbBehaviorGraph::computeUniqueNodeIdsInternal(int &nextNodeId, hkArray<hkbBehaviorGraph::GlobalTransitionData *,
    hkContainerHeapAllocator> &activeTransitionData) {
    if (!m_id) {
        nextNodeId = nextNodeId > 1 ? nextNodeId : 1;
        m_id = nextNodeId;
        ++nextNodeId;
    }
    if (!m_globalTransitionData.val())
        m_globalTransitionData.setAndDontIncrementRefCount(new hkbBehaviorGraph::GlobalTransitionData);
    GlobalTransitionData *transitionData = m_globalTransitionData.val();
    if (!transitionData->m_idToStateMachineTemplateMap.getSize())
        activeTransitionData.pushBack(transitionData);
    hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator> nodes;
    hkbUtils::collectNodesLeafFirst(m_rootGenerator.val(), this, 8, nodes);
    int numNodes = nodes.getSize();
    for (int i = 0; i < numNodes; ++i) {
        hkbNode *node = nodes[i].m_nodeTemplate;
        if (!node->m_id) {
            node->m_id = nextNodeId;
            ++nextNodeId;
        }
        if (node->getType() == HKB_NODE_TYPE_STATE_MACHINE) {
            for (int j = 0; j < activeTransitionData.getSize(); ++j)
                activeTransitionData[j]->m_idToStateMachineTemplateMap.insert(node->m_id, static_cast<hkbStateMachine *>(node));
        } else if (node->getType() == HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR) {
            hkbBehaviorGraph *referencedBehavior = static_cast<hkbBehaviorReferenceGenerator *>(node)->getBehavior();
            if (referencedBehavior)
                referencedBehavior->computeUniqueNodeIdsInternal(nextNodeId, activeTransitionData);
        }
    }
    m_nextUniqueId = 64512;
    int dataIndex = activeTransitionData.indexOf(m_globalTransitionData.val());
    if (dataIndex != -1)
        activeTransitionData.removeAt(dataIndex);
}

unsigned short hkbBehaviorGraph::getDynamicChildNodeId(const hkbNode *parentNode) {
    unsigned short uiValue = parentNode->m_id;
    return 64511 - ++uiValue;
}

int hkbBehaviorGraph::computeCheckSumOfActiveNodeIds() const {
    int sum = 0;
    hkArray<hkbNodeInfo *, hkContainerHeapAllocator> *a = m_activeNodes;
    if (a) {
        for (int i = 0; i < a->getSize(); ++i)
            sum += (*a)[i]->m_nodeClone->m_id;
    }
    return sum;
}
