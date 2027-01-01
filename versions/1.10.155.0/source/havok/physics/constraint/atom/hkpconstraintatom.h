#pragma once
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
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
    hkpConstraintAtom(AtomType type) : m_type(type) {}
public:
    hkpConstraintAtom(hkFinishLoadedObjectFlag f) {}
    AtomType getType() const;
    int isModifierType() const;
    static const hkInternalClassMember Members[];
    hkEnum<AtomType, unsigned short> m_type;
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetupStabilizationAtom);
    static const hkClass &staticClass();
    hkpSetupStabilizationAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION), m_enabled(false), m_maxLinImpulse(3.40282e+38f),
        m_maxAngImpulse(3.40282e+38f), m_maxAngle(1.8446726e19f) {

    }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 0; }
    void setMaxAngle(const float);
    const float &getMaxAngle() const { return m_maxAngle; }
    void setMaximumLinearImpulse(float maxLinImpulse) { m_maxLinImpulse = maxLinImpulse; }
    const float &getMaximumLinearImpulse() const { return m_maxLinImpulse; }
    void setMaximumAngularImpulse(float maxAngImpulse) { m_maxAngImpulse = maxAngImpulse; }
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
    hkp3dAngConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkp3dAngConstraintAtom() : hkpConstraintAtom(TYPE_3D_ANG) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 3; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x30, 3, 3); }
    static const hkInternalClassMember Members[];
    unsigned char m_padding[14];
};

struct hkpDeformableLinConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDeformableLinConstraintAtom);
    static const hkClass &staticClass();
    hkpDeformableLinConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpDeformableLinConstraintAtom() : hkpConstraintAtom(TYPE_DEFORMABLE_3D_LIN) { m_offset.setZero(); }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 3; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x80, 3, 3); }
    const hkSimdFloat32 getMaxDistance() const { return m_offset.getW(); }
    const hkVector4f &getOffset() const { return m_offset; }
    const hkVector4f &getYieldStrengthDiag() const { return m_yieldStrengthDiag; }
    const hkVector4f &getYieldStrengthOffDiag() const { return m_yieldStrengthOffDiag; }
    const hkVector4f &getUltimateStrengthDiag() const { return m_ultimateStrengthDiag; }
    const hkVector4f &getUltimateStrengthOffDiag() const { return m_ultimateStrengthOffDiag; }
    void setMaxDistance(const hkSimdFloat32 &);
    void setOffset(const hkVector4f &offset) { m_offset.setXYZ_W(offset, m_offset); }
    void setYieldStrength(const hkSymmetricMatrix3Impl<float> &strength) {
        m_yieldStrengthDiag = strength.m_diag;
        m_yieldStrengthOffDiag = strength.m_offDiag;
    }
    void setUltimateStrength(const hkSymmetricMatrix3Impl<float> &strength) {
        m_ultimateStrengthDiag = strength.m_diag;
        m_ultimateStrengthOffDiag = strength.m_offDiag;
    }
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
    hkpDeformableAngConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpDeformableAngConstraintAtom() : hkpConstraintAtom(TYPE_DEFORMABLE_3D_ANG) { m_offset.setIdentity(); }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 3; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x80, 3, 3); }
    const hkSimdFloat32 getCosMaxAngle() const { return m_yieldStrengthDiag.getW(); }
    const hkQuaternionf &getOffset() const { return m_offset; }
    const hkVector4f &getYieldStrengthDiag() const { return m_yieldStrengthDiag; }
    const hkVector4f &getYieldStrengthOffDiag() const { return m_yieldStrengthOffDiag; }
    const hkVector4f &getUltimateStrengthDiag() const { return m_ultimateStrengthDiag; }
    const hkVector4f &getUltimateStrengthOffDiag() const { return m_ultimateStrengthOffDiag; }
    void setCosMaxAngle(const hkSimdFloat32 &cosMaxAngle) { m_yieldStrengthDiag.setW(cosMaxAngle); }
    void setOffset(const hkQuaternionf &offset) { m_offset = offset; }
    void setYieldStrength(const hkSymmetricMatrix3Impl<float> &strength) {
        const hkSimdFloat32 cosMaxAngle = getCosMaxAngle();
        m_yieldStrengthDiag = strength.m_diag;
        m_yieldStrengthOffDiag = strength.m_offDiag;
        setCosMaxAngle(cosMaxAngle);
    }
    void setUltimateStrength(const hkSymmetricMatrix3Impl<float> &strength) {
        m_ultimateStrengthDiag = strength.m_diag;
        m_ultimateStrengthOffDiag = strength.m_offDiag;
    }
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
    hkpBallSocketConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET), m_solvingMethod(METHOD_OLD), m_bodiesToNotify(0) {
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = 3.40282e+38f;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 3; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x90, 3, 3); }
    hkUFloat8 getVelocityStabilizationFactor() const;
    void setVelocityStabilizationFactor(const hkUFloat8);
    float getInertiaStabilizationFactor() const { return m_inertiaStabilizationFactor; }
    void setInertiaStabilizationFactor(const float inertiaStabilizationFactor) {
        m_inertiaStabilizationFactor = hkMath::clamp(inertiaStabilizationFactor, 0.0f, 1.0f);
    }
    void setBreachImpulse(float breachImpulse) { m_breachImpulse = breachImpulse; }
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
    hkpStiffSpringConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpStiffSpringConstraintAtom() : hkpConstraintAtom(TYPE_STIFF_SPRING) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x30, 1, 1); }
    static const hkInternalClassMember Members[];
    float m_length;
    float m_maxLength;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetLocalTransformsConstraintAtom);
    static const hkClass &staticClass();
    hkpSetLocalTransformsConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetLocalTranslationsConstraintAtom);
    static const hkClass &staticClass();
    hkpSetLocalTranslationsConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSLATIONS) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

struct hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSetLocalRotationsConstraintAtom);
    static const hkClass &staticClass();
    hkpSetLocalRotationsConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 0; }
    static const hkInternalClassMember Members[];
    hkRotationf m_rotationA;
    hkRotationf m_rotationB;
};

struct hkpOverwritePivotConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpOverwritePivotConstraintAtom);
    static const hkClass &staticClass();
    hkpOverwritePivotConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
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
    hkpLinConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x30, 1, 1); }
    static const hkInternalClassMember Members[];
    unsigned char m_axisIndex;
    unsigned char m_padding[12];
};

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinSoftConstraintAtom);
    static const hkClass &staticClass();
    hkpLinSoftConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpLinSoftConstraintAtom() : hkpConstraintAtom(TYPE_LIN_SOFT) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 1, 1); }
    static const hkInternalClassMember Members[];
    unsigned char m_axisIndex;
    float m_tau;
    float m_damping;
    unsigned char m_padding[4];
};

struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinLimitConstraintAtom);
    static const hkClass &staticClass();
    hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 1, 1); }
    static const hkInternalClassMember Members[];
    unsigned char m_axisIndex;
    float m_min;
    float m_max;
    unsigned char m_padding[4];
};

struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkp2dAngConstraintAtom);
    static const hkClass &staticClass();
    hkp2dAngConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 2; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 2, 2); }
    static const hkInternalClassMember Members[];
    unsigned char m_freeRotationAxis;
    unsigned char m_padding[12];
};

struct hkpAngConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAngConstraintAtom);
    static const hkClass &staticClass();
    hkpAngConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpAngConstraintAtom() : hkpConstraintAtom(TYPE_ANG) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 0; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const {
        infoInOut.add(m_numConstrainedAxes * 0x20, m_numConstrainedAxes, m_numConstrainedAxes);
    }
    static const hkInternalClassMember Members[];
    unsigned char m_firstConstrainedAxis;
    unsigned char m_numConstrainedAxes;
    unsigned char m_padding[12];
};

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAngLimitConstraintAtom);
    static const hkClass &staticClass();
    hkpAngLimitConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpAngLimitConstraintAtom() : hkpConstraintAtom(TYPE_ANG_LIMIT), m_isEnabled(true) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x30, 1, 1); }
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
    hkpTwistLimitConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpTwistLimitConstraintAtom() : hkpConstraintAtom(TYPE_TWIST_LIMIT), m_isEnabled(true) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x30, 1, 1); }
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
    hkpConeLimitConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpConeLimitConstraintAtom() : hkpConstraintAtom(TYPE_CONE_LIMIT), m_isEnabled(true), m_memOffsetToAngleOffset(0) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x30, 1, 1); }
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
    hkpAngFrictionConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpAngFrictionConstraintAtom() : hkpConstraintAtom(TYPE_ANG_FRICTION), m_isEnabled(true), m_numFrictionAxes(1) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 0; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const {
        infoInOut.add(m_numFrictionAxes * 0x30, m_numFrictionAxes * 2, m_numFrictionAxes * 2);
    }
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
    hkpAngMotorConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpAngMotorConstraintAtom() : hkpConstraintAtom(TYPE_ANG_MOTOR), m_isEnabled(true), m_initializedOffset(-1),
        m_previousTargetAngleOffset(-1), m_correspondingAngLimitSolverResultOffset(-1) {

    }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 2; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 2, 2); }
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
    hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpRagdollMotorConstraintAtom() : hkpConstraintAtom(TYPE_RAGDOLL_MOTOR), m_isEnabled(true), m_initializedOffset(-1),
        m_previousTargetAnglesOffset(-1) {

    }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 6; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0xc0, 6, 6); }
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
    hkpLinFrictionConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpLinFrictionConstraintAtom() : hkpConstraintAtom(TYPE_LIN_FRICTION), m_isEnabled(true) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 2; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 2, 2); }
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
        Axle(hkFinishLoadedObjectFlag f) {}
        Axle();
        void init(int, float);
        void setInvInertia(float invInertia) {
            m_invInertia = invInertia;
            m_inertia = invInertia != 0.0f ? 1.0f / invInertia : 0.0f;
        }
        void setImpulseScaling(float impulseScaling, float impulseMax) {
            m_impulseScaling = impulseScaling;
            m_impulseMax = impulseMax;
        }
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
    hkpWheelFrictionConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {
        if (f.m_finishing) {
            resetSolverData();
        }
    }
    hkpWheelFrictionConstraintAtom();
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const;
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x70, 0, 2); }
    float getSpinVelocity() { return m_axle->m_spinVelocity; }
    void setSpinVelocity(float spinVelocity) { m_axle->m_spinVelocity = spinVelocity; }
    void resetSolverData() {
        m_frictionImpulse[0] = 0.0f;
        m_frictionImpulse[1] = 0.0f;
        m_slipImpulse[0] = 0.0f;
        m_slipImpulse[1] = 0.0f;
    }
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
    hkpLinMotorConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpLinMotorConstraintAtom() : hkpConstraintAtom(TYPE_LIN_MOTOR), m_isEnabled(true), m_initializedOffset(-1),
        m_previousTargetPositionOffset(-1) {

    }
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 2; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x50, 2, 2); }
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
    hkpPulleyConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpPulleyConstraintAtom() : hkpConstraintAtom(TYPE_PULLEY) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 1, 1); }
    static const hkInternalClassMember Members[];
    hkVector4f m_fixedPivotAinWorld;
    hkVector4f m_fixedPivotBinWorld;
    float m_ropeLength;
    float m_leverageOnBodyB;
};

struct hkpRackAndPinionConstraintAtom : public hkpConstraintAtom {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRackAndPinionConstraintAtom);
    static const hkClass &staticClass();
    hkpRackAndPinionConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpRackAndPinionConstraintAtom() : hkpConstraintAtom(TYPE_RACK_AND_PINION) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 1, 1); }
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
    hkpCogWheelConstraintAtom(hkFinishLoadedObjectFlag f) : hkpConstraintAtom(f) {}
    hkpCogWheelConstraintAtom() : hkpConstraintAtom(TYPE_COG_WHEEL) {}
    hkpConstraintAtom *next() const { return const_cast<hkpConstraintAtom *>(reinterpret_cast<const hkpConstraintAtom *>(this + 1)); }
    int numSolverResults() const { return 1; }
    void addToConstraintInfo(hkpConstraintInfo &infoInOut) const { infoInOut.add(0x40, 1, 1); }
    static const hkInternalClassMember Members[];
    float m_cogWheelRadiusA;
    float m_cogWheelRadiusB;
    hkBool m_isScrew;
    signed char m_memOffsetToInitialAngleOffset;
    signed char m_memOffsetToPrevAngle;
    signed char m_memOffsetToRevolutionCounter;
};
