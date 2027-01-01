#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdFloat32;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;
class hkpVelocityAccumulator;

class hkp2AngJacobian {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp2AngJacobian);
    float getEffMass() const { return m_angular[0].m_quad.m128_f32[3]; }
    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    void setEffMass(const hkSimdFloat32 &v) { m_angular[0].setComponent<3>(v); }
    void setEffMass(float v) { m_angular[0].m_quad.m128_f32[3] = v; }
    void setAngularRhs(const hkSimdFloat32 &v) { m_angular[1].setComponent<3>(v); }
    void setAngularRhs(float v) { m_angular[1].m_quad.m128_f32[3] = v; }
    float getAngularRhs() const { return m_angular[1].m_quad.m128_f32[3]; }
    float &getAngularRhs() { return m_angular[1].m_quad.m128_f32[3]; }
    hkSimdFloat32 getAngularRhsSr() const { return m_angular[1].getComponent<3>(); }
    const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
    hkSimdFloat32 getAngularDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB) const;
    hkSimdFloat32 getNonDiagOptimized(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp2AngJacobian &) const;
    hkSimdFloat32 getNonDiagSameObjects(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp2AngJacobian &) const;
    hkSimdFloat32 getNonDiagDifferentObjects_With2ndBodyFromFirstObject(const hkpVelocityAccumulator &, const hkp2AngJacobian &) const;
    hkVector4f m_angular[2];
};

class hkp1Lin2AngJacobian {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp1Lin2AngJacobian);
    template <class ACCUMULATOR_PTR>
    static hkSimdFloat32 computeDiag(const hkVector4f &linear, const hkVector4f &angularA, const hkVector4f &angularB, ACCUMULATOR_PTR const &mA, ACCUMULATOR_PTR const &mB);
    hkp2AngJacobian &as2AngJacobian_internal();
    void setRHS(const hkSimdFloat32 &v) { m_linear0.setComponent<3>(v); }
    void setRHS(float v) { m_linear0.m_quad.m128_f32[3] = v; }
    const float &getRHS() const { return m_linear0.m_quad.m128_f32[3]; }
    float &getRHS() { return m_linear0.m_quad.m128_f32[3]; }
    const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
    float getEffMass() const { return m_angular[0].m_quad.m128_f32[3]; }
    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    void setEffMass(const hkSimdFloat32 &v) { m_angular[0].setComponent<3>(v); }
    void setEffMass(float v) { m_angular[0].m_quad.m128_f32[3] = v; }
    float getUserValue() const { return m_angular[1].m_quad.m128_f32[3]; }
    hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
    void setUserValue(const hkSimdFloat32 &v) { m_angular[1].setComponent<3>(v); }
    void setUserValue(float v) { m_angular[1].m_quad.m128_f32[3] = v; }
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB) const;
    hkSimdFloat32 getNonDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB, const hkp1Lin2AngJacobian &jacB) const;
    hkSimdFloat32 getNonDiagSameObjects(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB, const hkp1Lin2AngJacobian &jacB) const;
    hkSimdFloat32 getNonDiagDifferentObjects(const hkpVelocityAccumulator &mA, const hkp1Lin2AngJacobian &jacB) const;
    hkSimdFloat32 getNonDiagDifferentObjects_With2ndBodyFromFirstObject(const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkVector4f m_linear0;
    hkVector4f m_angular[2];
};

class hkpJacDouble2Bil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacDouble2Bil);
    hkp1Lin2AngJacobian m_jac0;
    hkp1Lin2AngJacobian m_jac1;
};

class hkpJacTriple2Bil1Ang {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpJacTriple2Bil1Ang);
    hkp1Lin2AngJacobian m_jac0;
    hkp1Lin2AngJacobian m_jac1;
    hkp2AngJacobian m_jac2;
};

class hkp2Lin2AngJacobian {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp2Lin2AngJacobian);
    void setRHS(const hkSimdFloat32 &v) { m_linear[0].setComponent<3>(v); }
    void setRHS(float v) { m_linear[0].m_quad.m128_f32[3] = v; }
    float getRHS() const { return m_linear[0].m_quad.m128_f32[3]; }
    hkSimdFloat32 getRhsSr() const { return m_linear[0].getComponent<3>(); }
    float getEffMass() const { return m_angular[0].m_quad.m128_f32[3]; }
    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    void setEffMass(const hkSimdFloat32 &v) { m_angular[0].setComponent<3>(v); }
    void setEffMass(float v) { m_angular[0].m_quad.m128_f32[3] = v; }
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator &mA, const hkpVelocityAccumulator &mB, const hkSimdFloat32 &leverageRatio) const;
    hkVector4f m_linear[2];
    hkVector4f m_angular[2];
};

#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.inl"
