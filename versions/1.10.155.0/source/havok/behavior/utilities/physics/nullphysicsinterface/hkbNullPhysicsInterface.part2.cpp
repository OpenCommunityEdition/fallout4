#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141f518f0
// hkbNullPhysicsInterface::castRay   hkbnullphysicsinterface.cpp:28
namespace f4m_141f51900 {
unsigned char* hkbNullPhysicsInterface_castRay(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51900

// @f4 0x141f51900
// hkbNullPhysicsInterface::castRay   hkbnullphysicsinterface.cpp:29
namespace f4m_141f51910 {
unsigned char* hkbNullPhysicsInterface_castRay_2(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51910

// @f4 0x141f51920
// hkbNullPhysicsInterface::isRigidBodyInWorld   hkbnullphysicsinterface.cpp:36
namespace f4m_141f51930 {
unsigned char* hkbNullPhysicsInterface_isRigidBodyInWorld(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51930

// @f4 0x141f51930
// hkbNullPhysicsInterface::isCollisionEnabled   hkbnullphysicsinterface.cpp:42
namespace f4m_141f51940 {
unsigned char* hkbNullPhysicsInterface_isCollisionEnabled(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_141f51940

// @f4 0x141f51940
// hkbNullPhysicsInterface::getGravity   hkbnullphysicsinterface.cpp:43
namespace f4m_141f51950 {
class hkVector4f { public: __m128 quad; };
class hkbNullPhysicsInterface { public: virtual void getGravity(hkVector4f& gravityOut) const; };
// src: PC_PDB_2019 0x141f51950
void hkbNullPhysicsInterface::getGravity(hkVector4f& gravityOut) const { gravityOut.quad = _mm_setzero_ps(); }
}   // namespace f4m_141f51950

// @f4 0x141f51960
// hkbNullPhysicsInterface::getRigidBodyCenterOfMassImpl   hkbnullphysicsinterface.cpp:50
namespace f4m_141f51970 {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& comOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& comOut) const;
};

// The null physics interface has no bodies: every center of mass is the origin.
// src: PC_PDB_2019 0x141f51970
void hkbNullPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f& comOut) const
{
    comOut.m_quad = _mm_setzero_ps();
}
}   // namespace f4m_141f51970

// @f4 0x141f51980
// hkbNullPhysicsInterface::getRigidBodyTransformImpl   hkbnullphysicsinterface.cpp:52
namespace f4m_141f51990 {
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

void hkbNullPhysicsInterface_getRigidBodyTransformImpl(void* unused, void* unused2, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = DAT_143828650;
    out[2] = DAT_143828480;
}
}   // namespace f4m_141f51990

// @f4 0x141f519b0
// hkbNullPhysicsInterface::getRigidBodyFutureTransformImpl   hkbnullphysicsinterface.cpp:53
namespace f4m_141f519c0 {
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

void hkbNullPhysicsInterface_getRigidBodyFutureTransformImpl(void* unused1, void* unused2, void* unused3, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = DAT_143828650;
    out[2] = DAT_143828480;
}
}   // namespace f4m_141f519c0

// @f4 0x141f51a00
// hkbNullPhysicsInterface::getRigidBodyAngularVelocityImpl   hkbnullphysicsinterface.cpp:56
namespace f4m_141f51a10 {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const;
};

// The null physics interface has no bodies: every linear velocity is zero.
// src: PC_PDB_2019 0x141f51a10
void hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.m_quad = _mm_setzero_ps();
}
}   // namespace f4m_141f51a10

// @f4 0x141f51a20
// hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl   hkbnullphysicsinterface.cpp:58
namespace f4m_141f51a30 {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void hkbNullPhysicsInterface_getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& vectorOut) const;
};

// Another zero-vector getter of the null physics interface. The 2019 symbols give this address the same name and
// declaration as 0x141f51a10 (getRigidBodyLinearVelocityImpl), so it keeps its address name here.
void hkbNullPhysicsInterface::hkbNullPhysicsInterface_getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& vectorOut) const
{
    vectorOut.m_quad = _mm_setzero_ps();
}
}   // namespace f4m_141f51a30
