#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"

extern hkClass hkbLayerGeneratorClass;
extern hkClass hkbLayerGeneratorLayerInternalStateClass;

const hkClass &hkbLayerGenerator::LayerInternalState::staticClass() {
    return hkbLayerGeneratorLayerInternalStateClass;
}

const hkClass &hkbLayerGenerator::staticClass() {
    return hkbLayerGeneratorClass;
}
