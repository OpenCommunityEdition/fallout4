#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMatrix3f;
class hkVector4f;
class hkpConstraintModifier;
class hkpConstraintMotor;
class hkpGenericConstraintData;
class hkpGenericConstraintDataScheme;
class hkpRigidBody;
struct hkContainerHeapAllocator;
struct hkpConstraintInfo;
template <class T, class U> class hkArray;

class hkpConstraintConstructionKit {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintConstructionKit);
    void begin(hkpGenericConstraintData *);
    int setLinearDofA(const hkVector4f &, int);
    int setLinearDofB(const hkVector4f &, int);
    int setLinearDofWorld(const hkVector4f &, int);
    void constrainLinearDof(int);
    void constrainAllLinearDof();
    int setAngularBasisA(const hkMatrix3f &);
    int setAngularBasisB(const hkMatrix3f &);
    void setAngularBasisABodyFrame();
    void setAngularBasisBBodyFrame();
    void constrainToAngularDof(int);
    void constrainAllAngularDof();
    int setPivotA(const hkVector4f &);
    int setPivotB(const hkVector4f &);
    int setPivotsHelper(hkpRigidBody *, hkpRigidBody *, const hkVector4f &);
    int setLinearLimit(int, float, float);
    int setAngularLimit(int, float, float);
    int setConeLimit(int, float);
    int setTwistLimit(int, int, float, float);
    int setAngularMotor(int, hkpConstraintMotor *);
    int setLinearMotor(int, hkpConstraintMotor *);
    int setAngularFriction(int, float);
    int setLinearFriction(int, float);
    int setStrength(float);
    void restoreStrength();
    void addConstraintModifierCallback(hkpConstraintModifier *, int);
    void end();
    static void computeConstraintInfo(const hkArray<int, hkContainerHeapAllocator> &, hkpConstraintInfo &);
protected:
    hkpGenericConstraintData *m_constraint;
    hkpGenericConstraintDataScheme *m_scheme;
    int m_stiffnessReference;
    int m_dampingReference;
    hkBool m_linearDofSpecifiedA[3];
    hkBool m_linearDofSpecifiedB[3];
    hkBool m_angularBasisSpecifiedA;
    hkBool m_angularBasisSpecifiedB;
    hkBool m_pivotSpecifiedA;
    hkBool m_pivotSpecifiedB;
};
