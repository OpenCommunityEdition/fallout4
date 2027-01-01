#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkufloat8.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkpConstraintMotor;
struct hkInternalClassMember;
struct hkpConstraintAtom;
struct hkpConstraintInfo;
template <class T> class hkSymmetricMatrix3Impl;

struct hkpConstraintAtom {
    enum CallbackRequest {
        CALLBACK_REQUEST_NONE,
        CALLBACK_REQUEST_NEW_CONTACT_POINT,
        CALLBACK_REQUEST_SETUP_PPU_ONLY,
        CALLBACK_REQUEST_SETUP_CALLBACK = 4,
        CALLBACK_REQUEST_CONTACT_POINT_CALLBACK = 8,
    };
    enum AtomType {
        TYPE_INVALID,
        TYPE_BRIDGE,
        TYPE_SET_LOCAL_TRANSFORMS,
        TYPE_SET_LOCAL_TRANSLATIONS,
        TYPE_SET_LOCAL_ROTATIONS,
        TYPE_BALL_SOCKET,
        TYPE_STIFF_SPRING,
        TYPE_LIN,
        TYPE_LIN_SOFT,
        TYPE_LIN_LIMIT,
        TYPE_LIN_FRICTION,
        TYPE_LIN_MOTOR,
        TYPE_2D_ANG,
        TYPE_ANG,
        TYPE_ANG_LIMIT,
        TYPE_TWIST_LIMIT,
        TYPE_CONE_LIMIT,
        TYPE_ANG_FRICTION,
        TYPE_ANG_MOTOR,
        TYPE_RAGDOLL_MOTOR,
        TYPE_PULLEY,
        TYPE_RACK_AND_PINION,
        TYPE_COG_WHEEL,
        TYPE_SETUP_STABILIZATION,
        TYPE_3D_ANG,
        TYPE_DEFORMABLE_3D_LIN,
        TYPE_DEFORMABLE_3D_ANG,
        TYPE_OVERWRITE_PIVOT,
        TYPE_WHEEL_FRICTION,
        TYPE_CONTACT,
        FIRST_MODIFIER_TYPE,
        TYPE_MODIFIER_SOFT_CONTACT = 30,
        TYPE_MODIFIER_MASS_CHANGER,
        TYPE_MODIFIER_VISCOUS_SURFACE,
        TYPE_MODIFIER_MOVING_SURFACE,
        TYPE_MODIFIER_IGNORE_CONSTRAINT,
        TYPE_MODIFIER_CENTER_OF_MASS_CHANGER,
        LAST_MODIFIER_TYPE = 35,
        TYPE_MAX,
    };
    enum SolvingMethod {
        METHOD_STABILIZED,
        METHOD_OLD,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConstraintAtom);
    static const hkClass &staticClass();
private:
    hkpConstraintAtom();
protected:
    hkpConstraintAtom(AtomType);
public:
    hkpConstraintAtom(hkFinishLoadedObjectFlag);
    AtomType getType() const;
    int isModifierType() const;
    static const hkInternalClassMember Members[];
    hkEnum<AtomType, unsigned short> m_type;
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetupStabilizationAtom);
    static const hkClass &staticClass();
    hkpSetupStabilizationAtom(hkFinishLoadedObjectFlag);
    hkpSetupStabilizationAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void setMaxAngle(const float);
    const float &getMaxAngle() const;
    void setMaximumLinearImpulse(float);
    const float &getMaximumLinearImpulse() const;
    void setMaximumAngularImpulse(float);
    const float &getMaximumAngularImpulse() const { return m_maxAngImpulse; }
    static const hkInternalClassMember Members[];
    hkBool m_enabled;
    unsigned char m_padding[1];
    float m_maxLinImpulse;
    float m_maxAngImpulse;
    float m_maxAngle;
};

struct hkp3dAngConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp3dAngConstraintAtom);
    static const hkClass &staticClass();
    hkp3dAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkp3dAngConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_padding[14];
};

struct hkpDeformableLinConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDeformableLinConstraintAtom);
    static const hkClass &staticClass();
    hkpDeformableLinConstraintAtom(hkFinishLoadedObjectFlag);
    hkpDeformableLinConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    const hkSimdFloat32 getMaxDistance() const;
    const hkVector4f &getOffset() const { return m_offset; }
    const hkVector4f &getYieldStrengthDiag() const { return m_yieldStrengthDiag; }
    const hkVector4f &getYieldStrengthOffDiag() const { return m_yieldStrengthOffDiag; }
    const hkVector4f &getUltimateStrengthDiag() const { return m_ultimateStrengthDiag; }
    const hkVector4f &getUltimateStrengthOffDiag() const { return m_ultimateStrengthOffDiag; }
    void setMaxDistance(const hkSimdFloat32 &);
    void setOffset(const hkVector4f &);
    void setYieldStrength(const hkSymmetricMatrix3Impl<float> &);
    void setUltimateStrength(const hkSymmetricMatrix3Impl<float> &);
    static const hkInternalClassMember Members[];
    hkVector4f m_offset;
    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
};

struct hkpDeformableAngConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDeformableAngConstraintAtom);
    static const hkClass &staticClass();
    hkpDeformableAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkpDeformableAngConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    const hkSimdFloat32 getCosMaxAngle() const;
    const hkQuaternionf &getOffset() const { return m_offset; }
    const hkVector4f &getYieldStrengthDiag() const { return m_yieldStrengthDiag; }
    const hkVector4f &getYieldStrengthOffDiag() const { return m_yieldStrengthOffDiag; }
    const hkVector4f &getUltimateStrengthDiag() const { return m_ultimateStrengthDiag; }
    const hkVector4f &getUltimateStrengthOffDiag() const { return m_ultimateStrengthOffDiag; }
    void setCosMaxAngle(const hkSimdFloat32 &);
    void setOffset(const hkQuaternionf &);
    void setYieldStrength(const hkSymmetricMatrix3Impl<float> &);
    void setUltimateStrength(const hkSymmetricMatrix3Impl<float> &);
    static const hkInternalClassMember Members[];
    hkQuaternionf m_offset;
    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBallSocketConstraintAtom);
    static const hkClass &staticClass();
    hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag);
    hkpBallSocketConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    hkUFloat8 getVelocityStabilizationFactor() const;
    void setVelocityStabilizationFactor(const hkUFloat8);
    float getInertiaStabilizationFactor() const;
    void setInertiaStabilizationFactor(const float);
    void setBreachImpulse(float);
    const float &getBreachImpulse() const { return m_breachImpulse; }
    static const hkInternalClassMember Members[];
    hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char> m_solvingMethod;
    unsigned char m_bodiesToNotify;
protected:
    hkUFloat8 m_velocityStabilizationFactor;
public:
    hkBool m_enableLinearImpulseLimit;
    float m_breachImpulse;
protected:
    float m_inertiaStabilizationFactor;
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpStiffSpringConstraintAtom);
    static const hkClass &staticClass();
    hkpStiffSpringConstraintAtom(hkFinishLoadedObjectFlag);
    hkpStiffSpringConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    float m_length;
    float m_maxLength;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetLocalTransformsConstraintAtom);
    static const hkClass &staticClass();
    hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSetLocalTransformsConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetLocalTranslationsConstraintAtom);
    static const hkClass &staticClass();
    hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSetLocalTranslationsConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetLocalRotationsConstraintAtom);
    static const hkClass &staticClass();
    hkpSetLocalRotationsConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSetLocalRotationsConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    hkRotationf m_rotationA;
    hkRotationf m_rotationB;
};

struct hkpOverwritePivotConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpOverwritePivotConstraintAtom);
    static const hkClass &staticClass();
    hkpOverwritePivotConstraintAtom(hkFinishLoadedObjectFlag);
    hkpOverwritePivotConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    static const hkInternalClassMember Members[];
    unsigned char m_copyToPivotBFromPivotA;
    unsigned char m_padding[12];
};

struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinConstraintAtom);
    static const hkClass &staticClass();
    hkpLinConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_axisIndex;
    unsigned char m_padding[12];
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinSoftConstraintAtom);
    static const hkClass &staticClass();
    hkpLinSoftConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinSoftConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_axisIndex;
    float m_tau;
    float m_damping;
    unsigned char m_padding[4];
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinLimitConstraintAtom);
    static const hkClass &staticClass();
    hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinLimitConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_axisIndex;
    float m_min;
    float m_max;
    unsigned char m_padding[4];
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp2dAngConstraintAtom);
    static const hkClass &staticClass();
    hkp2dAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkp2dAngConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_freeRotationAxis;
    unsigned char m_padding[12];
};

struct hkpAngConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAngConstraintAtom);
    static const hkClass &staticClass();
    hkpAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
    unsigned char m_padding[12];
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAngLimitConstraintAtom);
    static const hkClass &staticClass();
    hkpAngLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngLimitConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_isEnabled;
    unsigned char m_limitAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpTwistLimitConstraintAtom);
    static const hkClass &staticClass();
    hkpTwistLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpTwistLimitConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_isEnabled;
    unsigned char m_twistAxis;
    unsigned char m_refAxis;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
    unsigned char m_padding[12];
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom {
    enum MeasurementMode {
        ZERO_WHEN_VECTORS_ALIGNED,
        ZERO_WHEN_VECTORS_PERPENDICULAR,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpConeLimitConstraintAtom);
    static const hkClass &staticClass();
    hkpConeLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpConeLimitConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_isEnabled;
    unsigned char m_twistAxisInA;
    unsigned char m_refAxisInB;
    hkEnum<MeasurementMode, unsigned char> m_angleMeasurementMode;
    unsigned char m_memOffsetToAngleOffset;
    float m_minAngle;
    float m_maxAngle;
    float m_angularLimitsTauFactor;
    unsigned char m_padding[12];
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAngFrictionConstraintAtom);
    static const hkClass &staticClass();
    hkpAngFrictionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngFrictionConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    float m_maxFrictionTorque;
    unsigned char m_padding[4];
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAngMotorConstraintAtom);
    static const hkClass &staticClass();
    hkpAngMotorConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngMotorConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetAngleOffset;
    short m_correspondingAngLimitSolverResultOffset;
    float m_targetAngle;
    hkpConstraintMotor *m_motor;
    unsigned char m_padding[12];
};

struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRagdollMotorConstraintAtom);
    static const hkClass &staticClass();
    hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag);
    hkpRagdollMotorConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    hkBool m_isEnabled;
    short m_initializedOffset;
    short m_previousTargetAnglesOffset;
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor *m_motors[3];
};

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinFrictionConstraintAtom);
    static const hkClass &staticClass();
    hkpLinFrictionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinFrictionConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    unsigned char m_isEnabled;
    unsigned char m_frictionAxis;
    float m_maxFrictionForce;
    unsigned char m_padding[8];
};

struct hkpWheelFrictionConstraintAtom : public hkpConstraintAtom {
    struct Axle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Axle);
        static const hkClass &staticClass();
        Axle(hkFinishLoadedObjectFlag);
        Axle();
        void init(int, float);
        void setInvInertia(float);
        void setImpulseScaling(float, float);
        static const hkInternalClassMember Members[];
        float m_spinVelocity;
        float m_sumVelocity;
        int m_numWheels;
        int m_wheelsSolved;
        int m_stepsSolved;
        float m_invInertia;
        float m_inertia;
        float m_impulseScaling;
        float m_impulseMax;
        hkBool m_isFixed;
        int m_numWheelsOnGround;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWheelFrictionConstraintAtom);
    static const hkClass &staticClass();
    hkpWheelFrictionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpWheelFrictionConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    float getSpinVelocity();
    void setSpinVelocity(float);
    void resetSolverData();
    static const hkInternalClassMember Members[];
    unsigned char m_isEnabled;
    unsigned char m_forwardAxis;
    unsigned char m_sideAxis;
    float m_maxFrictionForce;
    float m_torque;
    float m_radius;
    float m_frictionImpulse[2];
    float m_slipImpulse[2];
    Axle *m_axle;
};

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinMotorConstraintAtom);
    static const hkClass &staticClass();
    hkpLinMotorConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinMotorConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    hkBool m_isEnabled;
    unsigned char m_motorAxis;
    short m_initializedOffset;
    short m_previousTargetPositionOffset;
    float m_targetPosition;
    hkpConstraintMotor *m_motor;
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPulleyConstraintAtom);
    static const hkClass &staticClass();
    hkpPulleyConstraintAtom(hkFinishLoadedObjectFlag);
    hkpPulleyConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    hkVector4f m_fixedPivotAinWorld;
    hkVector4f m_fixedPivotBinWorld;
    float m_ropeLength;
    float m_leverageOnBodyB;
};

struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRackAndPinionConstraintAtom);
    static const hkClass &staticClass();
    hkpRackAndPinionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpRackAndPinionConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    float m_pinionRadiusOrScrewPitch;
    hkBool m_isScrew;
    signed char m_memOffsetToInitialAngleOffset;
    signed char m_memOffsetToPrevAngle;
    signed char m_memOffsetToRevolutionCounter;
    unsigned char m_padding[4];
};

struct hkpCogWheelConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCogWheelConstraintAtom);
    static const hkClass &staticClass();
    hkpCogWheelConstraintAtom(hkFinishLoadedObjectFlag);
    hkpCogWheelConstraintAtom();
    hkpConstraintAtom *next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[];
    float m_cogWheelRadiusA;
    float m_cogWheelRadiusB;
    hkBool m_isScrew;
    signed char m_memOffsetToInitialAngleOffset;
    signed char m_memOffsetToPrevAngle;
    signed char m_memOffsetToRevolutionCounter;
};
