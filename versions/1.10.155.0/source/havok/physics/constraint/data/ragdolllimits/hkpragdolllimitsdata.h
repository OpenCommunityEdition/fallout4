#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpRagdollLimitsData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[3];
        float m_coneAngleOffset;
    };
    struct Atoms {
        enum Axis {
            AXIS_TWIST,
            AXIS_PLANES,
            AXIS_CROSS_PRODUCT,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_rotations(flag), m_twistLimit(flag), m_coneLimit(flag), m_planesLimit(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_rotations; }
        int getSizeOfAllAtoms() const { return 208; }
        static const hkInternalClassMember Members[];
        hkpSetLocalRotationsConstraintAtom m_rotations;
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit;
        hkpConeLimitConstraintAtom m_planesLimit;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpRagdollLimitsData);
    static const hkClass &staticClass();
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpRagdollLimitsData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void getConstraintFrameA(hkMatrix3f &) const;
    void getConstraintFrameB(hkMatrix3f &) const;
    void setTwistMinAngularLimit(float rad) { m_atoms.m_twistLimit.m_minAngle = rad; }
    void setTwistMaxAngularLimit(float rad) { m_atoms.m_twistLimit.m_maxAngle = rad; }
    void setPlaneMaxAngularLimit(float rad) { m_atoms.m_planesLimit.m_maxAngle = rad; }
    void setPlaneMinAngularLimit(float rad) { m_atoms.m_planesLimit.m_minAngle = rad; }
    void setConeAngularLimit(float rad) { m_atoms.m_coneLimit.m_maxAngle = rad; }
    void setConeLimitStabilization(hkBool);
    void setAsymmetricConeAngle(float, float);
    void setAngularLimitsTauFactor(float);
    float getAngularLimitsTauFactor() const;
    float getTwistMinAngularLimit() const;
    float getTwistMaxAngularLimit() const;
    float getPlaneMaxAngularLimit() const;
    float getPlaneMinAngularLimit() const;
    float getConeAngularLimit() const;
    hkBool getConeLimitStabilization() const;
    static Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};

#include "havok/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.inl"
