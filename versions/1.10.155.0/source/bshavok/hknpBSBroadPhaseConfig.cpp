#include "bshavok/hknpbsbroadphaseconfig.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

int hknpBSBroadPhaseConfig::getNumLayers() const {
    return 7;
}

const hknpBroadPhaseConfig::Layer &hknpBSBroadPhaseConfig::getLayer(unsigned char index) const {
    return m_layers[index];
}
