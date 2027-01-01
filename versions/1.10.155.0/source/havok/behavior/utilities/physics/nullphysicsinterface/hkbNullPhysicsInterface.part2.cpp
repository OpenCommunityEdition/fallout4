#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141f518c0
// hkbNullPhysicsInterface::createRagdollInterface   hkbnullphysicsinterface.cpp:20
namespace f4m_141f518d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createRagdollInterface();
};

int BGSActionData::hkbNullPhysicsInterface_createRagdollInterface() {
    return 0;
}
}   // namespace f4m_141f518d0

// @f4 0x141f518d0
// hkbNullPhysicsInterface::createCharacterController   hkbnullphysicsinterface.cpp:21
namespace f4m_141f518e0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createCharacterController();
};

int BGSActionData::hkbNullPhysicsInterface_createCharacterController() {
    return 0;
}
}   // namespace f4m_141f518e0

// @f4 0x141f518e0
// hkbNullPhysicsInterface::createRagdollController   hkbnullphysicsinterface.cpp:22
namespace f4m_141f518f0 {
// returns 0 (shared stub, caller unknown)
int hkbNullPhysicsInterface_createRagdollController() {
    return 0;
}
}   // namespace f4m_141f518f0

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

// @f4 0x141f51910
// hkbNullPhysicsInterface::getNearbyRigidBodies   hkbnullphysicsinterface.cpp:30
namespace f4m_141f51920 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_getNearbyRigidBodies() {
}
}   // namespace f4m_141f51920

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

// @f4 0x141f51950
// hkbNullPhysicsInterface::step   hkbnullphysicsinterface.cpp:44
namespace f4m_141f51960 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_step() {
}
}   // namespace f4m_141f51960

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

// @f4 0x141f51970
// hkbNullPhysicsInterface::setRigidBodyTransformImpl   hkbnullphysicsinterface.cpp:51
namespace f4m_141f51980 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyTransformImpl() {
}
}   // namespace f4m_141f51980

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

// @f4 0x141f519e0
// hkbNullPhysicsInterface::getRigidBodyLocalFrameImpl   hkbnullphysicsinterface.cpp:54
namespace f4m_141f519f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl();
};

int BGSActionData::hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl() {
    return 0;
}
}   // namespace f4m_141f519f0

// @f4 0x141f519f0
// hkbNullPhysicsInterface::setRigidBodyAngularVelocityImpl   hkbnullphysicsinterface.cpp:55
namespace f4m_141f51a00 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyAngularVelocityImpl() {
}
}   // namespace f4m_141f51a00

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

// @f4 0x141f51a10
// hkbNullPhysicsInterface::setRigidBodyLinearVelocityImpl   hkbnullphysicsinterface.cpp:57
namespace f4m_141f51a20 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyLinearVelocityImpl() {
}
}   // namespace f4m_141f51a20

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

// @f4 0x141f51a30
// hkbNullPhysicsInterface::getRigidBodyTypeImpl   hkbnullphysicsinterface.cpp:59
namespace f4m_141f51a40 {
int hkbNullPhysicsInterface_getRigidBodyTypeImpl()
{
    return -1;
}
}   // namespace f4m_141f51a40

// @f4 0x141f51a40
// hkbNullPhysicsInterface::setRigidBodyTypeImpl   hkbnullphysicsinterface.cpp:61
namespace f4m_141f51a50 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyTypeImpl() {
}
}   // namespace f4m_141f51a50

// @f4 0x141f51a50
// hkbNullPhysicsInterface::getRigidBodyCollisionFilterInfoImpl   hkbnullphysicsinterface.cpp:63
namespace f4m_141f51a60 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl();
};

int BGSActionData::hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl() {
    return 0;
}
}   // namespace f4m_141f51a60

// @f4 0x141f51a60
// hkbNullPhysicsInterface::setRigidBodyCollisionFilterInfoImpl   hkbnullphysicsinterface.cpp:64
namespace f4m_141f51a70 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyCollisionFilterInfoImpl() {
}
}   // namespace f4m_141f51a70

// @f4 0x141f51a70
// hkbNullPhysicsInterface::disableRigidBodyCollisionImpl   hkbnullphysicsinterface.cpp:65
namespace f4m_141f51a80 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_disableRigidBodyCollisionImpl() {
}
}   // namespace f4m_141f51a80

// @f4 0x141f51a80
// hkbNullPhysicsInterface::getRigidBodyPropertyImpl   hkbnullphysicsinterface.cpp:66
namespace f4m_141f51a90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkbNullPhysicsInterface_getRigidBodyPropertyImpl(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141f51a90

// @f4 0x141f51aa0
// hkbNullPhysicsInterface::setRigidBodyPropertyImpl   hkbnullphysicsinterface.cpp:67
namespace f4m_141f51ab0 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyPropertyImpl() {
}
}   // namespace f4m_141f51ab0

// @f4 0x141f51ab0
// hkbNullPhysicsInterface::createConstraintImpl   hkbnullphysicsinterface.cpp:68
namespace f4m_141f51ac0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createConstraintImpl();
};

int BGSActionData::hkbNullPhysicsInterface_createConstraintImpl() {
    return 0;
}
}   // namespace f4m_141f51ac0

// @f4 0x141f51ac0
// hkbNullPhysicsInterface::removeConstraintImpl   hkbnullphysicsinterface.cpp:69
namespace f4m_141f51ad0 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_removeConstraintImpl() {
}
}   // namespace f4m_141f51ad0

// @f4 0x141f51ad0
// hkbNullPhysicsInterface::lock   hkbnullphysicsinterface.cpp:75
namespace f4m_141f51ae0 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_lock() {
}
}   // namespace f4m_141f51ae0

// @f4 0x141f51ae0
// hkbNullPhysicsInterface::unlock   hkbnullphysicsinterface.cpp:76
namespace f4m_141f51af0 {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_unlock() {
}
}   // namespace f4m_141f51af0
