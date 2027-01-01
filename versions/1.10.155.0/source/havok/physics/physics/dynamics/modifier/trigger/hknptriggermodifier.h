#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/hknptypes.h"

class hkVector4f;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;

class hknpTriggerModifier : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpTriggerModifier);
    virtual int getEnabledFunctions() { return 23; }
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpModifier::ManifoldCreatedCallbackInput *);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
    virtual void postContactSolve(const hknpSimulationThreadContext &, const hknpModifier::ContactSolverCallbackInput &, const hkVector4f &, float);
};
