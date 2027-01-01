#include "havok/source/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"

namespace hknpMxContactJacobianUtil {

void setMaxImpulse(hknpMxContactJacobianBase<1> *mxJac, int mxId, float impulse) {
    mxJac->m_maxImpulsePerStep[mxId] = impulse;
}

void setMaxFrictionImpulse(hknpMxContactJacobianBase<1> *mxJac, int mxId, float friction) {
    mxJac->m_friction[mxId].m_maxFrictionImpulse[0] = friction;
}

}  // namespace hknpMxContactJacobianUtil
