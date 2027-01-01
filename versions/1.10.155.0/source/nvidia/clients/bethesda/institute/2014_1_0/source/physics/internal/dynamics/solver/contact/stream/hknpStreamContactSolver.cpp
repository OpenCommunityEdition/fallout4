#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.local.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/source/physics/physics/collide/hknpcdbody.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"

namespace StreamContactSolver { extern float kLinearRhs_LinRecoveryVel; }
namespace StreamContactSolver { extern float kLinearRhs_ExpRecoveryVel; }

namespace StreamContactSolver {

int sizeoOfUpToJacAng(int index) {
    return static_cast<__int64>(index) + 2 << 5;
}

int sizeoOfUpToFriction(int numContactPoints) {
    return static_cast<__int64>(numContactPoints) + 2 << 5;
}

int sizeoOfJacModData(unsigned char modTypes, int numContactPoints) {
    if (modTypes != 0)
        return ((modTypes & 0x1C) != 0 ? 16 : 0) + (static_cast<__int64>(modTypes & 2) + 2 + static_cast<__int64>(modTypes & 1) * 2) * 8;
    return 0;
}

int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *jmh) {
    return (jmh->m_modTypes != 0 ? 16 : 0) + static_cast<__int64>(jmh->m_modTypes & 2) * 8;
}

const float *SolveStateHdr::getNormalImpulsesAddress() const {
    return &firstNormalImpulse;
}

float *SolveStateHdr::getNormalImpulsesAddress() {
    return &firstNormalImpulse;
}

int sizeOfSolveState(int numContactPoints) {
    return static_cast<__int64>(numContactPoints - 1) * 4 + 8;
}

bool decideNotBranchingContact(const hknpManifold *manifold) {
    return false;
}

bool decidePathStaticB(const hknpCdBodyBase &cdBodyB) {
    return cdBodyB.m_motion->m_solverId.value() == 0;
}

bool decidePairContact(bool pathContig, int numPoints) {
    return false;
}

bool decidePathContig(hknpCsContactJacWriter *writer, int fullSizeBytes) {
    return true;
}

bool decidePathPure(const hkHalf &clipImpulseMax, const hknpManifoldCollisionCache *cache) {
    return cache != 0 && clipImpulseMax.getStorage() == 0x7F7F;
}

}  // namespace StreamContactSolver

void hknpStreamContactSolver::initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity) {
    StreamContactSolver::kLinearRhs_LinRecoveryVel = linearErrorRecoveryVelocity;
    StreamContactSolver::kLinearRhs_ExpRecoveryVel = -exponentialErrorRecoveryVelocity;
}

void hknpStreamContactSolver::buildJacobianV(const hknpSolverInfo &solverInfo, const hknpManifold *manifold,
    const hknpStreamContactSolverTypes::BuildConfig &buildCfg, hknpStreamContactSolverTypes::ConstraintState &constraintState,
    const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpCsContactJacWriter *writer) {
    hknpStreamContactSolverTypes::BuildState bs;
    bs.m_mergeFrict.m_enable = false;
    buildJacobian(solverInfo, manifold, buildCfg, bs, constraintState, cdBodyA, cdBodyB, writer);
}

void hknpStreamContactSolver::flushInjectors(hknpCsContactJacInjector **injectors, int numInjectors) {}

void hknpStreamContactSolver::setMergeFriction(hknpCsContactJacInjector *injector, unsigned int mergeFriction) {}

void hknpStreamContactSolver::hintUsingSameBodies(hknpCsContactJacInjector *injector) {}

void hknpStreamContactSolver::resetHintUsingSameBodies(hknpCsContactJacInjector *injector) {}

hknpStreamContactJacobian *hknpStreamContactSolver::cloneJacobianIntoStream(const void *jacobian,
    hknpManifoldCollisionCache *collisionCacheInMainMemory, hknpCsUint8Reader *jacReader, hknpCsContactJacWriter *jacWriter,
    hkBlockStreamBase::Block **startOfBlockOut) {
    return copyJacobianIntoStream(jacobian, collisionCacheInMainMemory, static_cast<const unsigned char *>(jacobian)[2],
        static_cast<const unsigned char *>(jacobian)[3], static_cast<const unsigned char *>(jacobian)[4], jacReader, jacWriter,
        startOfBlockOut);
}
