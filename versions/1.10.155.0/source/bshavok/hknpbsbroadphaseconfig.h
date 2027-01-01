#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

class hknpBody;
struct hknpBodyId;

class hknpBSBroadPhaseConfig : public hknpBroadPhaseConfig {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSBroadPhaseConfig);
    hknpBSBroadPhaseConfig();
    virtual int getNumLayers() const;
    virtual const hknpBroadPhaseConfig::Layer &getLayer(unsigned char index) const;
    virtual void getLayerIndices(const hknpBodyId *bodyIds, int numBodyIds, hknpBody *bodies, unsigned char *layerIndicesOut) const;
protected:
    hknpBroadPhaseConfig::Layer m_layers[7];
};
