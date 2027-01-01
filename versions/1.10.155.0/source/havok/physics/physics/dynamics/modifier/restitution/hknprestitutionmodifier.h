#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;

class hknpRestitutionModifier : public hknpModifier {
public:
    struct Data {
        hkVector4f m_minVelocity;
        unsigned int m_contactIds[4];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRestitutionModifier);
    hknpRestitutionModifier() {}
    virtual int getEnabledFunctions() { return 5; }
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpModifier::ManifoldCreatedCallbackInput *);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
    static const float s_contactRestingVelocityFactor;
    static const float s_velocityBufferDamping;
};
