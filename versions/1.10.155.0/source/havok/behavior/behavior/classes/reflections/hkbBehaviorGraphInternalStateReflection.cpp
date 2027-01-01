#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbNodeInternalStateInfoClass;
extern hkClass hkbBehaviorGraphInternalStateClass;

const hkClass &hkbBehaviorGraphInternalState::staticClass() {
    return hkbBehaviorGraphInternalStateClass;
}

const hkClass &hkbNodeInternalStateInfo::staticClass() {
    return hkbNodeInternalStateInfoClass;
}
