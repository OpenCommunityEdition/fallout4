#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"

extern hkClass hkbEventInfoClass;

const hkClass &hkbEventInfo::staticClass() {
    return hkbEventInfoClass;
}
