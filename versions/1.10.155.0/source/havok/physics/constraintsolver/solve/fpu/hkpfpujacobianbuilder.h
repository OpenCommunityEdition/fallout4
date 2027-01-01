#pragma once
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"

namespace hkJacobianBuilder {

__forceinline void setJacRhs(hkp1Lin2AngJacobian *__restrict jac, float factor, float rhs) {
    jac->setRHS(rhs * factor);
}

__forceinline void setJacRhs(hkp1Lin2AngJacobian *__restrict jac, const hkSimdFloat32 &factor, const hkSimdFloat32 &rhs) {
    jac->setRHS(rhs * factor);
}

__forceinline void buildAngularJacobian(const hkpVelocityAccumulator *opaA, const hkpVelocityAccumulator *opaB, const hkVector4f &constrainedDofW, float invJacFactor, hkp2AngJacobian *__restrict jac) {
    hkVector4f constrainedDofWNeg;
    constrainedDofWNeg.setNeg<4>(constrainedDofW);

    jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), constrainedDofW);
    jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), constrainedDofWNeg);

    const hkSimdFloat32 diag = jac->getAngularDiag(*opaA, *opaB);
    hkSimdFloat32 invJacFactorSr;
    invJacFactorSr.setFromFloat(invJacFactor);
    invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(diag);
    jac->setEffMass(invJacFactorSr);
}

__forceinline void setJacRhs(hkp2AngJacobian *__restrict jac, float factor, float rhs) {
    jac->setAngularRhs(rhs * factor);
}

__forceinline void setJacRhs(hkp2AngJacobian *__restrict jac, const hkSimdFloat32 &factor, const hkSimdFloat32 &rhs) {
    jac->setAngularRhs(rhs * factor);
}

}  // namespace hkJacobianBuilder
