#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/geometryutilities/inertia/hkcompressedinertiatensor.h"

extern hkClass hkCompressedMassPropertiesClass;

const hkClass &hkCompressedMassProperties::staticClass() {
    return hkCompressedMassPropertiesClass;
}
