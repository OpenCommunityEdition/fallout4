#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    hkpConstraintAtom();
protected:
    hkpConstraintAtom(hkpConstraintAtom::AtomType);
public:
    hkpConstraintAtom(hkFinishLoadedObjectFlag);
    hkpConstraintAtom::AtomType getType() const;
    int isModifierType() const;
    static const hkInternalClassMember Members[0];
    hkEnum<hkpConstraintAtom::AtomType, unsigned short> m_type;  // 0x0
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpSetupStabilizationAtom(hkFinishLoadedObjectFlag);
    hkpSetupStabilizationAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void setMaxAngle(const float);
    const float & getMaxAngle() const;
    void setMaximumLinearImpulse(float);
    const float & getMaximumLinearImpulse() const;
    void setMaximumAngularImpulse(float);
    const float & getMaximumAngularImpulse() const;
    static const hkInternalClassMember Members[0];
    hkBool m_enabled;  // 0x2
    unsigned char m_padding[1];  // 0x3
    float m_maxLinImpulse;  // 0x4
    float m_maxAngImpulse;  // 0x8
    float m_maxAngle;  // 0xc
};

struct hkp3dAngConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkp3dAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkp3dAngConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_padding[14];  // 0x2
};

struct hkpDeformableLinConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpDeformableLinConstraintAtom(hkFinishLoadedObjectFlag);
    hkpDeformableLinConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    const hkSimdFloat32 getMaxDistance() const;
    const hkVector4f & getOffset() const;
    const hkVector4f & getYieldStrengthDiag() const;
    const hkVector4f & getYieldStrengthOffDiag() const;
    const hkVector4f & getUltimateStrengthDiag() const;
    const hkVector4f & getUltimateStrengthOffDiag() const;
    void setMaxDistance(const hkSimdFloat32 &);
    void setOffset(const hkVector4f &);
    void setYieldStrength(const hkSymmetricMatrix3Impl<float> &);
    void setUltimateStrength(const hkSymmetricMatrix3Impl<float> &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_offset;  // 0x10
    hkVector4f m_yieldStrengthDiag;  // 0x20
    hkVector4f m_yieldStrengthOffDiag;  // 0x30
    hkVector4f m_ultimateStrengthDiag;  // 0x40
    hkVector4f m_ultimateStrengthOffDiag;  // 0x50
};

struct hkpDeformableAngConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpDeformableAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkpDeformableAngConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    const hkSimdFloat32 getCosMaxAngle() const;
    const hkQuaternionf & getOffset() const;
    const hkVector4f & getYieldStrengthDiag() const;
    const hkVector4f & getYieldStrengthOffDiag() const;
    const hkVector4f & getUltimateStrengthDiag() const;
    const hkVector4f & getUltimateStrengthOffDiag() const;
    void setCosMaxAngle(const hkSimdFloat32 &);
    void setOffset(const hkQuaternionf &);
    void setYieldStrength(const hkSymmetricMatrix3Impl<float> &);
    void setUltimateStrength(const hkSymmetricMatrix3Impl<float> &);
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_offset;  // 0x10
    hkVector4f m_yieldStrengthDiag;  // 0x20
    hkVector4f m_yieldStrengthOffDiag;  // 0x30
    hkVector4f m_ultimateStrengthDiag;  // 0x40
    hkVector4f m_ultimateStrengthOffDiag;  // 0x50
};

struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag);
    hkpBallSocketConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    hkUFloat8 getVelocityStabilizationFactor() const;
    void setVelocityStabilizationFactor(const hkUFloat8);
    float getInertiaStabilizationFactor() const;
    void setInertiaStabilizationFactor(const float);
    void setBreachImpulse(float);
    const float & getBreachImpulse() const;
    static const hkInternalClassMember Members[0];
    hkEnum<hkpConstraintAtom::SolvingMethod, unsigned char> m_solvingMethod;  // 0x2
    unsigned char m_bodiesToNotify;  // 0x3
protected:
    hkUFloat8 m_velocityStabilizationFactor;  // 0x4
public:
    hkBool m_enableLinearImpulseLimit;  // 0x5
    float m_breachImpulse;  // 0x8
protected:
    float m_inertiaStabilizationFactor;  // 0xc
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpStiffSpringConstraintAtom(hkFinishLoadedObjectFlag);
    hkpStiffSpringConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    float m_length;  // 0x4
    float m_maxLength;  // 0x8
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSetLocalTransformsConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    static const hkInternalClassMember Members[0];
    hkTransformf m_transformA;  // 0x10
    hkTransformf m_transformB;  // 0x50
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSetLocalTranslationsConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    static const hkInternalClassMember Members[0];
    hkVector4f m_translationA;  // 0x10
    hkVector4f m_translationB;  // 0x20
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpSetLocalRotationsConstraintAtom(hkFinishLoadedObjectFlag);
    hkpSetLocalRotationsConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    static const hkInternalClassMember Members[0];
    hkRotationf m_rotationA;  // 0x10
    hkRotationf m_rotationB;  // 0x40
};

struct hkpOverwritePivotConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpOverwritePivotConstraintAtom(hkFinishLoadedObjectFlag);
    hkpOverwritePivotConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    static const hkInternalClassMember Members[0];
    unsigned char m_copyToPivotBFromPivotA;  // 0x2
    unsigned char m_padding[12];  // 0x3
};

struct hkpLinConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_axisIndex;  // 0x2
    unsigned char m_padding[12];  // 0x3
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinSoftConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinSoftConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_axisIndex;  // 0x2
    float m_tau;  // 0x4
    float m_damping;  // 0x8
    unsigned char m_padding[4];  // 0xc
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinLimitConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_axisIndex;  // 0x2
    float m_min;  // 0x4
    float m_max;  // 0x8
    unsigned char m_padding[4];  // 0xc
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkp2dAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkp2dAngConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_freeRotationAxis;  // 0x2
    unsigned char m_padding[12];  // 0x3
};

struct hkpAngConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpAngConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_firstConstrainedAxis;  // 0x2
    unsigned char m_numConstrainedAxes;  // 0x3
    unsigned char m_padding[12];  // 0x4
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpAngLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngLimitConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_isEnabled;  // 0x2
    unsigned char m_limitAxis;  // 0x3
    float m_minAngle;  // 0x4
    float m_maxAngle;  // 0x8
    float m_angularLimitsTauFactor;  // 0xc
};

struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpTwistLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpTwistLimitConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_isEnabled;  // 0x2
    unsigned char m_twistAxis;  // 0x3
    unsigned char m_refAxis;  // 0x4
    float m_minAngle;  // 0x8
    float m_maxAngle;  // 0xc
    float m_angularLimitsTauFactor;  // 0x10
    unsigned char m_padding[12];  // 0x14
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom {
    enum MeasurementMode {
        ZERO_WHEN_VECTORS_ALIGNED,
        ZERO_WHEN_VECTORS_PERPENDICULAR,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpConeLimitConstraintAtom(hkFinishLoadedObjectFlag);
    hkpConeLimitConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_isEnabled;  // 0x2
    unsigned char m_twistAxisInA;  // 0x3
    unsigned char m_refAxisInB;  // 0x4
    hkEnum<hkpConeLimitConstraintAtom::MeasurementMode, unsigned char> m_angleMeasurementMode;  // 0x5
    unsigned char m_memOffsetToAngleOffset;  // 0x6
    float m_minAngle;  // 0x8
    float m_maxAngle;  // 0xc
    float m_angularLimitsTauFactor;  // 0x10
    unsigned char m_padding[12];  // 0x14
};

struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpAngFrictionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngFrictionConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_isEnabled;  // 0x2
    unsigned char m_firstFrictionAxis;  // 0x3
    unsigned char m_numFrictionAxes;  // 0x4
    float m_maxFrictionTorque;  // 0x8
    unsigned char m_padding[4];  // 0xc
};

struct hkpAngMotorConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpAngMotorConstraintAtom(hkFinishLoadedObjectFlag);
    hkpAngMotorConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    hkBool m_isEnabled;  // 0x2
    unsigned char m_motorAxis;  // 0x3
    short m_initializedOffset;  // 0x4
    short m_previousTargetAngleOffset;  // 0x6
    short m_correspondingAngLimitSolverResultOffset;  // 0x8
    float m_targetAngle;  // 0xc
    hkpConstraintMotor * m_motor;  // 0x10
    unsigned char m_padding[12];  // 0x18
};

struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag);
    hkpRagdollMotorConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    hkBool m_isEnabled;  // 0x2
    short m_initializedOffset;  // 0x4
    short m_previousTargetAnglesOffset;  // 0x6
    hkMatrix3f m_target_bRca;  // 0x10
    hkpConstraintMotor * m_motors[3];  // 0x40
};

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinFrictionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinFrictionConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    unsigned char m_isEnabled;  // 0x2
    unsigned char m_frictionAxis;  // 0x3
    float m_maxFrictionForce;  // 0x4
    unsigned char m_padding[8];  // 0x8
};

struct hkpWheelFrictionConstraintAtom : public hkpConstraintAtom {
    struct Axle {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Axle(hkFinishLoadedObjectFlag);
        Axle();
        void init(int, float);
        void setInvInertia(float);
        void setImpulseScaling(float, float);
        static const hkInternalClassMember Members[0];
        float m_spinVelocity;  // 0x0
        float m_sumVelocity;  // 0x4
        int m_numWheels;  // 0x8
        int m_wheelsSolved;  // 0xc
        int m_stepsSolved;  // 0x10
        float m_invInertia;  // 0x14
        float m_inertia;  // 0x18
        float m_impulseScaling;  // 0x1c
        float m_impulseMax;  // 0x20
        hkBool m_isFixed;  // 0x24
        int m_numWheelsOnGround;  // 0x28
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpWheelFrictionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpWheelFrictionConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    float getSpinVelocity();
    void setSpinVelocity(float);
    void resetSolverData();
    static const hkInternalClassMember Members[0];
    unsigned char m_isEnabled;  // 0x2
    unsigned char m_forwardAxis;  // 0x3
    unsigned char m_sideAxis;  // 0x4
    float m_maxFrictionForce;  // 0x8
    float m_torque;  // 0xc
    float m_radius;  // 0x10
    float m_frictionImpulse[2];  // 0x14
    float m_slipImpulse[2];  // 0x1c
    hkpWheelFrictionConstraintAtom::Axle * m_axle;  // 0x28
};

struct hkpLinMotorConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpLinMotorConstraintAtom(hkFinishLoadedObjectFlag);
    hkpLinMotorConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    hkBool m_isEnabled;  // 0x2
    unsigned char m_motorAxis;  // 0x3
    short m_initializedOffset;  // 0x4
    short m_previousTargetPositionOffset;  // 0x6
    float m_targetPosition;  // 0x8
    hkpConstraintMotor * m_motor;  // 0x10
};

struct hkpPulleyConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpPulleyConstraintAtom(hkFinishLoadedObjectFlag);
    hkpPulleyConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    hkVector4f m_fixedPivotAinWorld;  // 0x10
    hkVector4f m_fixedPivotBinWorld;  // 0x20
    float m_ropeLength;  // 0x30
    float m_leverageOnBodyB;  // 0x34
};

struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpRackAndPinionConstraintAtom(hkFinishLoadedObjectFlag);
    hkpRackAndPinionConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    float m_pinionRadiusOrScrewPitch;  // 0x4
    hkBool m_isScrew;  // 0x8
    signed char m_memOffsetToInitialAngleOffset;  // 0x9
    signed char m_memOffsetToPrevAngle;  // 0xa
    signed char m_memOffsetToRevolutionCounter;  // 0xb
    unsigned char m_padding[4];  // 0xc
};

struct hkpCogWheelConstraintAtom : public hkpConstraintAtom {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkpCogWheelConstraintAtom(hkFinishLoadedObjectFlag);
    hkpCogWheelConstraintAtom();
    hkpConstraintAtom * next() const;
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &) const;
    static const hkInternalClassMember Members[0];
    float m_cogWheelRadiusA;  // 0x4
    float m_cogWheelRadiusB;  // 0x8
    hkBool m_isScrew;  // 0xc
    signed char m_memOffsetToInitialAngleOffset;  // 0xd
    signed char m_memOffsetToPrevAngle;  // 0xe
    signed char m_memOffsetToRevolutionCounter;  // 0xf
};
