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
struct hkResult;
struct hkpConstraintRuntime;

class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        float getCurrentPos() const;
        hkpSolverResults m_solverResults[10];  // 0x0
        unsigned char m_initialized;  // 0x50
        float m_previousTargetAngle;  // 0x54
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
        hkpSetLocalTransformsConstraintAtom m_transforms;  // 0x0
        hkpSetupStabilizationAtom m_setupStabilization;  // 0x90
        hkpAngMotorConstraintAtom m_angMotor;  // 0xa0
        hkpAngFrictionConstraintAtom m_angFriction;  // 0xc8
        hkpAngLimitConstraintAtom m_angLimit;  // 0xd8
        hkp2dAngConstraintAtom m_2dAng;  // 0xe8
        hkpBallSocketConstraintAtom m_ballSocket;  // 0xf8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLimitedHingeConstraintData(hkFinishLoadedObjectFlag);
    hkpLimitedHingeConstraintData();
    virtual ~hkpLimitedHingeConstraintData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    static hkpLimitedHingeConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
    void setMaxFrictionTorque(float tmag);
    float getMaxFrictionTorque() const;
    void setMaxAngularLimit(float rad);
    void setMinAngularLimit(float rad);
    float getMaxAngularLimit() const;
    float getMinAngularLimit() const;
    void setAngularLimitsTauFactor(float);
    float getAngularLimitsTauFactor() const;
    void disableLimits();
    void setMotor(hkpConstraintMotor *);
    hkpConstraintMotor * getMotor() const;
    void setMotorEnabled(hkpConstraintRuntime *, hkBool);
    hkBool isMotorEnabled() const;
    void setMotorTargetAngle(float);
    float getMotorTargetAngle() const;
    virtual int getType() const;
    virtual hkBool isValid() const;
    virtual void getConstraintInfo(hkpConstraintData::ConstraintInfo &) const;
    virtual void setBreachImpulse(float);
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult getInertiaStabilizationFactor(float &) const;
    virtual hkResult setInertiaStabilizationFactor(const float);
    virtual void getRuntimeInfo(hkBool, hkpConstraintData::RuntimeInfo &) const;
    static const hkInternalClassMember Members[0];
    hkpLimitedHingeConstraintData::Atoms m_atoms;  // 0x20
};
