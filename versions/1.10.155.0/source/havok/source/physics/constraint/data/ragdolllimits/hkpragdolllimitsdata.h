#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[3];  // 0x0
        float m_coneAngleOffset;  // 0x18
    };
    struct Atoms {
        enum Axis {
            AXIS_TWIST,
            AXIS_PLANES,
            AXIS_CROSS_PRODUCT,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Atoms(hkFinishLoadedObjectFlag);
        Atoms();
        const hkpConstraintAtom * getAtoms() const;
        int getSizeOfAllAtoms() const;
        static const hkInternalClassMember Members[0];
        hkpSetLocalRotationsConstraintAtom m_rotations;  // 0x0
        hkpTwistLimitConstraintAtom m_twistLimit;  // 0x70
        hkpConeLimitConstraintAtom m_coneLimit;  // 0x90
        hkpConeLimitConstraintAtom m_planesLimit;  // 0xb0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag);
    hkpRagdollLimitsData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void getConstraintFrameA(hkMatrix3f &) const;
    void getConstraintFrameB(hkMatrix3f &) const;
    void setTwistMinAngularLimit(float rad);
    void setTwistMaxAngularLimit(float rad);
    void setPlaneMaxAngularLimit(float rad);
    void setPlaneMinAngularLimit(float rad);
    void setConeAngularLimit(float rad);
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
    static hkpRagdollLimitsData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpRagdollLimitsData::Atoms m_atoms;  // 0x20
};
