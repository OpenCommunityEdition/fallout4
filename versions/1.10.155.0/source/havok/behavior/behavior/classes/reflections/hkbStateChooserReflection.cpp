#include "havok/behavior/behavior/statemachine/hkbstatechooser.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbStateChooserClass;
extern hkClass hkbStateChooserWrapperClass;

const hkClass &hkbStateChooser::staticClass() {
    return hkbStateChooserClass;
}

const hkClass &hkbStateChooserWrapper::staticClass() {
    return hkbStateChooserWrapperClass;
}
