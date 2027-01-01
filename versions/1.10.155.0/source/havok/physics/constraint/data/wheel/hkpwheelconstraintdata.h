#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpWheelConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[6];
    };
    struct Atoms {
        enum Axis {
            AXIS_SUSPENSION,
            AXIS_PERP_SUSPENSION,
            AXIS_AXLE = 0,
            AXIS_STEERING,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag flag) :
            m_suspensionBase(flag),
            m_lin0Limit(flag),
            m_lin0Soft(flag),
            m_lin1(flag),
            m_lin2(flag),
            m_steeringBase(flag),
            m_2dAng(flag) {
        }
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_suspensionBase; }
        int getSizeOfAllAtoms() const { return 336; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;
        hkpLinLimitConstraintAtom m_lin0Limit;
        hkpLinSoftConstraintAtom m_lin0Soft;
        hkpLinConstraintAtom m_lin1;
        hkpLinConstraintAtom m_lin2;
        hkpSetLocalRotationsConstraintAtom m_steeringBase;
        hkp2dAngConstraintAtom m_2dAng;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpWheelConstraintData);
    static const hkClass &staticClass();
    hkpWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpWheelConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setSteeringAngle(float);
    void setSuspensionMaxLimit(float maxLimit);
    void setSuspensionMinLimit(float minLimit);
    void setSuspensionStrength(float tau);
    void setSuspensionDamping(float damping);
    static Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
    hkVector4f m_initialAxleInB;
    hkVector4f m_initialSteeringAxisInB;
};
