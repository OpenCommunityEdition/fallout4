#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"

extern hkClass hkbLayerClass;

const hkClass &hkbLayer::staticClass() {
    return hkbLayerClass;
}
