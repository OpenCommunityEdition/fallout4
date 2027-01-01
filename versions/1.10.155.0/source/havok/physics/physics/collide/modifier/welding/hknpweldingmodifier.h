#pragma once
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;

class hknpTriangleWeldingModifier : public hknpWeldingModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpTriangleWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int);
};

class hknpNeighborWeldingModifier : public hknpWeldingModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpNeighborWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int);
};

class hknpMotionWeldingModifier : public hknpWeldingModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMotionWeldingModifier();
    virtual void postMeshCollideCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpWeldingModifier::WeldingInfo &, const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *, int);
};
