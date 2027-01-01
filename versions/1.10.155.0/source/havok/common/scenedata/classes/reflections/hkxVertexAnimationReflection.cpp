#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/mesh/hkxvertexanimation.h"

extern hkClass hkxVertexAnimationClass;
extern hkClass hkxVertexAnimationUsageMapClass;

const hkClass &hkxVertexAnimation::UsageMap::staticClass() {
    return hkxVertexAnimationUsageMapClass;
}

const hkClass &hkxVertexAnimation::staticClass() {
    return hkxVertexAnimationClass;
}
