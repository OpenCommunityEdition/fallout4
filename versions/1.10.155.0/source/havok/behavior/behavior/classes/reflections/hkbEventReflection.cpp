#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"

extern hkClass hkbEventBaseClass;
extern hkClass hkbEventClass;
extern hkClass hkbEventPropertyClass;

const hkClass &hkbEvent::staticClass() {
    return hkbEventClass;
}

const hkClass &hkbEventBase::staticClass() {
    return hkbEventBaseClass;
}

const hkClass &hkbEventProperty::staticClass() {
    return hkbEventPropertyClass;
}
