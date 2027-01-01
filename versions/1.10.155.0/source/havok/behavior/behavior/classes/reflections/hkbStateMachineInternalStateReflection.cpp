#include "havok/behavior/behavior/statemachine/hkbstatemachineinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbStateMachineInternalStateClass;

const hkClass &hkbStateMachineInternalState::staticClass() {
    return hkbStateMachineInternalStateClass;
}
