#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbNode *hkbStateMachine::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbStateMachine(*this, arHkbBehaviorGraph);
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

void hkbStateMachine::StateInfo::addListener(hkbStateListener *apHkbStateListener) {
    apHkbStateListener->addReference();
    m_listeners.pushBack(apHkbStateListener);
}

void hkbStateMachine::StateInfo::onUpdate(const hkbContext &arHkbContext, float afValue, hkbStateMachine &arHkbStateMachine) {
    for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onUpdateImplementation(arHkbContext, afValue, arHkbStateMachine);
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

hkbStateMachine::ActiveTransitionInfo::~ActiveTransitionInfo() {
    if (m_transitionEffectInternalStateInfo)
        m_transitionEffectInternalStateInfo->removeReference();
}
