#include "havok/physics/physics/dynamics/modifier/trigger/hknptriggermodifier.h"
#include "havok/source/geometry/internal/types/hkcdmanifold4.h"
#include "havok/source/physics/physics/collide/hknpcdbody.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/hknptypes.h"

namespace hknpContactJacobianUtil { float *accessPointEffectiveMass(hknpContactSolverType::Enum, const hknpContactJacobian *, int); }

void hknpTriggerModifier::postContactJacobianSetup(const hknpSimulationThreadContext &arHknpSimulationThreadContext,
                                                   const hknpSolverInfo &arHknpSolverInfo, const hknpCdBodyBase &arHknpCdBodyBase,
                                                   const hknpCdBodyBase &arHknpCdBodyBase2,
                                                   const hknpManifoldCollisionCache *apHknpManifoldCollisionCache,
                                                   const hknpManifold *apHknpManifold, hknpContactJacobian *apHknpContactJacobian,
                                                   int aiValue) {
    for (int i = 0; i < apHknpManifold->m_numPoints; ++i)
        *hknpContactJacobianUtil::accessPointEffectiveMass(arHknpSimulationThreadContext.m_contactSolverType, apHknpContactJacobian, i) =
            1.0f;
}
