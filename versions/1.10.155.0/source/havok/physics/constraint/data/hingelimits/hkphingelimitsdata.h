#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[3];
        float m_lastAngle;
    };
    struct Atoms {
        enum Axis {
            AXIS_AXLE,
            AXIS_PERP_TO_AXLE_1,
            AXIS_PERP_TO_AXLE_2,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) : m_rotations(flag), m_angLimit(flag), m_2dAng(flag) {}
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_rotations; }
        int getSizeOfAllAtoms() const { return 144; }
        static const hkInternalClassMember Members[];
        hkpSetLocalRotationsConstraintAtom m_rotations;
        hkpAngLimitConstraintAtom m_angLimit;
        hkp2dAngConstraintAtom m_2dAng;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpHingeLimitsData);
    static const hkClass &staticClass();
    hkpHingeLimitsData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpHingeLimitsData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &);
    static Runtime *getRuntime(hkpConstraintRuntime *);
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
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
