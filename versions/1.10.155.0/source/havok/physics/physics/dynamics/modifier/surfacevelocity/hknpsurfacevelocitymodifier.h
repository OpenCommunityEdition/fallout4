#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpSimulationThreadContext;
struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;

class hknpSurfaceVelocityModifier : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSurfaceVelocityModifier);
    hknpSurfaceVelocityModifier();
    virtual int getEnabledFunctions() { return 12; }
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpStreamContactJacobian *);
};
