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

class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[10];  // 0x0
        unsigned char m_initialized;  // 0x50
        float m_previousTargetPosition;  // 0x54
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
        hkpLinFrictionConstraintAtom m_friction;  // 0xa8
        hkpAngConstraintAtom m_ang;  // 0xb8
        hkpLinConstraintAtom m_lin0;  // 0xc8
        hkpLinConstraintAtom m_lin1;  // 0xd8
        hkpLinLimitConstraintAtom m_linLimit;  // 0xe8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpPrismaticConstraintData(hkFinishLoadedObjectFlag);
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
    hkpConstraintMotor * getMotor() const;
    void setMotorEnabled(hkpConstraintRuntime *, hkBool);
    hkBool isMotorEnabled() const;
    void setMotorTargetPosition(float);
    float getMotorTargetPosition();
    static hkpPrismaticConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpPrismaticConstraintData::Atoms m_atoms;  // 0x20
};
