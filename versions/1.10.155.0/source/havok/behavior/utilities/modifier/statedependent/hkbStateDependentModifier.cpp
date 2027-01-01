#include "havok/behavior/utilities/modifier/statedependent/hkbstatedependentmodifier.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

void hkbStateDependentModifier::setStateMachine(hkbStateMachine *apHkbStateMachine) {
    m_stateMachine = apHkbStateMachine;
}
