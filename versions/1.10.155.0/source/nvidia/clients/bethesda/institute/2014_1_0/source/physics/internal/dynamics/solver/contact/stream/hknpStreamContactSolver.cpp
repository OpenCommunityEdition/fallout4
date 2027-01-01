#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x1416b2a10
// hknpStreamContactJacobianUtil::getJacModHdr   hknpstreamcontactjacobianutil.h:313
namespace f4m_1416b2a20 {
extern int DAT_142dc0c58[];

void *hknpStreamContactJacobianUtil_getJacModHdr(void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint8_t third = bytes[3];
  uint8_t second = bytes[2];
  int offset = DAT_142dc0c58[third] + ((second + 2) << 5);
  return static_cast<char *>(object) + offset;
}
}   // namespace f4m_1416b2a20

// @f4 0x1416b2a40
// hknpStreamContactJacobianUtil::getJacModSurfaceVel   hknpstreamcontactjacobianutil.h:346
namespace f4m_1416b2a50 {
// Stand-in (Q5 flagged until include/ has the class).
struct Cls1416b2a50 {
    uint32_t f00;       // +0x00
    uint8_t f04;        // +0x04

    Cls1416b2a50* hknpStreamContactJacobianUtil_getJacModSurfaceVel();
};

Cls1416b2a50* Cls1416b2a50::hknpStreamContactJacobianUtil_getJacModSurfaceVel()
{
    return (Cls1416b2a50*)((char*)this + (f04 ? 0x10 : 0));
}
}   // namespace f4m_1416b2a50

// @f4 0x1416b2a60
// hknpStreamContactJacobianUtil::getJacModInertiaFactor   hknpstreamcontactjacobianutil.h:335
namespace f4m_1416b2a70 {
// Reasoned: the address of a part chosen by two flags in the byte at 0x04 (16 bytes each).
struct FUN_1416b2a70_Object
{
    void* hknpStreamContactJacobianUtil_getJacModInertiaFactor();

    uint32_t unk00;
    uint8_t  flags; // 0x04
};

void* FUN_1416b2a70_Object::hknpStreamContactJacobianUtil_getJacModInertiaFactor()
{
    uint8_t f = flags;
    int32_t offset = (f ? 0x10 : 0) + (int32_t)(((uint64_t)f << 3) & 0x10);
    return (char*)this + offset;
}
}   // namespace f4m_1416b2a70

// @f4 0x1416b2a90
// hknpStreamContactJacobianUtil::getJacModMfoldData   hknpstreamcontactjacobianutil.h:324
namespace f4m_1416b2aa0 {
namespace hknpStreamContactSolverTypes {
struct __declspec(align(16)) JacModHdr {
    hkUint32 m_enabledModifiers;
    unsigned char m_modifierFlags;
};
static_assert(sizeof(JacModHdr) == 16, "Jacobian modifier header stride");

struct JacModMfoldData;
}

class hknpStreamContactJacobianUtil {
public:
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* header);
};

// src: PC_PDB_2019 0x1416b2aa0
hknpStreamContactSolverTypes::JacModMfoldData* hknpStreamContactJacobianUtil::getJacModMfoldData(
    const hknpStreamContactSolverTypes::JacModHdr* header)
{
    const unsigned char flags = header->m_modifierFlags;
    const hk_size_t blockSize = sizeof(hknpStreamContactSolverTypes::JacModHdr);
    const int headerBytes = flags ? static_cast<int>(blockSize) : 0;
    const int surfaceVelocityBytes = static_cast<int>(hkUlong(flags) << 3) & static_cast<int>(blockSize);
    const int otherModifierBytes = static_cast<int>(hkUlong(flags) << 4) & static_cast<int>(blockSize);
    const int offset = surfaceVelocityBytes + otherModifierBytes + headerBytes;
    return reinterpret_cast<hknpStreamContactSolverTypes::JacModMfoldData*>(
        reinterpret_cast<unsigned char*>(const_cast<hknpStreamContactSolverTypes::JacModHdr*>(header)) + offset);
}
}   // namespace f4m_1416b2aa0

// @f4 0x1416b2ad0
// hknpStreamContactJacobianUtil::getProjVelDiff   hknpstreamcontactsolver.cpp:2947
namespace f4m_1416b2ae0 {
struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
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

struct hknpStreamContactJacobian {
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector3 m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil {
    // src: PC_PDB_2019 0x1416b2ae0
    static void getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv);
};

// src: PC_PDB_2019 0x1416b2ae0
void hknpStreamContactJacobianUtil::getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv)
{
    const hkVector4f* __restrict ja;
    ja = (const hkVector4f*)((const char*)jh + 0x40);
    for (int i = 0; numPoints > i; ++i) {
        hkVector4f v=(&motionA.m_linearVelocity)[0];
        hkVector4f d=ja[1];
        hkVector4f a=(&motionA.m_angularVelocity)[0];
        v.sub((&motionB.m_linearVelocity)[0]);
        d.mul((&motionB.m_angularVelocity)[0]);
        a.mul(ja[0]);
        v.mul(jh->m_normal);
        d.add(a);
        d.add(v);
        dv[i]=d.horizontalAdd<3>();
        ja += 2;
    }
}
}   // namespace f4m_1416b2ae0

// @f4 0x1416b2b40
// hknpStreamContactJacobianUtil::getPointEffMass   hknpstreamcontactjacobianutil.h:373
namespace f4m_1416b2b50 {
// src: reasoned; the address of the +0xc part of 32-byte record i + 2. Name unknown.
void* hknpStreamContactJacobianUtil_getPointEffMass(char* object, int index)
{
    return object + 0xc + ((index + 2) << 5);
}
}   // namespace f4m_1416b2b50

// @f4 0x1416b2b60
// hknpStreamContactJacobianUtil::getPointEffMassStride   hknpstreamcontactjacobianutil.h:383
namespace f4m_1416b2b70 {
// src: reasoned - constant getter
int hknpStreamContactJacobianUtil_getPointEffMassStride()
{
    return 0x20;
}
}   // namespace f4m_1416b2b70

// @f4 0x1416b2b70
// hknpStreamContactJacobianUtil::getPointRhs   hknpstreamcontactjacobianutil.h:390
namespace f4m_1416b2b80 {
// src: reasoned; the address of the +0x1c part of 32-byte record i + 2. Name unknown.
void* hknpStreamContactJacobianUtil_getPointRhs(char* object, int index)
{
    return object + 0x1c + ((index + 2) << 5);
}
}   // namespace f4m_1416b2b80

// @f4 0x1416b2b90
// hknpStreamContactJacobianUtil::scaleFriction   hknpstreamcontactjacobianutil.h:400
namespace f4m_1416b2ba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2];
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
};

struct Object2
{
    uint8_t pad0[0xc];
    float mc; // +0xc
    uint8_t pad10[0xc];
    float m1c; // +0x1c
    uint8_t pad20[0x1c];
    float m3c; // +0x3c
    uint8_t pad40[0xc];
    float m4c; // +0x4c
    uint8_t pad50[0x1c];
    float m6c; // +0x6c
    uint8_t pad70[0xc];
    float m7c; // +0x7c
};


void hknpStreamContactJacobianUtil_scaleFriction(Object* apArg1, float apArg2, float apArg3)
{
    if (3 <= apArg1->m3)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1 + ((__int64)((apArg1->m2 + 2) << 5)));
        float value4 = sub->m4c * apArg2;
        sub->m1c = apArg2 * sub->m1c;
        sub->m4c = value4;
        (&sub->m6c)[0] = (apArg2 * sub->m6c);
        {
            float value6 = apArg3 * (&sub->m3c)[0];
            sub->mc = sub->mc * apArg3;
            (&sub->m3c)[0] = value6;
            sub->m7c = apArg3 * (&sub->m7c)[0];
        }
    }
}
}   // namespace f4m_1416b2ba0

// @f4 0x1416b2c00
// hknpStreamContactJacobianUtil::disableContact   hknpstreamcontactjacobianutil.h:418
namespace f4m_1416b2c10 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

void hknpStreamContactJacobianUtil_disableContact(UnkObject* self) {
    self->unk05 = 3;
}
}   // namespace f4m_1416b2c10

// @f4 0x1416b2c10
// hknpStreamContactJacobianUtil::setMaxImpulse   hknpstreamcontactjacobianutil.h:426
namespace f4m_1416b2c20 {
// src: reasoned layout from this setter
struct State_1416b2c20 {
    unsigned char bit0 : 1;   // 00
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char dirty : 1;
    unsigned char unk01[5];
    unsigned char marker;     // 06
    unsigned char unk07[0x11];
    float value;              // 18
};

// src: reasoned; stores the value, clears bit 3 and sets the marker byte to 0xff. Name unknown.
void hknpStreamContactJacobianUtil_setMaxImpulse(State_1416b2c20* state, float value)
{
    state->dirty = 0;
    state->value = value;
    state->marker = 0xff;
}
}   // namespace f4m_1416b2c20

// @f4 0x1416b2c30
// hknpStreamContactJacobianUtil::scaleEffectiveMass   hknpstreamcontactjacobianutil.h:436
namespace f4m_1416b2c40 {
struct hkVector4f
{
    float& operator()(int i) { return m_quad.m128_f32[i]; }
    __m128 m_quad;
};

struct hknpStreamContactJacobian
{
    struct JacAng
    {
        hkVector4f m_angular[2];    // effective mass in m_angular[0](3)
    };

    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    char pad03[0x3d];
    JacAng m_jacAng[1];             // 0x40
};

struct hknpStreamContactJacobianUtil
{
    static void scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor);
};

// src: PC_PDB_2019 0x1416b2c40
void hknpStreamContactJacobianUtil::scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor)
{
    hknpStreamContactJacobian::JacAng* ja = jh->m_jacAng;
    const int numPoints = jh->m_numPoints;
    for (int i = 0; i < numPoints; i++)
    {
        ja->m_angular[0](3) *= factor;
        ja++;
    }
}
}   // namespace f4m_1416b2c40

// @f4 0x1416b2cd0
// hknpStreamContactJacobianUtil::scalePenetrations   hknpstreamcontactjacobianutil.h:448
namespace f4m_1416b2ce0 {
struct Slot_1416b2ce0
{
    char pad00[0x1c];
    float timer;            // 0x1c
};

struct Owner_1416b2ce0
{
    char pad00[2];
    uint8_t count;          // 0x02
    char pad03[0x40 - 3];
    Slot_1416b2ce0 slots[1];   // 0x40

    void hknpStreamContactJacobianUtil_scalePenetrations(float scale);
};

void Owner_1416b2ce0::hknpStreamContactJacobianUtil_scalePenetrations(float scale)
{
    Slot_1416b2ce0* slot = slots;
    int n = count;
    for (int i = 0; i < n; ++i, ++slot)
    {
        if (slot->timer > 0.0f)
            slot->timer *= scale;
    }
}
}   // namespace f4m_1416b2ce0

// @f4 0x1416b3130
// hknpStreamContactJacobianUtil::enableSticky   hknpstreamcontactjacobianutil.h:575
namespace f4m_1416b3140 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt1Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[1] |= 0x4;
    } else {
        fields[1] &= ~0x4;
    }
}
}   // namespace f4m_1416b3140

// @f4 0x1416b3150
// hknpStreamContactJacobianUtil::calculateContactPointsPosition   hknpstreamcontactjacobianutil.h:586
namespace f4m_1416b3160 {
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f

struct hknpManifoldCollisionCache;
struct hknpSolverIdDiscriminant;

// src: PC_PDB_2019 0x1416b3160
struct hknpBodyId
{
    hkUint32 m_value;
};

// src: PC_PDB_2019 0x1416b3160
struct hknpMotionPropertiesId
{
    hkUint16 m_value;
};

// src: PC_PDB_2019 0x1416b3160
typedef hkHandle<hkUint32, 0x7fffffff, hknpSolverIdDiscriminant> hknpSolverId;

// src: PC_PDB_2019 0x1416b3160
struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint32 m_solverVelIdA;
    hkUint32 m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;

    const hkVector4f* getJacAng(int point) const
    {
        // The angular Jacobians for both bodies follow the header in point order.
        const hkVector4f* jacobian = reinterpret_cast<const hkVector4f*>(this + 1);
        return jacobian + 2 * point;
    }
};

// src: PC_PDB_2019 0x1416b3160
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    bool isStatic() const
    {
        return m_solverId.valueUnchecked() == 0;
    }
};

// src: PC_PDB_2019 0x1416b3160
struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    hkReal m_distances[4];
    hkVector4f m_positions[4];
};

// src: PC_PDB_2019 0x1416b3160
struct hknpStreamContactJacobianUtil
{
    static void calculateContactPointsPosition(const hknpSolverInfo& si,
        const hknpStreamContactJacobian* jh, const hknpMotion& motionA,
        const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut);
};

// src: PC_PDB_2019 0x1416b3160
void hknpStreamContactJacobianUtil::calculateContactPointsPosition(const hknpSolverInfo& si,
    const hknpStreamContactJacobian* jh, const hknpMotion& motionA,
    const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut)
{
    const hknpMotion* motions[] = { &motionA, &motionB };
    const int refMotion = motionB.isStatic() ? 0 : 1;
    const hkSimdFloat32& f = refMotion == 0 ?
        hkSimdFloat32::getConstant<HK_QUADREAL_1>() : -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hknpMotion& motion = *motions[refMotion];
    const hkVector4f& com = motion.m_centerOfMassAndMassFactor;
    hkVector4f planeNormal;
    jh->m_contactPlaneNormal.unpackAligned16(&planeNormal);
    if (planeNormal.allExactlyEqualZero<3>())
        planeNormal = jh->m_normal;

    const hkSimdFloat32 rhsFactorInv = -(hkSimdFloat32::fromFloat(si.m_dampDivTau) * si.m_subStepDeltaTime);
    // Q14: Keep the minimum-distance initialization before the output setup.
    hkSimdFloat32 minDist = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const int numPoints = hkMath::min2(jh->m_numPoints, hkUint8(4));
    manifoldOut->m_normal = jh->m_normal;
    manifoldOut->m_numPoints = numPoints;
    const hkVector4f& normal = jh->m_normal;
    hkVector4f pos0;
    pos0.setZero();

    for (int i = 0; i < numPoints; ++i)
    {
        const hkVector4f* pointJacobians = jh->getJacAng(i);
        // Q14: Compute the body offset separately from the point stride.
        const hkLong referenceOffset = static_cast<hkLong>(refMotion) * sizeof(hkVector4f);
        const hkVector4f* jacAng = hkAddByteOffsetConst(pointJacobians, referenceOffset);
        hkVector4f angJacWs;
        angJacWs._setRotatedDir(motion.m_orientation, *jacAng);

        hkVector4f arm;
        arm.setCross(normal, angJacWs);
        arm.mul(f);

        hkVector4f pos;
        if (i == 0)
        {
            pos.setAddMul(arm, normal, jh->m_normal.getComponent<3>());
            pos0 = pos;
        }
        else
        {
            hkVector4f segment;
            segment.setSub(pos0, arm);
            hkSimdFloat32 normalDotProduct = normal.dot<3>(planeNormal);
            if (normalDotProduct.approxEqual(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                normalDotProduct.setFromFloat(1.0f);
            }

            pos.setAddMul(arm, normal, segment.dot<3>(planeNormal) / normalDotProduct);
        }

        manifoldOut->m_positions[i].setAdd(pos, com);
        const hkSimdFloat32 dist = rhsFactorInv * pointJacobians[1].getComponent<3>();
        minDist.setMin(minDist, dist);
        dist.store<1>(&manifoldOut->m_distances[i]);
    }

    manifoldOut->m_minimumDistance = minDist.getReal();
}
}   // namespace f4m_1416b3160

// @f4 0x1416b3490
// hknpStreamContactJacobianUtil::calcDistances   hknpstreamcontactjacobianutil.h:663
namespace f4m_1416b34a0 {
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};

struct hknpStreamContactJacobianUtil
{
    static void calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut);
};

// src: PC_PDB_2019 0x1416b34a0
void hknpStreamContactJacobianUtil::calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut)
{
    hkSimdFloat32 f = -(hkSimdFloat32::fromFloat(si.m_dampDivTau) * si.m_subStepDeltaTime);
    int numPoints = hkMath::min2(jh->m_numPoints, (hkUint8)4);
    const hkVector4f* jac = reinterpret_cast<const hkVector4f*>(jh + 1);
    for (int i = 0; i < numPoints; ++i)
    {
        hkSimdFloat32 rhs = jac[1].getComponent<3>();
        (rhs * f).store<1>(distancesOut);
        ++distancesOut;
        jac += 2;
    }
}
}   // namespace f4m_1416b34a0

// @f4 0x1416b3500
// hknpStreamContactJacobianUtil::setDistances   hknpstreamcontactjacobianutil.h:677
namespace f4m_1416b3510 {
// src: PC_PDB_2019 0x1416b3510

struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};

struct hknpJacobianAngular
{
    hkVector4f m_angular0;
    float m_angular1[3];
    float m_distance;
};

struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    uint16_t m_contactPlaneNormal[3];
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;

    hknpJacobianAngular* getJacAng()
    {
        return reinterpret_cast<hknpJacobianAngular*>(this + 1);
    }
};

struct hknpStreamContactJacobianUtil
{
    static void setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh);
};

void hknpStreamContactJacobianUtil::setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh)
{
    const float f = -si.m_rhsFactor.getReal();
    hknpJacobianAngular* ja = jh->getJacAng();
    const int numPoints = hkMath::min2<unsigned char>(jh->m_numPoints, 4);
    for (int i = 0; i < numPoints; ++i, ++ja)
    {
        ja->m_distance = f * distances[i];
    }
}
}   // namespace f4m_1416b3510

// @f4 0x1416b35d0
// hknpStreamContactJacobianUtil::getCellIndexA   hknpstreamcontactjacobianutil.h:357
namespace f4m_1416b35e0 {
uint32_t hknpStreamContactJacobianUtil_getCellIndexA(uint64_t arg1, uint64_t arg2)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(arg2 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1416b35e0

// @f4 0x1416b3600
// hknpStreamContactJacobianUtil::getCellIndexB   hknpstreamcontactjacobianutil.h:362
namespace f4m_1416b3610 {
uint32_t hknpStreamContactJacobianUtil_getCellIndexB(uint64_t arg1, uint64_t arg2)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(arg2 + 0xc);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1416b3610

// @f4 0x1416b3630
// hknpStreamContactJacobianUtil::getTotalSize   hknpstreamcontactjacobianutil.h:367
namespace f4m_1416b3640 {
extern const uint32_t DAT_142dc0c58[];

struct hknpBodyId;
class hkVector4f;
class hkPackedUnitVector3;
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    uint8_t m_frictionType;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
    uint8_t m_clipImpulseFraction;
    uint8_t m_padding0;
    hknpBodyId* m_bodyA;
    hknpBodyId* m_bodyB;
    uint32_t m_solverVelIdA;
    uint32_t m_solverVelIdB;
    float m_clipMaxImpulse;
    uint32_t m_padding1;
    hkVector4f* m_normal;
    hkPackedUnitVector3* m_contactPlaneNormal;
    uint16_t m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil
{
    static int getTotalSize(hknpStreamContactJacobian const* jac);
};

// src: PC_PDB_2019 0x1416b3640
int hknpStreamContactJacobianUtil::getTotalSize(hknpStreamContactJacobian const* jac)
{
    uint8_t flags = jac->m_modTypes;
    uint8_t type = jac->m_frictionType;
    uint64_t base = DAT_142dc0c58[type];
    uint32_t extra;

    if (flags != 0)
    {
        uint64_t part1 = ((uint64_t)flags << 3) & 0x10;
        uint64_t part2 = ((uint64_t)flags << 4) & 0x10;
        uint32_t part3 = (flags & 0x1c) ? 0x10 : 0;
        extra = (uint32_t)(part1 + part2 + part3 + 0x10);
    }
    else
    {
        extra = 0;
    }

    uint32_t points = jac->m_numPoints;
    return ((points + 2u) << 5) + (uint32_t)base + extra;
}
}   // namespace f4m_1416b3640

// @f4 0x1416b67f0
// hknpStreamContactSolver::buildJacobian   hknpstreamcontactsolver.cpp:2672
namespace f4m_1416b6800 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Target
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint16_t unknown030;
};

struct Source
{
    uint8_t unknown000[0xa8];
    Target* unknown0a8;
};

uint16_t StreamContactSolver_buildContact(void* object, Source* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, Object* entry);

void hknpStreamContactSolver_buildJacobian(void* object, Source* source, void* context, void* data, uint64_t first, uint64_t second, uint64_t third, Object* entry)
{
    uint16_t result = StreamContactSolver_buildContact(object, source, context, data, first, second, third, entry);
    Target* target = source->unknown0a8;
    uint64_t value = entry->unknown008;
    target->unknown030 = static_cast<uint16_t>(result - static_cast<uint16_t>(value));
    target->unknown028 = value;
}
}   // namespace f4m_1416b6800

// @f4 0x1416b6860
// hknpStreamContactSolver::buildJacobianV   hknpstreamcontactsolver.cpp:2687
namespace f4m_1416b6870 {
extern void hknpStreamContactSolver_buildJacobian(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpStreamContactSolver_buildJacobianV(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)
{
  uint8_t buffer48 [64];

  buffer48[0] = 0;
  hknpStreamContactSolver_buildJacobian((uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(buffer48), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7), (uint64_t)(argument8));
  return;
}
}   // namespace f4m_1416b6870

// @f4 0x1416b68d0
// hknpStreamContactSolver::cloneJacobianIntoStream   hknpstreamcontactsolver.cpp:3023
namespace f4m_1416b68e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpStreamContactJacobian;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
class hknpCsContactJacWriter;

namespace hkBlockStreamBase
{
    struct Block;
}

struct JacobianData
{
    uint8_t unknown000[2];
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
};

hknpStreamContactJacobian* hknpStreamContactSolver_copyJacobianIntoStream(void const*, hknpManifoldCollisionCache*, int, unsigned char, unsigned char, hknpCsUint8Reader*, hknpCsContactJacWriter*, hkBlockStreamBase::Block**);

hknpStreamContactJacobian* hknpStreamContactSolver_cloneJacobianIntoStream(
    void const* source,
    hknpManifoldCollisionCache* cache,
    hknpCsUint8Reader* reader,
    hknpCsContactJacWriter* writer,
    hkBlockStreamBase::Block** block)
{
    return hknpStreamContactSolver_copyJacobianIntoStream(
        source, cache,
        static_cast<JacobianData const*>(source)->unknown002,
        static_cast<JacobianData const*>(source)->unknown003,
        static_cast<JacobianData const*>(source)->unknown004,
        reader, writer, block);
}
}   // namespace f4m_1416b68e0

// @f4 0x1416b86a0
// hknpStreamContactSolver::createInjectors   hknpstreamcontactsolver.cpp:2835
namespace f4m_1416b86b0 {
extern uint8_t* hkContainerHeapAllocator_s_alloc;

struct AllocatorVtable_1416b86b0 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object_1416b86b0 {
    AllocatorVtable_1416b86b0* vtable;
};

void hknpStreamContactSolver_createInjectors(uint64_t unused, int count, uint8_t** out)
{
    uint32_t size = (uint32_t)(count * 9) << 5;
    Object_1416b86b0* allocator = (Object_1416b86b0*)&hkContainerHeapAllocator_s_alloc;
    uint8_t* block = (uint8_t*)allocator->vtable->unk18(allocator, &size);

    for (int i = 0; i < count; ++i) {
        out[i] = block;
        block += 0x120;
    }
}
}   // namespace f4m_1416b86b0

// @f4 0x1416b8710
// hknpStreamContactSolver::destroyInjectors   hknpstreamcontactsolver.cpp:2852
namespace f4m_1416b8720 {
// addr: 0x1416b8720
// src: reasoned; frees contact jacobian injector buffer and clears pointer array

struct InjectorAllocator_1416b8720 {
    virtual void dtor();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern InjectorAllocator_1416b8720 hkContainerHeapAllocator_s_alloc;

void hknpStreamContactSolver_destroyInjectors(void* solver, void** injectors, int numInjectors)
{
    (void)solver;
    InjectorAllocator_1416b8720* alloc = &hkContainerHeapAllocator_s_alloc;
    alloc->bufFree(injectors[0], numInjectors * 288);
    for (int i = 0; i < numInjectors; ++i) {
        injectors[i] = 0;
    }
}
}   // namespace f4m_1416b8720

// @f4 0x1416b8760
// hknpStreamContactSolver::bindInjectors   hknpstreamcontactsolver.cpp:2867
namespace f4m_1416b8770 {
// Stand-ins for the solver's contact types. Only the writer pointer stored at
// the head of an injector is touched by bindInjectors.
struct hknpCsContactJacWriter;

struct hknpCsContactJacInjector
{
	hknpCsContactJacWriter* m_writer;
};

class hknpStreamContactSolver
{
public:
	virtual void bindInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numInjectors);
};

// src: PC_PDB_2019 0x1416b8770
void hknpStreamContactSolver::bindInjectors(hknpCsContactJacInjector** injectors, hknpCsContactJacWriter** writers, int numInjectors)
{
	for (int i = 0; i < numInjectors; ++i)
	{
		injectors[i]->m_writer = writers[i];
	}
}
}   // namespace f4m_1416b8770

// @f4 0x1416b8790
// hknpStreamContactSolver::flushInjectors   hknpstreamcontactsolver.cpp:2876
namespace f4m_1416b87a0 {
// src: PC_PDB_2019 (hknpStreamContactSolver), 16 bytes
class hknpStreamContactSolver {
public:
    virtual void flushInjectors(void** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1416b87a0
void hknpStreamContactSolver::flushInjectors(void** injectors, int numInjectors)
{
}
}   // namespace f4m_1416b87a0

// @f4 0x1416b87a0
// hknpStreamContactSolver::initInjector   hknpstreamcontactsolver.cpp:2880
namespace f4m_1416b87b0 {
class hknpBody;

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpCsContactJacInjector
{
};

// Injector used by the stream solver: the two motions' centres of mass and orientations.
struct hknpStreamContactJacInjector : public hknpCsContactJacInjector
{
    hkVector4f vectorUnknown00;   // meaning unknown
    hkVector4f centerOfMassA;
    hkVector4f centerOfMassB;
    hkRotationf rotationA;
    hkRotationf rotationB;

    __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
    {
        centerOfMassA = motionA->m_centerOfMassAndMassFactor;
        centerOfMassB = motionB->m_centerOfMassAndMassFactor;
        hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
        hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
    }
};

class hknpContactConstraintSolver
{
};

class hknpStreamContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1416b87b0
void hknpStreamContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                           const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    static_cast<hknpStreamContactJacInjector*>(injector)->_init(motionA, motionB);
}
}   // namespace f4m_1416b87b0

// @f4 0x1416b88d0
// hknpStreamContactSolver::setMergeFriction   hknpstreamcontactsolver.cpp:2887
namespace f4m_1416b88e0 {
// The virtual setter has no observable effect in this build; its body is empty.
void hknpStreamContactSolver_setMergeFriction()
{
}
}   // namespace f4m_1416b88e0

// @f4 0x1416b8d50
// hknpStreamContactSolver::initConstants   hknpstreamcontactsolver.cpp:2621
namespace f4m_1416b8d60 {
// src: PC_PDB_2019 0x1416b8d60
// hknpStreamContactSolver::initConstants

extern "C" float StreamContactSolver_kLinearRhs_LinRecoveryVel;
extern "C" float StreamContactSolver_kLinearRhs_ExpRecoveryVel;

class hknpStreamContactSolver
{
public:
    virtual void reservedSlot();
    virtual void initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity);
};

void hknpStreamContactSolver::initConstants(float linearErrorRecoveryVelocity, float exponentialErrorRecoveryVelocity)
{
    StreamContactSolver_kLinearRhs_LinRecoveryVel = linearErrorRecoveryVelocity;
    StreamContactSolver_kLinearRhs_ExpRecoveryVel = -exponentialErrorRecoveryVelocity;
}
}   // namespace f4m_1416b8d60

// @f4 0x1416b8d70
// hknpStreamContactSolver::hintUsingSameBodies   hknpstreamcontactsolver.cpp:2939
namespace f4m_1416b8d80 {
struct hknpCsContactJacInjector;

class hknpStreamContactSolver
{
public:
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector* injector);
};

// src: PC_PDB_2019 0x1416b8d80
void hknpStreamContactSolver::resetHintUsingSameBodies(hknpCsContactJacInjector* injector)
{
}
}   // namespace f4m_1416b8d80

// @f4 0x1416b8d80
// hknpStreamContactSolver::resetHintUsingSameBodies   hknpstreamcontactsolver.cpp:2943
namespace f4m_1416b8d90 {
struct hknpCsContactJacInjector;

struct ContactSolverVariant
{
    virtual void hknpStreamContactSolver_resetHintUsingSameBodies(hknpCsContactJacInjector* injector);
};

void ContactSolverVariant::hknpStreamContactSolver_resetHintUsingSameBodies(hknpCsContactJacInjector*)
{
}
}   // namespace f4m_1416b8d90

// @f4 0x1416b8d90
// hknpStreamContactSolver::moveCrossGridRanges   hknpstreamcontactsolver.cpp:2997
namespace f4m_1416b8da0 {
namespace hkBlockStreamBase {
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
};
class Writer {
public:
  void *m_blockStream;
  struct Block {
    char header[32];
    char data[4064];
  } *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
};
} // namespace hkBlockStreamBase
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {};
class __declspec(align(16)) hknpCsContactJacRange
    : public hkBlockStreamBase::Range {
public:
  hknpCsContactJacRange *m_next;
  char m_solverAndState[56];
};
class hknpCsContactJacGrid : public hkArray<hknpCsContactJacRange> {};
struct ContactJacobian {
  int solverData[2];
  int m_bodyId[2];
};
struct hknpBody {
  char m_transformAndFlags[104];
  int m_motionId;
  char m_bodyData[36];
};
struct hknpMotion {
  char m_motionData[62];
  unsigned char m_cellIndex;
  char m_velocity[65];
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managerState[184];
  hknpMotion *m_motions;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
class hknpStreamContactSolver {
public:
  virtual void
  moveCrossGridRanges(hknpSimulationThreadContext *,
                      const hkArrayBase<const hknpCsContactJacRange *> &,
                      hknpCsContactJacWriter *, hknpCsContactJacGrid *,
                      hknpCsContactJacWriter *, hknpCsContactJacGrid *);
};
// src: PC_PDB_2019 0x1416b8da0
void hknpStreamContactSolver::moveCrossGridRanges(
    hknpSimulationThreadContext *tc,
    const hkArrayBase<const hknpCsContactJacRange *> &crossGridJacobianRanges,
    hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid,
    hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid) {
  for (int i = 0; i < crossGridJacobianRanges.getSize(); ++i) {
    const hknpCsContactJacRange *range = crossGridJacobianRanges[i];
    if (!range->m_numElements)
      continue;
    hkBlockStreamBase::Reader jacReader;
    jacReader.setToRange(range);
    const ContactJacobian *j =
        static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    hknpWorld *world = tc->m_world;
    int a = world->m_motions[world->m_bodies[j->m_bodyId[0]].m_motionId]
                .m_cellIndex;
    int b = world->m_motions[world->m_bodies[j->m_bodyId[1]].m_motionId]
                .m_cellIndex;
    hknpCsContactJacWriter *jacWriter;
    hknpCsContactJacGrid *jacGrid;
    int linkIdx;
    jacWriter = fixedWriter;
    jacGrid = fixedGrid;
    if (a == 255)
      linkIdx = b;
    else if (b == 255)
      linkIdx = a;
    else {
      jacWriter = movingWriter;
      jacGrid = movingGrid;
      unsigned cellA = (unsigned(a) + 1) & 0xff;
      unsigned cellB = (unsigned(b) + 1) & 0xff;
      linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[cellB][cellA];
    }
    if (range->m_numElements) {
      hknpCsContactJacRange &head = (*jacGrid)[linkIdx];
      if (!head.m_numElements)
        head = *range;
      else {
        hknpCsContactJacRange *copy = static_cast<hknpCsContactJacRange *>(
            jacWriter->reserve(sizeof(*range)));
        *copy = *range;
        if (!head.m_numElements)
          head = *copy;
        else {
          copy->m_next = head.m_next;
          head.m_next = copy;
        }
        jacWriter->m_currentByteLocation += sizeof(*range);
        ++jacWriter->m_currentBlockNumElems;
      }
    }
  }
}
}   // namespace f4m_1416b8da0

// @f4 0x1416b8fb0
// hknpStreamContactSolver::copyCrossGridJacobians   hknpstreamcontactsolver.cpp:3398
namespace f4m_1416b8fc0 {
namespace hkBlockStreamBase {
struct Block {
  char header[32];
  char data[4064];
};
class Writer;
class Range {
public:
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  void setEndPoint(const Writer *__restrict);
};
class Reader {
public:
  const void *m_currentBlock;
  const void *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
};
class Writer {
public:
  struct Stream {
    void *allocator;
    int m_numTotalElements;
  };
  Stream *m_blockStream;
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
};
} // namespace hkBlockStreamBase
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
  struct SolveStateInfo {
    int totalBytes, maxNumPoints;
  } m_solveStateInfo;
};
class __declspec(align(16)) hknpCsContactJacRange
    : public hkBlockStreamBase::Range {
public:
  hknpCsContactJacRange *m_next;
  char rangeState[8];
  unsigned char m_solverId;
  char solverPadding[15];
  hkBlockStreamBase::Range m_tempsRange;
  hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
  hknpCsContactJacRange() {
    m_numElements = 0;
    m_next = 0;
    m_solverId = 0;
    m_tempsRange.m_numElements = 0;
    m_solveStateInfo.totalBytes = 0;
    m_solveStateInfo.maxNumPoints = 0;
  }
};
class hknpCsContactJacGrid : public hkArray<hknpCsContactJacRange> {};
struct hknpManifoldCollisionCache {
  char m_solverInfo[40];
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
struct ContactJacobian {
  int solverData[2];
  int m_bodyId[2];
  char m_contactData[40];
  hknpManifoldCollisionCache *m_manifoldCache;
};
struct hknpBody {
  char m_transformAndFlags[104];
  int m_motionId;
  char m_bodyData[36];
};
struct hknpMotion {
  char m_motionData[62];
  unsigned char m_cellIndex;
  char m_velocity[65];
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managerState[184];
  hknpMotion *m_motions;
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
};
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];
class hknpCsUint8Reader : public hkBlockStreamBase::Reader {};
struct hknpStreamContactJacobian;

class hknpStreamContactSolver {
public:
  static hknpStreamContactJacobian *
  cloneJacobianIntoStream(const void *, hknpManifoldCollisionCache *,
                          hknpCsUint8Reader *, hknpCsContactJacWriter *,
                          hkBlockStreamBase::Block **);
  virtual void
  copyCrossGridJacobians(hknpSimulationThreadContext *,
                         const hkArrayBase<const hkBlockStreamBase::Range *> &,
                         hknpCsContactJacWriter *, hknpCsContactJacGrid *,
                         hknpCsContactJacWriter *, hknpCsContactJacGrid *);
};
// src: PC_PDB_2019 0x1416b8fc0
void hknpStreamContactSolver::copyCrossGridJacobians(
    hknpSimulationThreadContext *tc,
    const hkArrayBase<const hkBlockStreamBase::Range *>
        &crossGridJacobianRanges,
    hknpCsContactJacWriter *fixedWriter, hknpCsContactJacGrid *fixedGrid,
    hknpCsContactJacWriter *movingWriter, hknpCsContactJacGrid *movingGrid) {
  const int numRanges = crossGridJacobianRanges.getSize();
  for (int i = 0; i < numRanges; ++i) {
    const hkBlockStreamBase::Range *range = crossGridJacobianRanges[i];
    if (!range->m_numElements)
      continue;
    hknpCsUint8Reader jacReader;
    jacReader.setToRange(range);
    const ContactJacobian *jacobian =
        static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    do {
      hknpWorld *world = tc->m_world;
      int a =
          world->m_motions[world->m_bodies[jacobian->m_bodyId[0]].m_motionId]
              .m_cellIndex;
      int b =
          world->m_motions[world->m_bodies[jacobian->m_bodyId[1]].m_motionId]
              .m_cellIndex;
      hknpCsContactJacWriter *jacWriter;
      hknpCsContactJacGrid *jacGrid;
      int linkIdx;
      jacWriter = fixedWriter;
      jacGrid = fixedGrid;
      if (a == 255)
        linkIdx = b;
      else if (b == 255)
        linkIdx = a;
      else {
        jacWriter = movingWriter;
        jacGrid = movingGrid;
        unsigned cellA = (unsigned(a) + 1) & 0xff;
        unsigned cellB = (unsigned(b) + 1) & 0xff;
        linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[cellB][cellA];
      }
      hknpCsContactJacRange rangeCopy;
      hkBlockStreamBase::Block *currentBlock = jacWriter->m_currentBlock;
      unsigned short startByteLocation =
          (unsigned short)jacWriter->m_currentByteLocation;
      unsigned short startBlockNumElements =
          (unsigned short)jacWriter->m_currentBlockNumElems;
      int numElements = -(jacWriter->m_blockStream->m_numTotalElements +
                          jacWriter->m_currentBlockNumElems);
      rangeCopy.m_startBlock = currentBlock;
      rangeCopy.m_startByteLocation = startByteLocation;
      rangeCopy.m_startBlockNumElements = startBlockNumElements;
      rangeCopy.m_numElements = numElements;
      (&jacWriter->m_solveStateInfo.totalBytes)[0] = 0;
      (&jacWriter->m_solveStateInfo.maxNumPoints)[0] = 0;
      hknpManifoldCollisionCache *manifoldCache = jacobian->m_manifoldCache;
      hkBlockStreamBase::Block *jacobianBlock;
      hknpStreamContactJacobian *dest = cloneJacobianIntoStream(
          jacobian, manifoldCache, &jacReader, jacWriter, &jacobianBlock);
      if (manifoldCache) {
        hkBlockStreamBase::Block *block = jacWriter->m_currentBlock;
        manifoldCache->m_contactJacobianBlock = block;
        manifoldCache->m_contactJacobianOffset =
            static_cast<unsigned short>((char *)dest - (char *)block);
      }
      rangeCopy.setEndPoint(jacWriter);
      rangeCopy.m_solveStateInfo = jacWriter->m_solveStateInfo;
      if (rangeCopy.m_numElements) {

        hknpCsContactJacRange &head = (*jacGrid)[linkIdx];
        if (!head.m_numElements)
          head = rangeCopy;
        else {
          hknpCsContactJacRange *copy = static_cast<hknpCsContactJacRange *>(
              jacWriter->reserve(sizeof(rangeCopy)));
          *copy = rangeCopy;
          if (!head.m_numElements)
            head = *copy;
          else {
            copy->m_next = head.m_next;
            head.m_next = copy;
          }
          jacWriter->m_currentByteLocation += sizeof(rangeCopy);
          ++jacWriter->m_currentBlockNumElems;
        }
      }
      jacobian =
          static_cast<const ContactJacobian *>(jacReader.m_currentByteLocation);
    } while (jacobian);
  }
}
}   // namespace f4m_1416b8fc0

// @f4 0x1416b9280
// hknpStreamContactSolver::allocateTemps   hknpstreamcontactsolver.cpp:2630
namespace f4m_1416b9290 {
// src: PC_PDB_2019 0x1416b9290

namespace hkBlockStreamBase {
    class Stream {
    public:
        uint64_t unk00;
        int32_t m_numTotalElements;
    };

    class Block;

    class Writer {
    public:
        void batchReserveAndAdvance(int32_t numElements, int32_t elementSize);

        Stream* m_blockStream;
        Block* m_currentBlock;
        int32_t m_currentByteLocation;
        int32_t m_currentBlockNum;
        uint64_t unk18;
        uint64_t unk20;
    };

    class Range {
    public:
        void setEndPoint(const Writer* __restrict writer);
        void setStartPoint(const Writer* __restrict writer) {
            Block* blk = writer->m_currentBlock;
            uint16_t byteLoc = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockIdx = static_cast<uint16_t>(writer->m_currentBlockNum);
            int32_t num = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNum);
            m_startBlock = blk;
            m_startByteLocation = byteLoc;
            m_startBlockIndex = blockIdx;
            m_numElements = num;
        }

        Block* m_startBlock;
        uint16_t m_startByteLocation;
        uint16_t m_startBlockIndex;
        int32_t m_numElements;
    };

    class LinkedRange : public Range {
    public:
        LinkedRange* m_next;
        uint64_t unk18;
    };
}

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
    uint8_t m_solverId;
    uint8_t pad21;
    uint16_t pad22;
    uint32_t pad24;
    uint64_t pad28;
};

class hknpCsContactJacRange : public hknpCsJacRange {
public:
    hkBlockStreamBase::Range m_tempRange;
    int32_t m_numTempBytes;
    int32_t m_maxElemSize;
};

namespace StreamContactSolver {
    inline void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer) {
        int32_t elemSize = jacRange->m_maxElemSize * 4 + 4;
        int32_t totalSize = jacRange->m_numTempBytes + writer->m_currentByteLocation;
        int32_t extra = 0;
        int32_t numBlocks = totalSize / 4064;
        while (numBlocks > 0) {
            totalSize += numBlocks * (elemSize - 4064);
            extra += numBlocks * elemSize;
            numBlocks = totalSize / 4064;
        }
        jacRange->m_tempRange.setStartPoint(writer);
        writer->batchReserveAndAdvance((jacRange->m_numTempBytes + extra) / 4, 4);
        jacRange->m_tempRange.setEndPoint(writer);
    }
}

class hknpStreamContactSolverBase {
public:
    virtual ~hknpStreamContactSolverBase();
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);

    uint64_t unk08;
};

class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers);
};

hknpCsJacRange* hknpStreamContactSolver::allocateTemps(hknpCsJacRange* jacRange, hknpCsUint8Writer** writers) {
    hknpCsUint8Writer* writer = writers[0];
    uint8_t solverId = jacRange->m_solverId;
    do {
        if (&StreamContactSolver::allocateTemps) {
            StreamContactSolver::allocateTemps(static_cast<hknpCsContactJacRange*>(jacRange), writer);
        }
        jacRange = static_cast<hknpCsJacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}
}   // namespace f4m_1416b9290

// @f4 0x1416c0640
// StreamContactSolver::buildContact<1,1,3>   hknpstreamcontactsolver.cpp:1916
namespace f4m_1416c0650 {
// Q14: Body B is static in this instance (second template argument 1), so the STATIC_B == 0 arms in the shared helpers
// never run here and the compiler removes them. Dropping any one of them breaks the match, so they stay. The PDB lists
// <0> instances of most of these helpers. The arms' contents come from the matched sibling 0x1416c1930, where they run.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern const float DAT_142dba61c;

// Q14: Local type declarations cover the fields used here. Keep the scalar solver ID and body flags.
// Our helper names are calcLinEffMass and calcAngEffMass (the PDB has calcEffMass for both) and the el0 to el3 bodies.
// Our local names are dynamicStatic, pure, ja1, centerA, centerB, multiplier, impulsePerStep, tan0, tan1, twist,
// squared, invN, numPoints, linear0, linear1, angularA0, angularA1, lin, linA, angA and angB.

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (hknpcollisionflags.h)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}

    __forceinline explicit hknpCollisionFlags(const int& f) : hkFlags<void, int>(f) {}
};

// src: PC_PDB_2019 hknpBody (members up to the id)
struct hknpShape;

struct hknpBody
{
    hkTransformf m_transform;           // 0x00
    hknpCollisionFlags m_flags;         // 0x40
    unsigned int m_collisionFilterInfo; // 0x44
    const hknpShape* m_shape;           // 0x48
    hkAabb16 m_aabb;                    // 0x50
    hknpBodyId m_id;                    // 0x60
};

// src: PC_PDB_2019 hknpMotion
struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;        // 0x00
    hkQuaternionf m_orientation;                   // 0x10
    hkHalf m_inverseInertia[4];                    // 0x20
    hknpBodyId m_firstAttachedBodyId;              // 0x28
    unsigned int m_solverId;                       // 0x2c
    hkHalf m_linearVelocityCage[3];                // 0x30
    hkHalf m_integrationFactor;                    // 0x36
    unsigned short m_motionPropertiesId;           // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep; // 0x3a
    hkHalf m_maxRotationToPreventTunneling;        // 0x3c
    unsigned char m_cellIndex;                     // 0x3e
    unsigned char m_spaceSplitterWeight;           // 0x3f
    hkVector4f m_linearVelocity;                   // 0x40
    hkVector4f m_angularVelocity;                  // 0x50
    hkVector4f m_previousStepLinearVelocity;       // 0x60
    hkVector4f m_previousStepAngularVelocity;      // 0x70
};

struct hknpBodyQuality;
struct hknpMaterial;
struct hknpManifoldCollisionCache;

struct hknpCdBodyBase
{
    const hknpBody* m_body;           // 0x00
    const hknpBodyQuality* m_quality; // 0x08
    const hknpMotion* m_motion;       // 0x10
    const hknpShape* m_rootShape;     // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;          // 0x28
};

// src: PC_PDB_2019 hknpManifold
// Q14: Flatten hkcdManifold4 and hknpPaddedManifold<0> so the solver reads their fields directly.
struct hknpManifold
{
    int m_numPoints;           // 0x00
    float m_minimumDistance;   // 0x04
    hkVector4f m_normal;       // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];      // 0x30
    hkVector4f m_positions[4]; // 0x40
    hkVector4f m_gskPosition;  // 0x80
    // Q14: Read the byte storage of the manifold type.
    unsigned char m_manifoldType;                             // 0x90
    unsigned char m_useIncreasedIterations;                   // 0x91
    unsigned char m_isNewSurface;                             // 0x92
    unsigned char m_isNewManifold;                            // 0x93
    int m_numVerticesOfQuad;                                  // 0x94
    const hknpMaterial* m_materialB;                          // 0x98
    unsigned int m_shapeKeyA;                                 // 0xa0
    unsigned int m_shapeKeyB;                                 // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;             // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0xb0
    hkVector4f m_comAOffset;                                  // 0xc0
    hkVector4f m_comBOffset;                                  // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;                    // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;                    // 0xf0

    __forceinline const hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }
};

class hknpSimulationThreadContext;

struct hknpContactJacobian;
struct hknpCdBody;
class hknpModifierSharedData;

struct hknpCollisionCacheDestructReason
{
    // src: PC_PDB_2019 hknpCollisionCacheDestructReason::Enum
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0,
        OBJECTS_TOO_FAR = 1,
        BODY_IS_INVALID = 2,
        SHAPE_TAG_CHANGED = 3,
        CACHE_DISABLED = 4,
        CACHE_DEACTIVATED = 5,
        CACHE_DELETED_BY_USER = 6,
        CACHE_DUPLICATED_ENTRY_FOUND = 7,
        BODY_MOTION_CHANGED = 8
    };
};

// src: PC_PDB_2019 0x140635b40
class hknpModifier
{
  public:
    enum FunctionType
    {
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2
    };

    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;             // 0x0
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0x8
        hknpManifold* m_manifold;                                 // 0x10
    };

    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, ManifoldCreatedCallbackInput* info);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                           const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
                                           hknpCollisionCacheDestructReason::Enum reason);
    // src: PC_PDB_2019 0x140635b40
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& si,
                                          const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
                                          const hknpManifoldCollisionCache* cache, const hknpManifold* manifold,
                                          hknpContactJacobian* jacobian, int mxJacIdx);
};

// src: PC_PDB_2019 (hknpmodifiermanager.h)
class hknpModifierManager
{
  public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags; // 0x00
        hknpModifier* m_modifier;           // 0x08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;     // 0x00
        int m_numModifiers;         // 0x04
        ModifierEntry m_entries[8]; // 0x08
    };

    // src: PC_PDB_2019 0x1416d5d80
    __forceinline hkUint32 isFunctionRegistered(hknpModifier::FunctionType functionType,
                                                hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }

    ModifierEntries m_modifiersPerFunction[10]; // 0x00
};

class hknpWorld;
class hknpMotionProperties;

// src: PC_PDB_2019 hknpSimulationThreadContext (first members)
class hknpSimulationThreadContext
{
  public:
    hkPadSpu<hknpWorld*> m_world;                             // 0x00
    hkPadSpu<const hknpBodyQuality*> m_qualities;             // 0x08
    hkPadSpu<unsigned int> m_numQualities;                    // 0x10
    hkPadSpu<const hknpMaterial*> m_materials;                // 0x18
    hkPadSpu<unsigned int> m_numMaterials;                    // 0x20
    hkPadSpu<const hknpMotionProperties*> m_motionProperties; // 0x28
    hkPadSpu<hknpModifierManager*> m_modifierManager;         // 0x30
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace hknpStreamContactSolverTypes
{
    struct BuildConfig
    {
        hkVector4f m_comA;                       // 0x00
        hkVector4f m_comB;                       // 0x10
        hkRotationf m_orientA;                   // 0x20
        hkRotationf m_orientB;                   // 0x50
        hkSimdFloat32 m_linearRecoveryVel;       // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;  // 0x90
        hkHalf m_maxImpulse;                     // 0xa0
        hkUint8 m_clipImpulseFraction;           // 0xa2
        hkHalf m_friction;                       // 0xa4
        hkHalf m_staticFrictionExtra;            // 0xa6
        hkHalf m_frictionRhsMultiplier;          // 0xa8
        hknpCollisionFlags m_bodyFlags;          // 0xac
        hkUint16 m_qualityFlags;                 // 0xb0
        const hknpModifierManager* m_modManager; // 0xb8
        const hknpSimulationThreadContext* m_tc; // 0xc0
    };

    struct BuildState
    {
        bool m_enable;           // 0x00
        int m_numSamples;        // 0x04
        float m_sumImpulses;     // 0x08
        hkVector4f m_applNormal; // 0x10
        hkVector4f m_applPoint;  // 0x20
        hkVector4f m_M2;         // 0x30
    };

    struct ConstraintState
    {
        hkVector4f m_invInertiaA;            // 0x00
        hkVector4f m_invInertiaB;            // 0x10
        hkVector4f* m_integratedFrictionRhs; // 0x20
        float* m_distanceOffsets;            // 0x28
        float* m_prevFrameRhss;              // 0x30
        float* m_appliedImpulses;            // 0x38
    };

    struct JacModHdr
    {
        unsigned int m_bodyFlags;
        unsigned char m_modTypes;
        unsigned char m_pad1[11];
    };

    struct JacModSurfaceVel
    {
        hkVector4f m_deltaRhs;
    };

    struct JacModInertiaFactor
    {
        hkHalf m_inertiaFactorA[4];
        hkHalf m_inertiaFactorB[4];
    };

    struct JacModMfoldData
    {
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned int m_pad[2];
    };
} // namespace hknpStreamContactSolverTypes

class hkp1Lin2AngJacobian
{
  public:
    // Q14: stand-in bodies for the Havok jacobian accessors (w components carry the solver scalars)
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setW(rhs); }

    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

    __forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getW(); }

    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }

    hkVector4f m_linear0;    // 0x00
    hkVector4f m_angular[2]; // 0x10
};

class hkp2AngJacobian
{
  public:
    // Q14: stand-in bodies for the Havok jacobian accessors
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setXYZ_W(m_angular[1], rhs); }

    hkVector4f m_angular[2]; // 0x00
};

struct hknpStreamContactJacobianUtil
{
    static __forceinline int getJacModSize(unsigned char t)
    {
        return sizeof(hknpStreamContactSolverTypes::JacModHdr) +
               ((t & 1) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0) +
               ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
               ((t & 0x1c) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0);
    }

    // src: PC_PDB_2019 0x1416b2a50
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0);
        return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + offset);
    }

    static __forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0) +
                           ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
        return (hknpStreamContactSolverTypes::JacModInertiaFactor*)((char*)hdr + offset);
    }

    // src: PC_PDB_2019 0x1416b2aa0
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0) +
                           ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
                           ((t & 1) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0);
        return (hknpStreamContactSolverTypes::JacModMfoldData*)((char*)hdr + offset);
    }
};

class hknpCsContactJacWriter;

namespace StreamContactSolver
{
    // Header flags follow the sibling writer specialization. MODIFIER_FUNC_MASK is our combined mask.
    enum JacHeaderType
    {
        JH_DYNAMIC_STATIC = 1,
        JH_PURE = 8
    };

    enum JacHeaderFlags
    {
        JH_IS_LINK_FLIPPED = 1,
        JH_CONVERGE = 2,
        JH_ENABLE_STICKY = 4
    };

    enum ModifierType
    {
        MODIFIER_MASSCHANGER = 1,
        MODIFIER_SURFACEVEL = 2,
        MODIFIER_FUNC_MASK = 0x1c
    };

    struct JacAngular
    {
        // Q14: stand-in bodies for the jacobian accessors
        __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setXYZ_W(m_angular[0], effMass); }

        __forceinline void setRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setXYZ_W(m_angular[1], rhs); }

        hkVector4f m_angular[2];
    };

    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0; // 0x00
        hkp1Lin2AngJacobian m_jacDir1; // 0x30
        hkp2AngJacobian m_jacAng;      // 0x60
        float m_invJac01;              // 0x80
        float m_maxImpulse;            // 0x84
        float m_contactRadius;         // 0x88
        float m_iterativeFriction;     // 0x8c
    };

    // src: PC_PDB_2019 StreamContactSolver::WriterHelper<3>
    template <int N> struct WriterHelper;
    template <> struct WriterHelper<3>
    {
        // Q14: Reserve bytes on one cursor and advance the other by whole records.
        template <typename T> __forceinline T* reserve(int bytes = sizeof(T))
        {
            m_reserved += bytes;
            return reinterpret_cast<T*>(m_current);
        }

        template <typename T> __forceinline void advance() { m_current += sizeof(T); }

        // Q14: Update the reservation cursor directly for a batch.
        template <typename T> __forceinline T* reserveBatch(int count)
        {
            m_reserved += count * sizeof(T);
            return reinterpret_cast<T*>(m_current);
        }

        template <typename T> __forceinline void advanceBatch(int count)
        {
            m_current += count * sizeof(T);
        }

        char* m_buffer;
        char* m_current;
        char* m_reserved;
        int m_fullSize;
        hknpCsContactJacWriter* m_writer;
    };

    // Q14: stand-in bodies for the solver's inline helpers, written from the instruction sequence
    __forceinline const hkSimdFloat32 el0(hkVector4fParameter v)
    {
        return v.getComponent<0>();
    }

    __forceinline const hkSimdFloat32 el1(hkVector4fParameter v)
    {
        return v.getComponent<1>();
    }

    __forceinline const hkSimdFloat32 el2(hkVector4fParameter v)
    {
        return v.getComponent<2>();
    }

    __forceinline const hkSimdFloat32 el3(hkVector4fParameter v)
    {
        return v.getComponent<3>();
    }

    template <int STATIC_B>
    __forceinline void calcLinEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA, const hkVector4f& jacB,
                                      const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
                                      hkSimdFloat32& jacEffm)
    {
        hkVector4f effm, invMass;
        hkVector4f a;
        a.setMul(jacA, jacA);
        a.zeroComponent<3>();
        if (STATIC_B == 0)
        {
            hkVector4f b;
            b.setMul(jacB, jacB);
            b.zeroComponent<3>();
            b.mul(invInertiaB);
            effm.setMul(a, invInertiaA);
            effm.add(b);
            invMass.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm.setMul(a, invInertiaA);
            invMass = invInertiaA;
        }
        effm.setW(invMass);
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, effm.horizontalAdd<4>());
    }

    template <int STATIC_B>
    __forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                     const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                     const hkVector4f& position, const hkVector4f& direction,
                                     const hkSimdFloat32& effmFactor, hkVector4f* __restrict jacAngA,
                                     hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f angAxisAL, angAxisBL;
        hkVector4f armA;
        armA.setSub(position, comA);
        hkVector4f armB;
        armB.setSub(position, comB);
        hkVector4f angAxisA;
        angAxisA.setCross(armA, direction);
        hkVector4f angAxisB;
        angAxisB.setCross(direction, armB);
        angAxisAL._setRotatedInverseDir(orientA, angAxisA);
        if (STATIC_B == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, angAxisB);
        }
        else
        {
            angAxisBL.setZero();
        }
        // Q14: Store each full axis before computing its effective mass.
        angAxisAL.store<4>(reinterpret_cast<hkReal*>(jacAngA));
        angAxisBL.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcLinEffMass<STATIC_B>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                        const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f angA0;
        angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);
        hkVector4f angA1;
        angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);
        hkVector4f sm;
        if (STATIC_B == 0)
        {
            hkVector4f angB0;
            angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]);
            angB0.zeroComponent<3>();
            angB0.mul(invInertiaB);
            hkVector4f angB1;
            angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]);
            angB1.zeroComponent<3>();
            angB1.mul(invInertiaB);
            angA0.add(angB0);
            angA1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            sm = invInertiaA;
        }
        angA0.setW(sm);
        angA1.setW(sm);
        hkSimdFloat32 effm0;
        effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
        hkSimdFloat32 effm1;
        effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
        jac0->setEffMass(effm0);
        jac1->setEffMass(effm1);
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                                   const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                   const hkSimdFloat32& effMassFactor, const hkVector4f& angA0,
                                                   const hkVector4f& angB0, const hkVector4f& angA1,
                                                   const hkVector4f& angB1, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        jac0->m_angular[0]._setRotatedInverseDir(orientA, angA0);
        jac1->m_angular[0]._setRotatedInverseDir(orientA, angA1);
        if (STATIC_B == 0)
        {
            jac0->m_angular[1]._setRotatedInverseDir(orientB, angB0);
            jac1->m_angular[1]._setRotatedInverseDir(orientB, angB1);
        }
        else
        {
            jac0->m_angular[1].setZero();
            jac1->m_angular[1].setZero();
        }
        buildPairEffMass<STATIC_B, JAC>(invInertiaA, invInertiaB, effMassFactor, jac0, jac1);
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA,
                                                  const hkVector4f& invInertiaA, const hkVector4f& comB,
                                                  const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                  const hkVector4f& pos0, const hkVector4f& pos1,
                                                  const hkVector4f& direction, const hkSimdFloat32& effMassFactor,
                                                  JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f armA0;
        armA0.setSub(pos0, comA);
        hkVector4f armA1;
        armA1.setSub(pos1, comA);
        hkVector4f armB0;
        armB0.setSub(pos0, comB);
        hkVector4f armB1;
        armB1.setSub(pos1, comB);
        hkVector4f angA0;
        angA0.setCross(armA0, direction);
        hkVector4f angA1;
        angA1.setCross(armA1, direction);
        hkVector4f angB0, angB1;
        if (STATIC_B == 0)
        {
            angB0.setCross(direction, armB0);
            angB1.setCross(direction, armB1);
        }
        buildPairLinearJac_fromAxes<STATIC_B, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, angA0,
                                                  angB0, angA1, angB1, jac0, jac1);
    }

    template <int STATIC_B, int NUM_JAC, typename JAC>
    __forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA,
                                                  const hkVector4f& invInertiaA, const hkVector4f& comB,
                                                  const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                  const hkVector4f& normal, const hkSimdFloat32& minDist,
                                                  const hkVector4f& pos, const hkVector4f& dir0, const hkVector4f& dir1,
                                                  const hkSimdFloat32& effMassFactor, JAC* __restrict jac0,
                                                  JAC* __restrict jac1)
    {
        hkVector4f armA;
        armA.setSub(pos, comA);
        armA.addMul(normal, minDist);
        hkVector4f armB;
        if (STATIC_B == 0)
        {
            armB.setSub(pos, comB);
        }
        hkVector4f angA0;
        angA0.setCross(armA, dir0);
        hkVector4f angA1;
        angA1.setCross(armA, dir1);
        hkVector4f angB0;
        hkVector4f angB1;
        if (STATIC_B == 0)
        {
            angB0.setCross(dir0, armB);
            angB1.setCross(dir1, armB);
        }
        buildPairLinearJac_fromAxes<STATIC_B, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, angA0,
                                                  angB0, angA1, angB1, jac0, jac1);
    }

    template <typename JAC>
    __forceinline void calcLinearRhs(const hknpSolverInfo& si, unsigned char reset, const hkSimdFloat32& linRecovVel,
                                     const hkSimdFloat32& expRecovVel, const hkSimdFloat32& dist,
                                     const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const JAC* ja,
                                     hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
    {
        const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 rhs;
        if (!reset)
            rhs = prevVel * si.m_deltaTime + prevRhs;
        else
            rhs = prevRhs;
        if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > rhs - linRecoveryDist)
        {
            *rhsOut = dist;
            return;
        }
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }
        hkSimdFloat32 estimRhs = dist - distOffset;
        hkSimdFloat32 negEstimRhs;
        negEstimRhs.setMin(rhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        // Q14: Use setSub for the error and scalar operators for the threshold. Update distOffset and estimRhs in place
        // with add and sub, which the PDB lists as inlined here.
        hkSimdFloat32 secondOrderError;
        secondOrderError.setSub(negEstimRhs, estimRhs);
        const hkSimdFloat32 secondOrderThreshold =
            linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>();
        secondOrderError.setSelect(secondOrderError.greater(secondOrderThreshold), secondOrderError,
                                   hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        distOffset.add(recoveryDist);
        distOffset.sub(secondOrderError);
        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        *distOffsetInOut = distOffset;
        estimRhs.sub(recoveryDist);
        *rhsOut = estimRhs + secondOrderError;
    }

    template <int STATIC_B, typename JAC>
    __forceinline const hkSimdFloat32 diffPointVelsForJac(const JAC* jac, const hkVector4f& direction,
                                                          const hkVector4f& linVelA, const hkVector4f& angVelA,
                                                          const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkSimdFloat32 vel;
        if (STATIC_B == 0)
        {
            // Q14: Accumulate B before A and put the angular projection before the linear one.
            hkVector4f linVel;
            linVel.setSub(linVelA, linVelB);
            hkVector4f angVel;
            angVel.setMul(jac->m_angular[1], angVelB);
            angVel.addMul(jac->m_angular[0], angVelA);
            vel = angVel.horizontalAdd<3>() + linVel.dot<3>(direction);
        }
        else
        {
            hkVector4f angVel;
            angVel.setMul(jac->m_angular[0], angVelA);
            return angVel.horizontalAdd<3>() + linVelA.dot<3>(direction);
        }
        return vel;
    }

    template <int STATIC_B, typename JAC>
    __forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA,
                                      const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB,
                                      const hkVector4f& prevAngVelB, const hknpManifold& manifold, unsigned char reset,
                                      const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
                                      JAC* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset;
        distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs;
        prevRhs.load<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 dpv0 = diffPointVelsForJac<STATIC_B, JAC>(ja, manifold.m_normal, prevLinVelA, prevAngVelA,
                                                                     prevLinVelB, prevAngVelB);
        hkSimdFloat32 rhs;
        calcLinearRhs<JAC>(si, reset, linRecovVel, expRecovVel, manifold.getDistance(pi), dpv0, prevRhs, ja,
                           &distOffset, &rhs);
        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 factor = -si.m_rhsFactor;
        ja->setRhs(factor * rhs);
    }

    template <int STATIC_B>
    __forceinline const hkSimdFloat32 calcNonDiag(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                                  const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB)
    {
        // Q14: Bind the linear and A axes by reference. Read the two B axes from the Jacobians.
        const hkVector4f& linear0 = jacA.m_linear0;
        const hkVector4f& linear1 = jacB.m_linear0;
        const hkVector4f& angularA0 = jacA.m_angular[0];
        const hkVector4f& angularA1 = jacB.m_angular[0];
        // Q14: Multiply the linear terms in place from linear0. The static arm uses setMul for the angular terms.
        hkVector4f lin = linear0;
        lin.mul(linear1);
        hkVector4f linA;
        linA.setMul(lin, invInertiaA.getW());
        if (STATIC_B == 0)
        {
            linA.addMul(lin, invInertiaB.getW());
            hkVector4f angB;
            angB.setMul(jacA.m_angular[1], jacB.m_angular[1]);
            angB.mul(invInertiaB);
            hkVector4f angA = angularA1;
            angA.mul(angularA0);
            angA.mul(invInertiaA);
            angB.add(angA);
            linA.add(angB);
        }
        else
        {
            hkVector4f angA;
            angA.setMul(angularA0, angularA1);
            angA.mul(invInertiaA);
            linA.add(angA);
        }
        return linA.horizontalAdd<3>();
    }

    template <int STATIC_B>
    __forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                          const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
                                          const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC,
                                          hkSimdFloat32& invD)
    {
        const hkSimdFloat32 nonDiag = calcNonDiag<STATIC_B>(invInertiaA, jacA, invInertiaB, jacB);
        const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
        const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();
        const hkSimdFloat32 det = b * a - nonDiag * nonDiag;
        hkSimdFloat32 idet;
        idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
        invA = idet * b;
        invC = idet * a;
        invD = -nonDiag * idet;
    }

    template <int STATIC_B>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
                                       const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
                                       const hkVector4f& comB, const hkRotationf& orientB,
                                       const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
                                       const hkVector4f& frictPoint, const hkVector4f& frictNormal,
                                       const hkVector4f& tan0, const hkVector4f& tan1, const hkSimdFloat32& frictRhsMul,
                                       hkVector4f& ioRhs, hkVector4f& rhsOut)
    {
        hkVector4f diffVel, diffAngVel;
        if (STATIC_B == 0)
        {
            hkVector4f armA;
            armA.setSub(frictPoint, comA);
            hkVector4f armB;
            armB.setSub(frictPoint, comB);
            hkVector4f angVelA;
            angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f angVelB;
            angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f va;
            va.setCross(angVelA, armA);
            hkVector4f vb;
            vb.setCross(angVelB, armB);
            diffVel.setSub(prevLinVelA, prevLinVelB);
            diffVel.add(va);
            diffVel.sub(vb);
            diffAngVel.setSub(angVelA, angVelB);
        }
        else
        {
            hkVector4f armA;
            armA.setSub(frictPoint, comA);
            hkVector4f angVelA;
            angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f va;
            va.setCross(angVelA, armA);
            diffVel.setAdd(prevLinVelA, va);
            diffAngVel = angVelA;
        }
        hkSimdFloat32 angRhs = el3(ioRhs);
        ioRhs.addMul(diffVel, si.m_deltaTime);
        ioRhs.mul(frictRhsMul);
        hkVector4f planeRhsVec;
        planeRhsVec.setSubMul(ioRhs, frictNormal, ioRhs.dot<3>(frictNormal));
        angRhs.addMul(diffAngVel.dot<3>(frictNormal), si.m_deltaTime);
        angRhs.mul(frictRhsMul);
        rhsOut.set(planeRhsVec.dot<3>(tan0), planeRhsVec.dot<3>(tan1), angRhs,
                   hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        ioRhs.setXYZ_W(planeRhsVec, angRhs);
    }

    template <int STATIC_B>
    __forceinline void calcAngEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA, const hkVector4f& jacB,
                                      const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
                                      hkSimdFloat32& jacEffm)
    {
        // Q14: Group the squared twist axes in an array and pass the sum through jacEffm.
        hkVector4f squared[2];
        squared[0].setMul(jacA, jacA);
        squared[0].zeroComponent<3>();
        squared[0].mul(invInertiaA);
        if (STATIC_B == 0)
        {
            squared[1].setMul(jacB, jacB);
            squared[1].zeroComponent<3>();
            squared[1].mul(invInertiaB);
            squared[0].add(squared[1]);
        }

        jacEffm = squared[0].horizontalAdd<3>();
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, jacEffm);
    }

    template <int STATIC_B>
    __forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                      const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                      const hkVector4f& direction, const hkSimdFloat32& effmFactor,
                                      hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB,
                                      hkSimdFloat32& jacEffm)
    {
        hkVector4f angAxisAL, angAxisBL;
        hkVector4f negDir;
        negDir.setNeg<4>(direction);
        angAxisAL._setRotatedInverseDir(orientA, direction);
        if (STATIC_B == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, negDir);
        }
        else
        {
            angAxisBL.setZero();
        }
        // Q14: Write both twist axes before computing mass. Assign A through m_quad and use store<4> for B.
        jacAngA->m_quad = angAxisAL.m_quad;
        angAxisBL.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcAngEffMass<STATIC_B>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    __forceinline const hkVector4f calcFrictCenter(const hknpManifold* manifold)
    {
        hkVector4f center;
        center.setZero();
        const int numPoints = manifold->m_numPoints;
        for (int i = 0; i < numPoints; i++)
        {
            center.add(manifold->m_positions[i]);
        }
        // Q14: Convert the point count directly in the reciprocal calculation.
        hkSimdFloat32 invN;
        invN.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(numPoints));
        center.mul(invN);
        return center;
    }

    __forceinline void calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& center,
                                           hkSimdFloat32& radius)
    {
        hkVector4f d;
        d.setSub(center, manifold->m_positions[0]);
        const hkSimdFloat32 r2 = d.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        radius = r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    template <int STATIC_B>
    __forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold,
                                          const hknpStreamContactSolverTypes::BuildConfig& bcfg,
                                          const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA,
                                          const hkVector4f& prevAngVelA, const hkVector4f& invInertiaB,
                                          const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
                                          float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
    {
        // Q14: Copy the normal on declaration, return the center by value and write the radius by reference.
        const hkVector4f frictApplyNormal = manifold->m_normal;
        const hkVector4f frictApplyPoint = calcFrictCenter(manifold);
        hkSimdFloat32 frictContactRadius;
        calcFrictContactRad(manifold, frictApplyPoint, frictContactRadius);
        // Q14: Convert the half separately for scalar and SIMD use. Compute the impulse per step as a float.
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction;
        bcfg.m_friction.store(&friction);
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        const float impulsePerStep = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps;
        jfOut->m_iterativeFriction = friction;
        jfOut->m_maxImpulse = impulsePerStep * jfOut->m_iterativeFriction;
        frictContactRadius.store<1>(&jfOut->m_contactRadius);
        hkVector4f& tan0 = jfOut->m_jacDir0.m_linear0;
        hkVector4f& tan1 = jfOut->m_jacDir1.m_linear0;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, tan0, tan1);
        hkVector4f frictRhs;
        {
            hkSimdFloat32 multiplier;
            multiplier.setFromHalf(bcfg.m_frictionRhsMultiplier);
            calcFrictionRhs<STATIC_B>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB,
                                     bcfg.m_orientB, prevLinVelB, prevAngVelB, frictApplyPoint, frictApplyNormal, tan0,
                                     tan1, multiplier, *integratedFrictionRhs, frictRhs);
        }
        {
            hkSimdFloat32 minDist;
            minDist.load<1>(&manifold->m_minimumDistance);
            buildPairLinearJac_samePos<STATIC_B, 1, hkp1Lin2AngJacobian>(
                bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB, frictApplyNormal,
                minDist, frictApplyPoint, tan0, tan1, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
        }
        jfOut->m_jacDir0.setRHS(el0(frictRhs));
        jfOut->m_jacDir1.setRHS(el1(frictRhs));
        {
            hkSimdFloat32 invA, invC, invD;
            calcEffMassBlock2D<STATIC_B>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping,
                                        invA, invC, invD);
            jfOut->m_jacDir0.setUserValue(invA);
            jfOut->m_jacDir1.setUserValue(invC);
            invD.store<1>(&jfOut->m_invJac01);
        }
        // Q14: Bind the twist Jacobian by reference. Scale the inverse radius in the call.
        {
            hkSimdFloat32 effMassFactor;
            hkp2AngJacobian& twist = jfOut->m_jacAng;
            effMassFactor.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
            hkSimdFloat32 jacEffm;
            calcAngularJac<STATIC_B>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal,
                                    effMassFactor * si.m_damping, &twist.m_angular[0], &twist.m_angular[1], jacEffm);
            twist.setEffMass(jacEffm);
            twist.setAngularRhs(el2(frictRhs));
        }
    }

    inline int decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
    {
        return cache && clipImpulseMax.isMax() ? 1 : 0;
    }

    // src: PC_PDB_2019 0x1416d4980
    __forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tl,
                                              const hknpModifierManager* modifierManager, const hknpSolverInfo& si,
                                              const hknpManifold* manifold, const hknpCdBodyBase& cdBodyA,
                                              const hknpCdBodyBase& cdBodyB, hknpStreamContactJacobian* jac,
                                              hknpManifoldCollisionCache* cache, hkUint32 bodyFlags)
    {
        if (modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP,
                                                  hknpCollisionFlags(bodyFlags)))
        {
            const hknpModifierManager::ModifierEntries& entries =
                tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            int i = 0;
            do
            {
                if (entries.m_entries[i].m_enablingFlags.get() & bodyFlags)
                    entries.m_entries[i].m_modifier->postContactJacobianSetup(
                        *tl, si, cdBodyA, cdBodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jac), 0);
            } while (++i < entries.m_numModifiers);
            if (jac->m_clipMaxImpulse <= DAT_142dba61c)
                jac->m_type &= ~JH_PURE;
        }
    }

    template <int WITH_FRICTION, int STATIC_B, int STREAM>
    hknpStreamContactJacobian* buildContact(bool runtimePathStaticB, const hknpSolverInfo& si,
                                            const hknpManifold* manifold,
                                            const hknpStreamContactSolverTypes::BuildConfig& bcfg,
                                            hknpStreamContactSolverTypes::BuildState& bs,
                                            hknpStreamContactSolverTypes::ConstraintState& cs,
                                            const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
                                            unsigned char isLinkFlipped, unsigned char modTypes,
                                            unsigned char frictionType, float sumImpulses, WriterHelper<STREAM>& writer)
    {
        const unsigned char treatAsNew = manifold->m_isNewSurface;
        // Q14: Use restricted pointers for disjoint stream records and output rows.
        hknpStreamContactJacobian* __restrict jh = writer.template reserve<hknpStreamContactJacobian>();
        {
            // Q14: Use hkLong for both branches of the body mask and narrow it for the union.
            // Q14: Test the low byte of the pure predicate. Bind pure and type by reference.
            const hkLong dynamicStatic = runtimePathStaticB ? hkLong(JH_DYNAMIC_STATIC) : hkLong(0);
            const int& pure = hkUint8(decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache)) ? JH_PURE : 0;
            const int& type = int(dynamicStatic) | pure;
            jh->m_type = (unsigned char)type;
            jh->m_flags = (unsigned char)((manifold->m_useIncreasedIterations ? JH_CONVERGE : 0) |
                                          (isLinkFlipped ? JH_IS_LINK_FLIPPED : 0) | JH_ENABLE_STICKY);
            jh->m_numPoints = (unsigned char)manifold->m_numPoints;
            jh->m_frictionType = frictionType;
            jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
            jh->m_solverVelIdA = bodyA.m_motion->m_solverId;
            jh->m_solverVelIdB = bodyB.m_motion->m_solverId;
            jh->m_bodyA = bodyA.m_body->m_id;
            jh->m_bodyB = bodyB.m_body->m_id;
            // Q14: Declare planeNormal before assigning it.
            hkVector4f planeNormal;
            planeNormal = manifold->m_normal;
            const hknpMotion* motion = bodyB.m_motion->m_solverId == 0 ? bodyA.m_motion : bodyB.m_motion;
            hkVector4f arm;
            arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
            jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
            if (manifold->m_numPoints >= 3)
            {
                hkVector4f v0;
                v0.setSub(manifold->m_positions[1], manifold->m_positions[0]);
                hkVector4f v1;
                v1.setSub(manifold->m_positions[2], manifold->m_positions[0]);
                planeNormal.setCross(v0, v1);
                planeNormal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            }
            jh->m_contactPlaneNormal.pack(planeNormal);
            jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
            jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
            jh->m_modTypes = modTypes;
            jh->m_manifoldType = manifold->m_manifoldType;
        }
        // Q14: Advance past the header with the typed writer method.
        writer.template advance<hknpStreamContactJacobian>();

        {
            int bi = 0;
            int numPoints = manifold->m_numPoints;
            do
            {
                // Q14: Share ja0 across the paths. Put case 1 before the pair, which is the default case.
                // Q14: Share the B center across both paths and bind the A center only for pairs.
                const hkVector4f& centerB = bcfg.m_comB;
                JacAngular* __restrict ja0;
                switch (numPoints)
                {
                    case 0:
                        break;
                    case 1:
                    {
                        ja0 = writer.template reserve<JacAngular>();
                        hkSimdFloat32 jacEffm;
                        calcLinearJac<STATIC_B>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, centerB,
                                               bcfg.m_orientB, cs.m_invInertiaB, manifold->m_positions[bi],
                                               manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1],
                                               jacEffm);
                        ja0->setEffMass(jacEffm);
                        buildLinearRhs<STATIC_B, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        writer.template advance<JacAngular>();
                    }
                    break;
                    default:
                    {
                        const hkVector4f& centerA = bcfg.m_comA;
                        ja0 = writer.template reserveBatch<JacAngular>(2);
                        JacAngular* __restrict ja1 = ja0 + 1;
                        buildPairLinearJac_sameDir<STATIC_B, JacAngular>(
                            centerA, bcfg.m_orientA, cs.m_invInertiaA, centerB, bcfg.m_orientB,
                            cs.m_invInertiaB, manifold->m_positions[bi], manifold->m_positions[bi + 1],
                            manifold->m_normal, si.m_damping, ja0, ja1);
                        buildLinearRhs<STATIC_B, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        buildLinearRhs<STATIC_B, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        writer.template advanceBatch<JacAngular>(2);
                    }
                    break;
                }
                bi += 2;
                numPoints -= 2;
            } while (numPoints > 0);
        }

        if (frictionType)
        {
            Jac3dFriction* __restrict jf = writer.template reserve<Jac3dFriction>();

            buildJac3dFriction<STATIC_B>(
                si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity,
                bodyA.m_motion->m_previousStepAngularVelocity, cs.m_invInertiaB,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                sumImpulses, cs.m_integratedFrictionRhs, jf);
            writer.template advance<Jac3dFriction>();
        }

        // Q14: Write the optional modifier records here and keep the entry list in the callback helper.
        if (modTypes)
        {
            hknpStreamContactSolverTypes::JacModHdr* __restrict jm =
                writer.template reserve<hknpStreamContactSolverTypes::JacModHdr>(
                    hknpStreamContactJacobianUtil::getJacModSize(modTypes));
            jm->m_bodyFlags = bcfg.m_bodyFlags.get();
            jm->m_modTypes = modTypes;
            if (modTypes & MODIFIER_SURFACEVEL)
                hknpStreamContactJacobianUtil::getJacModSurfaceVel(jm)->m_deltaRhs.setZero();
            if (modTypes & MODIFIER_MASSCHANGER)
            {
                hknpStreamContactSolverTypes::JacModInertiaFactor* __restrict inertia =
                    hknpStreamContactJacobianUtil::getJacModInertiaFactor(jm);
                manifold->m_invInertiaAndMassFactorA.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
                    inertia->m_inertiaFactorA);
                manifold->m_invInertiaAndMassFactorB.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
                    inertia->m_inertiaFactorB);
            }
            if (modTypes & MODIFIER_FUNC_MASK)
            {
                hknpStreamContactSolverTypes::JacModMfoldData* __restrict mfoldData =
                    hknpStreamContactJacobianUtil::getJacModMfoldData(jm);
                mfoldData->m_shapeKeyA = manifold->m_shapeKeyA;
                mfoldData->m_shapeKeyB = manifold->m_shapeKeyB;
            }
        }

        firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache,
                               bcfg.m_bodyFlags.get());

        return jh;
    }

    // src: PC_PDB_2019 0x1416c0650
    template hknpStreamContactJacobian* buildContact<1, 1, 3>(
        bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg, hknpStreamContactSolverTypes::BuildState& bs,
        hknpStreamContactSolverTypes::ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
        unsigned char isLinkFlipped, unsigned char modTypes, unsigned char frictionType, float sumImpulses,
        WriterHelper<3>& writer);
} // namespace StreamContactSolver
}   // namespace f4m_1416c0650

// @f4 0x1416c1920
// StreamContactSolver::buildContact<1,0,1>   hknpstreamcontactsolver.cpp:1916
namespace f4m_1416c1930 {
// Q14: This instance has a dynamic body B, so the NUM_DYN arms for a static body B and the N & 2 size update
// never run and the compiler removes them. Dropping them changes the size, so they stay. Their contents are
// inferred.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern const float DAT_142dba61c;

// Q14: Local type declarations cover the fields used here. Keep the scalar solver ID and body flags.
// Our helper names include calcLinEffMass and calcAngEffMass for the two calcEffMass paths.
// Our local names include inverseMass, dynamicStatic, ja1, multiplier, impulsePerStep, stats, angularB, invN,
// linear0, linear1, angularA0, angularA1, pure, diagonalProduct, offDiagonalSquare, angularFactor, twist, squared, centerA and centerB.

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PC_PDB_2019 (hknpcollisionflags.h)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}

    __forceinline explicit hknpCollisionFlags(const int& f) : hkFlags<void, int>(f) {}
};

// src: PC_PDB_2019 hknpBody (members up to the id)
struct hknpShape;

struct hknpBody
{
    hkTransformf m_transform;           // 0x00
    hknpCollisionFlags m_flags;         // 0x40
    unsigned int m_collisionFilterInfo; // 0x44
    const hknpShape* m_shape;           // 0x48
    hkAabb16 m_aabb;                    // 0x50
    hknpBodyId m_id;                    // 0x60
};

// src: PC_PDB_2019 hknpMotion
struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;        // 0x00
    hkQuaternionf m_orientation;                   // 0x10
    hkHalf m_inverseInertia[4];                    // 0x20
    hknpBodyId m_firstAttachedBodyId;              // 0x28
    unsigned int m_solverId;                       // 0x2c
    hkHalf m_linearVelocityCage[3];                // 0x30
    hkHalf m_integrationFactor;                    // 0x36
    unsigned short m_motionPropertiesId;           // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep; // 0x3a
    hkHalf m_maxRotationToPreventTunneling;        // 0x3c
    unsigned char m_cellIndex;                     // 0x3e
    unsigned char m_spaceSplitterWeight;           // 0x3f
    hkVector4f m_linearVelocity;                   // 0x40
    hkVector4f m_angularVelocity;                  // 0x50
    hkVector4f m_previousStepLinearVelocity;       // 0x60
    hkVector4f m_previousStepAngularVelocity;      // 0x70
};

struct hknpBodyQuality;
struct hknpMaterial;
struct hknpManifoldCollisionCache;

struct hknpCdBodyBase
{
    const hknpBody* m_body;           // 0x00
    const hknpBodyQuality* m_quality; // 0x08
    const hknpMotion* m_motion;       // 0x10
    const hknpShape* m_rootShape;     // 0x18
    const hknpMaterial* m_material;   // 0x20
    unsigned int m_shapeKey;          // 0x28
};

// src: PC_PDB_2019 hknpManifold
// Q14: Flatten hkcdManifold4 and hknpPaddedManifold<0> so the solver reads their fields directly.
struct hknpManifold
{
    int m_numPoints;           // 0x00
    float m_minimumDistance;   // 0x04
    hkVector4f m_normal;       // 0x10
    hkVector4f m_weldNormal;   // 0x20
    float m_distances[4];      // 0x30
    hkVector4f m_positions[4]; // 0x40
    hkVector4f m_gskPosition;  // 0x80
    // Q14: Read the byte storage of the manifold type.
    unsigned char m_manifoldType;                             // 0x90
    unsigned char m_useIncreasedIterations;                   // 0x91
    unsigned char m_isNewSurface;                             // 0x92
    unsigned char m_isNewManifold;                            // 0x93
    int m_numVerticesOfQuad;                                  // 0x94
    const hknpMaterial* m_materialB;                          // 0x98
    unsigned int m_shapeKeyA;                                 // 0xa0
    unsigned int m_shapeKeyB;                                 // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;             // 0xa8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0xb0
    hkVector4f m_comAOffset;                                  // 0xc0
    hkVector4f m_comBOffset;                                  // 0xd0
    hkVector4f m_invInertiaAndMassFactorA;                    // 0xe0
    hkVector4f m_invInertiaAndMassFactorB;                    // 0xf0

    __forceinline const hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }
};

class hknpSimulationThreadContext;

struct hknpContactJacobian;
struct hknpCdBody;
class hknpModifierSharedData;

struct hknpCollisionCacheDestructReason
{
    // src: PC_PDB_2019 hknpCollisionCacheDestructReason::Enum
    enum Enum
    {
        AABBS_DONT_OVERLAP = 0,
        OBJECTS_TOO_FAR = 1,
        BODY_IS_INVALID = 2,
        SHAPE_TAG_CHANGED = 3,
        CACHE_DISABLED = 4,
        CACHE_DEACTIVATED = 5,
        CACHE_DELETED_BY_USER = 6,
        CACHE_DUPLICATED_ENTRY_FOUND = 7,
        BODY_MOTION_CHANGED = 8
    };
};

// src: PC_PDB_2019 0x140635b40
class hknpModifier
{
  public:
    enum FunctionType
    {
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2
    };

    struct ManifoldCreatedCallbackInput
    {
        hknpManifoldCollisionCache* m_collisionCache;             // 0x0
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0x8
        hknpManifold* m_manifold;                                 // 0x10
    };

    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, ManifoldCreatedCallbackInput* info);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA,
                                         const hknpCdBody& cdBodyB, hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl,
                                           const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA,
                                           const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
                                           hknpCollisionCacheDestructReason::Enum reason);
    // src: PC_PDB_2019 0x140635b40
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& si,
                                          const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
                                          const hknpManifoldCollisionCache* cache, const hknpManifold* manifold,
                                          hknpContactJacobian* jacobian, int mxJacIdx);
};

// src: PC_PDB_2019 (hknpmodifiermanager.h)
class hknpModifierManager
{
  public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags; // 0x00
        hknpModifier* m_modifier;           // 0x08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;     // 0x00
        int m_numModifiers;         // 0x04
        ModifierEntry m_entries[8]; // 0x08
    };

    // src: PC_PDB_2019 0x1416d5d80
    __forceinline hkUint32 isFunctionRegistered(hknpModifier::FunctionType functionType,
                                                hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }

    ModifierEntries m_modifiersPerFunction[10]; // 0x00
};

class hknpWorld;
class hknpMotionProperties;

// src: PC_PDB_2019 hknpSimulationThreadContext (first members)
class hknpSimulationThreadContext
{
  public:
    hkPadSpu<hknpWorld*> m_world;                             // 0x00
    hkPadSpu<const hknpBodyQuality*> m_qualities;             // 0x08
    hkPadSpu<unsigned int> m_numQualities;                    // 0x10
    hkPadSpu<const hknpMaterial*> m_materials;                // 0x18
    hkPadSpu<unsigned int> m_numMaterials;                    // 0x20
    hkPadSpu<const hknpMotionProperties*> m_motionProperties; // 0x28
    hkPadSpu<hknpModifierManager*> m_modifierManager;         // 0x30
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace hknpStreamContactSolverTypes
{
    struct BuildConfig
    {
        hkVector4f m_comA;                       // 0x00
        hkVector4f m_comB;                       // 0x10
        hkRotationf m_orientA;                   // 0x20
        hkRotationf m_orientB;                   // 0x50
        hkSimdFloat32 m_linearRecoveryVel;       // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;  // 0x90
        hkHalf m_maxImpulse;                     // 0xa0
        hkUint8 m_clipImpulseFraction;           // 0xa2
        hkHalf m_friction;                       // 0xa4
        hkHalf m_staticFrictionExtra;            // 0xa6
        hkHalf m_frictionRhsMultiplier;          // 0xa8
        hkUint32 m_bodyFlags;                    // 0xac
        hkUint16 m_qualityFlags;                 // 0xb0
        const hknpModifierManager* m_modManager; // 0xb8
        const hknpSimulationThreadContext* m_tc; // 0xc0
    };

    struct BuildState
    {
        bool m_enable;           // 0x00
        int m_numSamples;        // 0x04
        float m_sumImpulses;     // 0x08
        hkVector4f m_applNormal; // 0x10
        hkVector4f m_applPoint;  // 0x20
        hkVector4f m_M2;         // 0x30
    };

    struct ConstraintState
    {
        hkVector4f m_invInertiaA;            // 0x00
        hkVector4f m_invInertiaB;            // 0x10
        hkVector4f* m_integratedFrictionRhs; // 0x20
        float* m_distanceOffsets;            // 0x28
        float* m_prevFrameRhss;              // 0x30
        float* m_appliedImpulses;            // 0x38
    };

    struct JacModHdr
    {
        unsigned int m_bodyFlags;
        unsigned char m_modTypes;
        unsigned char m_pad1[11];
    };

    struct JacModSurfaceVel
    {
        hkVector4f m_deltaRhs;
    };

    struct JacModInertiaFactor
    {
        hkHalf m_inertiaFactorA[4];
        hkHalf m_inertiaFactorB[4];
    };

    struct JacModMfoldData
    {
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned int m_pad[2];
    };
} // namespace hknpStreamContactSolverTypes

class hkp1Lin2AngJacobian
{
  public:
    // Q14: stand-in bodies for the Havok jacobian accessors (w components carry the solver scalars)
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setW(rhs); }

    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

    __forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getW(); }

    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }

    hkVector4f m_linear0;    // 0x00
    hkVector4f m_angular[2]; // 0x10
};

class hkp2AngJacobian
{
  public:
    // Q14: stand-in bodies for the Havok jacobian accessors
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }

    hkVector4f m_angular[2]; // 0x00
};

struct hknpStreamContactJacobianUtil
{
    static __forceinline int getJacModSize(unsigned char t)
    {
        return sizeof(hknpStreamContactSolverTypes::JacModHdr) +
               ((t & 1) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0) +
               ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
               ((t & 0x1c) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0);
    }

    // src: PC_PDB_2019 0x1416b2a50
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0);
        return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + offset);
    }

    static __forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0) +
                           ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
        return (hknpStreamContactSolverTypes::JacModInertiaFactor*)((char*)hdr + offset);
    }

    // src: PC_PDB_2019 0x1416b2aa0
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* hdr)
    {
        const unsigned char t = hdr->m_modTypes;
        const int offset = (t ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0) +
                           ((t & 2) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
                           ((t & 1) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0);
        return (hknpStreamContactSolverTypes::JacModMfoldData*)((char*)hdr + offset);
    }
};

namespace hkBlockStreamBase
{
    class Stream;
    class Block;
} // namespace hkBlockStreamBase
class hkThreadLocalBlockStreamAllocator;

namespace StreamContactSolver
{
    // Header flags follow the sibling writer specialization. MODIFIER_FUNC_MASK is our combined mask.
    enum JacHeaderType
    {
        JH_DYNAMIC_STATIC = 1,
        JH_PURE = 8
    };

    enum JacHeaderFlags
    {
        JH_IS_LINK_FLIPPED = 1,
        JH_CONVERGE = 2,
        JH_ENABLE_STICKY = 4
    };

    enum ModifierType
    {
        MODIFIER_MASSCHANGER = 1,
        MODIFIER_SURFACEVEL = 2,
        MODIFIER_FUNC_MASK = 0x1c
    };

    struct JacAngular
    {
        // Q14: stand-in bodies for the jacobian accessors
        __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }

        __forceinline void setRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }

        hkVector4f m_angular[2];
    };

    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0; // 0x00
        hkp1Lin2AngJacobian m_jacDir1; // 0x30
        hkp2AngJacobian m_jacAng;      // 0x60
        float m_invJac01;              // 0x80
        float m_maxImpulse;            // 0x84
        float m_contactRadius;         // 0x88
        float m_iterativeFriction;     // 0x8c
    };

    // src: PC_PDB_2019 hknpCsContactJacWriter (hkBlockStreamBase::Writer members, then the solve state)
    struct SolveStateInfo
    {
        __forceinline void add(int numPoints)
        {
            m_totalBytes += 4 * (numPoints + 1);
            m_maxNumPoints = hkMath::max2(m_maxNumPoints, numPoints);
        }

        int m_totalBytes;   // 0x00
        int m_maxNumPoints; // 0x04
    };

    struct hknpCsContactJacWriter
    {
        hkBlockStreamBase::Stream* m_blockStream;         // 0x00
        hkBlockStreamBase::Block* m_currentBlock;         // 0x08
        int m_currentByteLocation;                        // 0x10
        int m_currentBlockNumElems;                       // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator; // 0x18
        hkBool m_finalized;                               // 0x20
        int m_accessSize;                                 // 0x24
        SolveStateInfo m_solveStateInfo;                  // 0x28
    };

    template <int N> struct WriterHelper
    {
        // Q14: stand-in bodies for the writer's inline members
        template <typename T> __forceinline T* reserve(int bytes = sizeof(T))
        {
            if (N & 2)
                m_fullSize += bytes;
            return static_cast<T*>(m_address);
        }

        template <typename T> __forceinline void advance() { m_address = static_cast<T*>(m_address) + 1; }

        template <typename T> __forceinline void advanceBatch(int count)
        {
            m_address = static_cast<T*>(m_address) + count;
        }

        hknpCsContactJacWriter* m_writer; // 0x00
        void* m_address;                  // 0x08
        int m_fullSize;                   // 0x10
    };

    // Q14: stand-in bodies for the solver's inline helpers, written from the instruction sequence
    __forceinline const hkSimdFloat32 el0(hkVector4fParameter v)
    {
        return v.getComponent<0>();
    }

    __forceinline const hkSimdFloat32 el1(hkVector4fParameter v)
    {
        return v.getComponent<1>();
    }

    __forceinline const hkSimdFloat32 el2(hkVector4fParameter v)
    {
        return v.getComponent<2>();
    }

    __forceinline const hkSimdFloat32 el3(hkVector4fParameter v)
    {
        return v.getComponent<3>();
    }

    template <int NUM_DYN>
    __forceinline void calcLinEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA, const hkVector4f& jacB,
                                      const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
                                      hkSimdFloat32& jacEffm)
    {
        hkVector4f effm, invMass;
        hkVector4f a;
        a.setMul(jacA, jacA);
        a.zeroComponent<3>();
        if (NUM_DYN == 0)
        {
            hkVector4f b;
            b.setMul(jacB, jacB);
            b.zeroComponent<3>();
            b.mul(invInertiaB);
            effm.setMul(a, invInertiaA);
            effm.add(b);
            invMass.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm.setMul(a, invInertiaA);
            invMass = invInertiaA;
        }
        effm.setW(invMass);
        // Q14: Name the horizontal sum before dividing to keep the reciprocal operands in order.
        const hkSimdFloat32 inverseMass = effm.horizontalAdd<4>();
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, inverseMass);
    }

    template <int NUM_DYN>
    __forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                     const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                     const hkVector4f& position, const hkVector4f& direction,
                                     const hkSimdFloat32& effmFactor, hkVector4f* __restrict jacAngA,
                                     hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f angAxisAL, angAxisBL;
        hkVector4f armA;
        armA.setSub(position, comA);
        hkVector4f armB;
        armB.setSub(position, comB);
        hkVector4f angAxisA;
        angAxisA.setCross(armA, direction);
        hkVector4f angAxisB;
        angAxisB.setCross(direction, armB);
        angAxisAL._setRotatedInverseDir(orientA, angAxisA);
        if (NUM_DYN == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, angAxisB);
        }
        else
        {
            angAxisBL.setZero();
        }
        // Q14: Store each full axis before computing its effective mass.
        angAxisAL.store<4>(reinterpret_cast<hkReal*>(jacAngA));
        angAxisBL.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcLinEffMass<NUM_DYN>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
                                        const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f angA0;
        angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);
        hkVector4f angA1;
        angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);
        hkVector4f sm;
        if (NUM_DYN == 0)
        {
            hkVector4f angB0;
            angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]);
            angB0.zeroComponent<3>();
            angB0.mul(invInertiaB);
            hkVector4f angB1;
            angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]);
            angB1.zeroComponent<3>();
            angB1.mul(invInertiaB);
            angA0.add(angB0);
            angA1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            sm = invInertiaA;
        }
        angA0.setW(sm);
        angA1.setW(sm);
        hkSimdFloat32 effm0;
        effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
        hkSimdFloat32 effm1;
        effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
        jac0->setEffMass(effm0);
        jac1->setEffMass(effm1);
    }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                                   const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                   const hkSimdFloat32& effMassFactor, const hkVector4f& angA0,
                                                   const hkVector4f& angB0, const hkVector4f& angA1,
                                                   const hkVector4f& angB1, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        jac0->m_angular[0]._setRotatedInverseDir(orientA, angA0);
        jac1->m_angular[0]._setRotatedInverseDir(orientA, angA1);
        if (NUM_DYN == 0)
        {
            jac0->m_angular[1]._setRotatedInverseDir(orientB, angB0);
            jac1->m_angular[1]._setRotatedInverseDir(orientB, angB1);
        }
        else
        {
            jac0->m_angular[1].setZero();
            jac1->m_angular[1].setZero();
        }
        buildPairEffMass<NUM_DYN, JAC>(invInertiaA, invInertiaB, effMassFactor, jac0, jac1);
    }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA,
                                                  const hkVector4f& invInertiaA, const hkVector4f& comB,
                                                  const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                  const hkVector4f& pos0, const hkVector4f& pos1,
                                                  const hkVector4f& direction, const hkSimdFloat32& effMassFactor,
                                                  JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f armA0;
        armA0.setSub(pos0, comA);
        hkVector4f armA1;
        armA1.setSub(pos1, comA);
        hkVector4f armB0;
        armB0.setSub(pos0, comB);
        hkVector4f armB1;
        armB1.setSub(pos1, comB);
        hkVector4f angA0;
        angA0.setCross(armA0, direction);
        hkVector4f angA1;
        angA1.setCross(armA1, direction);
        hkVector4f angB0, angB1;
        if (NUM_DYN == 0)
        {
            angB0.setCross(direction, armB0);
            angB1.setCross(direction, armB1);
        }
        buildPairLinearJac_fromAxes<NUM_DYN, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, angA0,
                                                  angB0, angA1, angB1, jac0, jac1);
    }

    template <int NUM_DYN, int NUM_JAC, typename JAC>
    __forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA,
                                                  const hkVector4f& invInertiaA, const hkVector4f& comB,
                                                  const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                                  const hkVector4f& normal, const hkSimdFloat32& minDist,
                                                  const hkVector4f& pos, const hkVector4f& dir0, const hkVector4f& dir1,
                                                  const hkSimdFloat32& effMassFactor, JAC* __restrict jac0,
                                                  JAC* __restrict jac1)
    {
        hkVector4f armA;
        armA.setSub(pos, comA);
        armA.addMul(normal, minDist);
        hkVector4f armB;
        if (NUM_DYN == 0)
        {
            armB.setSub(pos, comB);
        }
        else
        {
            armB.setZero();
        }
        hkVector4f angA0;
        angA0.setCross(armA, dir0);
        hkVector4f angA1;
        angA1.setCross(armA, dir1);
        // Q14: Group the two axes for body B in one array.
        hkVector4f angularB[2];
        angularB[0].setCross(dir0, armB);
        angularB[1].setCross(dir1, armB);
        buildPairLinearJac_fromAxes<NUM_DYN, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor, angA0,
                                                  angularB[0], angA1, angularB[1], jac0, jac1);
    }

    template <typename JAC>
    __forceinline void calcLinearRhs(const hknpSolverInfo& si, unsigned char reset, const hkSimdFloat32& linRecovVel,
                                     const hkSimdFloat32& expRecovVel, const hkSimdFloat32& dist,
                                     const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const JAC* ja,
                                     hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
    {
        const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 rhs;
        if (!reset)
            rhs = prevVel * si.m_deltaTime + prevRhs;
        else
            rhs = prevRhs;
        if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > rhs - linRecoveryDist)
        {
            *rhsOut = dist;
            return;
        }
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }
        const hkSimdFloat32 estimRhs = dist - distOffset;
        hkSimdFloat32 negEstimRhs;
        negEstimRhs.setMin(rhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        // Q14: Use setSub for the error, scalar operators for the threshold and one expression for the offset.
        hkSimdFloat32 secondOrderError;
        secondOrderError.setSub(negEstimRhs, estimRhs);
        const hkSimdFloat32 secondOrderThreshold =
            linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>();
        secondOrderError.setSelect(secondOrderError.greater(secondOrderThreshold), secondOrderError,
                                   hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        distOffset.setMax((distOffset + recoveryDist) - secondOrderError, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        *distOffsetInOut = distOffset;
        *rhsOut = (estimRhs - recoveryDist) + secondOrderError;
    }

    template <int NUM_DYN, typename JAC>
    __forceinline const hkSimdFloat32 diffPointVelsForJac(const JAC* jac, const hkVector4f& direction,
                                                          const hkVector4f& linVelA, const hkVector4f& angVelA,
                                                          const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkSimdFloat32 vel;
        if (NUM_DYN == 0)
        {
            // Q14: Accumulate B before A and add the angular projection to the linear one.
            hkVector4f linVel;
            linVel.setSub(linVelA, linVelB);
            hkVector4f angVel;
            angVel.setMul(jac->m_angular[1], angVelB);
            angVel.addMul(jac->m_angular[0], angVelA);
            vel = angVel.horizontalAdd<3>() + linVel.dot<3>(direction);
        }
        else
        {
            hkVector4f angVel;
            angVel.setMul(jac->m_angular[0], angVelA);
            vel = linVelA.dot<3>(direction) + angVel.horizontalAdd<3>();
        }
        return vel;
    }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA,
                                      const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB,
                                      const hkVector4f& prevAngVelB, const hknpManifold& manifold, unsigned char reset,
                                      const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
                                      JAC* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset;
        distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs;
        prevRhs.load<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 dpv0 = diffPointVelsForJac<NUM_DYN, JAC>(ja, manifold.m_normal, prevLinVelA, prevAngVelA,
                                                                     prevLinVelB, prevAngVelB);
        hkSimdFloat32 rhs;
        calcLinearRhs<JAC>(si, reset, linRecovVel, expRecovVel, manifold.getDistance(pi), dpv0, prevRhs, ja,
                           &distOffset, &rhs);
        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 factor = -si.m_rhsFactor;
        ja->setRhs(factor * rhs);
    }

    template <int NUM_DYN>
    __forceinline const hkSimdFloat32 calcNonDiag(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                                  const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB)
    {
        // Q14: Bind the linear and A axes by reference. Read the two B axes from the Jacobians.
        const hkVector4f& linear0 = jacA.m_linear0;
        const hkVector4f& linear1 = jacB.m_linear0;
        const hkVector4f& angularA0 = jacA.m_angular[0];
        const hkVector4f& angularA1 = jacB.m_angular[0];
        // Q14: Multiply in place from linear0 and angularA1. Accumulate the two inverse masses with addMul.
        hkVector4f lin = linear0;
        lin.mul(linear1);
        hkVector4f linA;
        linA.setMul(lin, invInertiaA.getW());
        if (NUM_DYN == 0)
        {
            linA.addMul(lin, invInertiaB.getW());
            hkVector4f angB;
            angB.setMul(jacA.m_angular[1], jacB.m_angular[1]);
            angB.mul(invInertiaB);
            hkVector4f angA = angularA1;
            angA.mul(angularA0);
            angA.mul(invInertiaA);
            angB.add(angA);
            linA.add(angB);
        }
        else
        {
            hkVector4f angA = angularA1;
            angA.mul(angularA0);
            angA.mul(invInertiaA);
            linA.add(angA);
        }
        return linA.horizontalAdd<3>();
    }

    template <int NUM_DYN>
    __forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
                                          const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
                                          const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC,
                                          hkSimdFloat32& invD)
    {
        const hkSimdFloat32 nonDiag = calcNonDiag<NUM_DYN>(invInertiaA, jacA, invInertiaB, jacB);
        const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
        const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();
        // Q14: Bind the two products by reference before subtracting them.
        const hkSimdFloat32& diagonalProduct = b * a;
        const hkSimdFloat32& offDiagonalSquare = nonDiag * nonDiag;
        const hkSimdFloat32 det = diagonalProduct - offDiagonalSquare;
        hkSimdFloat32 idet;
        idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
        invA = idet * b;
        invC = idet * a;
        invD = -nonDiag * idet;
    }

    template <int NUM_DYN>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
                                       const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
                                       const hkVector4f& comB, const hkRotationf& orientB,
                                       const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
                                       const hkVector4f& frictPoint, const hkVector4f& frictNormal,
                                       const hkVector4f& tan0, const hkVector4f& tan1, const hkSimdFloat32& frictRhsMul,
                                       hkVector4f& ioRhs, hkVector4f& rhsOut)
    {
        hkVector4f diffVel, diffAngVel;
        if (NUM_DYN == 0)
        {
            hkVector4f armA;
            armA.setSub(frictPoint, comA);
            hkVector4f armB;
            armB.setSub(frictPoint, comB);
            hkVector4f angVelA;
            angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f angVelB;
            angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f va;
            va.setCross(angVelA, armA);
            hkVector4f vb;
            vb.setCross(angVelB, armB);
            diffVel.setSub(prevLinVelA, prevLinVelB);
            diffVel.add(va);
            diffVel.sub(vb);
            diffAngVel.setSub(angVelA, angVelB);
        }
        else
        {
            hkVector4f armA;
            armA.setSub(frictPoint, comA);
            hkVector4f angVelA;
            angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f va;
            va.setCross(angVelA, armA);
            diffVel.setAdd(prevLinVelA, va);
            diffAngVel = angVelA;
        }
        hkSimdFloat32 angRhs = el3(ioRhs);
        ioRhs.addMul(diffVel, si.m_deltaTime);
        ioRhs.mul(frictRhsMul);
        hkVector4f planeRhsVec;
        planeRhsVec.setSubMul(ioRhs, frictNormal, ioRhs.dot<3>(frictNormal));
        angRhs.addMul(diffAngVel.dot<3>(frictNormal), si.m_deltaTime);
        angRhs.mul(frictRhsMul);
        rhsOut.set(planeRhsVec.dot<3>(tan0), planeRhsVec.dot<3>(tan1), angRhs,
                   hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        ioRhs.setXYZ_W(planeRhsVec, angRhs);
    }

    template <int NUM_DYN>
    __forceinline void calcAngEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA, const hkVector4f& jacB,
                                      const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
                                      hkSimdFloat32& jacEffm)
    {
        // Q14: Group the squared twist axes and accumulate the weighted sum in the first entry.
        hkVector4f squared[2];
        squared[0].setMul(jacA, jacA);
        squared[0].zeroComponent<3>();
        squared[0].mul(invInertiaA);
        if (NUM_DYN == 0)
        {
            squared[1].setMul(jacB, jacB);
            squared[1].zeroComponent<3>();
            squared[1].mul(invInertiaB);
            squared[0].add(squared[1]);
        }

        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, squared[0].horizontalAdd<3>());
    }

    template <int NUM_DYN>
    __forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA,
                                      const hkRotationf& orientB, const hkVector4f& invInertiaB,
                                      const hkVector4f& direction, const hkSimdFloat32& effmFactor,
                                      hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB,
                                      hkSimdFloat32& jacEffm)
    {
        hkVector4f angAxisAL, angAxisBL;
        hkVector4f negDir;
        negDir.setNeg<4>(direction);
        angAxisAL._setRotatedInverseDir(orientA, direction);
        if (NUM_DYN == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, negDir);
        }
        else
        {
            angAxisBL.setZero();
        }
        // Q14: Write both twist axes before computing mass. Assign A through m_quad and use store<4> for B.
        jacAngA->m_quad = angAxisAL.m_quad;
        angAxisBL.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcAngEffMass<NUM_DYN>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    __forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& center)
    {
        center.setZero();
        const int numPoints = manifold->m_numPoints;
        for (int i = 0; i < numPoints; i++)
        {
            center.add(manifold->m_positions[i]);
        }
        // Q14: Convert the point count directly in the reciprocal calculation.
        hkSimdFloat32 invN;
        invN.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(numPoints));
        center.mul(invN);
    }

    __forceinline const hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& center)
    {
        hkVector4f d;
        d.setSub(center, manifold->m_positions[0]);
        const hkSimdFloat32 r2 = d.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        return r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    template <int NUM_DYN>
    __forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold,
                                          const hknpStreamContactSolverTypes::BuildConfig& bcfg,
                                          const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA,
                                          const hkVector4f& prevAngVelA, const hkVector4f& invInertiaB,
                                          const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
                                          float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
    {
        // Q14: Assign the normal separately, write the center by reference and return the radius by value.
        hkVector4f frictApplyNormal;
        frictApplyNormal = manifold->m_normal;
        hkVector4f frictApplyPoint;
        calcFrictCenter(manifold, frictApplyPoint);
        const hkSimdFloat32 frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);
        // Q14: Convert the half separately for scalar and SIMD use. Compute the impulse per step as a float.
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction;
        bcfg.m_friction.store(&friction);
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        const float impulsePerStep = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps;
        jfOut->m_iterativeFriction = friction;
        jfOut->m_maxImpulse = impulsePerStep * jfOut->m_iterativeFriction;
        frictContactRadius.store<1>(&jfOut->m_contactRadius);
        hkVector4f& tan0 = jfOut->m_jacDir0.m_linear0;
        hkVector4f& tan1 = jfOut->m_jacDir1.m_linear0;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, tan0, tan1);
        hkVector4f frictRhs;
        {
            hkSimdFloat32 multiplier;
            multiplier.setFromHalf(bcfg.m_frictionRhsMultiplier);
            calcFrictionRhs<NUM_DYN>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB,
                                     bcfg.m_orientB, prevLinVelB, prevAngVelB, frictApplyPoint, frictApplyNormal, tan0,
                                     tan1, multiplier, *integratedFrictionRhs, frictRhs);
        }
        const hkSimdFloat32& effMassFactor = si.m_damping;
        {
            hkSimdFloat32 minDist;
            minDist.load<1>(&manifold->m_minimumDistance);
            buildPairLinearJac_samePos<NUM_DYN, 1, hkp1Lin2AngJacobian>(
                bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB, frictApplyNormal,
                minDist, frictApplyPoint, tan0, tan1, effMassFactor, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
        }
        jfOut->m_jacDir0.setRHS(el0(frictRhs));
        jfOut->m_jacDir1.setRHS(el1(frictRhs));
        {
            hkSimdFloat32 invA, invC, invD;
            calcEffMassBlock2D<NUM_DYN>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, effMassFactor,
                                        invA, invC, invD);
            jfOut->m_jacDir0.setUserValue(invA);
            jfOut->m_jacDir1.setUserValue(invC);
            invD.store<1>(&jfOut->m_invJac01);
        }
        // Q14: Bind the twist Jacobian and the scaled inverse radius by reference.
        {
            hkSimdFloat32 invRadius;
            hkp2AngJacobian& twist = jfOut->m_jacAng;
            invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
            const hkSimdFloat32& angularFactor = invRadius * effMassFactor;
            hkSimdFloat32 jacEffm;
            calcAngularJac<NUM_DYN>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal,
                                    angularFactor, &twist.m_angular[0], &twist.m_angular[1], jacEffm);
            twist.setEffMass(jacEffm);
            twist.setAngularRhs(el2(frictRhs));
        }
    }

    inline int decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
    {
        return cache && clipImpulseMax.isMax() ? 1 : 0;
    }

    // src: PC_PDB_2019 0x1416d4980
    __forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tl,
                                              const hknpModifierManager* modifierManager, const hknpSolverInfo& si,
                                              const hknpManifold* manifold, const hknpCdBodyBase& cdBodyA,
                                              const hknpCdBodyBase& cdBodyB, hknpStreamContactJacobian* jac,
                                              hknpManifoldCollisionCache* cache, hkUint32 bodyFlags)
    {
        if (modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP,
                                                  hknpCollisionFlags(bodyFlags)))
        {
            const hknpModifierManager::ModifierEntries& entries =
                tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            int i = 0;
            do
            {
                if (entries.m_entries[i].m_enablingFlags.get() & bodyFlags)
                    entries.m_entries[i].m_modifier->postContactJacobianSetup(
                        *tl, si, cdBodyA, cdBodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jac), 0);
            } while (++i < entries.m_numModifiers);
            if (jac->m_clipMaxImpulse <= DAT_142dba61c)
                jac->m_type &= ~JH_PURE;
        }
    }

    template <int WITH_FRICTION, int NUM_DYN, int STREAM>
    hknpStreamContactJacobian* buildContact(bool runtimePathStaticB, const hknpSolverInfo& si,
                                            const hknpManifold* manifold,
                                            const hknpStreamContactSolverTypes::BuildConfig& bcfg,
                                            hknpStreamContactSolverTypes::BuildState& bs,
                                            hknpStreamContactSolverTypes::ConstraintState& cs,
                                            const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
                                            unsigned char isLinkFlipped, unsigned char modTypes,
                                            unsigned char frictionType, float sumImpulses, WriterHelper<STREAM>& writer)
    {
        const unsigned char treatAsNew = manifold->m_isNewSurface;
        if (STREAM == 1)
            writer.m_writer->m_solveStateInfo.add(manifold->m_numPoints);

        // Q14: Use restricted pointers for disjoint stream records and output rows.
        hknpStreamContactJacobian* __restrict jh = writer.template reserve<hknpStreamContactJacobian>();
        {
            // Q14: Use hkLong for both branches of the body mask and narrow it for the union.
            // Q14: Test the low byte of the pure predicate. Bind both masks and their union by reference.
            const hkLong& dynamicStatic = runtimePathStaticB ? hkLong(JH_DYNAMIC_STATIC) : hkLong(0);
            const int& pure = hkUint8(decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache)) ? JH_PURE : 0;
            const int& type = int(dynamicStatic) | pure;
            jh->m_type = (unsigned char)type;
            jh->m_flags = (unsigned char)((manifold->m_useIncreasedIterations ? JH_CONVERGE : 0) |
                                          (isLinkFlipped ? JH_IS_LINK_FLIPPED : 0) | JH_ENABLE_STICKY);
            jh->m_numPoints = (unsigned char)manifold->m_numPoints;
            jh->m_frictionType = frictionType;
            jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
            jh->m_solverVelIdA = bodyA.m_motion->m_solverId;
            jh->m_solverVelIdB = bodyB.m_motion->m_solverId;
            jh->m_bodyA = bodyA.m_body->m_id;
            jh->m_bodyB = bodyB.m_body->m_id;
            hkVector4f planeNormal = manifold->m_normal;
            const hknpMotion* motion = bodyB.m_motion->m_solverId == 0 ? bodyA.m_motion : bodyB.m_motion;
            hkVector4f arm;
            arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
            jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
            if (manifold->m_numPoints >= 3)
            {
                // Q14: Form the second edge first and preserve the winding of the cross product.
                hkVector4f v1;
                v1.setSub(manifold->m_positions[2], manifold->m_positions[0]);
                hkVector4f v0;
                v0.setSub(manifold->m_positions[1], manifold->m_positions[0]);
                planeNormal.setCross(v0, v1);
                planeNormal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            }
            jh->m_contactPlaneNormal.pack(planeNormal);
            jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
            jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
            jh->m_modTypes = modTypes;
            jh->m_manifoldType = manifold->m_manifoldType;
        }
        // Q14: Advance past the header with the typed writer method.
        writer.template advance<hknpStreamContactJacobian>();

        {
            int bi = 0;
            int numPoints = manifold->m_numPoints;
            do
            {
                // Q14: Share ja0 and handle zero and one before the pair in the two-point loop.
                // Q14: Share the B center across both paths and bind the A center only for pairs.
                const hkVector4f& centerB = bcfg.m_comB;
                JacAngular* __restrict ja0;
                switch (numPoints)
                {
                    case 0:
                        break;
                    case 1:
                    {
                        ja0 = writer.template reserve<JacAngular>();
                        hkSimdFloat32 jacEffm;
                        calcLinearJac<NUM_DYN>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, centerB,
                                               bcfg.m_orientB, cs.m_invInertiaB, manifold->m_positions[bi],
                                               manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1],
                                               jacEffm);
                        ja0->setEffMass(jacEffm);
                        buildLinearRhs<NUM_DYN, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        writer.template advance<JacAngular>();
                    }
                    break;
                    default:
                    {
                        const hkVector4f& centerA = bcfg.m_comA;
                        ja0 = writer.template reserve<JacAngular>(2 * sizeof(JacAngular));
                        JacAngular* __restrict ja1 = ja0 + 1;
                        buildPairLinearJac_sameDir<NUM_DYN, JacAngular>(
                            centerA, bcfg.m_orientA, cs.m_invInertiaA, centerB, bcfg.m_orientB,
                            cs.m_invInertiaB, manifold->m_positions[bi], manifold->m_positions[bi + 1],
                            manifold->m_normal, si.m_damping, ja0, ja1);
                        buildLinearRhs<NUM_DYN, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        buildLinearRhs<NUM_DYN, JacAngular>(
                            si, bodyA.m_motion->m_previousStepLinearVelocity,
                            bodyA.m_motion->m_previousStepAngularVelocity, bodyB.m_motion->m_previousStepLinearVelocity,
                            bodyB.m_motion->m_previousStepAngularVelocity, *manifold, treatAsNew,
                            bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets,
                            cs.m_prevFrameRhss);
                        writer.template advanceBatch<JacAngular>(2);
                    }
                    break;
                }
                bi += 2;
                numPoints -= 2;
            } while (numPoints > 0);
        }

        if (frictionType)
        {
            Jac3dFriction* __restrict jf = writer.template reserve<Jac3dFriction>();

            buildJac3dFriction<NUM_DYN>(
                si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity,
                bodyA.m_motion->m_previousStepAngularVelocity, cs.m_invInertiaB,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                sumImpulses, cs.m_integratedFrictionRhs, jf);
            writer.template advance<Jac3dFriction>();
        }

        // Q14: Write the optional modifier records here and keep the entry list in the callback helper.
        if (modTypes)
        {
            hknpStreamContactSolverTypes::JacModHdr* __restrict jm =
                writer.template reserve<hknpStreamContactSolverTypes::JacModHdr>(
                    hknpStreamContactJacobianUtil::getJacModSize(modTypes));
            jm->m_bodyFlags = bcfg.m_bodyFlags;
            jm->m_modTypes = modTypes;
            if (modTypes & MODIFIER_SURFACEVEL)
                hknpStreamContactJacobianUtil::getJacModSurfaceVel(jm)->m_deltaRhs.setZero();
            if (modTypes & MODIFIER_MASSCHANGER)
            {
                hknpStreamContactSolverTypes::JacModInertiaFactor* __restrict inertia =
                    hknpStreamContactJacobianUtil::getJacModInertiaFactor(jm);
                manifold->m_invInertiaAndMassFactorA.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
                    inertia->m_inertiaFactorA);
                manifold->m_invInertiaAndMassFactorB.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
                    inertia->m_inertiaFactorB);
            }
            if (modTypes & MODIFIER_FUNC_MASK)
            {
                hknpStreamContactSolverTypes::JacModMfoldData* __restrict mfoldData =
                    hknpStreamContactJacobianUtil::getJacModMfoldData(jm);
                mfoldData->m_shapeKeyA = manifold->m_shapeKeyA;
                mfoldData->m_shapeKeyB = manifold->m_shapeKeyB;
            }
        }

        firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache,
                               bcfg.m_bodyFlags);

        if (STREAM == 1)
        {
            // Q14: Use one writer reference for the two counters.
            hknpCsContactJacWriter& stats = *writer.m_writer;
            stats.m_currentByteLocation += writer.m_fullSize;
            stats.m_currentBlockNumElems++;
        }
        return jh;
    }

    // src: PC_PDB_2019 0x1416c1930
    template hknpStreamContactJacobian* buildContact<1, 0, 1>(
        bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg, hknpStreamContactSolverTypes::BuildState& bs,
        hknpStreamContactSolverTypes::ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
        unsigned char isLinkFlipped, unsigned char modTypes, unsigned char frictionType, float sumImpulses,
        WriterHelper<1>& writer);
} // namespace StreamContactSolver
}   // namespace f4m_1416c1930

// @f4 0x1416c4ee0
// StreamContactSolver::buildJac3dFriction<0>   hknpstreamcontactsolver.cpp:1821
namespace f4m_1416c4ef0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpManifoldCollisionCache;

struct hknpManifold
{
    int m_numPoints;                                // 0x00
    float m_minimumDistance;                        // 0x04
    hkUint64 m_unk08;                               // 0x08
    hkVector4f m_normal;                            // 0x10
    hkVector4f m_unk20;                             // 0x20
    float m_distances[4];                           // 0x30
    hkVector4f m_positions[4];                      // 0x40
    hkVector4f m_unk80;                             // 0x80
    hkUint8 m_manifoldType;                         // 0x90
    hkUint8 m_useIncreasedIterations;               // 0x91
    bool m_isNewManifold;                           // 0x92
    hkUint8 m_unk93;                                // 0x93
    hkUint32 m_unk94;                               // 0x94
    hkUint64 m_unk98;                               // 0x98
    hkUint32 m_shapeKeyA;                           // 0xa0
    hkUint32 m_shapeKeyB;                           // 0xa4
    hknpManifoldCollisionCache* m_collisionCache;   // 0xa8
    hknpManifoldCollisionCache* m_manifoldCache;    // 0xb0
    hkUint64 m_unkB8;                               // 0xb8
    hkVector4f m_unkC0;                             // 0xc0
    hkVector4f m_unkD0;                             // 0xd0
    hkVector4f m_massChangerA;                      // 0xe0
    hkVector4f m_massChangerB;                      // 0xf0
};

class hknpModifierManager;
struct hknpSimulationThreadContext;

namespace hknpStreamContactSolverTypes
{
    struct BuildConfig
    {
        hkVector4f m_comA;                          // 0x00
        hkVector4f m_comB;                          // 0x10
        hkRotationf m_orientA;                      // 0x20
        hkRotationf m_orientB;                      // 0x50
        hkSimdFloat32 m_linearRecoveryVel;          // 0x80
        hkSimdFloat32 m_exponentialRecoveryVel;     // 0x90
        hkHalf m_maxImpulse;                        // 0xa0
        hkUint8 m_clipImpulseFraction;              // 0xa2
        hkHalf m_friction;                          // 0xa4
        hkHalf m_staticFrictionExtra;               // 0xa6
        hkHalf m_frictionRhsMultiplier;             // 0xa8
        hkUint32 m_bodyFlags;                       // 0xac
        hkUint16 m_qualityFlags;                    // 0xb0
        const hknpModifierManager* m_modManager;    // 0xb8
        const hknpSimulationThreadContext* m_tc;    // 0xc0
    };
}

class hkp1Lin2AngJacobian
{
public:
    // Q14: stand-in bodies for the Havok jacobian accessors (w components carry the solver scalars)
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setW(rhs); }
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }
    __forceinline const hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }

    hkVector4f m_linear0;                           // 0x00
    hkVector4f m_angular[2];                        // 0x10
};

class hkp2AngJacobian
{
public:
    // Q14: stand-in bodies for the Havok jacobian accessors
    __forceinline void setEffMass(hkSimdFloat32Parameter effMass) { m_angular[0].setW(effMass); }
    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }

    hkVector4f m_angular[2];                        // 0x00
};

namespace StreamContactSolver
{
    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0;              // 0x00
        hkp1Lin2AngJacobian m_jacDir1;              // 0x30
        hkp2AngJacobian m_jacAng;                   // 0x60
        float m_invJac01;                           // 0x80
        float m_maxImpulse;                         // 0x84
        float m_contactRadius;                      // 0x88
        float m_iterativeFriction;                  // 0x8c
    };

    // Q14: stand-in bodies for the solver's inline helpers, written from the instruction sequence
    __forceinline const hkSimdFloat32 el0(hkVector4fParameter v) { return v.getComponent<0>(); }
    __forceinline const hkSimdFloat32 el1(hkVector4fParameter v) { return v.getComponent<1>(); }
    __forceinline const hkSimdFloat32 el2(hkVector4fParameter v) { return v.getComponent<2>(); }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB,
        const hkSimdFloat32& effMassFactor, JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f e0, e1, invMass;
        hkVector4f a0; a0.setMul(jac0->m_angular[0], jac0->m_angular[0]); a0.zeroComponent<3>(); a0.mul(invInertiaA);
        hkVector4f a1; a1.setMul(jac1->m_angular[0], jac1->m_angular[0]); a1.zeroComponent<3>(); a1.mul(invInertiaA);
        if (NUM_DYN == 0)
        {
            hkVector4f b0; b0.setMul(jac0->m_angular[1], jac0->m_angular[1]); b0.zeroComponent<3>(); b0.mul(invInertiaB);
            hkVector4f b1; b1.setMul(jac1->m_angular[1], jac1->m_angular[1]); b1.zeroComponent<3>(); b1.mul(invInertiaB);
            e0.setAdd(a0, b0);
            e1.setAdd(a1, b1);
            invMass.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            e0 = a0;
            e1 = a1;
            invMass = invInertiaA;
        }
        e0.setXYZ_W(e0, invMass);
        e1.setXYZ_W(e1, invMass);
        hkSimdFloat32 m0; m0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, e0.horizontalAdd<4>());
        hkSimdFloat32 m1; m1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, e1.horizontalAdd<4>());
        jac0->setEffMass(m0);
        jac1->setEffMass(m1);
    }

    template <int NUM_DYN, typename JAC>
    __forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor,
        const hkVector4f& angA0, const hkVector4f& angB0, const hkVector4f& angA1, const hkVector4f& angB1,
        JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f jA0; jA0._setRotatedInverseDir(orientA, angA0);
        jac0->m_angular[0] = jA0;
        hkVector4f jA1; jA1._setRotatedInverseDir(orientA, angA1);
        jac1->m_angular[0] = jA1;
        hkVector4f jB0; jB0._setRotatedInverseDir(orientB, angB0);
        jac0->m_angular[1] = jB0;
        hkVector4f jB1; jB1._setRotatedInverseDir(orientB, angB1);
        jac1->m_angular[1] = jB1;
        buildPairEffMass<NUM_DYN, JAC>(invInertiaA, invInertiaB, effMassFactor, jac0, jac1);
    }

    template <int NUM_DYN, int NUM_JAC, typename JAC>
    __forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& normal, const hkSimdFloat32& minDist, const hkVector4f& pos,
        const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& effMassFactor,
        JAC* __restrict jac0, JAC* __restrict jac1)
    {
        hkVector4f armA; armA.setSub(pos, comA);
        armA.addMul(normal, minDist);
        hkVector4f armB; armB.setSub(pos, comB);
        hkVector4f angA0; angA0.setCross(armA, dir0);
        hkVector4f angA1; angA1.setCross(armA, dir1);
        hkVector4f angB0; angB0.setCross(dir0, armB);
        hkVector4f angB1; angB1.setCross(dir1, armB);
        buildPairLinearJac_fromAxes<NUM_DYN, JAC>(orientA, invInertiaA, orientB, invInertiaB, effMassFactor,
            angA0, angB0, angA1, angB1, jac0, jac1);
    }

    template <int NUM_DYN>
    __forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jac0,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jac1, const hkSimdFloat32& effMassFactor,
        hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
    {
        hkVector4f lin; lin.setMul(jac0.m_linear0, jac1.m_linear0);
        hkVector4f angA; angA.setMul(jac0.m_angular[0], jac1.m_angular[0]); angA.mul(invInertiaA);
        hkVector4f linA; linA.setMul(lin, invInertiaA.getW());
        if (NUM_DYN == 0)
        {
            hkVector4f angB; angB.setMul(jac0.m_angular[1], jac1.m_angular[1]); angB.mul(invInertiaB);
            hkVector4f linB; linB.setMul(lin, invInertiaB.getW());
            linA.add(linB);
            angA.add(angB);
        }
        linA.add(angA);
        const hkSimdFloat32 nonDiag = linA.horizontalAdd<3>();
        hkSimdFloat32 a; a.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jac0.getEffMass()); a.mul(effMassFactor);
        hkSimdFloat32 c; c.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(jac1.getEffMass()); c.mul(effMassFactor);
        const hkSimdFloat32 det = c * a - nonDiag * nonDiag;
        hkSimdFloat32 invDet; invDet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effMassFactor, det);
        invA = invDet * c;
        invC = invDet * a;
        invD = -nonDiag * invDet;
    }

    template <int NUM_DYN>
    __forceinline void calcFrictionRhs(const hknpSolverInfo& si,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& tan0, const hkVector4f& tan1,
        const hkSimdFloat32& frictRhsMul, hkVector4f& ioRhs, hkVector4f& rhsOut)
    {
        hkVector4f diffVel, angDiff;
        if (NUM_DYN == 0)
        {
            hkVector4f armA; armA.setSub(frictPoint, comA);
            hkVector4f armB; armB.setSub(frictPoint, comB);
            hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f velA; velA.setCross(angVelA, armA);
            hkVector4f velB; velB.setCross(angVelB, armB);
            hkVector4f linDiff; linDiff.setSub(prevLinVelA, prevLinVelB);
            angDiff.setSub(angVelA, angVelB);
            diffVel.setAdd(velA, linDiff);
            diffVel.sub(velB);
        }
        else
        {
            hkVector4f armA; armA.setSub(frictPoint, comA);
            hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
            hkVector4f velA; velA.setCross(angVelA, armA);
            diffVel.setAdd(velA, prevLinVelA);
            angDiff = angVelA;
        }
        const hkSimdFloat32 oldAngRhs = ioRhs.getComponent<3>();
        ioRhs.addMul(diffVel, si.m_deltaTime);
        ioRhs.mul(frictRhsMul);
        hkVector4f planeRhs; planeRhs.setSubMul(ioRhs, frictNormal, ioRhs.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (angDiff.dot<3>(frictNormal) * si.m_deltaTime + oldAngRhs) * frictRhsMul;
        rhsOut.set(planeRhs.dot<3>(tan0), planeRhs.dot<3>(tan1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhsOut.mul(si.m_frictionRhsFactor);
        ioRhs.setXYZ_W(planeRhs, angRhs);
    }

    template <int NUM_DYN>
    __forceinline void calcAngEffMass(const hkVector4f& jacA, const hkVector4f& invInertiaA,
        const hkVector4f& jacB, const hkVector4f& invInertiaB, const hkSimdFloat32& effMassFactor, hkSimdFloat32& jacEffm)
    {
        hkVector4f a; a.setMul(jacA, jacA); a.zeroComponent<3>();
        hkVector4f e; e.setMul(a, invInertiaA);
        if (NUM_DYN == 0)
        {
            hkVector4f b; b.setMul(jacB, jacB); b.zeroComponent<3>(); b.mul(invInertiaB);
            e.add(b);
        }
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effMassFactor, e.horizontalAdd<3>());
    }

    template <int NUM_DYN>
    __forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& direction, const hkSimdFloat32& effMassFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f angA, angB;
        hkVector4f neg; neg.setNeg<4>(direction);
        angA._setRotatedInverseDir(orientA, direction);
        if (NUM_DYN == 0)
        {
            angB._setRotatedInverseDir(orientB, neg);
        }
        else
        {
            angB.setZero();
        }
        angA.store<4>(reinterpret_cast<hkReal*>(jacAngA));
        angB.store<4>(reinterpret_cast<hkReal*>(jacAngB));
        calcAngEffMass<NUM_DYN>(angA, invInertiaA, angB, invInertiaB, effMassFactor, jacEffm);
    }

    __forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& center)
    {
        center.setZero();
        const int numPoints = manifold->m_numPoints;
        for (int i = 0; i < numPoints; i++)
        {
            center.add(manifold->m_positions[i]);
        }
        hkSimdFloat32 n; n.setFromInt32(numPoints);
        hkSimdFloat32 invN; invN.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(n);
        center.mul(invN);
    }

    __forceinline const hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, hkVector4fParameter center)
    {
        hkVector4f d; d.setSub(center, manifold->m_positions[0]);
        const hkSimdFloat32 r2 = d.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        return r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    }

    template <int NUM_DYN>
    void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg,
        const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
    {
        hkVector4f frictApplyNormal; frictApplyNormal.m_quad = manifold->m_normal.m_quad;
        hkSimdFloat32 frictContactRadius;
        hkVector4f frictApplyPoint; calcFrictCenter(manifold, frictApplyPoint);
        frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

        const float frictRhsMultiplier = bcfg.m_frictionRhsMultiplier.getReal();
        float friction; bcfg.m_friction.store(&friction);
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMultiplier;
        const float invNumSteps = si.m_invNumSteps;
        const float invNumMicroSteps = si.m_invNumMicroSteps;
        const float impulsePerStep = sumImpulses * invNumSteps * invNumMicroSteps;
        jfOut->m_iterativeFriction = friction;
        jfOut->m_maxImpulse = impulsePerStep * jfOut->m_iterativeFriction;
        frictContactRadius.store<1>(&jfOut->m_contactRadius);

        hkVector4f& tan0 = jfOut->m_jacDir0.m_linear0;
        hkVector4f& tan1 = jfOut->m_jacDir1.m_linear0;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, tan0, tan1);

        hkVector4f frictRhs;
        {
            hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
            calcFrictionRhs<NUM_DYN>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA,
                bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
                frictApplyPoint, frictApplyNormal, tan0, tan1, frictRhsMul, *integratedFrictionRhs, frictRhs);
        }

        const hkSimdFloat32& effMassFactor = si.m_damping;
        {
            hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
            buildPairLinearJac_samePos<NUM_DYN, 1, hkp1Lin2AngJacobian>(bcfg.m_comA, bcfg.m_orientA, invInertiaA,
                bcfg.m_comB, bcfg.m_orientB, invInertiaB, frictApplyNormal, minDist, frictApplyPoint,
                tan0, tan1, effMassFactor, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
        }
        jfOut->m_jacDir0.setRHS(el0(frictRhs));
        jfOut->m_jacDir1.setRHS(el1(frictRhs));

        {
            hkSimdFloat32 invA, invC, invD;
            calcEffMassBlock2D<NUM_DYN>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, effMassFactor, invA, invC, invD);
            jfOut->m_jacDir0.setUserValue(invA);
            jfOut->m_jacDir1.setUserValue(invC);
            invD.store<1>(&jfOut->m_invJac01);
        }

        {
            hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
            const hkSimdFloat32 angFactor = invRadius * effMassFactor;
            hkSimdFloat32 jacEffm;
            calcAngularJac<NUM_DYN>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, angFactor,
                &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
            jfOut->m_jacAng.setEffMass(jacEffm);
            jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
        }
    }

    // src: PC_PDB_2019 0x1416c4ef0
    template void buildJac3dFriction<0>(const hknpSolverInfo& si, const hknpManifold* manifold,
        const hknpStreamContactSolverTypes::BuildConfig& bcfg,
        const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut);
}
}   // namespace f4m_1416c4ef0

// @f4 0x1416c5860
// StreamContactSolver::buildLinearRhs<1,StreamContactSolver::JacAngular>   hknpstreamcontactsolver.cpp:1580
namespace f4m_1416c5870 {
struct hknpManifold
{
    hkUint8 pad00[0x10];
    hkVector4f m_normal;                            // 0x10
    hkUint8 pad20[0x10];
    hkReal m_distances[4];                          // 0x30
    hkUint8 pad40[0xc0];
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5870
    template <>
    void buildLinearRhs<1, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, prevLinVelA);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;


        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace f4m_1416c5870

// @f4 0x1416c5a30
// StreamContactSolver::buildLinearRhs<0,StreamContactSolver::JacAngular>   hknpstreamcontactsolver.cpp:1580
namespace f4m_1416c5a40 {
struct hknpManifold
{
    hkUint8 pad00[0x10];
    hkVector4f m_normal;                            // 0x10
    hkUint8 pad20[0x10];
    hkReal m_distances[4];                          // 0x30
    hkUint8 pad40[0xc0];
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    template <int N, typename T>
    void buildLinearRhs(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, T* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss);

    // src: PC_PDB_2019 0x1416c5a40
    template <>
    void buildLinearRhs<0, JacAngular>(const hknpSolverInfo& si, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
        hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB, const hknpManifold& manifold, hkUint8 reset,
        hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel, int pi, JacAngular* ja,
        hkReal* __restrict distanceOffsets, hkReal* __restrict prevFrameRhss)
    {
        hkVector4f dv; dv.setSub(prevLinVelA, prevLinVelB);
        hkVector4f angVel; angVel.setMul(ja->m_angular[0], prevAngVelA);
        hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
        hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
        hkVector4f angVelB; angVelB.setMul(ja->m_angular[1], prevAngVelB);
        angVel.setAdd(angVelB, angVel);
        hkVector4f linVel; linVel.setMul(manifold.m_normal, dv);
        hkSimdFloat32 rhs; rhs.load<1>(&manifold.m_distances[pi]);

        hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;



        hkSimdFloat32 dpv0;
        if (!reset)
        {
            dpv0 = (linVel.horizontalAdd<3>() + angVel.horizontalAdd<3>()) * si.m_deltaTime + prevRhs;
        }
        else
        {
            dpv0 = prevRhs;
        }

        const hkSimdFloat32 minOffset = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset < minOffset || !(rhs > dpv0 - maxRecov))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 factor;
            if (!reset)
            {
                factor.setMin(expRecovVel * distOffset, maxRecov);
            }
            else
            {
                hkSimdFloat32 f; f.setMin(expRecovVel * rhs, maxRecov);
                factor.setMax(zero, f);
            }
            const hkSimdFloat32 lowRhs = rhs - factor;
            hkSimdFloat32 clamped; clamped.setMin(dpv0, zero);
            const hkSimdFloat32 limit = factor * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
            const hkSimdFloat32 gap = rhs - distOffset;
            hkSimdFloat32 newOffset = distOffset + factor;
            const hkSimdFloat32 excess = clamped - gap;
            hkSimdFloat32 corr; corr.setSelect(limit.less(excess), excess, zero);
            newOffset = newOffset - corr;
            newOffset.setMax(newOffset, lowRhs);
            rhs = gap - factor;
            distOffset.setMin(newOffset, minOffset);
            rhs = rhs + corr;
        }

        distOffset.store<1>(&distanceOffsets[pi]);
        rhs.store<1>(&prevFrameRhss[pi]);
        const hkSimdFloat32 negRhsFactor = -si.m_rhsFactor;
        ja->m_angular[1].setW(negRhsFactor * rhs);
    }
}
}   // namespace f4m_1416c5a40

// @f4 0x1416c5c30
// StreamContactSolver::buildPairEffMass<1,StreamContactSolver::JacAngular>   hknpstreamcontactsolver.cpp:1201
namespace f4m_1416c5c40 {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5c40
    template <>
    void buildPairEffMass<1, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace f4m_1416c5c40

// @f4 0x1416c5d40
// StreamContactSolver::buildPairEffMass<1,hkp1Lin2AngJacobian>   hknpstreamcontactsolver.cpp:1201
namespace f4m_1416c5d50 {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5d50
    template <>
    void buildPairEffMass<1, hkp1Lin2AngJacobian>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        hkVector4f sm = invInertiaA;
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace f4m_1416c5d50

// @f4 0x1416c5e50
// StreamContactSolver::buildPairEffMass<0,StreamContactSolver::JacAngular>   hknpstreamcontactsolver.cpp:1201
namespace f4m_1416c5e60 {
namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5e60
    template <>
    void buildPairEffMass<0, JacAngular>(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        JacAngular* __restrict ja0,
        JacAngular* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
        angB0.mul(invInertiaB);
        effm0.add(angB0);
        hkVector4f effm1; effm1.setMul(angA1, invInertiaA);
        angB1.mul(invInertiaB);
        effm1.add(angB1);
        hkVector4f sm; sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }
}
}   // namespace f4m_1416c5e60

// @f4 0x1416c5f90
// StreamContactSolver::buildPairEffMass<0,hkp1Lin2AngJacobian>   hknpstreamcontactsolver.cpp:1201
namespace f4m_1416c5fa0 {
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int T, class Jacobian>
    void buildPairEffMass(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        Jacobian* __restrict ja0,
        Jacobian* __restrict ja1);

    // src: PC_PDB_2019 0x1416c5fa0
    template <>
    void buildPairEffMass<0, hkp1Lin2AngJacobian>(
        hkVector4f const& invInertiaA,
        hkVector4f const& invInertiaB,
        hkSimdFloat32 const& effmFactor,
        hkp1Lin2AngJacobian* __restrict ja0,
        hkp1Lin2AngJacobian* __restrict ja1)
    {
        hkVector4f angA0;
        angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]);
        angA0.zeroComponent<3>();
        angA0.mul(invInertiaA);

        hkVector4f angB0;
        angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        angB0.zeroComponent<3>();
        angB0.mul(invInertiaB);

        hkVector4f angA1;
        angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]);
        angA1.zeroComponent<3>();
        angA1.mul(invInertiaA);

        hkVector4f angB1;
        angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        angB1.zeroComponent<3>();
        angB1.mul(invInertiaB);

        hkVector4f effm0 = angB0;
        effm0.add(angA0);
        hkVector4f effm1 = angB1;
        effm1.add(angA1);

        hkVector4f sm;
        sm.setAdd(invInertiaA, invInertiaB);
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 e0;
        e0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 e1;
        e1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(e0);
        ja1->setEffMass(e1);
    }
}
}   // namespace f4m_1416c5fa0

// @f4 0x1416c7a60
// StreamContactSolver::calcAngularJac<0>   hknpstreamcontactsolver.cpp:1358
namespace f4m_1416c7a70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    template <int N>
    __forceinline void calcEffMass(
        hkVector4fParameter jacAngA, hkVector4fParameter invInertiaA,
        hkVector4fParameter jacAngB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor, hkSimdFloat32& jacEffm)
    {
        hkVector4f angA; angA.setMul(jacAngA, jacAngA); angA.zeroComponent<3>();
        hkVector4f effm; effm.setMul(angA, invInertiaA);
        if (N == 0)
        {
            hkVector4f angB; angB.setMul(jacAngB, jacAngB); angB.zeroComponent<3>();
            angB.mul(invInertiaB);
            effm.add(angB);
        }
        jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm.horizontalAdd<3>());
    }

    template <int N>
    void calcAngularJac(
        const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& direction, const hkSimdFloat32& effmFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
    {
        hkVector4f negDir; negDir.setNeg<4>(direction);
        hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, direction);
        *jacAngA = angAxisAL;
        hkVector4f angAxisBL;
        if (N == 0)
        {
            angAxisBL._setRotatedInverseDir(orientB, negDir);
        }
        else
        {
            angAxisBL.setZero();
        }
        *jacAngB = angAxisBL;
        calcEffMass<N>(angAxisAL, invInertiaA, angAxisBL, invInertiaB, effmFactor, jacEffm);
    }

    // src: PC_PDB_2019 0x1416c7a70
    template void calcAngularJac<0>(
        const hkRotationf& orientA, const hkVector4f& invInertiaA,
        const hkRotationf& orientB, const hkVector4f& invInertiaB,
        const hkVector4f& direction, const hkSimdFloat32& effmFactor,
        hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm);
}
}   // namespace f4m_1416c7a70

// @f4 0x1416c7d80
// StreamContactSolver::calcEffMassBlock2D<1>   hknpstreamcontactsolver.cpp:1380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c7d90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    hkSimdFloat32 getEffMassSr() const {
        return m_angular[0].getComponent<3>();
    }
};

namespace StreamContactSolver {

template <int N>
static inline hkSimdFloat32 calcNonDiag(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB)
{
    (void)invInertiaB;
    hkVector4f lin;
    lin.setMul(jacA.m_linear0, jacB.m_linear0);
    lin.setMul(invInertiaA.getComponent<3>(), lin);

    hkVector4f ang;
    ang.setMul(jacB.m_angular[0], jacA.m_angular[0]);
    ang.mul(invInertiaA);

    hkVector4f sum;
    sum.setAdd(lin, ang);
    return sum.horizontalAdd<3>();
}

template <int N>
void calcEffMassBlock2D(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD);

// src: PC_PDB_2019 0x1416c7d90
template <>
void calcEffMassBlock2D<1>(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD)
{
    hkSimdFloat32 nonDiag = calcNonDiag<1>(invInertiaA, jacA, invInertiaB, jacB);
    hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet;
    idet.setDiv(effmFactor, det);

    invA = idet * b;
    invC = idet * a;
    invD = (-nonDiag) * idet;
}

} // namespace StreamContactSolver
}   // namespace f4m_1416c7d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c7e90
// StreamContactSolver::calcEffMassBlock2D<0>   hknpstreamcontactsolver.cpp:1380
namespace f4m_1416c7ea0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline const hkSimdFloat32 getEffMassSr() const
    {
        return m_angular[0].getW();
    }
};

namespace StreamContactSolver
{
    __forceinline const hkSimdFloat32 reciprocal(hkSimdFloat32Parameter x)
    {
        hkSimdFloat32 r; r.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(x);
        return r;
    }

    template <int N>
    __forceinline const hkSimdFloat32 calcNonDiag(
        hkVector4fParameter invInertiaA, const hkp1Lin2AngJacobian& jacA,
        hkVector4fParameter invInertiaB, const hkp1Lin2AngJacobian& jacB)
    {
        hkVector4f lin; lin.setMul(jacA.m_linear0, jacB.m_linear0);
        hkVector4f angA; angA.setMul(jacA.m_angular[0], jacB.m_angular[0]);
        angA.mul(invInertiaA);
        hkVector4f linA; linA.setMul(lin, invInertiaA.getW());
        if (N == 0)
        {
            hkVector4f angB; angB.setMul(jacA.m_angular[1], jacB.m_angular[1]);
            angB.mul(invInertiaB);
            angA.add(angB);
            hkVector4f linB; linB.setMul(lin, invInertiaB.getW());
            linA.add(linB);
        }
        angA.add(linA);
        return angA.horizontalAdd<3>();
    }

    template <int N>
    void calcEffMassBlock2D(
        const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
        const hkSimdFloat32& effmFactor,
        hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
    {
        const hkSimdFloat32 nonDiag = calcNonDiag<N>(invInertiaA, jacA, invInertiaB, jacB);
        const hkSimdFloat32 a = effmFactor * reciprocal(jacA.getEffMassSr());
        const hkSimdFloat32 b = effmFactor * reciprocal(jacB.getEffMassSr());
        const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
        hkSimdFloat32 idet; idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
        invA = idet * b;
        invC = idet * a;
        invD = -nonDiag * idet;
    }

    // src: PC_PDB_2019 0x1416c7ea0
    template void calcEffMassBlock2D<0>(
        const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA,
        const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
        const hkSimdFloat32& effmFactor,
        hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD);
}
}   // namespace f4m_1416c7ea0

// @f4 0x1416c8180
// StreamContactSolver::calcFrictionRhs<0>   hknpstreamcontactsolver.cpp:1606
namespace f4m_1416c8190 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    template <int N>
    void calcFrictionRhs(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs)
    {
        hkVector4f armA; armA.setSub(frictPoint, comA);
        hkVector4f armB; armB.setSub(frictPoint, comB);
        hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
        hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
        hkVector4f diffAngVel; diffAngVel.setSub(angVelA, angVelB);
        hkVector4f va; va.setCross(angVelA, armA);
        hkVector4f vb; vb.setCross(angVelB, armB);
        hkVector4f diffVel; diffVel.setSub(prevLinVelA, prevLinVelB);
        diffVel.add(va);
        diffVel.sub(vb);
        const hkSimdFloat32 oldAngRhs = ioRhsVec.getW();
        ioRhsVec.addMul(diffVel, solverInfo.m_deltaTime);
        ioRhsVec.mul(frictRhsMultiplier);
        hkVector4f planeRhsVec; planeRhsVec.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (oldAngRhs + frictNormal.dot<3>(diffAngVel) * solverInfo.m_deltaTime) * frictRhsMultiplier;
        rhs.set(frictTan1.dot<3>(planeRhsVec), frictTan2.dot<3>(planeRhsVec), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhs.mul(solverInfo.m_frictionRhsFactor);
        ioRhsVec.setXYZ_W(planeRhsVec, angRhs);
    }

    // src: PC_PDB_2019 0x1416c8190
    template void calcFrictionRhs<0>(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs);
}
}   // namespace f4m_1416c8190

// @f4 0x1416c8460
// StreamContactSolver::calcLinearJac<0>   hknpstreamcontactsolver.cpp:1329
namespace f4m_1416c8470 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
	template <int N>
	__forceinline void calcEffMass(const hkVector4f& angAxisA, const hkVector4f& invInertiaA, const hkVector4f& angAxisB, const hkVector4f& invInertiaB, const hkSimdFloat32& effmFactor, hkSimdFloat32& jacEffm)
	{
		hkVector4f sqA; sqA.setMul(angAxisA, angAxisA); sqA.zeroComponent<3>();
		hkVector4f sum; sum.setMul(sqA, invInertiaA);
		hkVector4f invMass;
		if (N == 0)
		{
			hkVector4f sqB; sqB.setMul(angAxisB, angAxisB); sqB.zeroComponent<3>();
			sum.addMul(sqB, invInertiaB);
			invMass.setAdd(invInertiaA, invInertiaB);
		}
		else
		{
			invMass = invInertiaA;
		}
		sum.setW(invMass);
		jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum.horizontalAdd<4>());
	}

	template <int N>
	void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB, const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor, hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
	{
		hkVector4f armB;
		hkVector4f angAxisBL;
		hkVector4f armA;
		armA.setSub(position, comA);
		armB.setSub(position, comB);
		hkVector4f angAxisAL;
		angAxisAL.setCross(armA, direction);
		angAxisBL.setCross(direction, armB);
		hkVector4f angAxisA;
		angAxisA._setRotatedInverseDir(orientA, angAxisAL);
		hkVector4f angAxisB;
		angAxisB._setRotatedInverseDir(orientB, angAxisBL);
		*jacAngA = angAxisA;
		if (N == 0) { *jacAngB = angAxisB; } else { jacAngB->setZero(); }
		calcEffMass<N>(angAxisA, invInertiaA, angAxisB, invInertiaB, effmFactor, jacEffm);
	}
}

// src: PC_PDB_2019 0x1416c8470
template void StreamContactSolver::calcLinearJac<0>(const hkVector4f&, const hkRotationf&, const hkVector4f&, const hkVector4f&, const hkRotationf&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkSimdFloat32&, hkVector4f* __restrict, hkVector4f* __restrict, hkSimdFloat32&);
}   // namespace f4m_1416c8470

// @f4 0x1416c85f0
// StreamContactSolver::calcLinearRhs<StreamContactSolver::JacAngular>   hknpstreamcontactsolver.cpp:1481
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416c8600 {
#define g_vectorfConstants g_143828450

// src: PC_PDB_2019 0x1416c8600

typedef struct
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
} hknpSolverInfo;

namespace StreamContactSolver
{
    typedef struct
    {
        hkVector4f m_angular[2];
    } JacAngular;

    template <typename T>
    void calcLinearRhs(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        T const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut)
    {
        hkSimdFloat32 linRecoveryDist = (si.m_unitScale * si.m_deltaTime) * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 estimRhs;
        if (!reset)
        {
            estimRhs = prevVel * si.m_deltaTime + prevRhs;
        }
        else
        {
            estimRhs = prevRhs;
        }
        hkSimdFloat32 secondOrderThreshold = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset >= secondOrderThreshold && dist > estimRhs - linRecoveryDist)
        {
            *rhsOut = dist;
        }
        else
        {
            hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 recoveryDist;
            if (!reset)
            {
                recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
            }
            else
            {
                recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
                recoveryDist.setMax(zero, recoveryDist);
            }

            hkSimdFloat32 negEstimRhs;
            negEstimRhs.setMin(estimRhs, zero);

            hkSimdFloat32 rhs;
            rhs.setSub(dist, distOffset);
            hkSimdFloat32 secondOrderError = negEstimRhs - rhs;
            rhs.sub(recoveryDist);

            secondOrderError.setSelect(
                secondOrderError.greater(recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + linRecoveryDist),
                secondOrderError,
                zero);

            distOffset.setMax(distOffset + recoveryDist - secondOrderError, dist - recoveryDist);
            distOffset.setMin(distOffset, secondOrderThreshold);
            *distOffsetInOut = distOffset;
            *rhsOut = rhs + secondOrderError;
        }
    }

    template void calcLinearRhs<JacAngular>(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        JacAngular const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut);
}
}   // namespace f4m_1416c8600
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416c8d20
// hknpConstraintSolver::iterateAllocateTemps<hknpCsContactJacRange,void (__cdecl*)(hknpCsContactJacRange *,hknpCsUint8Writer *)>   hknpconstraintsolver.inl:40
namespace f4m_1416c8d30 {
struct Node_1416c8d30
{
    uint64_t unk00;
    uint64_t unk08;
    Node_1416c8d30* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback_1416c8d30)(Node_1416c8d30* node, void* arg);

Node_1416c8d30* hknpConstraintSolver_iterateAllocateTemps(Callback_1416c8d30 callback, Node_1416c8d30* node, void* arg)
{
    uint8_t key = node->key;

    while (node != 0)
    {
        if (callback != 0)
            callback(node, arg);

        node = node->next;
        if (node == 0 || node->key != key)
            break;
    }

    return node;
}
}   // namespace f4m_1416c8d30

// @f4 0x1416c9550
// StreamContactSolver::solve3dFriction<0>   hknpstreamcontactsolver.cpp:1171
namespace f4m_1416c9560 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416c9560 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int DAT_142dc0c58[];

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019
class hknpSolverVelocity;

// src: PC_PDB_2019 0x1416c9560
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const hknpStreamContactJacobian* jh, int offset)
	{
		return (T*)((char*)jh + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return DAT_142dc0c58[frictionType];
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return (int)sizeof(hknpStreamContactJacobian) + (numPoints << 5) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getW());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getW()); }
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		linVelA.addMul(linfA, impulse);
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY)
		{
			angfB.setMul(angular[1], invMassB);
		}
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel; vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(jac.m_angular[1], angVelB);
			a.add(b);
		}
		hkSimdFloat32 vel; vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY)
		{
			velAminusB = accum.m_linVelA;
		}
		else
		{
			velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
		}
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	// src: PC_PDB_2019
	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			// Q14: evaluated before setMin/setMax to match disassembly order (rsqrtps before minps/maxps; PC_PDB_2019 places sqrtInverse after setMax).
			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	// src: PC_PDB_2019 0x1416c9560
	template <bool ONE_BODY>
	void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	template void solve3dFriction<false>(const hknpSolverStep&, const hknpStreamContactJacobian*, const Jac3dFriction*, VelocityAccumulator&, SolveStateHdr*);
}
}   // namespace f4m_1416c9560

// @f4 0x1416c9ec0
// StreamContactSolver::solve3dFrictionOrig<0>   hknpstreamcontactsolver.cpp:1067
namespace f4m_1416c9ed0 {
// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416c9ed0 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

extern const int DAT_142dc0c58[];

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019
class hknpSolverVelocity;

// src: PC_PDB_2019 0x1416c9ed0
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const hknpStreamContactJacobian* jh, int offset)
	{
		return (T*)((char*)jh + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return DAT_142dc0c58[frictionType];
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return (int)sizeof(hknpStreamContactJacobian) + (numPoints << 5) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getW());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getW()); }
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		linVelA.addMul(linfA, impulse);
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY)
		{
			angfB.setMul(angular[1], invMassB);
		}
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel; vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(jac.m_angular[1], angVelB);
			a.add(b);
		}
		hkSimdFloat32 vel; vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY)
		{
			velAminusB = accum.m_linVelA;
		}
		else
		{
			velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
		}
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	// src: PC_PDB_2019 0x1416c9ed0
	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			// Q14: evaluated before setMin/setMax to match disassembly order (rsqrtps before minps/maxps; PC_PDB_2019 places sqrtInverse after setMax).
			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	template void solve3dFrictionOrig<false>(const hknpSolverStep&, const hknpStreamContactJacobian*, const Jac3dFriction*, const hkSimdFloat32&, VelocityAccumulator&, SolveStateHdr*);
}
}   // namespace f4m_1416c9ed0

// @f4 0x1416cac80
// StreamContactSolver::solveContact<1,1,0,1,0>   hknpstreamcontactsolver.cpp:2212
namespace f4m_1416cac90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, hkVector4f.h (hkVector4f / hkSimdFloat32 forms below)
extern int32_t DAT_142dc0c58[]; // src: PC_PDB_2019 0x1416cac90
extern hkSimdFloat32 DAT_143828500; // src: PC_PDB_2019 0x1416cac90
extern hkSimdFloat32 DAT_143828570; // src: PC_PDB_2019 0x1416cac90
extern hkSimdFloat32 DAT_1438285e0; // src: PC_PDB_2019 0x1416cac90

// src: REASONED from the reader, solver velocity and Jacobian accesses at 0x1416cac90.
// The offsets describe the fields used by this specialization.
namespace hkBlockStreamBase
{
    struct Block;

    class Reader
    {
    public:
        const Block* m_currentBlock;              // 0x00
        const char* m_currentByteLocation;        // 0x08
        int m_numElementsToReadInOtherBlocks;     // 0x10
        int m_numElementsToReadInThisBlock;       // 0x14
        const void* advanceAndAccessNext(int size)
        {
            if (--m_numElementsToReadInThisBlock > 0)
            {
                m_currentByteLocation += size;
                return m_currentByteLocation;
            }
            return advanceToNewBlock();
        }
    protected:
        const void* advanceToNewBlock(); // src: PC_PDB_2019 0x14175e5b0
    };
}

template <typename T>
class hkBlockStream
{
public:
    class Reader : public hkBlockStreamBase::Reader
    {
    };
};

struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;                  // 0x00
    hkUint8 unknown008[8];                        // 0x08
    hkSimdFloat32 m_intregratePositionFactor;     // 0x10
    int m_flags;                                  // 0x20
    hkUint8 unknown024[12];                       // 0x24
    unsigned int isLastIteration() const
    {
        return m_flags & 2;
    }
};

class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];                    // 0x00
    float m_angularVelocity[3];                   // 0x0c
    hkHalf m_invInertiaTensor[3];                 // 0x18
    hkHalf m_invMassIntertia;                     // 0x1e
    void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_BYTE_ALIGNED>(m_angularVelocity);
        out.setXYZ_0(out);
    }
    void getInvInertias(hkVector4f& out) const
    {
        hkHalf8Util::unpackSecond(*vector1(), out);
    }
    void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angPerm;
        angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
        hkVector4f merged;
        merged.setXYZ_W(linVel, angPerm);
        *vector0() = merged;
        angPerm.store<2>(&m_angularVelocity[1]);
    }
    hkVector4f* vector0()
    {
        return reinterpret_cast<hkVector4f*>(m_linearVelocity);
    }
    const hkVector4f* vector0() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    hkVector4f* vector1()
    {
        return reinterpret_cast<hkVector4f*>(&m_angularVelocity[1]);
    }
    const hkVector4f* vector1() const
    {
        return reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]);
    }
};

class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

typedef hkUint32 hknpBodyId;

struct hknpStreamContactJacobian
{
    hkUint8 m_type;                               // 0x00
    hkUint8 m_flags;                              // 0x01
    hkUint8 m_numPoints;                          // 0x02
    hkUint8 m_frictionType;                       // 0x03
    hkUint8 m_modTypes;                           // 0x04
    hkUint8 m_manifoldType;                       // 0x05
    hkUint8 m_clipImpulseFraction;                // 0x06
    hkUint8 m_padding0;                           // 0x07
    hknpBodyId m_bodyA;                           // 0x08
    hknpBodyId m_bodyB;                           // 0x0c
    hkUint32 m_solverVelIdA;                      // 0x10
    hkUint32 m_solverVelIdB;                      // 0x14
    float m_clipMaxImpulse;                       // 0x18
    hkUint32 m_padding1;                          // 0x1c
    hkVector4f m_normal;                          // 0x20
    hkPackedUnitVector<3> m_contactPlaneNormal;   // 0x30
    hkUint16 m_padding2;                          // 0x36
    void* m_manifoldCache;                        // 0x38
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }

    inline const hkSimdFloat32 getEffMassSr() const
    {
        return m_angular[0].getW();
    }

    inline void setRHS(hkSimdFloat32Parameter rhs)
    {
        m_linear0.setW(rhs);
    }

    inline void setUserValue(hkSimdFloat32Parameter v)
    {
        m_angular[1].setW(v);
    }
};

class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }

    inline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getW(); }
    inline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getW(); }

    inline void setAngularRhs(hkSimdFloat32Parameter rhs)
    {
        m_angular[1].setW(rhs);
    }
};

namespace StreamContactSolver
{
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;        // 0x00
        hkSimdFloat32 maxImpulseToAppply;         // 0x10
        float sumUnclipped;                       // 0x20
        float sumClipped;                         // 0x24
        hkUint32 wasClipped;                      // 0x28
        bool hasModifier;                         // 0x2c
        bool enableSticky;                        // 0x2d
        hkUint8 unknown02e[2];                    // 0x2e
        void init(const hknpStreamContactJacobian& header)
        {
            enableSticky = ((header.m_flags >> 2) & 1) != 0;
        }
        void clipBelow(const hkSimdFloat32& impulse, hkSimdFloat32& correction) const
        {
            hkSimdFloat32 lower;
            lower.setZero();
            if (enableSticky)
            {
                lower = -impulse;
            }
            correction.setMax(lower, correction);
        }
    };

    struct SolveStateHdr
    {
        float m_frictionMultiplier;               // 0x00
        float m_normalImpulses[16];               // 0x04
    };

    struct Stats
    {
        hkUint8 unknown000[8];                    // 0x00
    };

    struct Jac3dFriction
    {
        hkp1Lin2AngJacobian m_jacDir0;              // 0x00
        hkp1Lin2AngJacobian m_jacDir1;              // 0x30
        hkp2AngJacobian m_jacAng;                   // 0x60
        hkReal m_invJac01;                          // 0x80
        hkReal m_maxImpulse;                        // 0x84
        hkReal m_contactRadius;                     // 0x88
        hkReal m_iterativeFriction;                 // 0x8c
    };

    struct PairVelocities
    {
        hkVector4f m_angularVelocityA;            // 0x00
        hkVector4f m_angularVelocityB;            // 0x10
        hkVector4f m_linearVelocityA;             // 0x20
        hkVector4f m_linearVelocityB;             // 0x30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                    // 0x40
        hkVector4f m_invMassB;                    // 0x50
        hknpSolverVelocity* m_velA;               // 0x60
        hknpSolverVelocity* m_velB;               // 0x68
        hkSimdFloat32 m_iterSumImpulses;          // 0x70
        hkSimdFloat32 m_iterSumImpulsesB;
        void read(hknpSolverVelocity* velA)
        {
            m_velA = velA;
            velA->getAngularVelocity(m_angularVelocityA);
            m_linearVelocityA = *reinterpret_cast<const hkVector4f*>(velA->m_linearVelocity);
            velA->getInvInertias(m_invMassA);
            m_iterSumImpulses.setZero();
        }
        void applyImpulse(const hkVector4f& linear, const hkVector4f& angular, hkSimdFloat32Parameter impulse)
        {
            hkVector4f mass; mass.setBroadcast<3>(m_invMassA);
            hkVector4f ang = angular; ang.mul(m_invMassA);
            hkVector4f lin; lin = mass; lin.mul(linear);
            lin.mul(impulse); m_linearVelocityA.add(lin);
            m_angularVelocityA.addMul(ang, impulse);
        }
        void applyAngularImpulse(const hkVector4f& axis, hkSimdFloat32Parameter impulse)
        {
            hkVector4f ang = m_invMassA; ang.mul(axis);
            m_angularVelocityA.addMul(ang, impulse);
        }
        void write()
        {
            m_velA->setVelocity(m_linearVelocityA, m_angularVelocityA);
        }
    };

    struct ConvergeState
    {
        hkSimdFloat32 m_maxImpulse;
        void reset()
        {
            m_maxImpulse.setZero();
        }
        void update(const hkSimdFloat32& dv)
        {
            m_maxImpulse.setMax(m_maxImpulse, dv);
        }
        bool operator>=(const hkSimdFloat32& value) const
        {
            return m_maxImpulse >= value;
        }
    };

    struct JacModHdr
    {
        hkUint8 unknown000[4];                    // 0x00
        hkUint8 unknown004;                       // 0x04
    };

    inline int sizeOfUpToFriction(const hknpStreamContactJacobian& header)
    {
        return (header.m_numPoints + 2) * 32;
    }

    inline const Jac3dFriction* frictionOf(const hknpStreamContactJacobian& header)
    {
        return reinterpret_cast<const Jac3dFriction*>(reinterpret_cast<const char*>(&header) + sizeOfUpToFriction(header));
    }

    inline const JacModHdr* getJacModHdr(const hknpStreamContactJacobian& header)
    {
        return reinterpret_cast<const JacModHdr*>(reinterpret_cast<const char*>(&header) + (sizeOfUpToFriction(header) + DAT_142dc0c58[header.m_frictionType]));
    }

    struct JacModInertiaFactor
    {
        hkHalf m_inertiaFactors[8];               // 0x00
    };

    inline const JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactJacobian& header)
    {
        const JacModHdr* jmh = getJacModHdr(header);
        int offset = int(((hkUlong(jmh->unknown004) << 3) & 16)) + (jmh->unknown004 ? 16 : 0);
        return reinterpret_cast<const JacModInertiaFactor*>(reinterpret_cast<const char*>(jmh) + offset);
    }

    inline const hkVector4f* getJacModSurfaceVel(const hknpStreamContactJacobian& header)
    {
        const JacModHdr* jmh = getJacModHdr(header);
        return reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(jmh) + (jmh->unknown004 ? 16 : 0));
    }

    __forceinline unsigned sizeOfJacModData(hkUint8 flags)
    {
        return (((flags & 0x1c) ? 16 : 0) + ((hkUlong(flags) << 3) & 16)) + (16 + int(((hkUlong(flags) << 4) & 16)));
    }

    __forceinline int sizeOf(const hknpStreamContactJacobian& header)
    {
        const int frictionBytes = DAT_142dc0c58[header.m_frictionType];
        unsigned modifiers = 0; if (header.m_modTypes) modifiers = sizeOfJacModData(header.m_modTypes);
        return int(frictionBytes + sizeOfUpToFriction(header) + modifiers);
    }

    inline void modify(VelocityAccumulator& accum, const hknpStreamContactJacobian& header)
    {
        const JacModInertiaFactor* jmif = getJacModInertiaFactor(header);
        hkVector4f factors;
        factors.load<4>(jmif->m_inertiaFactors);
        accum.m_invMassA.mul(factors);
    }

    inline void applyNormalImpulse(VelocityAccumulator& accum, const hkp2AngJacobian& aj, const hkVector4f& normal, const hkSimdFloat32& impulseApplied)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulseApplied);
        hkVector4f linImp;
        linImp.setBroadcast<3>(impA);
        linImp.mul(normal);
        accum.m_linearVelocityA.add(linImp);
        hkVector4f angImp;
        angImp.setMul(impA, aj.m_angular[0]);
        accum.m_angularVelocityA.add(angImp);
    }


    inline hkSimdFloat32 calcNormalVelDiff(const VelocityAccumulator& accum, const hkp2AngJacobian& aj, const hkVector4f& normal)
    {
        hkVector4f a; a.setMul(accum.m_angularVelocityA, aj.m_angular[0]);
        hkVector4f c; c.setMul(normal, accum.m_linearVelocityA);
        a.add(c);
        hkSimdFloat32 dv; dv.setSub(aj.getUserValueSr(), a.horizontalAdd<3>());
        return dv;
    }

    __forceinline void solveNormal(VelocityAccumulator& accum, const hkp2AngJacobian& aj, const hkVector4f& normal, int pi, SolveStateHdr* state, ImpulseClipper& clipper, ConvergeState* converge)
    {
        hkSimdFloat32 dv = calcNormalVelDiff(accum, aj, normal);
        float& stateImpulse = state->m_normalImpulses[pi]; hkSimdFloat32 impulse; impulse.load<1>(&stateImpulse);
        if (converge != 0)
        {
            converge->update(dv);
        }
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            hkSimdFloat32 impulseApplied = aj.getEffMassSr(); impulseApplied.mul(dv);
            clipper.clipBelow(impulse, impulseApplied);
            impulse.add(impulseApplied);
            impulse.store<1>(&state->m_normalImpulses[pi]);
            applyNormalImpulse(accum, aj, normal, impulseApplied);
            accum.m_iterSumImpulses.add(impulseApplied);
        }
    }

    // Q14: Pass the current angular Jacobian directly to the shared point update.
    // The convergence pass also tracks the maximum normal velocity difference.
    __forceinline void solveNormals(VelocityAccumulator& accum, const hknpStreamContactJacobian* header, SolveStateHdr* state, ImpulseClipper& clipper, ConvergeState* converge)
    {
        const hkp2AngJacobian* point = reinterpret_cast<const hkp2AngJacobian*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; ++pi, ++point)
        {
            solveNormal(accum, *point, header->m_normal, pi, state, clipper, converge);
        }
    }

    inline const hkSimdFloat32 projectedVelocity(const hkp1Lin2AngJacobian& jac, const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angular; angular.setMul(angVel, jac.m_angular[0]);
        angular.addMul(linVel, jac.m_linear0);
        return angular.horizontalAdd<3>();
    }

    struct FrictionImpulse
    {
        hkSimdFloat32 angularImp, tangent1, tangent0;
    };

    __forceinline bool computeFriction(FrictionImpulse& result, SolveStateHdr* state, const Jac3dFriction* friction, VelocityAccumulator& accum, const hknpStreamContactJacobian* header, const hknpSolverStep& step)
    {
        hkSimdFloat32 iterFrict;
        if (header->m_frictionType == 4)
        {
            iterFrict.load<1>(&friction->m_iterativeFriction);
            iterFrict.mul(accum.m_iterSumImpulses);
        }
        else
        {
            iterFrict.load<1>(&friction->m_maxImpulse);
        }
        hkSimdFloat32 dv0;
        hkSimdFloat32 dv1;
        hkSimdFloat32 dv2;
        if (header->m_modTypes & 2)
        {
            const hkVector4f surfaceVel = *getJacModSurfaceVel(*header);
            const hkSimdFloat32 factor = step.m_intregratePositionFactor;
            dv0.setMul(surfaceVel.getComponent<0>(), factor);
            dv0.add(friction->m_jacDir0.m_linear0.getW());
            dv0.sub(projectedVelocity(friction->m_jacDir0, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv1.setMul(surfaceVel.getComponent<1>(), factor);
            dv1.add(friction->m_jacDir1.m_linear0.getW());
            dv1.sub(projectedVelocity(friction->m_jacDir1, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv2.setMul(surfaceVel.getComponent<2>(), factor);
            dv2.add(friction->m_jacAng.m_angular[1].getW());
            hkVector4f proj2;
            proj2 = accum.m_angularVelocityA;
            proj2.mul(friction->m_jacAng.m_angular[0]);
            dv2.sub(proj2.horizontalAdd<3>());
        }
        else
        {
            dv0 = friction->m_jacDir0.m_linear0.getW();
            dv0.sub(projectedVelocity(friction->m_jacDir0, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv1 = friction->m_jacDir1.m_linear0.getW();
            dv1.sub(projectedVelocity(friction->m_jacDir1, accum.m_linearVelocityA, accum.m_angularVelocityA));
            dv2 = friction->m_jacAng.m_angular[1].getW();
            hkVector4f proj2;
            proj2 = accum.m_angularVelocityA;
            proj2.mul(friction->m_jacAng.m_angular[0]);
            dv2.sub(proj2.horizontalAdd<3>());
        }
        hkSimdFloat32 invJac01;
        invJac01.load<1>(&friction->m_invJac01);
        result.angularImp.setMul(friction->m_jacAng.m_angular[0].getW(), dv2);
        result.tangent0.setMul(friction->m_jacDir0.m_angular[1].getW(), dv0);
        result.tangent0.addMul(invJac01, dv1);
        result.tangent1.setMul(friction->m_jacDir1.m_angular[1].getW(), dv1);
        result.tangent1.addMul(invJac01, dv0);
        hkSimdFloat32 maxSquared;
        maxSquared.setMul(iterFrict, iterFrict);
        hkSimdFloat32 linearSq; linearSq.setMul(result.tangent0, result.tangent0); linearSq.addMul(result.tangent1, result.tangent1);
        hkSimdFloat32 impSquared = linearSq; impSquared.addMul(result.angularImp, result.angularImp);
        if (impSquared.isGreater(maxSquared))
        {
            // At +0x42f the zero limit skips both tangential impulses and the angular impulse.
            if (maxSquared.isEqualZero())
            {
                state->m_frictionMultiplier = 0.0f;
                return false;
            }
            else
            {
                hkSimdFloat32 contactRadius;
                hkSimdFloat32 ones = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 dva;
                contactRadius.load<1>(&friction->m_contactRadius);
                hkSimdFloat32 linFrictionMultiplier;
                dva.setMul(contactRadius, dv2);
                hkSimdFloat32 sumSqrLinFrictionImpulses;
                sumSqrLinFrictionImpulses.setMul(dv0, dv0);
                sumSqrLinFrictionImpulses.addMul(dv1, dv1);
                sumSqrLinFrictionImpulses.mul(DAT_143828570);
                hkSimdFloat32 relLinFrictionImportance;
                const hkSimdFloat32 angularSq = dva * dva;
                relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(sumSqrLinFrictionImpulses, angularSq);
                const hkSimdFloat32 invLinear = linearSq.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
                linFrictionMultiplier.setMin(relLinFrictionImportance, ones);
                linFrictionMultiplier.setMax(linFrictionMultiplier, DAT_1438285e0);
                hkSimdFloat32 angFrictionMultiplier;
                angFrictionMultiplier.setSub(ones, linFrictionMultiplier);
                angFrictionMultiplier.setMax(angFrictionMultiplier, DAT_1438285e0);
                linFrictionMultiplier.mul(iterFrict);
                angFrictionMultiplier.mul(iterFrict);
                linFrictionMultiplier.mul(invLinear);
                hkSimdFloat32 absAngularImp;
                absAngularImp.setAbs(result.angularImp);
                hkSimdFloat32 relAngFrictionImportance;
                relAngFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(angFrictionMultiplier, absAngularImp);
                hkSimdFloat32 minMultiplier;
                minMultiplier.setMin(ones, linFrictionMultiplier);
                hkSimdFloat32 maxMultiplier;
                maxMultiplier.setMin(ones, relAngFrictionImportance);
                result.tangent0.mul(minMultiplier);
                result.tangent1.mul(minMultiplier);
                result.angularImp.mul(maxMultiplier);
                if (!step.isLastIteration()) return true;
                hkSimdFloat32 multiplier;
                multiplier.setMin(minMultiplier, maxMultiplier);
                hkSimdFloat32 upper;
                upper.setMax(minMultiplier, maxMultiplier);
                multiplier.mul(DAT_143828500);
                multiplier.setMin(multiplier, upper);
                multiplier.store<1>(&state->m_frictionMultiplier);
            }
        }
        else
        {
            state->m_frictionMultiplier = 1.0f;
        }
        return true;
    }

    // Q14: Keep the impulse parameters by reference while applying the three friction terms.
    __forceinline void solve3dFriction(const hknpSolverStep& step, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, const Jac3dFriction* friction, SolveStateHdr* state)
    {
        FrictionImpulse result;
        if (!computeFriction(result, state, friction, accum, header, step)) return;
        accum.applyImpulse(friction->m_jacDir0.m_linear0, friction->m_jacDir0.m_angular[0], result.tangent0);
        accum.applyImpulse(friction->m_jacDir1.m_linear0, friction->m_jacDir1.m_angular[0], result.tangent1);
        hkSimdFloat32 contactRadius;
        contactRadius.load<1>(&friction->m_contactRadius);
        const hkSimdFloat32 angularImpulse = result.angularImp * contactRadius;
        accum.applyAngularImpulse(friction->m_jacAng.m_angular[0], angularImpulse);
    }

    // src: PC_PDB_2019 0x1416cac90
    template <bool A, bool B, int C, bool D, int E>
    void solveContact(const hknpSolverStep& step, hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, hknpSolverVelocity** const sv, ImpulseClipper& clipper, SolveStateHdr* state, Stats& stats);

    template <>
    void solveContact<1, 1, 0, 1, 0>(const hknpSolverStep& step, hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, hknpSolverVelocity** const sv, ImpulseClipper& clipper, SolveStateHdr* state, Stats& stats)
    {
        clipper.init(*header);
        VelocityAccumulator accum;
        accum.read(sv[header->m_flags & 1] + header->m_solverVelIdA);
        if (header->m_modTypes & 1)
        {
            modify(accum, *header);
        }
        solveNormals(accum, header, state, clipper, 0);
        if (header->m_frictionType)
        {
            const Jac3dFriction* friction = frictionOf(*header);
            solve3dFriction(step, header, accum, friction, state);
        }
        if (header->m_flags & 2)
        {
            ConvergeState converge; converge.reset();
            int z = 0;
            do
            {
                solveNormals(accum, header, state, clipper, &converge);
                ++z;
            } while (z < 16 && converge.m_maxImpulse >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        }
        accum.write();
        reader.advanceAndAccessNext(sizeOf(*header));
    }
}
}   // namespace f4m_1416cac90

// @f4 0x1416cbe40
// StreamContactSolver::solveContact<1,0,0,1,0>   hknpstreamcontactsolver.cpp:2212
namespace f4m_1416cbe50 {
// src: PC_PDB_2019 0x1416cbe50 (types, fields and inline sites)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// Q14: Inline the stream, size and solver helpers into the contact specialization.
// Our names include byteOffset, the mode labels, applied and vector intermediates.
// The shared template also covers the paired normal solvers and clipping modes.

extern const int DAT_142dc0c58[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase
{
	struct Block;

	class Reader
	{
	protected:
		const void* advanceToNewBlock();

	public:
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst((const char*)m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return (const void*)nextLocation;
			}
			else
			{
				const void* data = advanceToNewBlock();
				return data;
			}
		}

		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename T2>
		__forceinline const T2* advanceAndAccessNext(int thisElemSize)
		{
			return (const T2*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
	};
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpManifoldCollisionCache;

// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};

	struct JacModInertiaFactor
	{
		hkHalf m_inertiaFactorA[4];
		hkHalf m_inertiaFactorB[4];
	};

	struct JacModMfoldData
	{
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned int m_pad[2];
	};
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity
{
private:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector1() const { return (const hkVector4f*)this + 1; }

public:
	__forceinline const hkVector4f* linearVelocity() const { return (const hkVector4f*)this; }
	__forceinline hkVector4f* linearVelocity() { return (hkVector4f*)this; }

	__forceinline void getAngularVelocity(hkVector4f& angVelOut) const
	{
		angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		angVelOut.zeroComponent<3>();
	}

	__forceinline void getInvInertias(hkVector4f& invInertiasOut) const
	{
		hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
	}

	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f angPerm;
		angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
		linearVelocity()->setXYZ_W(linVel, angPerm);
		angPerm.store<2>(&m_angularVelocity[1]);
	}
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	enum JacHeaderFlags
	{
		JH_NO_FLAGS = 0x0,
		JH_IS_LINK_FLIPPED = 0x1,
		JH_CONVERGE = 0x2,
		JH_ENABLE_STICKY = 0x4,
		JH_SURFACE_VELOCITY_DIRTY = 0x8
	};

	struct JacAngular
	{
		hkVector4f m_angular[2];

		__forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
		__forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;

		template <bool ONE_BODY>
		__forceinline void read(const hknpStreamContactJacobian* header, hknpSolverVelocity** sv)
		{
			const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
			m_velA = &sv[flipped][header->m_solverVelIdA];
			m_velA->getAngularVelocity(m_angVelA);
			m_linVelA = *m_velA->linearVelocity();
			m_velA->getInvInertias(m_invMassA);
			if (!ONE_BODY)
			{
				m_velB = &sv[1 - flipped][header->m_solverVelIdB];
				m_velB->getAngularVelocity(m_angVelB);
				m_linVelB = *m_velB->linearVelocity();
				m_velB->getInvInertias(m_invMassB);
			}
			m_iterSumImpulses.setZero();
		}

		template <bool ONE_BODY>
		__forceinline void write(hknpSolverVelocity* velA, hknpSolverVelocity* velB)
		{
			velA->setVelocity(m_linVelA, m_angVelA);
			if (!ONE_BODY)
			{
				velB->setVelocity(m_linVelB, m_angVelB);
			}
		}

		template <bool ONE_BODY>
		__forceinline void write()
		{
			write<ONE_BODY>(m_velA, m_velB);
		}
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		__forceinline float* normalImpulse(int idx) { return &firstNormalImpulse + idx; }
	};

	struct ConvergeState
	{
		hkSimdFloat32 maxDv;

		__forceinline void reset() { maxDv.setZero(); }
		__forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
	};

	struct ImpulseClipper
	{
		hkSimdFloat32 maxImpulseThreshold;
		hkSimdFloat32 maxImpulseToAppply;
		float sumUnclipped;
		float sumClipped;
		unsigned int wasClipped;
		bool hasModifier;
		bool enableSticky;

		template <bool CLIP>
		__forceinline void init(const hknpStreamContactJacobian* header)
		{
			if (CLIP)
			{
				hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
				sumClipped = 0.0f;
				wasClipped = 0;
				sumUnclipped = 0.0f;
				maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
				hkSimdFloat32 fraction;
				fraction.setFromUint8(header->m_clipImpulseFraction);
				fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
				maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
			}
			enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
		}

		__forceinline void clipBelow(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse) const
		{
			hkSimdFloat32 minImp;
			if (enableSticky)
			{
				minImp = -impulseApplied;
			}
			else
			{
				minImp.setZero();
			}
			impulse.setMax(minImp, impulse);
		}

		__forceinline void clipAbove(hkSimdFloat32& impulse)
		{
			wasClipped |= impulse.isGreater(maxImpulseThreshold);
			hkSimdFloat32 suc; suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			hkSimdFloat32 sc; sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
			suc.add(impulse);
			impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
			sc.add(impulse);
			suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
		}

		template <bool CLIP>
		__forceinline void clip(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse)
		{
			clipBelow(impulseApplied, impulse);
			if (CLIP)
			{
				clipAbove(impulse);
			}
		}
	};

	struct Stats
	{
		int iter;
		unsigned int id;
		unsigned int solveJacCallCount;
		unsigned int manifoldCount;
		unsigned int contactPointCount;
		unsigned int contactPairPointCount;
		unsigned int solveSingleNoEarlyOutCount;
		unsigned int contiguousManifoldCount;
		unsigned int staticManifoldCount;
		unsigned int staticContactPointCount;
	};

	template <typename T>
	__forceinline T* byteOffset(const void* base, int offset)
	{
		return (T*)((char*)base + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return DAT_142dc0c58[frictionType];
	}

	__forceinline int sizeoOfUpToJacAng(int pointIdx)
	{
		return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
	}

	__forceinline int sizeoOfUpToFriction(int numPoints)
	{
		return sizeoOfUpToJacAng(numPoints);
	}

	__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToFriction(jh->m_numPoints);
	}

	__forceinline int sizeoOfJacModData(unsigned char modTypes)
	{
		if (!modTypes)
		{
			return 0;
		}
		return (int)(sizeof(hknpStreamContactSolverTypes::JacModHdr)
			+ ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0)
			+ ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0)
			+ ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
	{
		// Q14: Sum the point, friction and modifier sizes in the header overload.
		return sizeoOfUpToFriction(jh) + sizeoOfJacFriction(jh->m_frictionType) + sizeoOfJacModData(jh->m_modTypes);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void modify(const hknpStreamContactJacobian* header, VelocityAccumulator* accum)
	{
		if (header->m_modTypes & MODIFIER_MASSCHANGER)
		{
			const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(header);
			const hknpStreamContactSolverTypes::JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
			hkVector4f inertiaFactorA;
			inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
			accum->m_invMassA.mul(inertiaFactorA);
			if (!ONE_BODY)
			{
				inertiaFactorA.load<4>(jmif->m_inertiaFactorB);
				accum->m_invMassB.mul(inertiaFactorA);
			}
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hkVector4f& normal,
		const JacAngular* aj,
		const hkVector4f& linVelA,
		const hkVector4f& angVelA,
		const hkVector4f& linVelB,
		const hkVector4f& angVelB)
	{
		hkVector4f c;
		if (ONE_BODY)
		{
			c = linVelA;
		}
		else
		{
			c.setSub(linVelA, linVelB);
		}
		c.mul(normal);
		hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			// Q14: Accumulate the second angular product directly in the normal projection.
			a.addMul(aj->m_angular[1], angVelB);
		}
		a.add(c);
		return a.horizontalAdd<3>();
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		// Q14: Subtract the projection directly from the target velocity.
		return aj->getRhs() - calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		hkSimdFloat32 prevImpulse;
		prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse + impulse;
		impulseApplied.store<1>(impulseAppliedPtr);
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulseBroadscast(
		const hkSimdFloat32& impulse,
		const hkVector4f& normal,
		const hkVector4f& angularA,
		const hkVector4f& angularB,
		VelocityAccumulator& accum)
	{
		hkVector4f impA; impA.setMul(impulse, accum.m_invMassA);
		hkVector4f impB;
		if (!ONE_BODY)
		{
			impB.setMul(impulse, accum.m_invMassB);
		}
		hkVector4f linA; linA.setBroadcast<3>(impA);
		accum.m_linVelA.addMul(normal, linA);
		if (!ONE_BODY)
		{
			hkVector4f linB; linB.setBroadcast<3>(impB);
			accum.m_linVelB.subMul(normal, linB);
		}
		accum.m_angVelA.addMul(angularA, impA);
		if (!ONE_BODY)
		{
			accum.m_angVelB.addMul(angularB, impB);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY>(header, aj, accum);
		if (CONVERGE)
		{
			converge.update(dv);
		}
		if (!D)
		{
			hkSimdFloat32 impulse = dv * aj->getEffMass();
			clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
			return;
		}
		// Q14: Use one impulse slot for the early check and the update.
		float* applied = state->normalImpulse(pi);
		hkSimdFloat32 checkdv; checkdv.load<1, HK_IO_NATIVE_ALIGNED>(applied);
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse = dv * aj->getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse, applied);
		applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
	}

	template <bool ONE_BODY, bool A, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj = (const JacAngular*)(header + 1);
		// Q14: Keep a read-only header alias and advance the angular row in the call.
		const hknpStreamContactJacobian* const h = header;
		for (int pi = 0; pi < h->m_numPoints; ++pi)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(h, aj++, pi, accum, clipper, state, converge, stats);
		}
	}


	// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcPairDependency(
		const hkVector4f& angA0,
		const hkVector4f& angA1,
		const hkVector4f& invMassA,
		const hkVector4f& angB0,
		const hkVector4f& angB1,
		const hkVector4f& invMassB)
	{
		hkVector4f va; va.setMul(angA0, angA1);
		va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkSimdFloat32 dep = va.dot<4>(invMassA);
		if (!ONE_BODY)
		{
			va.setMul(angB0, angB1);
			va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			dep.add(va.dot<4>(invMassB));
		}
		return dep;
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj0,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
		if (CONVERGE) { converge.update(dv0); }
		hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
		if (CONVERGE) { converge.update(dv1); }
		hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
		dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA, aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB), impulse0);
		hkSimdFloat32 checkdv1; checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
		checkdv1.setMax(checkdv1, dv1);
		if (checkdv1.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
		applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj0 = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
		{
			solvePairNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveContactNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		if (USE_PAIR)
		{
			solvePairNormals<ONE_BODY, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
		else
		{
			solveNormals<ONE_BODY, A, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP>
	__forceinline void solveContactNormalsConverge(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		converge.reset();
		int z = 0;
		do
		{
			solveContactNormals<A, ONE_BODY, USE_PAIR, D, CLIP, true>(reader, header, accum, clipper, state, converge, stats);
			++z;
		} while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		// Q14: Index the angular rows directly in both impulse helpers.
		hkVector4f linfA; linfA.setMul(linear, invMassA.getComponent<3>());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getComponent<3>()); }
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		linVelA.addMul(linfA, impulse);
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
		hkVector4f c; c.setMul(velAminusB, jac.m_linear0);
		// Q14: Accumulate the second angular product directly in the friction projection.
		if (!ONE_BODY) { a.addMul(angVelB, jac.m_angular[1]); }
		a.add(c);
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		// Q14: Form the two-body velocity difference with setSub.
		hkVector4f velAminusB;
		if (ONE_BODY) { velAminusB = accum.m_linVelA; }
		else { velAminusB.setSub(accum.m_linVelA, accum.m_linVelB); }
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			// Q14: Read each surface component directly at its projection.
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), sv->m_deltaRhs.getComponent<0>(), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), sv->m_deltaRhs.getComponent<1>(), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), sv->m_deltaRhs.getComponent<2>(), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		// Q14: Initialize the angular impulse with the product operator.
		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		// Q14: Broadcast the off-diagonal coefficient with setFromFloat.
		hkSimdFloat32 invJac01; invJac01.setFromFloat(jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	template <bool ONE_BODY>
	__forceinline void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			// Q14: Broadcast the iterative coefficient with setFromFloat.
			hkSimdFloat32 iterFrict; iterFrict.setFromFloat(jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	template <int A, int ONE_BODY, int C, int D, int CLIP>
	void solveContact(
		const hknpSolverStep& step,
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		hknpSolverVelocity** const sv,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		Stats& stats)
	{
		clipper.init<(CLIP != 0)>(header);
		VelocityAccumulator accum;
		accum.read<(ONE_BODY != 0)>(header, sv);
		modify<(ONE_BODY != 0)>(header, &accum);
		ConvergeState converge;
		solveContactNormals<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0), false>(reader, header, accum, clipper, state, converge, stats);
		if (header->m_frictionType != JH_NO_FRICTION)
		{
			const Jac3dFriction* friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
			solve3dFriction<(ONE_BODY != 0)>(step, header, friction, accum, state);
		}
		if (header->m_flags & JH_CONVERGE)
		{
			solveContactNormalsConverge<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0)>(reader, header, accum, clipper, state, converge, stats);
		}
		accum.write<(ONE_BODY != 0)>();
		reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(header));
	}
	// src: PC_PDB_2019 0x1416cbe50
	template void solveContact<1, 0, 0, 1, 0>(const hknpSolverStep&, hknpCsUint8Reader&, const hknpStreamContactJacobian*, hknpSolverVelocity** const, ImpulseClipper&, SolveStateHdr*, Stats&);
}
}   // namespace f4m_1416cbe50

// @f4 0x1416cc8e0
// StreamContactSolver::solveContactNormals<1,1,0,1,1,0>   hknpstreamcontactsolver.cpp:2202
namespace f4m_1416cc8f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
};

struct hknpManifoldCollisionCache;
class hknpSolverVelocity;
class hknpCsUint8Reader;

struct hknpStreamContactJacobian
{
	hkUint8 m_type;
	hkUint8 m_flags;
	hkUint8 m_numPoints;
	hkUint8 m_frictionType;
	hkUint8 m_modTypes;
	hkUint8 m_manifoldType;
	hkUint8 m_clipImpulseFraction;
	hkUint8 m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkUint32 m_solverVelIdA;
	hkUint32 m_solverVelIdB;
	hkReal m_clipMaxImpulse;
	hkUint32 m_padding1;
	hkVector4 m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	hkUint16 m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
	struct JacAngular
	{
		hkVector4 m_angular[2];
	};

	struct PairVelocities
	{
		hkVector4 m_angular[2];
		hkVector4 m_linear[2];
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4 m_invMassA;
		hkVector4 m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdReal m_iterSumImpulses;
	};

	struct ImpulseClipper
	{
		hkSimdReal maxImpulseThreshold;
		hkSimdReal maxImpulseToAppply;
		hkReal sumUnclipped;
		hkReal sumClipped;
		hkUint32 wasClipped;
		bool hasModifier;
		bool enableSticky;
	};

	struct SolveStateHdr
	{
		hkReal frictionFraction;
		hkReal firstNormalImpulse;
	};

	struct ConvergeState;
	struct Stats;

	inline const hkSimdReal getEffMass(const JacAngular* angularJacobian)
	{
		return angularJacobian->m_angular[0].getComponent<3>();
	}

	template <int SINGLE>
	inline const hkSimdReal calcNormalVelDiff(const PairVelocities& vel, const hkVector4& normal, const JacAngular* angularJacobian)
	{
		hkVector4 lin;
		if (SINGLE)
		{
			lin.setMul(vel.m_linear[0], normal);
		}
		else
		{
			hkVector4 linDiff;
			linDiff.setSub(vel.m_linear[0], vel.m_linear[1]);
			lin.setMul(linDiff, normal);
		}
		hkVector4 ang;
		ang.setMul(angularJacobian->m_angular[0], vel.m_angular[0]);
		if (!SINGLE)
		{
			ang.addMul(angularJacobian->m_angular[1], vel.m_angular[1]);
		}
		ang.add(lin);
		return angularJacobian->m_angular[1].getComponent<3>() - ang.horizontalAdd<3>();
	}

	inline void normalImpulse(const ImpulseClipper& clipper, const hkReal* impulsePtr, hkSimdReal& impulse)
	{
		hkSimdReal accImpulse;
		accImpulse.load<1>(impulsePtr);
		hkSimdReal minImpulse;
		minImpulse.setZero();
		if (clipper.enableSticky)
		{
			minImpulse = minImpulse - accImpulse;
		}
		impulse.setMax(minImpulse, impulse);
	}

	template <int Clip>
	inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkReal* savedImpulse, hkSimdReal& impulse)
	{
		hkSimdReal previous;
		previous.load<1>(savedImpulse);
		if (Clip)
		{
			// Q14: update impulse in place from an unclipped copy so previous.add(impulse) adds into xmm5 in place
			const hkSimdReal unclipped = impulse;
			clipper.wasClipped |= unclipped.isGreater(clipper.maxImpulseThreshold);
			impulse.setSelect(unclipped.greater(clipper.maxImpulseThreshold), clipper.maxImpulseToAppply, unclipped);
			hkSimdReal sums[2];
			sums[0].load<1>(&clipper.sumUnclipped);
			sums[1].load<1>(&clipper.sumClipped);
			sums[0].add(unclipped);
			sums[1].add(impulse);
			sums[0].store<1>(&clipper.sumUnclipped);
			sums[1].store<1>(&clipper.sumClipped);
		}
		previous.add(impulse);
		previous.store<1>(savedImpulse);
	}

	template <int SINGLE>
	inline void applyImpulse(VelocityAccumulator& accum, const hkVector4& normal, const JacAngular* angularJacobian, const hkSimdReal& impulse)
	{
		hkVector4 impA;
		impA.setMul(accum.m_invMassA, impulse);
		if (SINGLE)
		{
			accum.m_linear[0].addMul(impA.getComponent<3>(), normal);
			// Q14: stage the angular velocity update through a local hkVector4 so m_iterSumImpulses.add(impulse) folds [r8+0x70] into addps xmm2, [r8+0x70]
			hkVector4 updatedAngular;
			updatedAngular.setAddMul(accum.m_angular[0], impA, angularJacobian->m_angular[0]);
			accum.m_angular[0] = updatedAngular;
		}
		else
		{
			hkVector4 impB;
			impB.setMul(accum.m_invMassB, impulse);
			accum.m_linear[0].addMul(impA.getComponent<3>(), normal);
			accum.m_linear[1].subMul(impB.getComponent<3>(), normal);
			accum.m_angular[0].addMul(impA, angularJacobian->m_angular[0]);
			accum.m_angular[1].addMul(impB, angularJacobian->m_angular[1]);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <int SINGLE, int B, int CLIP, int CONVERGE>
	inline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* angularJacobian, int pointIndex, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
	{
		const hkSimdReal dv = calcNormalVelDiff<SINGLE>(accum, header->m_normal, angularJacobian);
		hkSimdReal checkdv;
		checkdv.load<1>(&state->firstNormalImpulse + pointIndex);
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero())
		{
			return;
		}
		hkSimdReal impulse;
		impulse.setMul(getEffMass(angularJacobian), dv);
		normalImpulse(clipper, &state->firstNormalImpulse + pointIndex, impulse);
		clipAndStoreImpulse<CLIP>(clipper, &state->firstNormalImpulse + pointIndex, impulse);
		applyImpulse<SINGLE>(accum, header->m_normal, angularJacobian, impulse);
	}

	template <int A, int SINGLE, int C, int D, int CLIP, int CONVERGE>
	void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}

// src: PC_PDB_2019 0x1416cc8f0
template <>
void StreamContactSolver::solveContactNormals<1,1,0,1,1,0>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, StreamContactSolver::VelocityAccumulator& accum, StreamContactSolver::ImpulseClipper& clipper, StreamContactSolver::SolveStateHdr* state, StreamContactSolver::ConvergeState& converge, StreamContactSolver::Stats& stats)
{
	const JacAngular* angularJacobian = reinterpret_cast<const JacAngular*>(jh + 1);
	for (int pointIndex = 0; pointIndex < jh->m_numPoints; pointIndex++)
	{
		solveNormal<1, 1, 1, 0>(jh, angularJacobian, pointIndex, accum, clipper, state, converge, stats);
		angularJacobian++;
	}
}
}   // namespace f4m_1416cc8f0

// @f4 0x1416ccc10
// StreamContactSolver::solveContactNormals<1,0,0,1,1,1>   hknpstreamcontactsolver.cpp:2202
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416ccc20 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
        m_padding0;
    hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkUint16 m_contactPlaneNormal[3], m_padding2;
    void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
    hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
    hkVector4f m_invMassA, m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
    hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
    float sumUnclipped, sumClipped;
    unsigned wasClipped;
    bool hasModifier, enableSticky;
    hkSimdFloat32 clipImpulse(hkSimdFloat32 impulse) {
        hkSimdFloat32 unclipped = impulse;
        hkSimdFloat32 limit = maxImpulseToAppply;
        wasClipped |= unclipped.isGreater(maxImpulseThreshold);
        hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
        impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                   _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
        hkSimdFloat32 clippedSum, unclippedSum;
        unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
        unclippedSum.add(unclipped);
        clippedSum.load<1>(&sumClipped);
        clippedSum.add(impulse);
        unclippedSum.store<1>(&sumUnclipped);
        clippedSum.store<1>(&sumClipped);
        return impulse;
    }
};
struct SolveStateHdr {
    float frictionFraction, firstNormalImpulse;
    float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
    hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
    hkVector4f m_angular[2];
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 &previous, float *storedImpulse) {
    hkSimdFloat32 lower;
    lower.setZero();
    if (clipper.enableSticky)
        lower = -previous;
    impulse.setMax(lower, impulse);
    if (CLIP) {
        impulse = clipper.clipImpulse(impulse);
    }
    (impulse + previous).store<1>(storedImpulse);
    return impulse;
}
template <int STATIC_B>
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f linVelA = accum.m_linVelA;
    hkVector4f angularVelocityB = accum.m_angVelB;
    hkVector4f scale[2];
    scale[0].setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scale[1].setMul(impulse, accum.m_invMassB);
    hkVector4f linVelB = accum.m_linVelB;
    linVelA.addMul(scale[0].getComponent<3>(), normal);
    accum.m_linVelA = linVelA;
    if (!STATIC_B) {
        linVelB.subMul(scale[1].getComponent<3>(), normal);
        accum.m_linVelB = linVelB;
    }
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(angularVelocityB);
        accum.m_angVelB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int, int>
void solveContactNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                         ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ccc20
template <>
void solveContactNormals<1, 0, 0, 1, 1, 1>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jh,
                                           VelocityAccumulator &accum, ImpulseClipper &clipper,
                                           SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
    // The variable-length array of angular rows immediately follows the contact header.
    const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
    for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
        enum { AngularA, AngularB, RelativeLinear };
        hkVector4f contributions[3] = {accum.m_angVelA, angular->m_angular[1], accum.m_linVelA};
        contributions[AngularA].mul(angular->m_angular[0]);
        contributions[AngularB].mul(accum.m_angVelB);
        contributions[RelativeLinear].sub(accum.m_linVelB);
        contributions[RelativeLinear].mul(jh->m_normal);
        contributions[AngularA].add(contributions[AngularB]);
        contributions[AngularA].add(contributions[RelativeLinear]);
        hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularA].horizontalAdd<3>();
        converge.maxDv.setMax(converge.maxDv, dv);
        hkSimdFloat32 previous, active;
        previous.load<1>(state->normalImpulse(point));
        active.setMax(previous, dv);
        if (active.isGreaterZero()) {
            hkSimdFloat32 impulse = angular->getEffMass() * dv;
            hkSimdFloat32 applied =
                clipAndStoreImpulse<1>(clipper, impulse, previous, state->normalImpulse(point));
            applyImpulseBroadcast<0>(jh->m_normal, *angular, applied, accum);
        }
    }
}
} // namespace StreamContactSolver
}   // namespace f4m_1416ccc20
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416ccdc0
// StreamContactSolver::solveContactNormals<1,0,0,1,1,0>   hknpstreamcontactsolver.cpp:2202
namespace f4m_1416ccdd0 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
        m_padding0;
    hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkUint16 m_contactPlaneNormal[3], m_padding2;
    void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
    hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
    hkVector4f m_invMassA, m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
    hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
    float sumUnclipped, sumClipped;
    unsigned wasClipped;
    bool hasModifier, enableSticky;
    hkSimdFloat32 clipImpulse(hkSimdFloat32 impulse) {
        hkSimdFloat32 unclipped = impulse;
        hkSimdFloat32 limit = maxImpulseToAppply;
        wasClipped |= unclipped.isGreater(maxImpulseThreshold);
        hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
        impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                   _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
        hkSimdFloat32 clippedSum, unclippedSum;
        unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
        unclippedSum.add(unclipped);
        clippedSum.load<1>(&sumClipped);
        clippedSum.add(impulse);
        unclippedSum.store<1>(&sumUnclipped);
        clippedSum.store<1>(&sumClipped);
        return impulse;
    }
};
struct SolveStateHdr {
    float frictionFraction, firstNormalImpulse;
    float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
    hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
    hkVector4f m_angular[2];
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 &previous, float *storedImpulse) {
    hkSimdFloat32 lower;
    lower.setZero();
    if (clipper.enableSticky)
        lower = -previous;
    impulse.setMax(lower, impulse);
    if (CLIP) {
        impulse = clipper.clipImpulse(impulse);
    }
    (impulse + previous).store<1>(storedImpulse);
    return impulse;
}
template <int STATIC_B>
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f &angularB = accum.m_angVelB;
    hkVector4f scale[2] = {accum.m_invMassA, accum.m_invMassB};
    scale[0].mul(impulse);
    if (!STATIC_B)
        scale[1].mul(impulse);
    accum.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
    if (!STATIC_B)
        accum.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(angularB);
        angularB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int, int>
void solveContactNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                         ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ccdd0
template <>
void solveContactNormals<1, 0, 0, 1, 1, 0>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jh,
                                           VelocityAccumulator &accum, ImpulseClipper &clipper,
                                           SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
    const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
    for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
        enum { AngularB, RelativeLinear, AngularA };
        hkVector4f contributions[3] = {angular->m_angular[1], accum.m_linVelA, angular->m_angular[0]};
        contributions[AngularB].mul(accum.m_angVelB);
        contributions[RelativeLinear].sub(accum.m_linVelB);
        contributions[RelativeLinear].mul(jh->m_normal);
        contributions[AngularA].mul(accum.m_angVelA);
        contributions[AngularB].add(contributions[AngularA]);
        contributions[AngularB].add(contributions[RelativeLinear]);
        hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularB].horizontalAdd<3>();
        hkSimdFloat32 previous, active;
        previous.load<1>(state->normalImpulse(point));
        active.setMax(previous, dv);
        if (active.isGreaterZero()) {
            hkSimdFloat32 impulse = angular->getEffMass() * dv;
            hkSimdFloat32 applied =
                clipAndStoreImpulse<1>(clipper, impulse, previous, state->normalImpulse(point));
            applyImpulseBroadcast<0>(jh->m_normal, *angular, applied, accum);
        }
    }
}
} // namespace StreamContactSolver
}   // namespace f4m_1416ccdd0

// @f4 0x1416cd340
// StreamContactSolver::solveContactNormalsConverge<1,1,0,1,0>   hknpstreamcontactsolverhelper.h:285
namespace f4m_1416cd350 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
        m_padding0;
    hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkUint16 m_contactPlaneNormal[3], m_padding2;
    void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
    hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
    hkVector4f m_invMassA, m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
    hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
    float sumUnclipped, sumClipped;
    unsigned wasClipped;
    bool hasModifier, enableSticky;
};
struct SolveStateHdr {
    float frictionFraction, firstNormalImpulse;
    float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
    hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
    hkVector4f m_angular[2];
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                                                       float *stored) {
    hkSimdFloat32 old;
    old.load<1>(stored);
    hkSimdFloat32 lower;
    lower.setZero();
    if (clipper.enableSticky)
        lower = -old;
    impulse.setMax(lower, impulse);
    (impulse + old).store<1>(stored);
    return impulse;
}
template <int STATIC_B>
static __forceinline void applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f scaleA, scaleB;
    scaleA.setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scaleB.setMul(impulse, accum.m_invMassB);
    accum.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
    if (!STATIC_B)
        accum.m_linVelB.subMul(scaleB.getComponent<3>(), normal);
    accum.m_angVelA.addMul(scaleA, aj.m_angular[0]);
    if (!STATIC_B)
        accum.m_angVelB.addMul(scaleB, aj.m_angular[1]);
    accum.m_iterSumImpulses.add(impulse);
}
template <int StaticB, int Normal, int Clip, int Converge, int StatsEnabled>
void solveContactNormalsConverge(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                                 VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *, ConvergeState &,
                                 Stats &);

// src: PC_PDB_2019 0x1416cd350
template <>
void solveContactNormalsConverge<1, 1, 0, 1, 0>(hknpCsUint8Reader &reader,
                                                const hknpStreamContactJacobian *jh,
                                                VelocityAccumulator &accum, ImpulseClipper &clipper,
                                                SolveStateHdr *state, ConvergeState &converge,
                                                Stats &stats) {
    converge.maxDv.setZero();
    int z = 0;
    do {
        const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
        for (int pi = 0; pi < jh->m_numPoints; ++pi, ++angular) {
            hkVector4f contributions[2] = {accum.m_linVelA, accum.m_angVelA};
            contributions[0].mul(jh->m_normal);
            contributions[1].mul(angular->m_angular[0]);
            contributions[0].add(contributions[1]);
            hkSimdFloat32 dv =
                angular->m_angular[1].getComponent<3>() - contributions[0].horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);
            hkSimdFloat32 previous, active;
            previous.load<1>(state->normalImpulse(pi));
            active.setMax(previous, dv);
            if (active.isGreaterZero()) {
                hkSimdFloat32 impulse =
                    clipAndStoreImpulse(clipper, angular->getEffMass() * dv, state->normalImpulse(pi));
                applyImpulseBroadscast<1>(jh->m_normal, *angular, impulse, accum);
            }
        }
    } while (++z < 16 && converge.maxDv.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_1>()));
}
} // namespace StreamContactSolver
}   // namespace f4m_1416cd350

// @f4 0x1416cd650
// StreamContactSolver::solveContactNormalsConverge<1,0,0,1,0>   hknpstreamcontactsolverhelper.h:285
namespace f4m_1416cd660 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
        m_padding0;
    hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkUint16 m_contactPlaneNormal[3], m_padding2;
    void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
    hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
    hkVector4f m_invMassA, m_invMassB;
    hknpSolverVelocity *m_velA;
    hknpSolverVelocity *m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
    hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
    float sumUnclipped, sumClipped;
    unsigned wasClipped;
    bool hasModifier, enableSticky;
};
struct SolveStateHdr {
    float frictionFraction, firstNormalImpulse;
    float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
    hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
    hkVector4f m_angular[2];
    hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int STATIC_B>
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
    hkVector4f scale[2];
    scale[0].setMul(impulse, accum.m_invMassA);
    if (!STATIC_B)
        scale[1].setMul(impulse, accum.m_invMassB);
    accum.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
    if (!STATIC_B)
        accum.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
    accum.m_angVelA.addMul(scale[0], aj.m_angular[0]);
    if (!STATIC_B) {
        scale[1].mul(aj.m_angular[1]);
        scale[1].add(accum.m_angVelB);
        accum.m_angVelB = scale[1];
    }
    accum.m_iterSumImpulses.add(impulse);
}
template <int, int, int, int, int>
void solveContactNormalsConverge(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                                 VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *, ConvergeState &,
                                 Stats &);

// src: 0x1416cd660 solver specialization symbol
template <>
void solveContactNormalsConverge<1, 0, 0, 1, 0>(hknpCsUint8Reader &reader,
                                                const hknpStreamContactJacobian *jh,
                                                VelocityAccumulator &accum, ImpulseClipper &clipper,
                                                SolveStateHdr *state, ConvergeState &converge,
                                                Stats &stats) {
    converge.maxDv.setZero();
    int iteration = 0;
    do {
        const JacAngular *angular = reinterpret_cast<const JacAngular *>(jh + 1);
        for (int point = 0; point < jh->m_numPoints; ++point, ++angular) {
            enum { AngularB, RelativeLinear, AngularA };
            hkVector4f contributions[3] = {angular->m_angular[1], accum.m_linVelA, accum.m_angVelA};
            contributions[AngularB].mul(accum.m_angVelB);
            contributions[RelativeLinear].sub(accum.m_linVelB);
            contributions[RelativeLinear].mul(jh->m_normal);
            contributions[AngularA].mul(angular->m_angular[0]);
            contributions[AngularB].add(contributions[AngularA]);
            contributions[AngularB].add(contributions[RelativeLinear]);
            hkSimdFloat32 dv = angular->m_angular[1].getComponent<3>() - contributions[AngularB].horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);
            hkSimdFloat32 previous, active;
            previous.load<1>(state->normalImpulse(point));
            active.setMax(previous, dv);
            if (active.isGreaterZero()) {
                hkSimdFloat32 impulse = angular->getEffMass() * dv;
                hkSimdFloat32 lower;
                lower.setZero();
                if (clipper.enableSticky)
                    lower = -previous;
                impulse.setMax(lower, impulse);
                previous.add(impulse);
                previous.store<1>(state->normalImpulse(point));
                applyImpulseBroadcast<0>(jh->m_normal, *angular, impulse, accum);
            }
        }
    } while (++iteration < 16 && converge.maxDv.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_1>()));
}
} // namespace StreamContactSolver
}   // namespace f4m_1416cd660

// @f4 0x1416cd8e0
// StreamContactSolver::solveNormal<1,1,1,0>   hknpstreamcontactsolver.cpp:821
namespace f4m_1416cd8f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        hkSimdFloat32 result;
        result.setAdd(impulse, accum.m_iterSumImpulses);
        accum.m_iterSumImpulses = result;
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            hkSimdFloat32 imp = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    // src: PC_PDB_2019 0x1416cd8f0
    template void solveNormal<1, 1, 1, 0>(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace f4m_1416cd8f0

// @f4 0x1416ce050
// StreamContactSolver::solveNormals<1,1,1,1,1>   hknpstreamcontactsolver.cpp:842
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416ce060 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes,
      m_manifoldType, m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipImpulse(hkSimdFloat32 impulse) {
    hkSimdFloat32 unclipped = impulse;
    hkSimdFloat32 limit = maxImpulseToAppply;
    wasClipped |= unclipped.isGreater(maxImpulseThreshold);
    hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    clippedSum.load<1>(&sumClipped);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&sumClipped);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32
clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                    hkSimdFloat32 previous, float *storedImpulse) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -previous;
  impulse.setMax(lower, impulse);
  if (CLIP) {
    impulse = clipper.clipImpulse(impulse);
  }
  (impulse + previous).store<1>(storedImpulse);
  return impulse;
}
template <int STATIC_B>
static __forceinline void
applyImpulseBroadscast(const hkVector4f &normal, const JacAngular &aj,
                       hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  hkVector4f scaleA, scaleB;
  scaleA.setMul(impulse, accum.m_invMassA);
  if (!STATIC_B)
    scaleB.setMul(impulse, accum.m_invMassB);
  accum.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  if (!STATIC_B)
    accum.m_linVelB.subMul(scaleB.getComponent<3>(), normal);
  accum.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  if (!STATIC_B)
    accum.m_angVelB.addMul(scaleB, aj.m_angular[1]);
  accum.m_iterSumImpulses.add(impulse);
}
template <int StaticB, int Normal, int Clip, int Converge, int StatsEnabled>
void solveNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                  VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *,
                  ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ce060
template <>
void solveNormals<1, 1, 1, 1, 1>(hknpCsUint8Reader &reader,
                                 const hknpStreamContactJacobian *header,
                                 VelocityAccumulator &accum,
                                 ImpulseClipper &clipper, SolveStateHdr *state,
                                 ConvergeState &converge, Stats &stats) {
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj) {
    hkVector4f linear, angularVelocity;
    linear.setMul(header->m_normal, accum.m_linVelA);
    angularVelocity.setMul(accum.m_angVelA, aj->m_angular[0]);
    angularVelocity.add(linear);
    hkSimdFloat32 dv =
        aj->m_angular[1].getComponent<3>() - angularVelocity.horizontalAdd<3>();
    converge.maxDv.setMax(converge.maxDv, dv);
    hkSimdFloat32 previous =
        hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
    hkSimdFloat32 checkdv;
    checkdv.setMax(previous, dv);
    if (checkdv.isGreaterZero()) {
      hkSimdFloat32 impulse = clipAndStoreImpulse<1>(
          clipper, aj->getEffMass() * dv, previous, state->normalImpulse(pi));
      applyImpulseBroadscast<1>(header->m_normal, *aj, impulse, accum);
    }
  }
}
} // namespace StreamContactSolver
}   // namespace f4m_1416ce060
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416ce1c0
// StreamContactSolver::solveNormals<1,1,1,1,0>   hknpstreamcontactsolver.cpp:842
namespace f4m_1416ce1d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId { hkUint32 m_serialAndIndex; };
struct hknpManifoldCollisionCache;
class hknpSolverVelocity;
class hknpCsUint8Reader;

struct hknpStreamContactJacobian
{
	hkUint8 m_type;
	hkUint8 m_flags;
	hkUint8 m_numPoints;
	hkUint8 m_frictionType;
	hkUint8 m_modTypes;
	hkUint8 m_manifoldType;
	hkUint8 m_clipImpulseFraction;
	hkUint8 m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkUint32 m_solverVelIdA;
	hkUint32 m_solverVelIdB;
	hkReal m_clipMaxImpulse;
	hkUint32 m_padding1;
	hkVector4 m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	hkUint16 m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
	struct JacAngular
	{
		hkVector4 m_angular[2];
	};

	struct PairVelocities
	{
		hkVector4 m_angular[2];
		hkVector4 m_linear[2];
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4 m_invMassA;
		hkVector4 m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdReal m_iterSumImpulses;
	};

	struct ImpulseClipper
	{
		hkSimdReal maxImpulseThreshold;
		hkSimdReal maxImpulseToApply;
		hkReal sumUnclipped;
		hkReal sumClipped;
		hkUint32 wasClipped;
		bool hasModifier;
		bool enableSticky;
	};

	struct SolveStateHdr
	{
		hkReal frictionFraction;
		hkReal firstNormalImpulse;
	};

	struct ConvergeState
	{
		hkSimdReal maxDv;
	};

	struct Stats;
	inline const hkSimdReal getEffMass(const JacAngular* angularJacobian)
	{
		return angularJacobian->m_angular[0].getComponent<3>();
	}

	template <int SINGLE>
	inline const hkSimdReal calcNormalVelDiff(const PairVelocities& vel, const hkVector4& normal, const JacAngular* angularJacobian)
	{
		hkVector4 lin;
		if (SINGLE)
		{
			lin.setMul(vel.m_linear[0], normal);
		}
		else
		{
			hkVector4 linDiff; linDiff.setSub(vel.m_linear[0], vel.m_linear[1]);
			lin.setMul(linDiff, normal);
		}
		hkVector4 ang;
		ang.setMul(angularJacobian->m_angular[0], vel.m_angular[0]);
		if (!SINGLE)
		{
			ang.addMul(angularJacobian->m_angular[1], vel.m_angular[1]);
		}
		ang.add(lin);
		return angularJacobian->m_angular[1].getComponent<3>() - ang.horizontalAdd<3>();
	}

	inline void normalImpulse(const ImpulseClipper& clipper, const hkReal* impulsePtr, hkSimdReal& impulse)
	{
		hkSimdReal accImpulse; accImpulse.load<1>(impulsePtr);
		hkSimdReal minImpulse; minImpulse.setZero();
		if (clipper.enableSticky)
		{
			minImpulse = minImpulse - accImpulse;
		}
		impulse.setMax(minImpulse, impulse);
	}

	template <int Clip>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkReal* savedImpulse, hkSimdReal& impulse)
    {
        hkSimdReal previous;
        previous.load<1>(savedImpulse);
        if (Clip)
        {
            clipper.wasClipped |= impulse.isGreater(clipper.maxImpulseThreshold);
            hkSimdReal applied;
            applied.setSelect(impulse.greater(clipper.maxImpulseThreshold), clipper.maxImpulseToApply, impulse);
            hkSimdReal sums[2];
            sums[0].load<1>(&clipper.sumUnclipped);
            sums[1].load<1>(&clipper.sumClipped);
            sums[0].add(impulse);
            sums[1].add(applied);
            sums[0].store<1>(&clipper.sumUnclipped);
            sums[1].store<1>(&clipper.sumClipped);
            impulse = applied;
        }
        (previous + impulse).store<1>(savedImpulse);
    }

    template <int SINGLE>
	inline void applyImpulse(VelocityAccumulator& accum, const hkVector4& normal, const JacAngular* angularJacobian, const hkSimdReal& impulse)
	{
		hkVector4 impA; impA.setMul(accum.m_invMassA, impulse);
		if (SINGLE)
		{
			accum.m_linear[0].addMul(impA.getComponent<3>(), normal);
			accum.m_angular[0].addMul(impA, angularJacobian->m_angular[0]);
		}
		else
		{
			hkVector4 impB; impB.setMul(accum.m_invMassB, impulse);
			accum.m_linear[0].addMul(impA.getComponent<3>(), normal);
			accum.m_linear[1].subMul(impB.getComponent<3>(), normal);
			accum.m_angular[0].addMul(impA, angularJacobian->m_angular[0]);
			accum.m_angular[1].addMul(impB, angularJacobian->m_angular[1]);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <int SINGLE, int B, int CLIP, int CONVERGE>
	void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* angularJacobian, int pointIndex, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
	{
		const hkSimdReal dv = calcNormalVelDiff<SINGLE>(accum, header->m_normal, angularJacobian);
		if (CONVERGE)
		{
			converge.maxDv.setMax(converge.maxDv, dv);
		}
		hkSimdReal checkdv;
		checkdv.load<1>(&state->firstNormalImpulse + pointIndex);
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero())
		{
			return;
		}
		hkSimdReal impulse;
		impulse.setMul(getEffMass(angularJacobian), dv);
		normalImpulse(clipper, &state->firstNormalImpulse + pointIndex, impulse);
		clipAndStoreImpulse<CLIP>(clipper, &state->firstNormalImpulse + pointIndex, impulse);
		applyImpulse<SINGLE>(accum, header->m_normal, angularJacobian, impulse);
	}

	template <int SINGLE, int B, int C, int CLIP, int CONVERGE>
	void solveNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
	{
		const JacAngular* angularJacobian = reinterpret_cast<const JacAngular*>(header + 1);
		for (int pointIndex = 0; pointIndex < header->m_numPoints; pointIndex++)
		{
			solveNormal<SINGLE, B, CLIP, CONVERGE>(header, angularJacobian, pointIndex, accum, clipper, state, converge, stats);
			angularJacobian++;
		}
	}
}


template void StreamContactSolver::solveNormals<1,1,1,1,0>(hknpCsUint8Reader&, const hknpStreamContactJacobian*, StreamContactSolver::VelocityAccumulator&, StreamContactSolver::ImpulseClipper&, StreamContactSolver::SolveStateHdr*, StreamContactSolver::ConvergeState&, StreamContactSolver::Stats&);
}   // namespace f4m_1416ce1d0

// @f4 0x1416ce6d0
// StreamContactSolver::solveNormals<0,1,1,1,0>   hknpstreamcontactsolver.cpp:842
namespace f4m_1416ce6e0 {
class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes,
      m_manifoldType, m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipImpulse(hkSimdFloat32 impulse) {
    hkSimdFloat32 unclipped = impulse;
    hkSimdFloat32 limit = maxImpulseToAppply;
    wasClipped |= unclipped.isGreater(maxImpulseThreshold);
    hkVector4fComparison exceeds = unclipped.greater(maxImpulseThreshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    clippedSum.load<1>(&sumClipped);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&sumClipped);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
template <int CLIP>
static __forceinline hkSimdFloat32
clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                    hkSimdFloat32 previous, float *storedImpulse) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -previous;
  impulse.setMax(lower, impulse);
  if (CLIP) {
    impulse = clipper.clipImpulse(impulse);
  }
  (impulse + previous).store<1>(storedImpulse);
  return impulse;
}
template <int STATIC_B>
static __forceinline void
applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                       hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  hkVector4f scaleA, scaleB;
  scaleA.setMul(impulse, accum.m_invMassA);
  if (!STATIC_B)
    scaleB.setMul(impulse, accum.m_invMassB);
  accum.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  if (!STATIC_B)
    accum.m_linVelB.subMul(scaleB.getComponent<3>(), normal);
  accum.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  if (!STATIC_B)
    accum.m_angVelB.addMul(scaleB, aj.m_angular[1]);
  accum.m_iterSumImpulses.add(impulse);
}
template <int StaticB, int Normal, int Clip, int Converge, int StatsEnabled>
void solveNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *,
                  VelocityAccumulator &, ImpulseClipper &, SolveStateHdr *,
                  ConvergeState &, Stats &);

// src: PC_PDB_2019 0x1416ce6e0
template <>
void solveNormals<0, 1, 1, 1, 0>(hknpCsUint8Reader &reader,
                                 const hknpStreamContactJacobian *header,
                                 VelocityAccumulator &accum,
                                 ImpulseClipper &clipper, SolveStateHdr *state,
                                 ConvergeState &converge, Stats &stats) {
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj) {
    hkVector4f angularA, angularB, relativeLinear;
    angularA.setMul(aj->m_angular[0], accum.m_angVelA);
    angularB.setMul(aj->m_angular[1], accum.m_angVelB);
    relativeLinear.setSub(accum.m_linVelA, accum.m_linVelB);
    relativeLinear.mul(header->m_normal);
    angularA.add(angularB);
    angularA.add(relativeLinear);
    hkSimdFloat32 dv =
        aj->m_angular[1].getComponent<3>() - angularA.horizontalAdd<3>();
    hkSimdFloat32 previous =
        hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
    hkSimdFloat32 checkdv;
    checkdv.setMax(previous, dv);
    if (checkdv.isGreaterZero()) {
      hkSimdFloat32 impulse = clipAndStoreImpulse<1>(
          clipper, aj->getEffMass() * dv, previous, state->normalImpulse(pi));
      applyImpulseBroadcast<0>(header->m_normal, *aj, impulse, accum);
    }
  }
}
} // namespace StreamContactSolver
}   // namespace f4m_1416ce6e0

// @f4 0x1416ced50
// StreamContactSolver::solvePairNormal<1,1,1,0>   hknpstreamcontactsolver.cpp:870
namespace f4m_1416ced60 {
struct hknpBodyIdBaseDiscriminant;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    struct PairVelocities
    {
        hkVector4f angularA;  // src: reasoned, from the velocity update
        hkVector4f angularB;  // src: reasoned
        hkVector4f linearA;  // src: reasoned
        hkVector4f linearB;  // src: reasoned
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState;
    struct Stats;

    // src: PC_PDB_2019 0x1416ced60
    template <int SINGLE_BODY, int, int, int>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi,
                         VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
                         ConvergeState&, Stats&)
    {
        hkSimdFloat32 dv0;
        {
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, aj0[0].m_angular[0]);
            projectedVelocity.addMul(accum.linearA, header->m_normal);
            dv0 = aj0[0].m_angular[1].getW() - projectedVelocity.horizontalAdd<3>();
        }
        hkSimdFloat32 dv1;
        {
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, aj0[1].m_angular[0]);
            projectedVelocity.addMul(accum.linearA, header->m_normal);
            dv1 = aj0[1].m_angular[1].getW() - projectedVelocity.horizontalAdd<3>();
        }

        hkSimdFloat32 impulse0 = aj0[0].m_angular[0].getW() * dv0;
        {
            hkSimdFloat32 prevImpulse;
            prevImpulse.load<1>(&state->firstNormalImpulse + pi);
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (clipper.enableSticky)
                minImpulse.sub(prevImpulse);
            impulse0.setMax(minImpulse, impulse0);
            clipper.wasClipped |= impulse0.isGreater(clipper.maxImpulseThreshold);
            hkSimdFloat32 sumClipped;
            sumClipped.load<1>(&clipper.sumClipped);
            hkSimdFloat32 sumUnclipped;
            sumUnclipped.load<1>(&clipper.sumUnclipped);
            sumUnclipped.add(impulse0);
            const hkVector4fComparison over = clipper.maxImpulseThreshold.less(impulse0);
            impulse0.setSelect(over, clipper.maxImpulseToAppply, impulse0);
            sumClipped.add(impulse0);
            sumUnclipped.store<1>(&clipper.sumUnclipped);
            sumClipped.store<1>(&clipper.sumClipped);
            const hkSimdFloat32 impulseApplied = prevImpulse + impulse0;
            impulseApplied.store<1>(&state->firstNormalImpulse + pi);
        }
        {
            hkVector4f velocityImpulse;
            velocityImpulse.setMul(accum.m_invMassA, impulse0);
            accum.linearA.addMul(velocityImpulse.getComponent<3>(), header->m_normal);
            accum.angularA.addMul(velocityImpulse, aj0[0].m_angular[0]);
            if (!SINGLE_BODY)
            {
                hkVector4f velocityImpulseB;
                velocityImpulseB.setMul(accum.m_invMassB, impulse0);
                accum.linearB.subMul(velocityImpulseB.getComponent<3>(), header->m_normal);
                accum.angularB.addMul(aj0[0].m_angular[1], velocityImpulseB);
            }
            accum.m_iterSumImpulses.add(impulse0);
        }

        // The second point sees the velocity change from the first impulse.
        hkVector4f dependency;
        dependency.setMul(aj0[0].m_angular[0], aj0[1].m_angular[0]);
        dependency.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        const hkSimdFloat32 pairDependency = dependency.dot<4>(accum.m_invMassA);
        dv1.subMul(pairDependency, impulse0);

        const int nextPoint = pi + 1;
        hkSimdFloat32 previousImpulse1;
        previousImpulse1.load<1>(&state->firstNormalImpulse + nextPoint);
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(previousImpulse1, dv1);
        if (checkdv1.isLessEqualZero())
            return;

        hkSimdFloat32 impulse1 = aj0[1].m_angular[0].getW() * dv1;
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (clipper.enableSticky)
                minImpulse.sub(previousImpulse1);
            impulse1.setMax(minImpulse, impulse1);
            clipper.wasClipped |= impulse1.isGreater(clipper.maxImpulseThreshold);
            hkSimdFloat32 sumClipped;
            sumClipped.load<1>(&clipper.sumClipped);
            hkSimdFloat32 sumUnclipped;
            sumUnclipped.load<1>(&clipper.sumUnclipped);
            sumUnclipped.add(impulse1);
            const hkVector4fComparison over = clipper.maxImpulseThreshold.less(impulse1);
            impulse1.setSelect(over, clipper.maxImpulseToAppply, impulse1);
            sumClipped.add(impulse1);
            sumUnclipped.store<1>(&clipper.sumUnclipped);
            sumClipped.store<1>(&clipper.sumClipped);
            const hkSimdFloat32 impulseApplied = previousImpulse1 + impulse1;
            impulseApplied.store<1>(&state->firstNormalImpulse + nextPoint);
        }
        {
            hkVector4f velocityImpulse;
            velocityImpulse.setMul(accum.m_invMassA, impulse1);
            accum.linearA.addMul(velocityImpulse.getComponent<3>(), header->m_normal);
            accum.angularA.addMul(velocityImpulse, aj0[1].m_angular[0]);
            if (!SINGLE_BODY)
            {
                hkVector4f velocityImpulseB;
                velocityImpulseB.setMul(accum.m_invMassB, impulse1);
                accum.linearB.subMul(velocityImpulseB.getComponent<3>(), header->m_normal);
                accum.angularB.addMul(aj0[1].m_angular[1], velocityImpulseB);
            }
            accum.m_iterSumImpulses.add(impulse1);
        }
    }

    template void solvePairNormal<1, 1, 1, 0>(const hknpStreamContactJacobian*, const JacAngular*, int,
                                             VelocityAccumulator&, ImpulseClipper&, SolveStateHdr*, ConvergeState&, Stats&);
}
}   // namespace f4m_1416ced60

// @f4 0x1416cefa0
// StreamContactSolver::solvePairNormal<1,1,0,1>   hknpstreamcontactsolver.cpp:870
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416cefb0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear = accum.m_linVelA;
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}
static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       hkSimdFloat32 old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  (old + impulse).store<1>(stored);
}
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 hkSimdFloat32 impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f scaleA;
  scaleA.setMul(impulse, accum.m_invMassA);
  velocity.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  hkSimdFloat32 sum = accum.m_iterSumImpulses;
  sum.add(impulse);
  accum.m_iterSumImpulses = sum;
}
static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cefb0
template <>
void solvePairNormal<1, 1, 0, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  const JacAngular &second = aj0[1];
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, second, accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0;
  old0.load<1>(state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadcast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], second, accum));
  hkSimdFloat32 old1, checkdv1;
  old1.load<1>(state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * second.getEffMass();
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadcast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace f4m_1416cefb0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416cf160
// StreamContactSolver::solvePairNormal<1,1,0,0>   hknpstreamcontactsolver.cpp:870
namespace f4m_1416cf170 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class and members)
struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

// src: PDB 1.10.155 (class, base, size <0x4> and members)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class and members)
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // src: PDB 1.10.155 (class and members)
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    // src: PDB 1.10.155 (class and members)
    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    // src: PDB 1.10.155 (class, base and members)
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    // src: PDB 1.10.155 (class and members)
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    // src: PDB 1.10.155 (class and members)
    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    // src: PDB 1.10.155 (class and members)
    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    // src: PDB 1.10.155
    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B, const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
    {
        hkVector4f va;
        va.setMul(angJac0A, angJac1A);
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 result = va.dot<4>(invMassA);
        if (!SINGLE_BODY)
        {
            hkVector4f vb;
            vb.setMul(angJac0B, angJac1B);
            vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            result.add(vb.dot<4>(invMassB));
        }
        return result;
    }

    template <int BODY_A_ONLY, int APPLY_A_ONLY, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cf170
    template <>
    void solvePairNormal<1, 1, 0, 0>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<1>(header, aj0, accum);
        hkSimdFloat32 dv1 = calcNormalVelDiff<1>(header, aj0 + 1, accum);

        hkSimdFloat32 impulse0 = aj0[0].getEffMass() * dv0;
        clipAndStoreImpulse<0>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<1>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);

        hkSimdFloat32 dep = calcPairDependency<1>(aj0[0].m_angular[0], aj0[0].m_angular[1], aj0[1].m_angular[0], aj0[1].m_angular[1], accum.m_invMassA, accum.m_invMassB);
        dv1.subMul(dep, impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 impulse = aj0[1].getEffMass() * dv1;
            clipAndStoreImpulse<0>(clipper, impulse, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<1>(impulse, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
        }
    }
}
}   // namespace f4m_1416cf170

// @f4 0x1416cf300
// StreamContactSolver::solvePairNormal<0,1,1,1>   hknpstreamcontactsolver.cpp:870
namespace f4m_1416cf310 {
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToApply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipImpulse(hkSimdFloat32 unclipped) {
    hkSimdFloat32 impulse;
    const hkSimdFloat32 threshold = maxImpulseThreshold;
    wasClipped |= unclipped.isGreater(threshold);
    hkVector4fComparison exceeds = unclipped.greater(threshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(exceeds.m_mask, maxImpulseToApply.m_real),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    float &limitedTotal = sumClipped;
    clippedSum.load<1>(&limitedTotal);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&limitedTotal);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction;
  float normalImpulses[1];
  float *normalImpulse(int i) { return normalImpulses + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear;
  linear.setSub(accum.m_linVelA, accum.m_linVelB);
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.addMul(accum.m_angVelB, aj.m_angular[1]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}

static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       const hkSimdFloat32 &old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  impulse = clipper.clipImpulse(impulse);
  (old + impulse).store<1>(stored);
}

static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 const hkSimdFloat32 &impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f &angularB = accum.m_angVelB;
  hkVector4f scale[2];
  scale[0].setMul(impulse, accum.m_invMassA);
  scale[1].setMul(impulse, accum.m_invMassB);
  velocity.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
  velocity.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scale[0], aj.m_angular[0]);
  angularB.addMul(scale[1], aj.m_angular[1]);
  accum.m_iterSumImpulses.setAdd(impulse, accum.m_iterSumImpulses);
}

static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  // Both dot products use body A. The linear weight is set twice.
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  coupling.add(crossMass.dot<4>(accum.m_invMassA));
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cf310
template <>
void solvePairNormal<0, 1, 1, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, aj0[1], accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0 = hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadcast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], aj0[1], accum));
  hkSimdFloat32 old1, checkdv1;
  old1.setFromFloat(*state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  const JacAngular &second = aj0[1];
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadcast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace f4m_1416cf310

// @f4 0x1416cf610
// StreamContactSolver::solvePairNormal<0,1,1,0>   hknpstreamcontactsolver.cpp:870
namespace f4m_1416cf620 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416cf620
    template void solvePairNormal<0, 1, 1, 0>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace f4m_1416cf620

// @f4 0x1416cfb70
// StreamContactSolver::solvePairNormal<0,1,0,0>   hknpstreamcontactsolver.cpp:870
namespace f4m_1416cfb80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416cfb80
    template void solvePairNormal<0, 1, 0, 0>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace f4m_1416cfb80

// @f4 0x1416d0080
// StreamContactSolver::solvePairNormals<1,1,1,0>   hknpstreamcontactsolver.cpp:905
namespace f4m_1416d0090 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        dv1 = dv1 - dependency.dot<4>(accum.m_invMassA) * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d0090
    template void solvePairNormals<1, 1, 1, 0>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace f4m_1416d0090

// @f4 0x1416d0500
// StreamContactSolver::solvePairNormals<1,1,0,0>   hknpstreamcontactsolver.cpp:905
namespace f4m_1416d0510 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpCsUint8Reader;
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToAppply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
};
struct SolveStateHdr {
  float frictionFraction;
  float firstNormalImpulse;
  float *normalImpulse(int i) { return &firstNormalImpulse + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear = accum.m_linVelA;
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}
static __forceinline hkSimdFloat32 clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 impulse,
                                                       float *stored) {
  hkSimdFloat32 old;
  old.load<1>(stored);
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  (impulse + old).store<1>(stored);
  return impulse;
}
static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 const hkSimdFloat32& impulse, VelocityAccumulator &accum) {
  PairVelocities& velocity = accum;
  hkVector4f scaleA;
  scaleA.setMul(impulse, accum.m_invMassA);
  velocity.m_linVelA.addMul(scaleA.getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scaleA, aj.m_angular[0]);
  accum.m_iterSumImpulses.add(impulse);
}
static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular *aj,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj[0].m_angular[0], aj[1].m_angular[0]);
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  return coupling;
}
static __forceinline void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0,
                                          int pi, VelocityAccumulator &accum, ImpulseClipper &clipper,
                                          SolveStateHdr *state) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, aj0[1], accum);
  hkSimdFloat32 impulse0 =
      clipAndStoreImpulse(clipper, dv0 * aj0[0].getEffMass(), state->normalImpulse(pi));
  applyImpulseBroadcast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0, accum));
  hkSimdFloat32 old;
  old.load<1>(state->normalImpulse(pi + 1));
  hkSimdFloat32 active;
  active.setMax(old, dv1);
  if (!active.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse1.setMax(lower, impulse1);
  hkSimdFloat32 total;
  total.setAdd(old, impulse1);
  total.store<1>(state->normalImpulse(pi + 1));
  applyImpulseBroadcast(header->m_normal, aj0[1], impulse1, accum);
}
template <int STATIC_B, int PAIR, int CLIP, int CONVERGE>
void solvePairNormals(hknpCsUint8Reader &, const hknpStreamContactJacobian *, VelocityAccumulator &,
                      ImpulseClipper &, SolveStateHdr *, ConvergeState &, Stats &);

// src: shared symbol map 0x1416d0510
template <>
void solvePairNormals<1, 1, 0, 0>(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                  VelocityAccumulator &accum, ImpulseClipper &clipper,
                                  SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  const JacAngular *aj0 = reinterpret_cast<const JacAngular *>(header + 1);
  for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
    solvePairNormal(header, aj0, pi, accum, clipper, state);
}
} // namespace StreamContactSolver
}   // namespace f4m_1416d0510

// @f4 0x1416d0a20
// StreamContactSolver::solvePairNormals<0,1,1,0>   hknpstreamcontactsolver.cpp:905
namespace f4m_1416d0a30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 effMassDep = dependency.dot<4>(accum.m_invMassA);
        if (!BODY_A_ONLY)
        {
            // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
            // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
            dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
            effMassDep = dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
        }
        dv1 = dv1 - effMassDep * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d1020
    template void solvePairNormals<0, 1, 1, 0>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace f4m_1416d0a30

// @f4 0x1416d1010
// StreamContactSolver::solvePairNormals<0,1,0,0>   hknpstreamcontactsolver.cpp:905
namespace f4m_1416d1020 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 effMassDep = dependency.dot<4>(accum.m_invMassA);
        if (!BODY_A_ONLY)
        {
            // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
            // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
            dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
            effMassDep = dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
        }
        dv1 = dv1 - effMassDep * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d1020
    template void solvePairNormals<0, 1, 0, 0>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace f4m_1416d1020

// @f4 0x1416d1300
// StreamContactSolver::SolveStateHdr::write<1>   hknpstreamcontactsolver.cpp:560
namespace f4m_1416d1310 {
struct hknpManifoldSolverInfo
{
	hkHalf m_frictionRhsMultiplier;
};

struct hknpManifoldCollisionCache
{
	hkUint8 m_pad00[0x0b];
	hkUint8 m_sizeInQuads;             // 0x0b
	hkUint8 m_pad0c[0x09];
	hkUint8 m_flags;                   // 0x15
	hkUint8 m_pad16[0x02];
	hkUint32 m_numContactPointsBits;   // 0x18
	hkUint8 m_pad1c[0x04];
	hknpManifoldSolverInfo m_manifoldSolverInfo; // 0x20

	__forceinline int getNumPoints() const { return m_numContactPointsBits & 0xf; }

	__forceinline hkReal* getNormalImpulsesAddress()
	{
		const int hasNoImpulses = m_flags & 1;
		const int pointsSize = ((getNumPoints() * int(sizeof(hkReal)) + 15) & ~15) * (1 - hasNoImpulses);
		const int offset = pointsSize + (m_sizeInQuads + hasNoImpulses * 4) * 16;
		return reinterpret_cast<hkReal*>(reinterpret_cast<char*>(this) + offset);
	}

	__forceinline hkHalf& getImpulsesApplied() { return m_manifoldSolverInfo.m_frictionRhsMultiplier; }
};

namespace StreamContactSolver
{
	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		template <int N>
		void write(hknpManifoldCollisionCache* cache, int numPoints);
	};
}

// src: PC_PDB_2019 0x1416d1310
template <>
void StreamContactSolver::SolveStateHdr::write<1>(hknpManifoldCollisionCache* cache, int numPoints)
{
	hkReal* __restrict normalImpulses = cache->getNormalImpulsesAddress();
	const hkReal* __restrict src = &firstNormalImpulse;
	for (int i = 0; i < numPoints; i++)
	{
		normalImpulses[i] = src[i];
	}
	hkHalf& pimp = cache->getImpulsesApplied();
	pimp.setReal<false>(frictionFraction);
}
}   // namespace f4m_1416d1310

// @f4 0x1416d1460
// StreamContactSolver::WriterHelper<1>::WriterHelper<1>   hknpstreamcontactsolverhelper.h:130
namespace f4m_1416d1470 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object2*, Object2*, void*, int);

void* StreamContactSolver_WriterHelper_ctor(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m10 = apArg4;
    if (((int)(apArg2->m10 + apArg4)) <= 0xfe0)
    {
        apArg1->m8 = ((uint8_t*)&apArg2->m8->m20 + (__int64)apArg2->m10);
        return apArg1;
    }
    apArg1->m8 = (hkBlockStreamBase_Writer_allocateAndAccessNewBlock(apArg2, apArg2, apArg3, apArg4));
    return apArg1;
}
}   // namespace f4m_1416d1470

// @f4 0x1416d15b0
// hknpContactSolverEvent::hknpContactSolverEvent   hknpsolverevents.h:36
namespace f4m_1416d15c0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpEventType
{
    enum Enum : int;
};

class hkCommand
{
protected:
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENT = 0,
    };

    enum DispatchFilter
    {
        DISPATCH_ALL = 3,
    };

    hkCommand(PrimaryType primaryType, hkUint16 secondaryType, int size)
    {
        const hkUint16 alignedSize = static_cast<hkUint16>((size + 15) & ~15);
        m_primaryType = primaryType;
        m_dispatchFilter = DISPATCH_ALL;
        m_secondaryType = secondaryType;
        m_size = alignedSize;
    }

    hkUint16 m_size;
    hkEnum<PrimaryType, hkUint8> m_primaryType;
    hkEnum<DispatchFilter, hkUint8> m_dispatchFilter;
    hkUint16 m_secondaryType;
};

struct hknpEvent : hkCommand
{
protected:
    hknpEvent(hknpEventType::Enum type, int size)
        : hkCommand(TYPE_PHYSICS_EVENT, static_cast<hkUint16>(type), size)
    {
    }
};

struct hknpBinaryBodyEvent : hknpEvent
{
protected:
    hknpBinaryBodyEvent(hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB)
        : hknpEvent(type, size)
    {
        m_bodyIds[0] = bodyA;
        m_bodyIds[1] = bodyB;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpContactJacobian;

struct __declspec(align(16)) hknpContactSolverEvent : hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB);

    enum JacobianType
    {
        JACOBIAN_TYPE_INVALID = 2,
    };

    const hknpContactJacobian* m_contactJacobian;
    hkUint8 m_manifoldIndex;
    hkEnum<JacobianType, hkUint8> m_jacobianType;
};

// src: PC_PDB_2019 0x1416d15c0
hknpContactSolverEvent::hknpContactSolverEvent(
    hknpEventType::Enum type, int size, hknpBodyId bodyA, hknpBodyId bodyB)
    : hknpBinaryBodyEvent(type, size, bodyA, bodyB),
      m_contactJacobian(nullptr),
      m_manifoldIndex(0),
      m_jacobianType(JACOBIAN_TYPE_INVALID)
{
}
}   // namespace f4m_1416d15c0

// @f4 0x1416d15f0
// hknpCsContactJacRange::hknpCsContactJacRange   hknpconstraintsolver.h:336
namespace f4m_1416d1600 {
// src: PC_PDB_2019 0x1416d1600 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpCsJacAndTempsRange
{
public:
    hknpCsJacAndTempsRange() : unk0C(0), unk10(0), unk20(0), unk3C(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    uint8_t unk20;   // 20
    uint8_t pad21[0x1b];
    uint32_t unk3C;   // 3C
};

struct hknpCsContactJacWriter_SolveStateInfo
{
    hknpCsContactJacWriter_SolveStateInfo() : unk00(0), unk04(0) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint8_t pad08[0x8];
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacRange();

    hknpCsContactJacWriter_SolveStateInfo m_solveStateInfo;   // 40 hknpCsContactJacWriter::SolveStateInfo
};

hknpCsContactJacRange::hknpCsContactJacRange()
    : m_solveStateInfo()
{
}
}   // namespace f4m_1416d1600

// @f4 0x1416d1610
// hknpCsJacAndTempsRange::hknpCsJacAndTempsRange   hknpconstraintsolver.inl:16
namespace f4m_1416d1620 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0x1b];
    int m3c; // +0x3c
};


Object* hknpCsJacAndTempsRange_ctor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m20 = apArg2;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    apArg1->m3c = 0;
    return apArg1;
}
}   // namespace f4m_1416d1620

// @f4 0x1416d1630
// hknpCsJacRange::hknpCsJacRange   hknpconstraintsolver.inl:11
namespace f4m_1416d1640 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};


Object* hknpCsJacRange_ctor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m20 = apArg2;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1416d1640

// @f4 0x1416d1640
// hknpCsUint8Reader::hknpCsUint8Reader
namespace f4m_1416d1650 {
// src: PC_PDB_2019 0x1416d1650  
struct hknpCsUint8Reader_ctor
{
    hknpCsUint8Reader_ctor();
};

hknpCsUint8Reader_ctor::hknpCsUint8Reader_ctor()
{
}
}   // namespace f4m_1416d1650

// @f4 0x1416d1650
// hknpManifold::hknpManifold
namespace f4m_1416d1660 {
// src: PC_PDB_2019 0x1416d1660  hknpStreamContactJacobian::hknpStreamContactJacobian()
struct hknpManifold_ctor
{
    hknpManifold_ctor();
};

hknpManifold_ctor::hknpManifold_ctor()
{
}
}   // namespace f4m_1416d1660

// @f4 0x1416d1660
// hknpMotionWeldTOICommand::hknpMotionWeldTOICommand   hknpinternalcommands.h:124
namespace f4m_1416d1670 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

struct hknpBodyIdBaseDiscriminant;

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hkCommand
{
    enum PrimaryType
    {
        TYPE_PHYSICS_EVENTS = 2
    };

    hkCommand(PrimaryType type, hkUint16 subType, int sizeInBytes)
    {
        m_sizePaddedTo16 = hkUint16(sizeInBytes);
        m_filterBits = 0;
        m_primaryType = hkUint8(type);
        m_secondaryType = subType;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8  m_filterBits;
    hkUint8  m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpEventType
{
    enum Enum
    {
        MOTION_WELD_TOI = 3
    };
};

struct hknpEvent : public hkCommand
{
    hknpEvent(hkUint16 subType, int sizeInBytes) : hkCommand(TYPE_PHYSICS_EVENTS, subType, sizeInBytes) {}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBinaryBodyEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpEvent(subType, sizeInBytes)
    {
        m_bodyIds[0] = idA;
        m_bodyIds[1] = idB;
    }

    hknpBodyId m_bodyIds[2];
};

struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    hknpContactSolverEvent(hkUint16 subType, int sizeInBytes, hknpBodyId idA, hknpBodyId idB)
        : hknpBinaryBodyEvent(subType, sizeInBytes, idA, idB)
    {
        m_contactJacobian = 0;
        unk18 = 0;
        unk19 = 2;
    }

    void*   m_contactJacobian;
    hkUint8 unk18;
    hkUint8 unk19;
};

struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
    hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB);
};

// src: PC_PDB_2019 0x1416d1670
hknpMotionWeldTOICommand::hknpMotionWeldTOICommand(hknpBodyId idA, hknpBodyId idB)
    : hknpContactSolverEvent(hknpEventType::MOTION_WELD_TOI, sizeof(hknpMotionWeldTOICommand), idA, idB)
{
}
}   // namespace f4m_1416d1670

// @f4 0x1416d1690
// hknpStreamContactJacobian::hknpStreamContactJacobian
namespace f4m_1416d16a0 {
// src: PC_PDB_2019 0x1416d16a0  hknpStreamContactJacobian::hknpStreamContactJacobian()
struct hknpStreamContactJacobian_ctor
{
    hknpStreamContactJacobian_ctor();
};

hknpStreamContactJacobian_ctor::hknpStreamContactJacobian_ctor()
{
}
}   // namespace f4m_1416d16a0

// @f4 0x1416d16a0
// hkBlockStream<unsigned char>::Modifier::~Modifier
namespace f4m_1416d16b0 {
struct BlockStreamReaderU8
{
    void hkBlockStream_Modifier_dtor();
};

void BlockStreamReaderU8::hkBlockStream_Modifier_dtor()
{
}
}   // namespace f4m_1416d16b0

// @f4 0x1416d16b0
// hkBlockStreamBase::Modifier::~Modifier
namespace f4m_1416d16c0 {
class hkBaseObject {
public:
    virtual void hkBlockStreamBase_Modifier_dtor();
};

// src: PC_PDB_2019 0x1416d16c0
void hkBaseObject::hkBlockStreamBase_Modifier_dtor() {}
}   // namespace f4m_1416d16c0

// @f4 0x1416d16c0
// hkBlockStream<unsigned char>::Reader::~Reader
namespace f4m_1416d16d0 {
class hknpCsUint8Reader
{
public:
    ~hknpCsUint8Reader();
    void* m_reader;
};

// src: PC_PDB_2019 0x1416d16d0
hknpCsUint8Reader::~hknpCsUint8Reader()
{
}
}   // namespace f4m_1416d16d0

// @f4 0x1416d16d0
// hkBlockStreamBase::Reader::~Reader   hkblockstreambaseiterators.inl:17
namespace f4m_1416d16e0 {
class hkBlockStreamBase
{
public:
    class Reader
    {
    public:
        ~Reader();
        void* m_data;
    };
};

// src: PC_PDB_2019 0x1416d16e0
hkBlockStreamBase::Reader::~Reader()
{
}
}   // namespace f4m_1416d16e0

// @f4 0x1416d16e0
// hknpCsUint8Reader::~hknpCsUint8Reader
namespace f4m_1416d16f0 {
// No-op stub: the function performs no work and returns without a value.
void hknpCsUint8Reader_dtor()
{
}
}   // namespace f4m_1416d16f0

// @f4 0x1416d16f0
// hkEnum<enum hknpContactSolverType::Enum,unsigned char>::operator=   hkbasetypes.h:763
namespace f4m_1416d1700 {
struct ContactSolverTypeEnum
{
    void hkEnum_op_assign(int e);
    unsigned char m_storage;
};

void ContactSolverTypeEnum::hkEnum_op_assign(int e)
{
    m_storage = (unsigned char)e;
}
}   // namespace f4m_1416d1700

// @f4 0x1416d1700
// hknpStreamContactJacobian::operator=
namespace f4m_1416d1710 {
struct Big { char bytes[8]; int a[6]; __m128 v; int b; short s1, s2; unsigned long long q; };
void* Copy(Big* dst, const Big* src) {

    for (int i = 0; i < 8; ++i) ((unsigned char*)dst)[i] = ((const unsigned char*)src)[i];
    for (int i = 0; i < 6; ++i) dst->a[i] = src->a[i];
    dst->v = src->v;
    dst->b = src->b;
    dst->s1 = src->s1;
    dst->s2 = src->s2;
    dst->q = src->q;
    return dst;
}
}   // namespace f4m_1416d1710

// @f4 0x1416d1790
// hkEnum<enum hknpManifoldBase::ManifoldType,unsigned char>::operator==   hkbasetypes.h:767
namespace f4m_1416d17a0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkEnum_op_equals(Object* apArg1, Object2* apArg2, unsigned char apArg3)
{
    apArg2->m0 = (apArg1->m0 == apArg3);
    return apArg2;
}
}   // namespace f4m_1416d17a0

// @f4 0x1416d17a0
// hkArrayBase<hkBlockStreamBase::Range const *>::operator[]   hkarray.inl:20
namespace f4m_1416d17b0 {
struct PointerArray_1416d17b0 {
    void** data;
};

void** hkArrayBase_op_at(const PointerArray_1416d17b0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1416d17b0

// @f4 0x1416d17b0
// hkArrayBase<hknpCsContactJacRange const *>::operator[]   hkarray.inl:20
namespace f4m_1416d17c0 {
struct PointerArray_1416d17c0 {
    void** data;
};

void** hkArrayBase_op_at_2(const PointerArray_1416d17c0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1416d17c0

// @f4 0x1416d17c0
// hkArrayBase<hknpCsContactJacRange>::operator[]   hkarray.inl:13
namespace f4m_1416d17d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacRange
{
    uint8_t unknown000[0x50];
};

struct hkArrayBasehknpCsContactJacRange
{
    hknpCsContactJacRange* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hknpCsContactJacRange& hkArrayBase_op_at_3(hkArrayBasehknpCsContactJacRange* const object, int index)
{
    return object->m_data[index];
}
}   // namespace f4m_1416d17d0

// @f4 0x1416d17d0
// hkEnum<enum hknpManifoldBase::ManifoldType,unsigned char>::operator enum hknpManifoldBase::ManifoldType   hkbasetypes.h:759
namespace f4m_1416d17e0 {
// src: PC_PDB_2019 0x1416d17e0  hkPadSpu<hknpModifierManager*>::operator->
struct hkPadSpu
{
    uint8_t value;            // 0x00
    unsigned int operator->() const;
};

unsigned int hkPadSpu::operator->() const
{
    return value;
}
}   // namespace f4m_1416d17e0

// @f4 0x1416d17e0
// hkPadSpu<hknpModifierManager *>::operator hknpModifierManager *   hkbasetypes.h:883
namespace f4m_1416d17f0 {
// src: PC_PDB_2019 0x1416d17f0  hkPadSpu<hknpModifierManager*>::operator hknpModifierManager*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkPadSpu::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1416d17f0

// @f4 0x1416d17f0
// hkPadSpu<hknpModifierManager *>::operator->   hkbasetypes.h:878
namespace f4m_1416d1800 {
// src: PC_PDB_2019 0x1416d1800  hkPadSpu<hknpModifierManager*>::operator->
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_op_arrow() const;
};

void* hkPadSpu::hkPadSpu_op_arrow() const
{
    return ptr;
}
}   // namespace f4m_1416d1800

// @f4 0x1416d1800
// hkBlockStream<unsigned char>::Modifier::access   hkblockstream.inl:193
namespace f4m_1416d1810 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStream_Modifier_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStream_Modifier_access()
{
    return form;
}
}   // namespace f4m_1416d1810

// @f4 0x1416d1810
// hkBlockStreamBase::Modifier::access   hkblockstreambaseiterators.inl:370
namespace f4m_1416d1820 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStreamBase_Modifier_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStreamBase_Modifier_access()
{
    return form;
}
}   // namespace f4m_1416d1820

// @f4 0x1416d1820
// hkBlockStreamBase::Reader::access   hkblockstreambaseiterators.inl:53
namespace f4m_1416d1830 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkBlockStreamBase_Reader_access();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkBlockStreamBase_Reader_access()
{
    return form;
}
}   // namespace f4m_1416d1830

// @f4 0x1416d1830
// hknpCsContactJacWriter::SolveStateInfo::add   hknpconstraintsolver.h:319
namespace f4m_1416d1840 {
void hknpCsContactJacWriter_SolveStateInfo_add(int* object, int count, int maximum)
{
    *object += count;
    if (object[1] > maximum)
        maximum = object[1];
    object[1] = maximum;
}
}   // namespace f4m_1416d1840

// @f4 0x1416d1840
// hkSimdFloat32::addMul   hksimdfloat32.inl:90
namespace f4m_1416d1850 {
// src: REASONED 0x1416d1850
//
// No name for this address survived in the symbol data. It is the four-wide float kernel of
// the engine's vector math: it multiplies two adjacent vectors and adds the running value,
// all four lanes at once, which is why it moves whole 16-byte values.

// A four-wide float vector: the engine keeps one per SSE register.
class Vector4
{
public:
    __m128 m_quad;
};

// Stores a * b + value back into value.
void hkSimdFloat32_addMul(Vector4* apResult, const Vector4* apA, const Vector4* apB)
{
    apResult->m_quad = _mm_add_ps(_mm_mul_ps(apA->m_quad, apB->m_quad), apResult->m_quad);
}
}   // namespace f4m_1416d1850

// @f4 0x1416d1850
// hkBlockStream<unsigned char>::Reader::advanceAndAccessNext   hkblockstream.inl:131
namespace f4m_1416d1860 {
// src: PC_PDB_2019 0x1416d1860
namespace hkBlockStreamBase
{
	class Reader
	{
	public:
		char m_pad0[8];
		const char* m_pData;
		char m_pad10[4];
		int m_iCount;

		const void* Advance(int numBytes);

	protected:
		const void* advanceToNewBlock();
	};
}

// src: PC_PDB_2019 0x1416d1860
const void* hkBlockStreamBase::Reader::Advance(int numBytes)
{
	if (--m_iCount > 0)
	{
		const char* pNew = m_pData + numBytes;
		m_pData = pNew;
		return pNew;
	}
	return advanceToNewBlock();
}
}   // namespace f4m_1416d1860

// @f4 0x1416d1870
// hkBlockStreamBase::Reader::advanceAndAccessNext   hkblockstreambaseiterators.inl:31
namespace f4m_1416d1880 {
class hkBlockStreamBase
{
public:
    class Block;

    class Reader
    {
    public:
        const void* advanceAndAccessNext(int thisElemSize);

        const Block* m_currentBlock;              // 0x00
        const char* m_currentByteLocation;        // 0x08
        int m_numElementsToReadInOtherBlocks;     // 0x10
        int m_numElementsToReadInThisBlock;       // 0x14

    protected:
        const void* advanceToNewBlock();
    };
};

// src: PC_PDB_2019 0x1416d1880
const void* hkBlockStreamBase::Reader::advanceAndAccessNext(int thisElemSize)
{
    if (--m_numElementsToReadInThisBlock > 0)
    {
        const char* pNext = m_currentByteLocation + thisElemSize;
        m_currentByteLocation = pNext;
        return pNext;
    }
    return advanceToNewBlock();
}
}   // namespace f4m_1416d1880

// @f4 0x1416d1890
// StreamContactSolver::allocateTemps   hknpstreamcontactsolver.cpp:2553
namespace f4m_1416d18a0 {
class hkBlockStreamBase {
public:
    class Stream {
    public:
        void* m_allocator;
        int m_numTotalElements;
    };

    class Writer {
    public:
        Stream* m_blockStream;
        void* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        void* unk18;
        void* unk20;

        void batchReserveAndAdvance(int numElements, int elementSize);
    };

    class Range {
    public:
        void* m_startBlock;
        uint16_t m_startByteOffset;
        uint16_t m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* writer)
        {
            void* block = writer->m_currentBlock;
            uint16_t byteOffset = static_cast<uint16_t>(writer->m_currentByteLocation);
            uint16_t blockNumElems = static_cast<uint16_t>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteOffset = byteOffset;
            m_startBlockNumElements = blockNumElems;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {
};

class hknpCsJacAndTempsRange {
public:
    uint8_t m_jacobians[0x30];
    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
    int m_numTempBytes;
    int m_numManifolds;
    uint64_t unk48;
};

namespace StreamContactSolver {
    void allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer);
}

// Reserves the solver temporaries of a jacobian range in the writer, adding the per-block overhead
// for every block boundary the reservation crosses.
// src: PC_PDB_2019 0x1416d18a0
void StreamContactSolver::allocateTemps(hknpCsContactJacRange* jacRange, hknpCsUint8Writer* writer)
{
    int overheadPerBlock = jacRange->m_numManifolds * 4 + 4;
    int bytes = writer->m_currentByteLocation + jacRange->m_numTempBytes;
    int overhead = 0;
    int numBlocks = bytes / 0xfe0;
    while (numBlocks > 0) {
        bytes += numBlocks * (overheadPerBlock - 0xfe0);
        overhead += numBlocks * overheadPerBlock;
        numBlocks = bytes / 0xfe0;
    }
    hkBlockStreamBase::Range* range = &jacRange->m_tempsRange;
    range->setStartPoint(writer);
    writer->batchReserveAndAdvance((jacRange->m_numTempBytes + overhead) / 4, 4);
    range->setEndPoint(writer);
}
}   // namespace f4m_1416d18a0

// @f4 0x1416d1ad0
// StreamContactSolver::WriterHelperContig::begin   hknpstreamcontactsolverhelper.h:41
namespace f4m_1416d1ae0 {
extern void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock();

void StreamContactSolver_WriterHelperContig_begin(void* apArg1, int apArg2, void*& apArg3)
{
    int size = *(int*)((uint8_t*)apArg1 + 0x10);
    int offset = size + apArg2;
    if (offset <= 0xfe0)
    {
        void* block = *(void**)((uint8_t*)apArg1 + 0x8);
        block = (uint8_t*)block + 0x20 + size;
        apArg3 = block;
    }
    else
    {
        apArg3 = hkBlockStreamBase_Writer_allocateAndAccessNewBlock();
    }
}
}   // namespace f4m_1416d1ae0

// @f4 0x1416d4970
// StreamContactSolver::firePostBuildModifiers   hknpstreamcontactjacobianutil.h:206
namespace f4m_1416d4980 {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpManifold;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
class hknpModifierManager;

struct hknpStreamContactJacobian
{
	hkUint8 m_flags;
	char pad1[0x17];
	float m_clipMaxImpulse;
};

class hknpModifier
{
public:
	virtual ~hknpModifier();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tc, const hknpSolverInfo& solverInfo,
		const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
		const hknpManifold* manifold, hknpStreamContactJacobian* jacobian, int manifoldIndex);
};

class hknpModifierManager
{
public:
	enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 1 };

	struct ModifierEntry
	{
		hkUint32 m_enabledFunctions;
		hknpModifier* m_modifier;
	};

	struct ModifierEntries
	{
		hkUint32 m_allEnabledFlags;
		int m_numModifiers;
		ModifierEntry m_entries[16];
		char pad108[8];
	};

	__forceinline bool isFunctionRegistered(FunctionType f, hkUint32 flags) const
	{
		return (m_modifiersPerFunction[f].m_allEnabledFlags & flags) != 0;
	}

	ModifierEntries m_modifiersPerFunction[5];
};

class hknpSimulationThreadContext
{
public:
	char pad0[0x30];
	hknpModifierManager* m_modifierManager;
};

namespace StreamContactSolver
{
	void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
		const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
		hknpManifoldCollisionCache* cache, unsigned int bodyFlags);
}

// src: PC_PDB_2019 0x1416d4980
void StreamContactSolver::firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
	const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
	hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
	if (modMan->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, bodyFlags))
	{
		const hknpModifierManager::ModifierEntries& entries = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
		int i = 0;
		do
		{
			const hknpModifierManager::ModifierEntry& entry = entries.m_entries[i];
			if (entry.m_enabledFunctions & bodyFlags)
			{
				entry.m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
			}
		} while (++i < entries.m_numModifiers);

		if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
		{
			jh->m_flags &= ~0x08;
		}
	}
}
}   // namespace f4m_1416d4980

// @f4 0x1416d4a60
// StreamContactSolver::firePostSolveModifiers   hknpstreamcontactjacobianutil.h:244
namespace f4m_1416d4a70 {
class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;

    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
};

struct hknpJacobianModifierHeader
{
    hkUint32 m_enabledFlags;
};

extern "C" const int DAT_142dc0c58[];

struct hknpStreamContactJacobian
{
    enum ModifierType
    {
        MOD_POST_SOLVE = 4,
        MOD_POST_SOLVE_CLIPPED = 8,
        MOD_IMPULSE_CLIPPED_EVENT = 16
    };

    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    char pad10[0x28];
    hknpManifoldCollisionCache* m_manifoldCache;

    __forceinline const hknpJacobianModifierHeader* getJacModHdr() const
    {
        const int offset = (m_numPoints + 2) * 32 + DAT_142dc0c58[m_frictionType];
        return reinterpret_cast<const hknpJacobianModifierHeader*>(reinterpret_cast<const char*>(this) + offset);
    }
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpStreamContactJacobian* m_contactJacobian;
        const hknpStreamContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };

    virtual ~hknpModifier();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void postContactSolve(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFraction);
    virtual void postContactSolveImpulseClipped(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const float& sumUnclipped, const float& sumClipped);
};

class hknpModifierManager
{
public:
    enum FunctionType { FUNCTION_POST_SOLVE = 2, FUNCTION_POST_SOLVE_CLIPPED = 3 };

    struct ModifierEntry
    {
        hkUint32 m_enabledFunctions;
        hknpModifier* m_modifier;
    };

    // Q14: Traverse the entries using the address of each modifier pointer.
    class UniqueIterator
    {
    public:
        __forceinline explicit UniqueIterator(const ModifierEntry& entry) : m_modifier(&entry.m_modifier) {}

        __forceinline hkUint32 getEnabledFlags() const
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            const ModifierEntry* entry = reinterpret_cast<const ModifierEntry*>(member - offsetof(ModifierEntry, m_modifier));
            return entry->m_enabledFunctions;
        }

        __forceinline hknpModifier* operator->() const { return *m_modifier; }

        __forceinline void advance()
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            m_modifier = reinterpret_cast<hknpModifier* const*>(member + sizeof(ModifierEntry));
        }

    private:
        hknpModifier* const* m_modifier;
    };

    struct ModifierEntries
    {
        hkUint32 m_allEnabledFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    __forceinline bool isFunctionRegistered(FunctionType function, hkUint32 flags) const
    {
        return (getModifierEntries(function).m_allEnabledFlags & flags) != 0;
    }

    __forceinline const ModifierEntries& getModifierEntries(FunctionType function) const
    {
        return function == FUNCTION_POST_SOLVE ? m_postSolveModifiers : m_postSolveClippedModifiers;
    }

    char pad0[0x220];
    ModifierEntries m_postSolveModifiers;
    ModifierEntries m_postSolveClippedModifiers;
};

struct hkCommand
{
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpContactImpulseClippedEvent : hkCommand
{
    __forceinline void initialize(hknpBodyId bodyA, hknpBodyId bodyB,
        const hknpModifier::ContactSolverCallbackInput& input)
    {
        m_jacobian = input.m_contactJacobian;
        m_bodyIds[0] = bodyA;
        // Q14: Read the manifold index between the body ID assignments.
        const hkUint8 manifoldIndex = hkUint8(input.m_manifoldIndex);
        m_bodyIds[1] = bodyB;
        m_filterBits = 0;
        m_primaryType = 2;
        m_secondaryType = 3;
        m_manifoldIndex = manifoldIndex;
        m_sizePaddedTo16 = sizeof(*this);
        m_contactSolverType = 0;
    }

    hknpBodyId m_bodyIds[2];
    const hknpStreamContactJacobian* m_jacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command, int size);
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x30];
    hknpModifierManager* m_modifierManager;
    char pad38[0x368];
    hkBlockStreamCommandWriter* m_commandWriter;

    __forceinline void execCommand(const hkCommand& command, int size) const
    {
        m_commandWriter->exec(command, size);
    }
};

namespace StreamContactSolver
{
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        hkUint32 wasClipped;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    void firePostSolveModifiers(const hknpSimulationThreadContext& tc, const hknpStreamContactJacobian* jh,
        const hknpStreamContactJacobian* jhInMainMemory, const ImpulseClipper& clipper, const SolveStateHdr* state);
}

// src: PC_PDB_2019 0x1416d4a70
void StreamContactSolver::firePostSolveModifiers(const hknpSimulationThreadContext& tc,
    const hknpStreamContactJacobian* jh, const hknpStreamContactJacobian* jhInMainMemory,
    const ImpulseClipper& clipper, const SolveStateHdr* state)
{
    const hkUint8 modTypes = jh->m_modTypes;
    if (modTypes < hknpStreamContactJacobian::MOD_POST_SOLVE)
        return;

    const hknpJacobianModifierHeader* jmh = jh->getJacModHdr();
    hknpModifier::ContactSolverCallbackInput callbackInput;
    callbackInput.m_contactJacobian = jh;
    callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
    callbackInput.m_collisionCache = jh->m_manifoldCache;
    callbackInput.m_manifoldIndex = 0;
    callbackInput.m_wasImpulseClipped = clipper.wasClipped;

    if ((modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE_CLIPPED) && callbackInput.m_wasImpulseClipped)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE_CLIPPED;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolveImpulseClipped(tc, callbackInput, clipper.sumUnclipped, clipper.sumClipped);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }

    if ((jh->m_modTypes & hknpStreamContactJacobian::MOD_IMPULSE_CLIPPED_EVENT)
        && jh->m_manifoldType == 2 && clipper.wasClipped)
    {
        hknpContactImpulseClippedEvent event;
        event.initialize(jh->m_bodyA, jh->m_bodyB, callbackInput);
        tc.execCommand(event, sizeof(event));
    }

    if (jh->m_modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            hkVector4f contactImpulses;
            contactImpulses.setZero();
            const float* normalImpulses = &state->firstNormalImpulse;
            switch (jh->m_numPoints)
            {
            case 0: break;
            case 1: contactImpulses.load<1>(normalImpulses); break;
            case 2: contactImpulses.load<2>(normalImpulses); break;
            case 3: contactImpulses.load<3>(normalImpulses); break;
            default: contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(normalImpulses); break;
            }

            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolve(tc, callbackInput, contactImpulses, state->frictionFraction);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }
}
}   // namespace f4m_1416d4a70

// @f4 0x1416d4f60
// StreamContactSolver::getJacCrossGridTarget   hknpstreamcontactsolver.cpp:2970
namespace f4m_1416d4f70 {
class hknpCsContactJacGrid;
class hknpCsContactJacWriter;
class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
namespace StreamContactSolver { void getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx); }

extern uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup;

// src: PC_PDB_2019 0x1416d4f70
void StreamContactSolver::getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx)
{
    uint8_t * a1 = (uint8_t *)tc;
    uint8_t * a2 = (uint8_t *)jh;
    uint8_t * a3 = (uint8_t *)fixedWriter;
    uint8_t * a4 = (uint8_t *)fixedGrid;
    uint8_t * a5 = (uint8_t *)movingWriter;
    uint8_t * a6 = (uint8_t *)movingGrid;
    uint8_t ** a7 = (uint8_t **)&writer;
    uint8_t ** a8 = (uint8_t **)&grid;
    int * a9 = (int *)&linkIdx;
    uint32_t v1;
    uint32_t v2;
    int64_t v3;
    int64_t v4;

    v3 = *(int64_t *)(*(int64_t *)a1 + 0xe0);
    v4 = *(int64_t *)(*(int64_t *)a1 + 0x20);
    v1 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 8) * 0x90) * 0x80 + 0x3e + v3);
    v2 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 0xc) * 0x90) * 0x80 + 0x3e + v3);
    *a7 = a3;
    *a8 = a4;
    if (v1 != 0xff) {
        if (v2 == 0xff) {
            *a9 = (uint32_t)v1;
            return;
        }
        *a7 = a5;
        *a8 = a6;
        v2 = (&hknpSpaceSplitter_s_cellPairToLinkIdlookup)[(uint64_t)(v2 + 1 & 0xff) * 0x11 + (uint64_t)(v1 + 1 & 0xff)];
    }
    *a9 = (uint32_t)v2;
    return;
}
}   // namespace f4m_1416d4f70

// @f4 0x1416d5460
// StreamContactSolver::SolveStateHdr::init   hknpstreamcontactsolver.cpp:544
namespace f4m_1416d5470 {
typedef uint32_t hkUint32;

namespace hkString
{
    inline void memClear4(void* dst, int numWords)
    {
        hkUint32* d = static_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; i--)
        {
            *(d++) = 0;
        }
    }
}

namespace StreamContactSolver
{
    struct SolveStateHdr
    {
        void init(int numPoints);

        float frictionFraction;
        float firstNormalImpulse;
    };

    // Clears the header word and one impulse per contact point.
    // src: PC_PDB_2019 0x1416d5470
    void SolveStateHdr::init(int numPoints)
    {
        int numBytes = int(sizeof(float)) * numPoints + int(sizeof(float));
        hkString::memClear4(this, numBytes / 4);
    }
}
}   // namespace f4m_1416d5470

// @f4 0x1416d5730
// StreamContactSolver::initContactBuildingParams   hknpstreamcontactsolver.cpp:2705
namespace f4m_1416d5740 {
extern "C"
{
	extern const float DAT_142c4b7a8;
	extern const float DAT_142c5b73c;
	extern const float DAT_142d3d798;
}

// Havok collision-detection types of the streaming contact solver. Only the
// members this code reads are declared. Layouts: hknpCdBodyBase, hknpManifold,
// hknpMotion, BuildConfig and ConstraintState follow the 1.10.155 symbols.
// src: PDB 1.10.155

struct hknpBody;                       // src: PDB 1.10.155
struct hknpBodyQuality;                // src: PDB 1.10.155
struct hknpShape;                      // src: PDB 1.10.155
struct hknpMaterial;                   // src: PDB 1.10.155
struct hknpManifoldCollisionCache;     // src: PDB 1.10.155
struct hknpSimulationThreadContext;    // src: PDB 1.10.155
class hknpModifierManager;             // src: PDB 1.10.155

struct hkcdManifold4
{
	int m_numPoints;              // 0x00
	float m_minimumDistance;      // 0x04
	hkVector4f m_normal;          // 0x10
	hkVector4f m_weldNormal;      // 0x20
	float m_distances[4];         // 0x30
	hkVector4f m_positions[4];    // 0x40
};

struct hknpManifoldBase : public hkcdManifold4
{
	enum ManifoldType
	{
		TYPE_NORMAL = 0,
		TYPE_TRIGGER,
		TYPE_TOI,
		TYPE_DISABLED
	};
};

struct hknpManifold : public hknpManifoldBase
{
	hkVector4f m_gskPosition;                                             // 0x080
	hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType; // 0x090
	unsigned char m_useIncreasedIterations;                               // 0x091
	unsigned char m_isNewSurface;                                         // 0x092
	unsigned char m_isNewManifold;                                        // 0x093
	int m_numVerticesOfQuad;                                              // 0x094
	const hknpMaterial* m_materialB;                                      // 0x098
	unsigned int m_shapeKeyA;                                             // 0x0a0
	unsigned int m_shapeKeyB;                                             // 0x0a4
	hknpManifoldCollisionCache* m_collisionCache;                         // 0x0a8
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory;             // 0x0b0
	char m_unnamedPadding[8];                                             // 0x0b8
	hkVector4f m_comAOffset;                                              // 0x0c0
	hkVector4f m_comBOffset;                                              // 0x0d0
	hkVector4f m_invInertiaAndMassFactorA;                                // 0x0e0
	hkVector4f m_invInertiaAndMassFactorB;                                // 0x0f0
};

struct hknpMotion
{
	hkVector4f m_centerOfMassAndMassFactor;   // 0x00
	hkQuaternionf m_orientation;              // 0x10
	hkHalf m_inverseInertia[4];               // 0x20
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;             // 0x00
	const hknpBodyQuality* m_quality;   // 0x08
	const hknpMotion* m_motion;         // 0x10
	const hknpShape* m_rootShape;       // 0x18
	const hknpMaterial* m_material;     // 0x20
	unsigned int m_shapeKey;            // 0x28
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

namespace hknpStreamContactSolverTypes
{
	struct BuildConfig
	{
		hkVector4f m_comA;                  // 0x00
		hkVector4f m_comB;                  // 0x10
		hkRotationf m_orientA;              // 0x20
		hkRotationf m_orientB;              // 0x50
		hkSimdFloat32 m_linearRecoveryVel;  // 0x80
		hkSimdFloat32 m_exponentialRecoveryVel; // 0x90
		hkHalf m_maxImpulse;                // 0xa0
		unsigned char m_clipImpulseFraction;    // 0xa2
		hkHalf m_friction;                  // 0xa4
		hkHalf m_staticFrictionExtra;       // 0xa6
		hkHalf m_frictionRhsMultiplier;     // 0xa8
		hknpCollisionFlags m_bodyFlags;     // 0xac
		unsigned short m_qualityFlags;      // 0xb0
		const hknpModifierManager* m_modManager;            // 0xb8
		const hknpSimulationThreadContext* m_tc;            // 0xc0
	};

	struct ConstraintState
	{
		hkVector4f m_invInertiaA;           // 0x00
		hkVector4f m_invInertiaB;           // 0x10
		hkVector4f* m_integratedFrictionRhs;    // 0x20
		float* m_distanceOffsets;           // 0x28
		float* m_prevFrameRhss;             // 0x30
		float* m_appliedImpulses;           // 0x38
	};
}

namespace StreamContactSolver
{
	// src: PC_PDB_2019 0x1416d5740
	void initContactBuildingParams(
		const hknpManifold& manifold,
		const hknpSolverInfo& solverInfo,
		const hknpModifierManager* modifierManager,
		float frictionIn,
		float maxImpulseIn,
		float clipImpulseFractionIn,
		hknpCollisionFlags bodyFlagsIn,
		unsigned short bodyQualityFlagsIn,
		const hknpBody* bodyA,
		const hknpMotion* motionA,
		const hknpMaterial* childMaterialA,
		const hknpBody* bodyB,
		const hknpMotion* motionB,
		const hknpMaterial* childMaterialB,
		hkVector4f* frictionRhsBuffer,
		float* distancesOfssetBuffer,
		float* prevRhsBuffer,
		float* prevImpulsesBuffer,
		hknpStreamContactSolverTypes::BuildConfig& bcfgOut,
		hknpStreamContactSolverTypes::ConstraintState& csOut,
		hknpCdBodyBase& cdBodyAOut,
		hknpCdBodyBase& cdBodyBOut)
	{
		// friction is kept as a half float and used by two of the types
		hkHalf maxImpulse;
		maxImpulse = maxImpulseIn;
		hkHalf friction;
		friction = frictionIn;

		bcfgOut.m_comA = motionA->m_centerOfMassAndMassFactor;
		bcfgOut.m_comB = motionB->m_centerOfMassAndMassFactor;

		hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, bcfgOut.m_orientA);
		hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, bcfgOut.m_orientB);

		switch (manifold.m_manifoldType.val())
		{
		case hknpManifoldBase::TYPE_NORMAL:
			bcfgOut.m_maxImpulse = maxImpulse;
			bcfgOut.m_clipImpulseFraction = (unsigned char)(clipImpulseFractionIn * 0.003921569f);
			bcfgOut.m_friction = friction;
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_TRIGGER:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction.setStorage(0);
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_TOI:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction = friction;
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags = bodyFlagsIn;
			bcfgOut.m_qualityFlags = bodyQualityFlagsIn;
			break;
		case hknpManifoldBase::TYPE_DISABLED:
			bcfgOut.m_maxImpulse.setStorage(0);
			bcfgOut.m_clipImpulseFraction = 0xFF;
			bcfgOut.m_friction.setStorage(0);
			bcfgOut.m_staticFrictionExtra.setStorage(0);
			bcfgOut.m_frictionRhsMultiplier.setStorage(0);
			bcfgOut.m_bodyFlags.clear();
			bcfgOut.m_qualityFlags = 0;
			break;
		}

		bcfgOut.m_comA.add(manifold.m_comAOffset);
		hknpStreamContactSolverTypes::BuildConfig* __restrict bcfgPtr = &bcfgOut;
		bcfgPtr->m_comB.add(manifold.m_comBOffset);
		bcfgPtr->m_linearRecoveryVel.setFromFloat(DAT_142c4b7a8);
		bcfgOut.m_exponentialRecoveryVel.setFromFloat(DAT_142d3d798);
		bcfgPtr->m_modManager = modifierManager;
		bcfgPtr->m_tc = nullptr;

		// The inverse inertia is stored as four half floats and is widened to a
		// vector by placing each half in the high end of its float lane.
		_mm_store_ps(reinterpret_cast<float*>(&csOut.m_invInertiaA), _mm_castsi128_ps(_mm_unpacklo_epi16(
			_mm_setzero_si128(),
			_mm_castps_si128(_mm_castpd_ps(_mm_load_sd((const double*)&motionA->m_inverseInertia[0]))))));
		csOut.m_invInertiaB.getQuad() = _mm_castsi128_ps(_mm_unpacklo_epi16(
			_mm_setzero_si128(),
			_mm_castps_si128(_mm_castpd_ps(_mm_load_sd((const double*)&motionB->m_inverseInertia[0])))));

		hkVector4f invInertiaSum;
		invInertiaSum.setAdd(csOut.m_invInertiaA, csOut.m_invInertiaB);
		hkSimdFloat32 invInertia = invInertiaSum.getW();

		hkSimdFloat32 effMass;
		effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invInertia);

		hkSimdFloat32 accPerSubStep;
		accPerSubStep.setFromFloat(solverInfo.m_nominalGravityLength);
		accPerSubStep.mul(solverInfo.m_subStepDeltaTime);
		effMass.mul(accPerSubStep);
		*prevImpulsesBuffer = effMass.getReal();

		csOut.m_integratedFrictionRhs = frictionRhsBuffer;
		csOut.m_distanceOffsets = distancesOfssetBuffer;
		csOut.m_prevFrameRhss = prevRhsBuffer;
		csOut.m_appliedImpulses = prevImpulsesBuffer;

		cdBodyAOut.m_body = bodyA;
		cdBodyAOut.m_rootShape = nullptr;
		cdBodyAOut.m_material = childMaterialA;
		cdBodyAOut.m_quality = nullptr;
		cdBodyAOut.m_motion = motionA;
		cdBodyAOut.m_shapeKey = 0xFFFFFFFF;

		cdBodyBOut.m_body = bodyB;
		cdBodyBOut.m_rootShape = nullptr;
		cdBodyBOut.m_material = childMaterialB;
		cdBodyBOut.m_quality = nullptr;
		cdBodyBOut.m_motion = motionB;
		cdBodyBOut.m_shapeKey = 0xFFFFFFFF;
	}
}
}   // namespace f4m_1416d5740

// @f4 0x1416d5ae0
// hknpStreamContactSolverTypes::BuildConfig::initMotion   hknpstreamcontactsolverbase.inl:18
namespace f4m_1416d5af0 {
extern const __m128 DAT_142dba810;
extern const __m128 DAT_142dba820;
extern const __m128 DAT_143828620;

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[8];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[6];
    hkHalf m_integrationFactor;
    unsigned int m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

namespace hknpStreamContactSolverTypes {
struct BuildConfig {
    hkVector4f m_comA;
    hkVector4f m_comB;
    hkRotationf m_orientA;
    hkRotationf m_orientB;
    hkSimdFloat32 m_linearRecoveryVel;
    hkSimdFloat32 m_exponentialRecoveryVel;
    hkHalf m_maxImpulse;
    unsigned char m_clipImpulseFraction;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_frictionRhsMultiplier;
    unsigned int m_bodyFlags;
    unsigned short m_qualityFlags;
    const void* m_modManager;
    const void* m_tc;

    void initMotion(hknpMotion const* motionA, hknpMotion const* motionB);
};
}

static __forceinline void convertQuatToRot(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);

    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1, 0, 0, 1));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2, 2, 1, 1));
    tmp2 = _mm_mul_ps(tmp2, tmp3);

    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3, 3, 3, 2));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0, 1, 2, 2));
    tmp4 = _mm_mul_ps(tmp4, tmp5);

    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);

    hkQuadFloat32 tmp6 = DAT_143828620;
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);

    tmp2 = _mm_xor_ps(tmp2, DAT_142dba810);
    tmp4 = _mm_xor_ps(tmp4, DAT_142dba820);
    tmp4 = _mm_add_ss(tmp4, DAT_143828620);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);

    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, DAT_142dba810);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2, 3, 0, 1));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);

    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2, 0, 3, 1));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

// src: PC_PDB_2019 0x1416d5af0
void hknpStreamContactSolverTypes::BuildConfig::initMotion(
    hknpMotion const* motionA, hknpMotion const* motionB)
{
    m_comA = motionA->m_centerOfMassAndMassFactor;
    m_comB = motionB->m_centerOfMassAndMassFactor;
    convertQuatToRot(motionA->m_orientation, m_orientA);
    convertQuatToRot(motionB->m_orientation, m_orientB);
}
}   // namespace f4m_1416d5af0

// @f4 0x1416d5c10
// hknpStreamContactSolverTypes::ConstraintState::initState   hknpstreamcontactsolverbase.inl:138
namespace f4m_1416d5c20 {
struct hkVector4f { __m128 m_quad; };

struct hknpManifoldCollisionCache
{
    char pad00[0x0b];
    uint8_t m_b;                    // 0x0b
    char pad0c[0x15 - 0x0c];
    uint8_t m_flags;                // 0x15
    char pad16[2];
    uint32_t m_count;               // 0x18
    char pad1c[0x3b - 0x1c];
    uint8_t m_numContactPoints;     // 0x3b
    char pad3c[4];
    hkVector4f m_integratedFrictionRhs;     // 0x40
};

namespace hknpStreamContactSolverTypes {

struct ConstraintState
{
    hkVector4f m_invInertiaA;
    hkVector4f m_invInertiaB;
    hkVector4f* m_integratedFrictionRhs;
    float* m_distanceOffsets;
    float* m_prevFrameRhss;
    float* m_appliedImpulses;

    void initState(hknpManifoldCollisionCache& cache);
};

static inline float* getImpulsesApplied(hknpManifoldCollisionCache& cache)
{
    int jacSize = 1 - (cache.m_flags & 1);
    int a = (((cache.m_count & 0xf) * 4 + 15) & ~15) * jacSize;
    int b = (cache.m_b + (cache.m_flags & 1) * 4) * 16;
    return (float*)((char*)&cache + (a + b));
}

static inline float* getPreviousFrameRhs(hknpManifoldCollisionCache& cache)
{
    int n = (cache.m_numContactPoints + 3) & ~3;
    return (float*)((char*)getImpulsesApplied(cache) + n * 8);
}

static inline float* getDistanceOffsets(hknpManifoldCollisionCache& cache)
{
    int n = (cache.m_numContactPoints + 3) & ~3;
    return (float*)((char*)getImpulsesApplied(cache) + n * 4);
}

// src: PC_PDB_2019 0x1416d5c20
void ConstraintState::initState(hknpManifoldCollisionCache& cache)
{
    m_integratedFrictionRhs = &cache.m_integratedFrictionRhs;
    m_distanceOffsets = getDistanceOffsets(cache);
    m_prevFrameRhss = getPreviousFrameRhs(cache);
    m_appliedImpulses = getImpulsesApplied(cache);
}

}
}   // namespace f4m_1416d5c20

// @f4 0x1416d5fd0
// hknpCsContactJacRange::setEndPoint   hknpconstraintsolver.h:347
namespace f4m_1416d5fe0 {
// hknpCsContactJacWriter: the solve-state info word is at +0x28.
struct hknpCsContactJacWriter {
    unsigned long long pad00;
    unsigned long long pad08;
    unsigned long long pad10;
    unsigned long long pad18;
    unsigned long long pad20;
    unsigned long long m_solveStateInfo;  // +0x28
};

// hknpCsContactJacRange: its own solve-state info copy is at +0x40.
struct hknpCsContactJacRange {
    unsigned long long pad00;
    unsigned long long pad08;
    unsigned long long pad10;
    unsigned long long pad18;
    unsigned long long pad20;
    unsigned long long pad28;
    unsigned long long pad30;
    unsigned long long pad38;
    unsigned long long m_solveStateInfo;  // +0x40
};

extern void hkBlockStreamBase_Range_setEndPoint(hknpCsContactJacRange* self, const hknpCsContactJacWriter* it);

// src: PC_PDB_2019 0x1416d5fe0
void hknpCsContactJacRange_setEndPoint(hknpCsContactJacRange* self, const hknpCsContactJacWriter* it)
{
    hkBlockStreamBase_Range_setEndPoint(self, it);
    self->m_solveStateInfo = it->m_solveStateInfo;
}
}   // namespace f4m_1416d5fe0

// @f4 0x1416d6350
// StreamContactSolver::skipContact   hknpstreamcontactsolver.cpp:2253
namespace f4m_1416d6360 {
class hknpCsUint8Reader;
extern const void *hkBlockStreamBase_Reader_advanceToNewBlock(hknpCsUint8Reader *);
class hknpCsUint8Reader {
public:
  const void *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
  void advance(int size) {
    if (--m_numElementsToReadInThisBlock > 0)
      m_currentByteLocation += size;
    else
      hkBlockStreamBase_Reader_advanceToNewBlock(this);
  }
};
struct hknpStreamContactJacobian {
  unsigned char flags, solverFlags, numContactPoints, frictionType,
      modifierFlags;
  unsigned char bodyFlags, surfaceFlags, quality;
  unsigned bodyA, bodyB, motionA, motionB;
  float friction;
  unsigned material;
  __m128 normal;
  unsigned manifoldId;
  unsigned short indexA, indexB;
  const void *cache;
  void copyFrom(const hknpStreamContactJacobian &s) {
    flags = s.flags;
    solverFlags = s.solverFlags;
    numContactPoints = s.numContactPoints;
    frictionType = s.frictionType;
    modifierFlags = s.modifierFlags;
    bodyFlags = s.bodyFlags;
    surfaceFlags = s.surfaceFlags;
    quality = s.quality;
    bodyA = s.bodyA;
    bodyB = s.bodyB;
    motionA = s.motionA;
    motionB = s.motionB;
    friction = s.friction;
    material = s.material;
    normal = s.normal;
    manifoldId = s.manifoldId;
    indexA = s.indexA;
    indexB = s.indexB;
    cache = s.cache;
  }
  int modifierSize() const {
    unsigned char f = modifierFlags;
    if (!f)
      return 0;
    const int firstVectorBytes = int((size_t(f) << 4) & 16);
    const int secondVectorBytes = int((size_t(f) << 3) & 16);
    return 16 + ((f & 28) ? 16 : 0) + firstVectorBytes + secondVectorBytes;
  }
};
extern const int DAT_142dc0c58[];
namespace StreamContactSolver {
struct Stats;
// src: PC_PDB_2019 0x1416d6360
void skipContact(hknpCsUint8Reader &reader,
                 const hknpStreamContactJacobian *jac, Stats &) {
  const bool contiguous = !(jac->flags & 2);
  hknpStreamContactJacobian local;
  if (!contiguous) {
    local.copyFrom(*jac);
    reader.advance(sizeof(local));
  }
  const hknpStreamContactJacobian *header = contiguous ? jac : &local;
  for (int i = 0; i < jac->numContactPoints; ++i)
    if (!contiguous)
      reader.advance(32);
  if (header->frictionType && !contiguous)
    reader.advance(144);
  if (!contiguous) {
    if (header->modifierFlags)
      reader.advance(header->modifierSize());
  } else {
    int modifierSize = 0;
    int frictionSize = DAT_142dc0c58[header->frictionType];
    modifierSize = header->modifierSize();
    reader.advance((header->numContactPoints + 2) * 32 + frictionSize +
                   modifierSize);
  }
}
} // namespace StreamContactSolver
}   // namespace f4m_1416d6360
