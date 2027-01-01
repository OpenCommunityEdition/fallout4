#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"

extern hkClass hkbBindableClass;

const hkClass &hkbBindable::staticClass() {
    return hkbBindableClass;
}
