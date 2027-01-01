#include "havok/source/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"

namespace hknpMxContactJacobianUtil {

void disableContacts(hknpMxContactJacobianBase<1> *mxJac, int mxIdx) {
    __int64 iValue = mxIdx;
    mxJac->m_contactPointData[0].m_effectiveMass[iValue] = 0.0f;
    mxJac->m_contactPointData[1].m_effectiveMass[iValue] = 0.0f;
    mxJac->m_contactPointData[2].m_effectiveMass[iValue] = 0.0f;
    mxJac->m_contactPointData[3].m_effectiveMass[iValue] = 0.0f;
    mxJac->m_friction[iValue].m_maxFrictionImpulse[0] = 0.0f;
}

void setMaxImpulse(hknpMxContactJacobianBase<1> *mxJac, int mxId, float impulse) {
    mxJac->m_maxImpulsePerStep[mxId] = impulse;
}

void setMaxFrictionImpulse(hknpMxContactJacobianBase<1> *mxJac, int mxId, float friction) {
    mxJac->m_friction[mxId].m_maxFrictionImpulse[0] = friction;
}

}  // namespace hknpMxContactJacobianUtil
