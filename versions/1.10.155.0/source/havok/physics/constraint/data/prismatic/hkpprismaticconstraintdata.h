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
class hkpConstraintMotor;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[10];
        unsigned char m_initialized;
        float m_previousTargetPosition;
    };
    struct Atoms {
        enum Axis {
            AXIS_SHAFT,
            AXIS_PERP_TO_SHAFT,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag);
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 248; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction;
        hkpAngConstraintAtom m_ang;
        hkpLinConstraintAtom m_lin0;
        hkpLinConstraintAtom m_lin1;
        hkpLinLimitConstraintAtom m_linLimit;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpPrismaticConstraintData);
    static const hkClass &staticClass();
    hkpPrismaticConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpPrismaticConstraintData();
    virtual ~hkpPrismaticConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void allowRotationAroundAxis(bool);
    void setMaxLinearLimit(float mmax);
    void setMinLinearLimit(float mmin);
    void setMaxFrictionForce(float fmag);
    float getMaxLinearLimit() const;
    float getMinLinearLimit() const;
    float getMaxFrictionForce() const;
    void setMotor(hkpConstraintMotor *);
    hkpConstraintMotor *getMotor() const { return m_atoms.m_motor.m_motor; }
    void setMotorEnabled(hkpConstraintRuntime *, hkBool);
    hkBool isMotorEnabled() const;
    void setMotorTargetPosition(float);
    float getMotorTargetPosition();
    static Runtime *getRuntime(hkpConstraintRuntime *runtime) { return reinterpret_cast<Runtime *>(runtime); }
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
