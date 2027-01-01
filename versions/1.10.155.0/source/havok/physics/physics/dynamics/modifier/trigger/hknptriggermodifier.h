#pragma once
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpModifier::ManifoldCreatedCallbackInput *);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
    virtual void postContactSolve(const hknpSimulationThreadContext &, const hknpModifier::ContactSolverCallbackInput &, const hkVector4f &, float);
};
