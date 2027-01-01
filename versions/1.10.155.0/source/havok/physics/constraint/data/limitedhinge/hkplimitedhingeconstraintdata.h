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
struct hkResult;
struct hkpConstraintRuntime;

class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    struct __declspec(align(16)) Runtime {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Runtime);
        float getCurrentPos() const;
        hkpSolverResults m_solverResults[10];
        unsigned char m_initialized;
        float m_previousTargetAngle;
    };
    struct Atoms {
        enum Axis {
            AXIS_AXLE,
            AXIS_PERP_TO_AXLE_1,
            AXIS_PERP_TO_AXLE_2,
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Atoms);
        static const hkClass &staticClass();
        Atoms(hkFinishLoadedObjectFlag);
        Atoms();
        const hkpConstraintAtom *getAtoms() const { return &m_transforms; }
        int getSizeOfAllAtoms() const { return 264; }
        static const hkInternalClassMember Members[];
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpAngMotorConstraintAtom m_angMotor;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpAngLimitConstraintAtom m_angLimit;
        hkp2dAngConstraintAtom m_2dAng;
        hkpBallSocketConstraintAtom m_ballSocket;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpLimitedHingeConstraintData);
    static const hkClass &staticClass();
    hkpLimitedHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag), m_atoms(flag) {}
    hkpLimitedHingeConstraintData();
    virtual ~hkpLimitedHingeConstraintData();
    void setInBodySpace(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setInWorldSpace(const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkVector4f &);
    static Runtime *getRuntime(hkpConstraintRuntime *runtime) { return reinterpret_cast<Runtime *>(runtime); }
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
    hkpConstraintMotor *getMotor() const { return m_atoms.m_angMotor.m_motor; }
    void setMotorEnabled(hkpConstraintRuntime *, hkBool);
    hkBool isMotorEnabled() const;
    void setMotorTargetAngle(float targetAngle) { m_atoms.m_angMotor.m_targetAngle = targetAngle; }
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
    static const hkInternalClassMember Members[];
    Atoms m_atoms;
};

#include "havok/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.inl"
