#pragma once
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverresults.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkRotationf;
class hkTransformf;
class hkVector4f;
class hkpConstraintMotor;
struct hkInternalClassMember;
struct hkResult;
struct hkpConstraintRuntime;

class hkpRagdollConstraintData : public hkpConstraintData {
public:
    enum MotorIndex {
        MOTOR_TWIST,
        MOTOR_PLANE,
        MOTOR_CONE,
    };
    struct Runtime {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkpSolverResults m_solverResults[18];  // 0x0
        unsigned char m_initialized[3];  // 0x90
        float m_previousTargetAngles[3];  // 0x94
        float m_coneAngleOffset;  // 0xa0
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
        hkpSetLocalTransformsConstraintAtom m_transforms;  // 0x0
        hkpSetupStabilizationAtom m_setupStabilization;  // 0x90
        hkpRagdollMotorConstraintAtom m_ragdollMotors;  // 0xa0
        hkpAngFrictionConstraintAtom m_angFriction;  // 0x100
        hkpTwistLimitConstraintAtom m_twistLimit;  // 0x110
        hkpConeLimitConstraintAtom m_coneLimit;  // 0x130
        hkpConeLimitConstraintAtom m_planesLimit;  // 0x150
        hkpBallSocketConstraintAtom m_ballSocket;  // 0x170
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpRagdollConstraintData(hkFinishLoadedObjectFlag);
    hkpRagdollConstraintData();
    virtual ~hkpRagdollConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void getConstraintFrameA(hkMatrix3f &) const;
    void getConstraintFrameB(hkMatrix3f &) const;
    void setTwistMinAngularLimit(float rad);
    void setTwistMaxAngularLimit(float rad);
    void setPlaneMaxAngularLimit(float rad);
    void setPlaneMinAngularLimit(float rad);
    void setConeAngularLimit(float);
    void setConeLimitStabilization(hkBool);
    void setAsymmetricConeAngle(float, float);
    void setMaxFrictionTorque(float);
    void setAngularLimitsTauFactor(float);
    float getAngularLimitsTauFactor() const;
    float getTwistMinAngularLimit() const;
    float getTwistMaxAngularLimit() const;
    float getPlaneMaxAngularLimit() const;
    float getPlaneMinAngularLimit() const;
    float getConeAngularLimit() const;
    hkBool getConeLimitStabilization() const;
    float getMaxFrictionTorque() const;
    void setMotor(hkpRagdollConstraintData::MotorIndex, hkpConstraintMotor *);
    void setTwistMotor(hkpConstraintMotor *);
    hkpConstraintMotor * getTwistMotor() const;
    void setPlaneMotor(hkpConstraintMotor *);
    hkpConstraintMotor * getPlaneMotor() const;
    void setConeMotor(hkpConstraintMotor *);
    hkpConstraintMotor * getConeMotor() const;
    void setMotorsEnabled(hkpConstraintRuntime *, hkBool);
    hkBool areMotorsEnabled() const;
    void setTarget(const hkMatrix3f &);
    void setTargetRelativeOrientationOfBodies(const hkRotationf &);
    void getTarget(hkMatrix3f &);
    static hkpRagdollConstraintData::Runtime * getRuntime(hkpConstraintRuntime *);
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
    hkpRagdollConstraintData::Atoms m_atoms;  // 0x20
};
