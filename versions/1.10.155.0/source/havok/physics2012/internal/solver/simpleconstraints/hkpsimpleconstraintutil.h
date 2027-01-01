#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkSimdFloat32;
class hkTransformf;
struct hkpBodyVelocity;

struct hkpSimpleConstraintInfo {
    struct BodyInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyInfo);
        float getMass() const;
        float getEnergy(const hkpBodyVelocity &) const;
        hkRotationf m_jacT;
        hkMatrix3f m_invIjac;
        hkVector4f m_invMasses;
        float m_mass;
        const hkTransformf *m_transform;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleConstraintInfo);
    float getMass00() const;
    float &getMass00();
    hkSimdFloat32 getMass00Sr() const;
    float getInvDetM12() const;
    float &getInvDetM12();
    hkSimdFloat32 getInvDetM12Sr() const;
    BodyInfo m_bodyInfo[2];
    hkRotationf m_base;
    hkMatrix3f m_invMassMatrix;
    hkMatrix3f m_massMatrix;
};

struct hkpSimpleConstraintInfoInitInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleConstraintInfoInitInput);
    hkVector4f m_massRelPos;
    hkMatrix3f m_invInertia;
    hkVector4f m_invMasses;
    const hkTransformf *m_transform;
};

struct hkpSimpleConstraintUtilCollideParams {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleConstraintUtilCollideParams);
    float m_friction;
    float m_restitution;
    float m_maxImpulse;
    float m_externalSeperatingVelocity;
    float m_extraSeparatingVelocity;
    float m_extraSlope;
    hkBool m_contactImpulseLimitBreached;
};

struct hkpBodyVelocity {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBodyVelocity);
    hkVector4f m_linear;
    hkVector4f m_angular;
};
