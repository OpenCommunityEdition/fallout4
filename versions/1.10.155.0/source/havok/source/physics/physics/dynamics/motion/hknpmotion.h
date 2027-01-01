#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkClass;
class hkMatrix3f;
class hkSimdFloat32;
class hkTransformf;
class hknpMotion;
struct hkInternalClassMember;
struct hkMassProperties;
struct hkQTransform;
struct hknpSolverIdDiscriminant;
namespace hkTrait { template <int T> struct TraitBool; }

class hknpMotion {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hknpMotion();
    void operator=(const hknpMotion &);
    void reset();
    bool isValid() const;
    bool isStatic() const;
    unsigned int isDynamic() const;
    bool isActive() const;
    bool hasInfiniteMass() const;
    void setInverseMass(const hkSimdFloat32 &);
    void setInverseInertia(const hkVector4f &);
    void setInverseInertiaAndMass(const hkVector4f &);
    void setInfiniteInertiaAndMass();
    void setFromMassProperties(const hkMassProperties &, const hkTransformf &);
    void setCenterOfMassInWorld(const hkVector4f &);
    const hkVector4f & getCenterOfMassInWorld() const;
    void getWorldTransform(hkQTransform & transform) const;
    hkSimdFloat32 getInverseMass() const;
    hkSimdFloat32 getMass() const;
    void getInverseInertiaLocal(hkVector4f & invInertiaOut) const;
    void getInertiaLocal(hkVector4f &) const;
    void getInverseInertiaWorld(hkMatrix3f &) const;
    void getInertiaWorld(hkMatrix3f &) const;
    void setMassFactor(const hkSimdFloat32 &);
    hkSimdFloat32 getMassFactor() const;
    const hkVector4f & getLinearVelocity() const;
    const hkVector4f & getAngularVelocityLocal() const;
    void getAngularVelocity(hkVector4f &) const;
    void _getAngularVelocity(hkVector4f &) const;
    hkSimdFloat32 getProjectedPointVelocity(const hkVector4f &, const hkVector4f &) const;
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    void _getPointVelocity(const hkVector4f &, hkVector4f &) const;
    void _getPointVelocityUsingVelocity(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &) const;
    hkSimdFloat32 _calcProjectedInverseMass(const hkVector4f &, const hkVector4f &) const;
    void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    void _applyPointImpulse(const hkVector4f &, const hkVector4f &);
    void applyAngularImpulse(const hkVector4f &);
    void _applyAngularImpulse(const hkVector4f &);
    void applyLinearImpulse(const hkVector4f &);
    void _applyLinearImpulse(const hkVector4f &);
    void setLinearVelocity(const hkVector4f &);
    void setPointVelocity(const hkVector4f &, const hkVector4f &);
    void setAngularVelocity(const hkVector4f &);
    void _setAngularVelocity(const hkVector4f &);
    void setVelocities(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setPreviousStepVelocities(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void reintegrate(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void buildEffMassMatrixAt(const hkVector4f &, hkMatrix3f &) const;
    hkSimdFloat32 calcKineticEnergy() const;
    void reduceKineticEnergy(const hkSimdFloat32 &);
    void setSpaceSplitterWeight(unsigned char);
    void checkConsistency() const;
    static const hkInternalClassMember Members[0];
protected:
    hkVector4f m_centerOfMassAndMassFactor;  // 0x0
public:
    hkQuaternionf m_orientation;  // 0x10
    hkHalf m_inverseInertia[4];  // 0x20
    hknpBodyId m_firstAttachedBodyId;  // 0x28
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;  // 0x2c
    hkHalf m_linearVelocityCage[3];  // 0x30
    hkHalf m_integrationFactor;  // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;  // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;  // 0x3a
    hkHalf m_maxRotationToPreventTunneling;  // 0x3c
    unsigned char m_cellIndex;  // 0x3e
    unsigned char m_spaceSplitterWeight;  // 0x3f
    hkVector4f m_linearVelocity;  // 0x40
    hkVector4f m_angularVelocity;  // 0x50
    hkVector4f m_previousStepLinearVelocity;  // 0x60
    hkVector4f m_previousStepAngularVelocity;  // 0x70
};
