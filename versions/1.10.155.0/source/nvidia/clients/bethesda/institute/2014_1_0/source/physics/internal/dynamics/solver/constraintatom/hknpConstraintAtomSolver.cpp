#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolver.local.h"

namespace {

const hkVector4f &hknpVelocityAccumulator::getSumLinearVel() const {
    return m_sumLinearVel;
}

const hkVector4f &hknpVelocityAccumulator::getSumAngularVel() const {
    return m_sumAngularVel;
}

}  // namespace
