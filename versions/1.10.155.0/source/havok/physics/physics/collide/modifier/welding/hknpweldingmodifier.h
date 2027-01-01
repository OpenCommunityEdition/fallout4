#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;

class hknpTriangleWeldingModifier : public hknpWeldingModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpTriangleWeldingModifier);
    hknpTriangleWeldingModifier() {}
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int);
};

class hknpNeighborWeldingModifier : public hknpWeldingModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpNeighborWeldingModifier);
    hknpNeighborWeldingModifier() {}
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int);
};

class hknpMotionWeldingModifier : public hknpWeldingModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMotionWeldingModifier);
    hknpMotionWeldingModifier() {}
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int);
};
