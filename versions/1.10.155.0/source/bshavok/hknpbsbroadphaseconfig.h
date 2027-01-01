#pragma once
#include "havok/source/physics/physics/collide/broadphase/hknpbroadphaseconfig.h"

class hknpBody;
struct hknpBodyId;

class hknpBSBroadPhaseConfig : public hknpBroadPhaseConfig {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBSBroadPhaseConfig();
    virtual int getNumLayers() const;
    virtual const hknpBroadPhaseConfig::Layer & getLayer(unsigned char index) const;
    virtual void getLayerIndices(const hknpBodyId * bodyIds, int numBodyIds, hknpBody * bodies, unsigned char * layerIndicesOut) const;
protected:
    hknpBroadPhaseConfig::Layer m_layers[7];  // 0x10
};
