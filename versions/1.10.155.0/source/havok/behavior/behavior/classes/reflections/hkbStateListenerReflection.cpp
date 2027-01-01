#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbStateListenerClass;

const hkClass &hkbStateListener::staticClass() {
    return hkbStateListenerClass;
}
