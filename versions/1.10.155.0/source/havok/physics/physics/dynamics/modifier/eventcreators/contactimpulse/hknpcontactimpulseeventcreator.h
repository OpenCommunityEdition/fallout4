#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/hknptypes.h"

class hkVector4f;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;

class hknpContactImpulseEventCreator : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpContactImpulseEventCreator);
    virtual int getEnabledFunctions() { return 17; }
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactSolve(const hknpSimulationThreadContext &, const hknpModifier::ContactSolverCallbackInput &, const hkVector4f &, float);
};
