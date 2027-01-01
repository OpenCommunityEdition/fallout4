#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"

extern hkClass hknpBSMaterialClass;
extern hkClass hknpBSMaterialPropertiesClass;

const hkClass &hknpBSMaterial::staticClass() {
    return hknpBSMaterialClass;
}

const hkClass &hknpBSMaterialProperties::staticClass() {
    return hknpBSMaterialPropertiesClass;
}
