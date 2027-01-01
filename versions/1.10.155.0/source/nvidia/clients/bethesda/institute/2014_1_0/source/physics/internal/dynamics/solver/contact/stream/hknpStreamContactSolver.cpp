#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.local.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/hknpcdbody.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

namespace StreamContactSolver {

float *JacAngular::getEffMassPtr() {
    return &m_angular[0].m_quad.m128_f32[3];
}

float *JacAngular::getRhsPtr() {
    return &m_angular[1].m_quad.m128_f32[3];
}

const float *SolveStateHdr::getNormalImpulsesAddress() const {
    return &firstNormalImpulse;
}

float *SolveStateHdr::getNormalImpulsesAddress() {
    return &firstNormalImpulse;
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
