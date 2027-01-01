#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

extern hkClass hkbStateMachineClass;
extern hkClass hkbStateMachineTimeIntervalClass;
extern hkClass hkbStateMachineTransitionInfoClass;
extern hkClass hkbStateMachineTransitionInfoReferenceClass;
extern hkClass hkbStateMachineActiveTransitionInfoClass;
extern hkClass hkbStateMachineProspectiveTransitionInfoClass;
extern hkClass hkbStateMachineTransitionInfoArrayClass;
extern hkClass hkbStateMachineEventPropertyArrayClass;
extern hkClass hkbStateMachineStateInfoClass;
extern hkClass hkbStateMachineNestedStateMachineDataClass;
extern hkClass hkbStateMachineDelayedTransitionInfoClass;

const hkClass &hkbStateMachine::TimeInterval::staticClass() {
    return hkbStateMachineTimeIntervalClass;
}

const hkClass &hkbStateMachine::TransitionInfo::staticClass() {
    return hkbStateMachineTransitionInfoClass;
}

const hkClass &hkbStateMachine::TransitionInfoReference::staticClass() {
    return hkbStateMachineTransitionInfoReferenceClass;
}

const hkClass &hkbStateMachine::ActiveTransitionInfo::staticClass() {
    return hkbStateMachineActiveTransitionInfoClass;
}

const hkClass &hkbStateMachine::ProspectiveTransitionInfo::staticClass() {
    return hkbStateMachineProspectiveTransitionInfoClass;
}

const hkClass &hkbStateMachine::TransitionInfoArray::staticClass() {
    return hkbStateMachineTransitionInfoArrayClass;
}

const hkClass &hkbStateMachine::EventPropertyArray::staticClass() {
    return hkbStateMachineEventPropertyArrayClass;
}

const hkClass &hkbStateMachine::StateInfo::staticClass() {
    return hkbStateMachineStateInfoClass;
}

const hkClass &hkbStateMachine::NestedStateMachineData::staticClass() {
    return hkbStateMachineNestedStateMachineDataClass;
}

const hkClass &hkbStateMachine::DelayedTransitionInfo::staticClass() {
    return hkbStateMachineDelayedTransitionInfoClass;
}

const hkClass &hkbStateMachine::staticClass() {
    return hkbStateMachineClass;
}
