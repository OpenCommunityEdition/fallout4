#pragma once
#include "havok/source/common/scenedata/material/hkxmaterial.h"

class hkBool;

class _texStageLessFn {
public:
    hkBool operator()(const hkxMaterial::TextureStage &, const hkxMaterial::TextureStage &);
};
