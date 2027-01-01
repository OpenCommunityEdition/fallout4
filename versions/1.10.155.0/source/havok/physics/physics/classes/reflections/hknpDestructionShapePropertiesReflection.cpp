#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/physics/extensions/destruction/serialization/hknpdestructionshapeproperties.h"

extern hkClass hknpDestructionShapePropertiesClass;

const hkClass &hknpDestructionShapeProperties::staticClass() {
    return hknpDestructionShapePropertiesClass;
}
