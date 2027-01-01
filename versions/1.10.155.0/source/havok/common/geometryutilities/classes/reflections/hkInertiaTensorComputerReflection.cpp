#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"

extern hkClass hkMassPropertiesClass;

const hkClass &hkMassProperties::staticClass() {
    return hkMassPropertiesClass;
}
