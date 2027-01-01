#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/hkpconstraintdata.h"
#include "havok/physics/constraintsolver/solve/hkpsolverresults.h"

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
    struct __declspec(align(16)) Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        hkpSolverResults m_solverResults[18];
        unsigned char m_initialized[3];
        float m_previousTargetAngles[3];
        float m_coneAngleOffset;
    };
    struct Atoms {
        enum Axis {
            AXIS_TWIST,
            AXIS_PLANES,
            AXIS_CROSS_PRODUCT,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag);
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 384; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit;
        hkpConeLimitConstraintAtom m_planesLimit;
        hkpBallSocketConstraintAtom m_ballSocket;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpRagdollConstraintData);
    static const hkClass &staticClass();
    hkpRagdollConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpRagdollConstraintData();
    virtual ~hkpRagdollConstraintData();
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void getConstraintFrameA(hkMatrix3f &) const;
    void getConstraintFrameB(hkMatrix3f &) const;
    void setTwistMinAngularLimit(float rad) { m_atoms.m_twistLimit.m_minAngle = rad; }
    void setTwistMaxAngularLimit(float rad) { m_atoms.m_twistLimit.m_maxAngle = rad; }
    void setPlaneMaxAngularLimit(float rad) { m_atoms.m_planesLimit.m_maxAngle = rad; }
    void setPlaneMinAngularLimit(float rad) { m_atoms.m_planesLimit.m_minAngle = rad; }
    void setConeAngularLimit(float maxAngle) { m_atoms.m_coneLimit.m_maxAngle = maxAngle; }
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
    void setMotor(MotorIndex, hkpConstraintMotor *);
    void setTwistMotor(hkpConstraintMotor *);
    hkpConstraintMotor *getTwistMotor() const;
    void setPlaneMotor(hkpConstraintMotor *);
    hkpConstraintMotor *getPlaneMotor() const;
    void setConeMotor(hkpConstraintMotor *);
    hkpConstraintMotor *getConeMotor() const;
    void setMotorsEnabled(hkpConstraintRuntime *, hkBool);
    hkBool areMotorsEnabled() const;
    void setTarget(const hkMatrix3f &);
    void setTargetRelativeOrientationOfBodies(const hkRotationf &);
    void getTarget(hkMatrix3f &);
    static Runtime *getRuntime(hkpConstraintRuntime *runtime) { return reinterpret_cast<Runtime *>(runtime); }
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
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};

#include "havok/physics/constraint/data/ragdoll/hkpragdollconstraintdata.inl"
