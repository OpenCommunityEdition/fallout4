#include "havok/behavior/behavior/statemachine/hkbstatemachineinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

hkReferencedObject *hkbStateMachine::createInternalState() {
    return new hkbStateMachineInternalState;
}
