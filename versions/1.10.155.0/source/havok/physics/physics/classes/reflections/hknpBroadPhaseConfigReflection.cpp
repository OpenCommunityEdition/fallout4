#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

extern hkClass hknpBroadPhaseConfigLayerClass;
extern hkClass hknpBroadPhaseConfigClass;
extern hkClass hknpDefaultBroadPhaseConfigClass;

const hkClass &hknpBroadPhaseConfig::Layer::staticClass() {
    return hknpBroadPhaseConfigLayerClass;
}

const hkClass &hknpBroadPhaseConfig::staticClass() {
    return hknpBroadPhaseConfigClass;
}

const hkClass &hknpDefaultBroadPhaseConfig::staticClass() {
    return hknpDefaultBroadPhaseConfigClass;
}
