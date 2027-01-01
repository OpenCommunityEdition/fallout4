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

class hkpLinearClearanceConstraintData : public hkpConstraintData {
public:
    enum Type {
        PRISMATIC,
        HINGE,
        BALL_SOCKET,
    };
    struct Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[14];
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
        const hkpConstraintAtom *getAtoms() const;
        int getSizeOfAllAtoms() const { return 280; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction0;
        hkpLinFrictionConstraintAtom m_friction1;
        hkpLinFrictionConstraintAtom m_friction2;
        hkpAngConstraintAtom m_ang;
        hkpLinLimitConstraintAtom m_linLimit0;
        hkpLinLimitConstraintAtom m_linLimit1;
        hkpLinLimitConstraintAtom m_linLimit2;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpLinearClearanceConstraintData);
    static const hkClass &staticClass();
    hkpLinearClearanceConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpLinearClearanceConstraintData();
    virtual ~hkpLinearClearanceConstraintData();
    void setInWorldSpace(Type, const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(Type, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void allowRotationAroundPrismaticAxis(bool);
    void setLimits(float, float, float, float, float, float);
    void setMaxFrictionForce(float);
    float getMaxFrictionForce() const;
    void setMotor(hkpConstraintMotor *);
    hkpConstraintMotor *getMotor() const;
    void setMotorEnabled(hkpConstraintRuntime *, hkBool);
    hkBool isMotorEnabled() const;
    void setMotorTargetPosition(float);
    float getMotorTargetPosition();
    static Runtime *getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};
