#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[14];  // 0x0
        unsigned char m_initialized;  // 0x70
        float m_previousTargetPosition;  // 0x74
    };
    struct Atoms {
        enum Axis {
            AXIS_SHAFT,
            AXIS_PERP_TO_SHAFT,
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
        hkpSetLocalTransformsConstraintAtom m_transforms;  // 0x0
        hkpLinMotorConstraintAtom m_motor;  // 0x90
        hkpLinFrictionConstraintAtom m_friction0;  // 0xa8
        hkpLinFrictionConstraintAtom m_friction1;  // 0xb8
        hkpLinFrictionConstraintAtom m_friction2;  // 0xc8
        hkpAngConstraintAtom m_ang;  // 0xd8
        hkpLinLimitConstraintAtom m_linLimit0;  // 0xe8
        hkpLinLimitConstraintAtom m_linLimit1;  // 0xf8
        hkpLinLimitConstraintAtom m_linLimit2;  // 0x108
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinearClearanceConstraintData(hkFinishLoadedObjectFlag);
    hkpLinearClearanceConstraintData();
    virtual ~hkpLinearClearanceConstraintData();
    void setInWorldSpace(hkpLinearClearanceConstraintData::Type, const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(hkpLinearClearanceConstraintData::Type, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void allowRotationAroundPrismaticAxis(bool);
    void setLimits(float, float, float, float, float, float);
    void setMaxFrictionForce(float);
    float getMaxFrictionForce() const;
    void setMotor(hkpConstraintMotor *);
    hkpConstraintMotor * getMotor() const;
    void setMotorEnabled(hkpConstraintRuntime *, hkBool);
    hkBool isMotorEnabled() const;
    void setMotorTargetPosition(float);
    float getMotorTargetPosition();
    static hkpLinearClearanceConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpLinearClearanceConstraintData::Atoms m_atoms;  // 0x20
};
