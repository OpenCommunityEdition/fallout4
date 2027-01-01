#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpHingeLimitsData : public hkpConstraintData {
public:
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[3];  // 0x0
        float m_lastAngle;  // 0x18
    };
    struct Atoms {
        enum Axis {
            AXIS_AXLE,
            AXIS_PERP_TO_AXLE_1,
            AXIS_PERP_TO_AXLE_2,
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
        hkpAngLimitConstraintAtom m_angLimit;  // 0x70
        hkp2dAngConstraintAtom m_2dAng;  // 0x80
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpHingeLimitsData(hkFinishLoadedObjectFlag);
    hkpHingeLimitsData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &);
    static hkpHingeLimitsData::Runtime * getRuntime(hkpConstraintRuntime *);
    void setMaxAngularLimit(float rad);
    void setMinAngularLimit(float rad);
    float getMaxAngularLimit() const;
    float getMinAngularLimit() const;
    void setAngularLimitsTauFactor(float);
    float getAngularLimitsTauFactor() const;
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpHingeLimitsData::Atoms m_atoms;  // 0x20
};
