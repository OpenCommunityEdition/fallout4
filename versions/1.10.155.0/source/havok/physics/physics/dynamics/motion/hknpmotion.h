#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkClass;
class hkMatrix3f;
class hkSimdFloat32;
class hkTransformf;
class hknpMotion;
struct hkInternalClassMember;
struct hkMassProperties;
struct hkQTransform;
struct hknpSolverIdDiscriminant;
namespace hkTrait { template <bool B> struct TraitBool; }

class hknpMotion {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMotion);
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hknpMotion();
    void operator=(const hknpMotion &other);
    void reset();
    bool isValid() const { return m_spaceSplitterWeight != 0; }
    bool isStatic() const;
    unsigned int isDynamic() const;
    bool isActive() const;
    bool hasInfiniteMass() const;
    void setInverseMass(const hkSimdFloat32 &invMass);
    void setInverseInertia(const hkVector4f &invInertia);
    void setInverseInertiaAndMass(const hkVector4f &);
    void setInfiniteInertiaAndMass();
    void setFromMassProperties(const hkMassProperties &, const hkTransformf &);
    void setCenterOfMassInWorld(const hkVector4f &centerOfMass);
    const hkVector4f &getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    void getWorldTransform(hkQTransform &transform) const;
    hkSimdFloat32 getInverseMass() const;
    hkSimdFloat32 getMass() const;
    void getInverseInertiaLocal(hkVector4f &invInertiaOut) const;
    void getInertiaLocal(hkVector4f &inertiaOut) const;
    void getInverseInertiaWorld(hkMatrix3f &) const;
    void getInertiaWorld(hkMatrix3f &) const;
    void setMassFactor(const hkSimdFloat32 &factor);
    hkSimdFloat32 getMassFactor() const;
    const hkVector4f &getLinearVelocity() const { return m_linearVelocity; }
    const hkVector4f &getAngularVelocityLocal() const { return m_angularVelocity; }
    void getAngularVelocity(hkVector4f &) const;
    void _getAngularVelocity(hkVector4f &angularVelocity) const;
    hkSimdFloat32 getProjectedPointVelocity(const hkVector4f &, const hkVector4f &) const;
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    void _getPointVelocity(const hkVector4f &position, hkVector4f &velocity) const;
    void _getPointVelocityUsingVelocity(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &) const;
    hkSimdFloat32 _calcProjectedInverseMass(const hkVector4f &, const hkVector4f &) const;
    void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    void _applyPointImpulse(const hkVector4f &impulse, const hkVector4f &position);
    void applyAngularImpulse(const hkVector4f &);
    void _applyAngularImpulse(const hkVector4f &impulse);
    void applyLinearImpulse(const hkVector4f &);
    void _applyLinearImpulse(const hkVector4f &impulse);
    void setLinearVelocity(const hkVector4f &velocity);
    void setPointVelocity(const hkVector4f &, const hkVector4f &);
    void setAngularVelocity(const hkVector4f &);
    void _setAngularVelocity(const hkVector4f &velocity);
    void setVelocities(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setPreviousStepVelocities(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void reintegrate(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void buildEffMassMatrixAt(const hkVector4f &, hkMatrix3f &) const;
    hkSimdFloat32 calcKineticEnergy() const;
    void reduceKineticEnergy(const hkSimdFloat32 &);
    void setSpaceSplitterWeight(unsigned char);
    void checkConsistency() const;
    static const hkInternalClassMember Members[];
protected:
    hkVector4f m_centerOfMassAndMassFactor;
public:
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

#include "havok/physics/physics/dynamics/motion/hknpmotion.inl"
