#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkbStateMachine::~hkbStateMachine() {
    for (int i = 0; i < m_activeTransitions.getSize(); ++i)
        m_activeTransitions[i].m_transitionEffect->removeReference();
    if (m_states.getSize() && *m_states.begin())
        (*m_states.begin())->removeReference();
    for (int j = 1; j < m_states.getSize(); ++j)
        m_states[j]->removeReference();
    if (m_wildcardTransitions)
        m_wildcardTransitions->removeReference();
    delete m_stateIdToIndexMap;
}

void hkbStateMachine::collectBindables(hkbBindableCollector &visitor) {
    visitor.collectBindable(this);
    int count = m_states.getSize();
    for (int i = 0; i < count; ++i) {
        StateInfo *child = m_states[i];
        child->collectBindables(visitor);
    }
}

hkbNode *hkbStateMachine::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbStateMachine(*this, arHkbBehaviorGraph);
}

void hkbStateMachine::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator> &activeVariables) const {
    if (m_syncVariableIndex >= 0)
        activeVariables.insert(m_syncVariableIndex, true);
}

bool hkbStateMachine::canRecycleOutput() const {
    return true;
}

int hkbStateMachine::getUnusedStateId() const {
    unsigned int uiValue = 0;
    for (; getStateIndex(uiValue) != -1; ++uiValue)
        ;
    return uiValue;
}

void hkbStateMachine::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                               hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (m_isActive && &arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

void hkbStateMachine::startEcho(float afValue) {
    m_echoNextUpdate = true;
}

void hkbStateMachine::processEvent(const hkbContext &arHkbContext, int aiValue) {
    if (aiValue != -1)
        updateTransitionIntervalsForEvent(aiValue);
    updateTransitions(arHkbContext, aiValue, false);
}

void hkbStateMachine::handleEvent(const hkbContext &arHkbContext, hkbEvent aHkbEvent) {
    processEvent(arHkbContext, aHkbEvent.m_id);
}

void hkbStateMachine::removeTransitionsToState(int aiValue) {
    for (int i = 0; i < m_states.getSize(); ++i)
        removeTransitionsToState(aiValue, m_states[i]->getTransitions());
    if (m_wildcardTransitions)
        removeTransitionsToState(aiValue, m_wildcardTransitions);
}

hkbStateMachine::StateInfo::~StateInfo() {
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->removeReference();
}

void hkbStateMachine::StateInfo::addListener(hkbStateListener *apHkbStateListener) {
    apHkbStateListener->addReference();
    m_listeners.pushBack(apHkbStateListener);
}

void hkbStateMachine::StateInfo::onUpdate(const hkbContext &arHkbContext, float afValue, hkbStateMachine &arHkbStateMachine) {
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onUpdateImplementation(arHkbContext, afValue, arHkbStateMachine);
}

void hkbStateMachine::StateInfo::addEnterNotifyEvent(int eventId, hkbEventPayload *eventPayload) {
    if (!m_enterNotifyEvents.val())
        m_enterNotifyEvents.setAndDontIncrementRefCount(new hkbStateMachine::EventPropertyArray);
    hkbEventProperty property(eventId, eventPayload);
    m_enterNotifyEvents->m_events.pushBack(property);
}

void hkbStateMachine::StateInfo::addExitNotifyEvent(int eventId, hkbEventPayload *eventPayload) {
    if (!m_exitNotifyEvents.val())
        m_exitNotifyEvents.setAndDontIncrementRefCount(new hkbStateMachine::EventPropertyArray);
    hkbEventProperty property(eventId, eventPayload);
    m_exitNotifyEvents->m_events.pushBack(property);
}

void hkbStateMachine::StateInfo::setGenerator(hkbGenerator *apHkbGenerator) {
    m_generator = apHkbGenerator;
}

void hkbStateMachine::setStateInternal(int aiValue, bool abValue, const hkbContext &arHkbContext, bool abValue2) {
    initTransitionIntervals(m_states[getStateIndex(aiValue)]->getTransitions(), m_transitionFlags);
    if (m_wildcardTransitions)
        initTransitionIntervals(m_wildcardTransitions, m_wildcardTransitionFlags);
    if (m_isActive)
        sendCurrentStateOnExit(arHkbContext);
    if (abValue)
        m_previousStateId = aiValue;
    else
        m_previousStateId = m_currentStateId;
    setCurrentStateID(aiValue);
    m_timeInState = 0.0f;
    sendCurrentStateOnEnter(arHkbContext);
}

hkbStateMachine *hkbStateMachine::getNestedStateMachineTemplate(const hkbBehaviorGraph &arHkbBehaviorGraph, int aiValue) {
    const hkbBehaviorGraph::StateMachineInfo *pNestedStateMachineInfo = getNestedStateMachineInfo(arHkbBehaviorGraph, aiValue);
    if (pNestedStateMachineInfo)
        return pNestedStateMachineInfo->m_stateMachineTemplate;
    return 0;
}

bool hkbStateMachine::isThereNextClosestStateId(int stateId, int eventId, int &nextClosestStateId) {
    int minStateId = (*m_states.begin())->getStateId();
    int maxStateId = minStateId;
    nextClosestStateId = m_currentStateId;
    bool goToHigher = m_transitionToNextHigherStateEventId != eventId;
    for (int i = 0; i < m_states.getSize(); ++i) {
        int candidateId = m_states[i]->getStateId();
        if (candidateId < minStateId)
            minStateId = candidateId;
        if (candidateId > maxStateId)
            maxStateId = candidateId;
        if (goToHigher) {
            if (candidateId < m_currentStateId && (m_currentStateId == nextClosestStateId || candidateId > nextClosestStateId))
                nextClosestStateId = candidateId;
        } else if (candidateId > m_currentStateId && (m_currentStateId == nextClosestStateId || candidateId < nextClosestStateId))
            nextClosestStateId = candidateId;
    }
    if (m_currentStateId == nextClosestStateId)
        nextClosestStateId = goToHigher ? maxStateId : minStateId;
    if (m_wrapAroundStateId)
        return true;
    if (!goToHigher) {
        if (nextClosestStateId > m_currentStateId)
            return true;
    } else if (nextClosestStateId < m_currentStateId)
        return true;
    return false;
}

bool hkbStateMachine::isTransitionInAbutmentRange(const hkbGeneratorSyncInfo &syncInfo, hkbTransitionEffect *transition) const {
    if (syncInfo.m_duration != 0.0f) {
        float blendInDuration = transition ? transition->getFromGeneratorBlendOutTime() : 0.0f;
        return syncInfo.m_duration - blendInDuration <= syncInfo.m_localTime;
    }
    return true;
}

hkbStateMachine::ActiveTransitionInfo::~ActiveTransitionInfo() {
    if (m_transitionEffectInternalStateInfo)
        m_transitionEffectInternalStateInfo->removeReference();
}

bool hkbStateMachine::TransitionInfoArray::hasEventlessTransitions() const {
    bool bResult = false;
    int count = m_transitions.getSize();
    for (int i = 0; i < count; ++i)
        bResult |= m_transitions[i].m_eventId == -1;
    return bResult;
}
