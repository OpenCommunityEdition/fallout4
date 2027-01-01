#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"

extern hkClass hkxMaterialClass;
extern hkClass hkxMaterialTextureStageClass;
extern hkClass hkxMaterialPropertyClass;

const hkClass &hkxMaterial::TextureStage::staticClass() {
    return hkxMaterialTextureStageClass;
}

const hkClass &hkxMaterial::Property::staticClass() {
    return hkxMaterialPropertyClass;
}

const hkClass &hkxMaterial::staticClass() {
    return hkxMaterialClass;
}
