#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

hknpBroadPhaseConfig::hknpBroadPhaseConfig(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                           hkReferencedObject(aFinishLoadedObjectFlag) {}

hknpDefaultBroadPhaseConfig::hknpDefaultBroadPhaseConfig(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                         hknpBroadPhaseConfig(aFinishLoadedObjectFlag) {}

int hknpDefaultBroadPhaseConfig::getNumLayers() const {
    return 4;
}

const hknpBroadPhaseConfig::Layer &hknpDefaultBroadPhaseConfig::getLayer(unsigned char aucValue) const {
    return m_layers[aucValue];
}
