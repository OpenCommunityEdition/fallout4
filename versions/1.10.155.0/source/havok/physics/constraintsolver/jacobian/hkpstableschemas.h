#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkRotationf;
class hkSimdFloat32;
template <class T> class hkSymmetricMatrix3Impl;

class hkpStableBallSocketSchema : public hkpJacobianSchemaInfo::StableBallSocket {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initStableBallInSocketSchema();
    void setData(const hkSimdFloat32 & erp, const hkSimdFloat32 & maxLinearImpulse, const hkSimdFloat32 & maxAngularImpulse, const hkSimdFloat32 & breachImpulse, const hkSimdFloat32 & fA, const hkSimdFloat32 & fB);
    void setArms(const hkVector4f & vArmA, const hkVector4f & vArmB);
    const hkSimdFloat32 getErp() const;
    const hkSimdFloat32 getMaximumAngularImpulse() const;
    const hkSimdFloat32 getMaximumLinearImpulse() const;
    const hkSimdFloat32 getInertiaScaleA() const;
    const hkSimdFloat32 getInertiaScaleB() const;
    const hkSimdFloat32 getArmLengthA() const;
    const hkSimdFloat32 getArmLengthB() const;
    const hkSimdFloat32 getBreachImpulse() const;
    hkVector4f m_data0;  // 0x0
    hkVector4f m_armVecA;  // 0x10
    hkVector4f m_armVecB;  // 0x20
    hkVector4f m_data1;  // 0x30
};

class hknpStableBallSocketSchema : public hkpStableBallSocketSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initNpStableBallInSocketSchema();
    hkVector4f m_comAinWorld;  // 0x40
    hkQuaternionf m_coreQworldA;  // 0x50
    hkVector4f m_comBinWorld;  // 0x60
    hkQuaternionf m_coreQworldB;  // 0x70
};

class hkpStableAngularSchema3d : public hkpJacobianSchemaInfo::StableAngular3D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initStableAngularSchema3d();
    void setData(const hkSimdFloat32 & erp, const hkSimdFloat32 & maxAngImpulse);
    void setPivots(const hkQuaternionf & lA, const hkQuaternionf & lB);
    hkSimdFloat32 getErp() const;
    hkSimdFloat32 getMaximumAngularImpulse() const;
    hkVector4f m_data;  // 0x0
    hkQuaternionf m_pivotA;  // 0x10
    hkQuaternionf m_pivotB;  // 0x20
};

class hknpStableAngularSchema3d : public hkpStableAngularSchema3d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initNpStableAngularSchema3d();
    hkVector4f m_worldComA;  // 0x30
    hkVector4f m_worldComB;  // 0x40
    hkQuaternionf m_coreFromWorldA;  // 0x50
    hkQuaternionf m_coreFromWorldB;  // 0x60
};

class hkpDeformableLinSchema : public hkpJacobianSchemaInfo::DeformableLinear3D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initDeformableLinSchema();
    void setPivots(const hkVector4f & vArmA, const hkVector4f & vArmB);
    void setOffsets(const hkVector4f & pivotOffsetA, const hkVector4f & pivotOffsetB);
    void setData(const hkSimdFloat32 & erp, const hkSimdFloat32 & tau, const hkSimdFloat32 & initialDistance, const hkSimdFloat32 & maxDistance);
    void setStrength(const hkSimdFloat32 & timeStep, const hkSymmetricMatrix3Impl<float> & yieldStrength, const hkSymmetricMatrix3Impl<float> & ultimateStrength);
    const hkSimdFloat32 getErp() const;
    const hkSimdFloat32 getTau() const;
    const hkSimdFloat32 getInitialDistance() const;
    const hkSimdFloat32 getMaxDistance() const;
    const hkVector4f & getPivotA() const;
    const hkVector4f & getPivotB() const;
    const hkVector4f & getOffsetA() const;
    const hkVector4f & getOffsetB() const;
    const hkSimdFloat32 getArmLengthA() const;
    const hkSimdFloat32 getArmLengthB() const;
    void computeMaxImpulse(const hkVector4f & vMovementDir, hkVector4f & vMaxLinImpulseOut) const;
protected:
    hkVector4f m_yieldStrengthDiag;  // 0x0
    hkVector4f m_yieldStrengthOffDiag;  // 0x10
    hkVector4f m_ultimateStrengthDiag;  // 0x20
    hkVector4f m_ultimateStrengthOffDiag;  // 0x30
    hkVector4f m_pivotA;  // 0x40
    hkVector4f m_pivotB;  // 0x50
    hkVector4f m_offsetA;  // 0x60
    hkVector4f m_offsetB;  // 0x70
};

class hknpDeformableLinSchema : public hkpDeformableLinSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initNpDeformableLinSchema();
    hkVector4f m_worldComA;  // 0x80
    hkVector4f m_worldComB;  // 0x90
    hkQuaternionf m_coreFromWorldA;  // 0xa0
    hkQuaternionf m_coreFromWorldB;  // 0xb0
};

class hkpDeformableAngSchema : public hkpJacobianSchemaInfo::DeformableAngular3D {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initDeformableAngSchema();
    void setPivots(const hkRotationf & pivotLocalA, const hkRotationf & pivotLocalB);
    void setOffsets(const hkQuaternionf & pivotOffsetA, const hkQuaternionf & pivotOffsetB);
    void setData(const hkSimdFloat32 & erp, const hkSimdFloat32 & tau, const hkSimdFloat32 & cosInitialAngle, const hkSimdFloat32 & cosMaxAngle);
    void setStrength(const hkSimdFloat32 & timeStep, const hkSymmetricMatrix3Impl<float> & yieldStrength, const hkSymmetricMatrix3Impl<float> & ultimateStrength);
    const hkSimdFloat32 getErp() const;
    const hkSimdFloat32 getTau() const;
    const hkSimdFloat32 getCosInitialAngle() const;
    const hkSimdFloat32 getCosMaxAngle() const;
    const hkQuaternionf & getPivotA() const;
    const hkQuaternionf & getPivotB() const;
    const hkQuaternionf & getOffsetA() const;
    const hkQuaternionf & getOffsetB() const;
    void computeMaxImpulse(const hkVector4f & vRotationAxis, hkVector4f & vMaxAngImpulseOut) const;
protected:
    hkVector4f m_yieldStrengthDiag;  // 0x0
    hkVector4f m_yieldStrengthOffDiag;  // 0x10
    hkVector4f m_ultimateStrengthDiag;  // 0x20
    hkVector4f m_ultimateStrengthOffDiag;  // 0x30
    hkQuaternionf m_coreFromPivotA;  // 0x40
    hkQuaternionf m_coreFromPivotB;  // 0x50
    hkQuaternionf m_pivotFromOffsetA;  // 0x60
    hkQuaternionf m_pivotFromOffsetB;  // 0x70
};

class hknpDeformableAngSchema : public hkpDeformableAngSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initNpDeformableAngSchema();
    hkVector4f m_worldComA;  // 0x80
    hkVector4f m_worldComB;  // 0x90
    hkQuaternionf m_coreFromWorldA;  // 0xa0
    hkQuaternionf m_coreFromWorldB;  // 0xb0
};

class hkpStableStiffSpringSchema : public hkpJacobianSchemaInfo::StableStiffSpring {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initStableStiffSpringSchema();
    void setErp(const hkSimdFloat32 & erp);
    hkSimdFloat32 getErp() const;
    void setArms(const hkVector4f & vArmA, const hkVector4f & vArmB);
    const hkSimdFloat32 getArmLengthA() const;
    const hkSimdFloat32 getArmLengthB() const;
    void setRestLenghts(const hkSimdFloat32 & minLength, const hkSimdFloat32 & maxLength);
    hkSimdFloat32 getMinRestLength() const;
    hkSimdFloat32 getMaxRestLength() const;
    hkVector4f m_data0;  // 0x0
    hkVector4f m_armVecA;  // 0x10
    hkVector4f m_armVecB;  // 0x20
};

class hknpStableStiffSpringSchema : public hkpStableStiffSpringSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initNpStableStiffSpringSchema();
    hkVector4f m_comAinWorld;  // 0x30
    hkQuaternionf m_coreQworldA;  // 0x40
    hkVector4f m_comBinWorld;  // 0x50
    hkQuaternionf m_coreQworldB;  // 0x60
};
