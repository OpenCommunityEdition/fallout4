#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/hknptypes.h"

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;

class hknpManifoldEventCreator : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpManifoldEventCreator);
    virtual int getEnabledFunctions() { return 11; }
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpModifier::ManifoldCreatedCallbackInput *);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpStreamContactJacobian *);
};
