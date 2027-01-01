#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

class hkSimdFloat32;
class hkp1Lin2AngJacobian;
class hkp2AngJacobian;
class hkpVelocityAccumulator;

class hkp2AngJacobian {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float getEffMass() const;
    hkSimdFloat32 getEffMassSr() const;
    void setEffMass(const hkSimdFloat32 & v);
    void setEffMass(float v);
    void setAngularRhs(const hkSimdFloat32 & v);
    void setAngularRhs(float v);
    float getAngularRhs() const;
    float & getAngularRhs();
    hkSimdFloat32 getAngularRhsSr() const;
    const hkSimdFloat32 getRhsSr() const;
    hkSimdFloat32 getAngularDiag(const hkpVelocityAccumulator & mA, const hkpVelocityAccumulator & mB) const;
    hkSimdFloat32 getNonDiagOptimized(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp2AngJacobian &) const;
    hkSimdFloat32 getNonDiagSameObjects(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp2AngJacobian &) const;
    hkSimdFloat32 getNonDiagDifferentObjects_With2ndBodyFromFirstObject(const hkpVelocityAccumulator &, const hkp2AngJacobian &) const;
    hkVector4f m_angular[2];  // 0x0
};

class hkp1Lin2AngJacobian {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp2AngJacobian & as2AngJacobian_internal();
    void setRHS(const hkSimdFloat32 & v);
    void setRHS(float v);
    const float & getRHS() const;
    float & getRHS();
    const hkSimdFloat32 getRhsSr() const;
    float getEffMass() const;
    hkSimdFloat32 getEffMassSr() const;
    void setEffMass(const hkSimdFloat32 & v);
    void setEffMass(float v);
    float getUserValue() const;
    hkSimdFloat32 getUserValueSr() const;
    void setUserValue(const hkSimdFloat32 & v);
    void setUserValue(float v);
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator & mA, const hkpVelocityAccumulator & mB) const;
    hkSimdFloat32 getNonDiag(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkSimdFloat32 getNonDiagSameObjects(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkSimdFloat32 getNonDiagDifferentObjects(const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkSimdFloat32 getNonDiagDifferentObjects_With2ndBodyFromFirstObject(const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkVector4f m_linear0;  // 0x0
    hkVector4f m_angular[2];  // 0x10
};

class hkpJacDouble2Bil {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp1Lin2AngJacobian m_jac0;  // 0x0
    hkp1Lin2AngJacobian m_jac1;  // 0x30
};

class hkpJacTriple2Bil1Ang {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkp1Lin2AngJacobian m_jac0;  // 0x0
    hkp1Lin2AngJacobian m_jac1;  // 0x30
    hkp2AngJacobian m_jac2;  // 0x60
};

class hkp2Lin2AngJacobian {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setRHS(const hkSimdFloat32 & v);
    void setRHS(float v);
    float getRHS() const;
    hkSimdFloat32 getRhsSr() const;
    float getEffMass() const;
    hkSimdFloat32 getEffMassSr() const;
    void setEffMass(const hkSimdFloat32 & v);
    void setEffMass(float v);
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator & mA, const hkpVelocityAccumulator & mB, const hkSimdFloat32 & leverageRatio) const;
    hkVector4f m_linear[2];  // 0x0
    hkVector4f m_angular[2];  // 0x20
};
