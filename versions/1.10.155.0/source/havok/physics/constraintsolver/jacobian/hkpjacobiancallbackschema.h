#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/constraint/data/hkpconstraintinfo.h"

class hkpJacobianSetMassSchema : public hkpJacobianSchemaInfo::SetMass {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initSetMass(const hkVector4f &, const hkVector4f &);
    hkVector4f m_invMass0;  // 0x0
    hkVector4f m_invMass1;  // 0x10
};

class hkpJacobianAddVelocitySchema : public hkpJacobianSchemaInfo::AddVelocity {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initAddVelocity(const hkVector4f &, int);
    hkVector4f m_deltaVel;  // 0x0
    int m_bodyIndex;  // 0x10
    int m_padding[3];  // 0x14
};

class hkpJacobianSetCenterOfMassSchema : public hkpJacobianSchemaInfo::SetCenterOfMass {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initAddAngularVelocity(const hkMatrix3f &, const hkMatrix3f &);
    hkMatrix3f m_angToLinVelA;  // 0x0
    hkMatrix3f m_angToLinVelB;  // 0x30
};
