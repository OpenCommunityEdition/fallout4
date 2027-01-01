#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkRotationf;
class hkSimdFloat32;
template <class T> class hkSymmetricMatrix3Impl;

class hkpStableBallSocketSchema : public hkpJacobianSchemaInfo::StableBallSocket {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpStableBallSocketSchema);
    void initStableBallInSocketSchema() {
        m_data0.m_quad.m128_f32[0] += 1.1920929e-07f;
        m_data0.m_quad.m128_i8[0] = 16;
    }
    void setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &maxLinearImpulse, const hkSimdFloat32 &maxAngularImpulse, const hkSimdFloat32 &breachImpulse, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB);
    void setArms(const hkVector4f &vArmA, const hkVector4f &vArmB);
    const hkSimdFloat32 getErp() const;
    const hkSimdFloat32 getMaximumAngularImpulse() const;
    const hkSimdFloat32 getMaximumLinearImpulse() const;
    const hkSimdFloat32 getInertiaScaleA() const;
    const hkSimdFloat32 getInertiaScaleB() const;
    const hkSimdFloat32 getArmLengthA() const;
    const hkSimdFloat32 getArmLengthB() const;
    const hkSimdFloat32 getBreachImpulse() const;
    hkVector4f m_data0;
    hkVector4f m_armVecA;
    hkVector4f m_armVecB;
    hkVector4f m_data1;
};

class hknpStableBallSocketSchema : public hkpStableBallSocketSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStableBallSocketSchema);
    void initNpStableBallInSocketSchema() {
        m_data0.m_quad.m128_f32[0] = m_data0.m_quad.m128_f32[0] + 1.1920929e-07f;
        m_data0.m_quad.m128_i8[0] = 17;
    }
    hkVector4f m_comAinWorld;
    hkQuaternionf m_coreQworldA;
    hkVector4f m_comBinWorld;
    hkQuaternionf m_coreQworldB;
};

class hkpStableAngularSchema3d : public hkpJacobianSchemaInfo::StableAngular3D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpStableAngularSchema3d);
    void initStableAngularSchema3d() {
        m_data.m_quad.m128_f32[0] += 1.1920929e-07f;
        m_data.m_quad.m128_i8[0] = 32;
    }
    void setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &maxAngImpulse);
    void setPivots(const hkQuaternionf &lA, const hkQuaternionf &lB) {
        m_pivotA = lA;
        m_pivotB = lB;
    }
    hkSimdFloat32 getErp() const;
    hkSimdFloat32 getMaximumAngularImpulse() const;
    hkVector4f m_data;
    hkQuaternionf m_pivotA;
    hkQuaternionf m_pivotB;
};

class hknpStableAngularSchema3d : public hkpStableAngularSchema3d {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStableAngularSchema3d);
    void initNpStableAngularSchema3d() {
        m_data.m_quad.m128_f32[0] = m_data.m_quad.m128_f32[0] + 1.1920929e-07f;
        m_data.m_quad.m128_i8[0] = 33;
    }
    hkVector4f m_worldComA;
    hkVector4f m_worldComB;
    hkQuaternionf m_coreFromWorldA;
    hkQuaternionf m_coreFromWorldB;
};

class hkpDeformableLinSchema : public hkpJacobianSchemaInfo::DeformableLinear3D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDeformableLinSchema);
    void initDeformableLinSchema() {
        m_yieldStrengthDiag.m_quad.m128_f32[0] += 1.1920929e-07f;
        m_yieldStrengthDiag.m_quad.m128_i8[0] = 34;
    }
    void setPivots(const hkVector4f &vArmA, const hkVector4f &vArmB);
    void setOffsets(const hkVector4f &pivotOffsetA, const hkVector4f &pivotOffsetB) {
        m_offsetA = pivotOffsetA;
        m_offsetB = pivotOffsetB;
    }
    void setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &tau, const hkSimdFloat32 &initialDistance, const hkSimdFloat32 &maxDistance);
    void setStrength(const hkSimdFloat32 &timeStep, const hkSymmetricMatrix3Impl<float> &yieldStrength, const hkSymmetricMatrix3Impl<float> &ultimateStrength);
    const hkSimdFloat32 getErp() const;
    const hkSimdFloat32 getTau() const;
    const hkSimdFloat32 getInitialDistance() const;
    const hkSimdFloat32 getMaxDistance() const;
    const hkVector4f &getPivotA() const { return m_pivotA; }
    const hkVector4f &getPivotB() const { return m_pivotB; }
    const hkVector4f &getOffsetA() const { return m_offsetA; }
    const hkVector4f &getOffsetB() const { return m_offsetB; }
    const hkSimdFloat32 getArmLengthA() const;
    const hkSimdFloat32 getArmLengthB() const;
    void computeMaxImpulse(const hkVector4f &vMovementDir, hkVector4f &vMaxLinImpulseOut) const;
protected:
    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_offsetA;
    hkVector4f m_offsetB;
};

class hknpDeformableLinSchema : public hkpDeformableLinSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeformableLinSchema);
    void initNpDeformableLinSchema() {
        m_yieldStrengthDiag.m_quad.m128_f32[0] = m_yieldStrengthDiag.m_quad.m128_f32[0] + 1.1920929e-07f;
        m_yieldStrengthDiag.m_quad.m128_i8[0] = 36;
    }
    hkVector4f m_worldComA;
    hkVector4f m_worldComB;
    hkQuaternionf m_coreFromWorldA;
    hkQuaternionf m_coreFromWorldB;
};

class hkpDeformableAngSchema : public hkpJacobianSchemaInfo::DeformableAngular3D {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDeformableAngSchema);
    void initDeformableAngSchema() {
        m_yieldStrengthDiag.m_quad.m128_f32[0] += 1.1920929e-07f;
        m_yieldStrengthDiag.m_quad.m128_i8[0] = 35;
    }
    void setPivots(const hkRotationf &pivotLocalA, const hkRotationf &pivotLocalB);
    void setOffsets(const hkQuaternionf &pivotOffsetA, const hkQuaternionf &pivotOffsetB) {
        m_pivotFromOffsetA = pivotOffsetA;
        m_pivotFromOffsetB = pivotOffsetB;
    }
    void setData(const hkSimdFloat32 &erp, const hkSimdFloat32 &tau, const hkSimdFloat32 &cosInitialAngle, const hkSimdFloat32 &cosMaxAngle);
    void setStrength(const hkSimdFloat32 &timeStep, const hkSymmetricMatrix3Impl<float> &yieldStrength, const hkSymmetricMatrix3Impl<float> &ultimateStrength);
    const hkSimdFloat32 getErp() const;
    const hkSimdFloat32 getTau() const;
    const hkSimdFloat32 getCosInitialAngle() const;
    const hkSimdFloat32 getCosMaxAngle() const;
    const hkQuaternionf &getPivotA() const { return m_coreFromPivotA; }
    const hkQuaternionf &getPivotB() const { return m_coreFromPivotB; }
    const hkQuaternionf &getOffsetA() const { return m_pivotFromOffsetA; }
    const hkQuaternionf &getOffsetB() const { return m_pivotFromOffsetB; }
    void computeMaxImpulse(const hkVector4f &vRotationAxis, hkVector4f &vMaxAngImpulseOut) const;
protected:
    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
    hkQuaternionf m_coreFromPivotA;
    hkQuaternionf m_coreFromPivotB;
    hkQuaternionf m_pivotFromOffsetA;
    hkQuaternionf m_pivotFromOffsetB;
};

class hknpDeformableAngSchema : public hkpDeformableAngSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDeformableAngSchema);
    void initNpDeformableAngSchema() {
        m_yieldStrengthDiag.m_quad.m128_f32[0] = m_yieldStrengthDiag.m_quad.m128_f32[0] + 1.1920929e-07f;
        m_yieldStrengthDiag.m_quad.m128_i8[0] = 37;
    }
    hkVector4f m_worldComA;
    hkVector4f m_worldComB;
    hkQuaternionf m_coreFromWorldA;
    hkQuaternionf m_coreFromWorldB;
};

class hkpStableStiffSpringSchema : public hkpJacobianSchemaInfo::StableStiffSpring {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpStableStiffSpringSchema);
    void initStableStiffSpringSchema() {
        m_data0.m_quad.m128_f32[0] += 1.1920929e-07f;
        m_data0.m_quad.m128_i8[0] = 18;
    }
    void setErp(const hkSimdFloat32 &erp);
    hkSimdFloat32 getErp() const;
    void setArms(const hkVector4f &vArmA, const hkVector4f &vArmB);
    const hkSimdFloat32 getArmLengthA() const;
    const hkSimdFloat32 getArmLengthB() const;
    void setRestLenghts(const hkSimdFloat32 &minLength, const hkSimdFloat32 &maxLength);
    hkSimdFloat32 getMinRestLength() const;
    hkSimdFloat32 getMaxRestLength() const;
    hkVector4f m_data0;
    hkVector4f m_armVecA;
    hkVector4f m_armVecB;
};

class hknpStableStiffSpringSchema : public hkpStableStiffSpringSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStableStiffSpringSchema);
    void initNpStableStiffSpringSchema() {
        m_data0.m_quad.m128_f32[0] = m_data0.m_quad.m128_f32[0] + 1.1920929e-07f;
        m_data0.m_quad.m128_i8[0] = 19;
    }
    hkVector4f m_comAinWorld;
    hkQuaternionf m_coreQworldA;
    hkVector4f m_comBinWorld;
    hkQuaternionf m_coreQworldB;
};

#include "havok/physics/constraintsolver/jacobian/hkpstableschemas.inl"
