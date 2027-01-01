#include "havok/behavior/behavior/modifier/aicontrol/hkbaicontrolcontroldata.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbAiControlControlDataBlendableClass;
extern hkClass hkbAiControlControlDataNonBlendableClass;
extern hkClass hkbAiControlControlDataClass;

const hkClass &hkbAiControlControlData::staticClass() {
    return hkbAiControlControlDataClass;
}

const hkClass &hkbAiControlControlDataBlendable::staticClass() {
    return hkbAiControlControlDataBlendableClass;
}

const hkClass &hkbAiControlControlDataNonBlendable::staticClass() {
    return hkbAiControlControlDataNonBlendableClass;
}
