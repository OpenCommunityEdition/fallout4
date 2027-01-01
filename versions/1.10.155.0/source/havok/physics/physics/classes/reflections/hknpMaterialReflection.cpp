#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

extern hkClass hknpMaterialClass;
extern hkClass hknpRefMaterialClass;
extern hkClass hknpMaterialDescriptorClass;

const hkClass &hknpMaterial::staticClass() {
    return hknpMaterialClass;
}

const hkClass &hknpMaterialDescriptor::staticClass() {
    return hknpMaterialDescriptorClass;
}

const hkClass &hknpRefMaterial::staticClass() {
    return hknpRefMaterialClass;
}
