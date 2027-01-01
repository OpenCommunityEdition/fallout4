#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x14174e8a0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_14174e8b0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_14174e8b0

// @f4 0x14174e8c0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_14174e8d0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_14174e8d0

// @f4 0x14174eb10
// hknpMotion::getInverseInertiaWorld   hknpmotion.cpp:31
namespace f4m_14174eb20 {
struct Matrix_14174eb20
{
    __m128 rows[3];                       
};

struct Source_14174eb20
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint16_t scale0;                      
    uint16_t scale1;                      
    uint16_t scale2;                      
    uint16_t scale3;                      
};

void hkRotationf_set(void* matrix, const void* source);
void hkMatrix3f_setMulInverse(void* destination, const Matrix_14174eb20* scaled, const Matrix_14174eb20* matrix);

void hknpMotion_getInverseInertiaWorld(Source_14174eb20* source, void* destination)
{
    Matrix_14174eb20 matrix;
    Matrix_14174eb20 scaled;

    hkRotationf_set(&matrix, &source->unk10);

    __m128d raw = _mm_load_sd((const double*)&source->scale0);
    __m128 zero = _mm_setzero_ps();
    __m128 lanes = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_castps_si128(zero), _mm_castpd_si128(raw)));

    __m128 s0 = _mm_shuffle_ps(lanes, lanes, 0);
    __m128 s1 = _mm_shuffle_ps(lanes, lanes, 0x55);
    __m128 s2 = _mm_shuffle_ps(lanes, lanes, 0xaa);

    __m128 r0 = _mm_mul_ps(s0, matrix.rows[0]);
    __m128 r1 = _mm_mul_ps(s1, matrix.rows[1]);
    __m128 r2 = _mm_mul_ps(s2, matrix.rows[2]);

    scaled.rows[0] = r0;
    scaled.rows[1] = r1;
    scaled.rows[2] = r2;

    hkMatrix3f_setMulInverse(destination, &scaled, &matrix);
}
}   // namespace f4m_14174eb20

// @f4 0x14174eba0
// hknpMotion::getInertiaWorld   hknpmotion.cpp:48
namespace f4m_14174ebb0 {
#define g_vectorfConstants g_vectorfConstants_f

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
    void getInertiaWorld(hkMatrix3f&) const;
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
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

// src: PC_PDB_2019 0x14174ebb0
void hknpMotion::getInertiaWorld(hkMatrix3f& inertiaOut) const {
 hkRotationf rotation;
 rotation.set(m_orientation);
 hkVector4f inverseInertia,inertia;
 inverseInertia.load<4,HK_IO_SIMD_ALIGNED>(m_inverseInertia);
 inertia.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_HIGH>(inverseInertia);
 hkMatrix3f scaled;
 scaled.getColumn<0>().setMul(inertia.getComponent<0>(),rotation.getColumn<0>());
 scaled.getColumn<1>().setMul(inertia.getComponent<1>(),rotation.getColumn<1>());
 scaled.getColumn<2>().setMul(inertia.getComponent<2>(),rotation.getColumn<2>());
 inertiaOut.setMulInverse(scaled,rotation);
}
}   // namespace f4m_14174ebb0

// @f4 0x14174ec60
// hknpMotion::getAngularVelocity   hknpmotion.cpp:127
namespace f4m_14174ec70 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
};

extern "C" const __m128 DAT_143828570;

void hknpMotion_getAngularVelocity(const hknpMotion* object, hkVector4f& result)
{
    __m128 angular = object->angular.value;
    __m128 inertia = object->angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, DAT_143828570);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    result.value = sum;
}
}   // namespace f4m_14174ec70

// @f4 0x14174ecf0
// hknpMotion::getPointVelocity   hknpmotion.cpp:137
namespace f4m_14174ed00 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {};
struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpMotionPropertiesId : hkHandle<hkUint16, 0xffffu, hknpMotionPropertiesIdBaseDiscriminant> {};

class hknpMotion
{
public:
    void getPointVelocity(const hkVector4f& position, hkVector4f& velocity) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<hkUint32, 0x7fffffffu, hknpSolverIdDiscriminant> m_solverId;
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
};

// src: PC_PDB_2019 0x14174ed00
void hknpMotion::getPointVelocity(const hkVector4f& position, hkVector4f& velocity) const
{
    hkVector4f offset;
    offset.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f angularVelocity;
    angularVelocity._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f tangentialVelocity;
    tangentialVelocity.setCross(angularVelocity, offset);
    velocity.setAdd(tangentialVelocity, m_linearVelocity);
}
}   // namespace f4m_14174ed00

// @f4 0x14174eda0
// hknpMotion::applyPointImpulse   hknpmotion.cpp:132
namespace f4m_14174edb0 {
extern const __m128 DAT_143828570;

class hknpMotion
{
public:
    void applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position);

private:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174edb0
void hknpMotion::applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position)
{
    hkVector4f inverseInertia;
    inverseInertia.load<4>(m_inverseInertia);

    hkVector4f relativePosition = position;
    relativePosition.sub(m_centerOfMassAndMassFactor);

    hkVector4f torque;
    torque.setCross(relativePosition, impulse);

    hkVector4f localTorque;
    localTorque._setRotatedInverseDir(m_orientation, torque);

    hkVector4f linearVelocity = m_linearVelocity;
    linearVelocity.addMul(impulse, inverseInertia.getComponent<3>());

    hkVector4f angularVelocity = m_angularVelocity;
    angularVelocity.addMul(localTorque, inverseInertia);

    linearVelocity.zeroComponent<3>();
    angularVelocity.zeroComponent<3>();

    m_linearVelocity = linearVelocity;
    m_angularVelocity = angularVelocity;
}
}   // namespace f4m_14174edb0

// @f4 0x14174eea0
// hknpMotion::applyAngularImpulse   hknpmotion.cpp:147
namespace f4m_14174eeb0 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpMotion
{
public:
    void applyAngularImpulse(const hkVector4f& angImpulseWorld);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174eeb0
void hknpMotion::applyAngularImpulse(const hkVector4f& angImpulseWorld)
{
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f localImpulse;
    localImpulse._setRotatedInverseDir(m_orientation, angImpulseWorld);
    localImpulse.mul(invInertia);
    m_angularVelocity.add(localImpulse);
}
}   // namespace f4m_14174eeb0

// @f4 0x14174ef70
// hknpMotion::setPointVelocity   hknpmotion.cpp:179
namespace f4m_14174ef80 {
typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkUint16 hknpMotionPropertiesId;

class hknpMotion
{
public:
    void setPointVelocity(const hkVector4f& velocity, const hkVector4f& position);
    void buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& matrix) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<hkUint32, 0x7fffffff, struct hknpSolverIdDiscriminant> m_solverId;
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
};

static_assert(sizeof(hknpMotion) == 128, "hknpMotion size");
static_assert(offsetof(hknpMotion, m_inverseInertia) == 32, "inverse inertia offset");
static_assert(offsetof(hknpMotion, m_linearVelocity) == 64, "linear velocity offset");
static_assert(offsetof(hknpMotion, m_angularVelocity) == 80, "angular velocity offset");

// src: PC_PDB_2019 0x14174ef80
void hknpMotion::setPointVelocity(const hkVector4f& velocity, const hkVector4f& position)
{
    hkMatrix3f effMassMatrix;
    buildEffMassMatrixAt(position, effMassMatrix);

    hkVector4f offset;
    offset.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f angularVelocityWorld;
    angularVelocityWorld._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f pointVelocity;
    pointVelocity.setCross(angularVelocityWorld, offset);
    pointVelocity.add(m_linearVelocity);

    hkVector4f deltaVelocity;
    deltaVelocity.setSub(velocity, pointVelocity);

    hkVector4f impulse, impulseOffset, angularImpulse;
    hkVector4f linearVelocity, localAngularDelta, inverseInertiaAndMass;
    effMassMatrix.multiplyVector(deltaVelocity, impulse);

    // Q14: Capture both velocities with aligned loads before applying the impulse.
    hkVector4f angular;
    angular.m_quad = _mm_load_ps((const float*)&m_angularVelocity);
    hkVector4f linear;
    linear.m_quad = _mm_load_ps((const float*)&m_linearVelocity);
    inverseInertiaAndMass.load<4>(m_inverseInertia);
    impulseOffset.setSub(position, m_centerOfMassAndMassFactor);

    linearVelocity.setMul(impulse, inverseInertiaAndMass.getComponent<3>());
    linearVelocity.add(linear);

    // The inverse inertia is diagonal in the local frame.
    angularImpulse.setCross(impulseOffset, impulse);
    localAngularDelta._setRotatedInverseDir(m_orientation, angularImpulse);
    localAngularDelta.mul(inverseInertiaAndMass);

    linearVelocity.zeroComponent<3>();
    linearVelocity.store<4>((float*)&m_linearVelocity);
    localAngularDelta.setAdd(angular, localAngularDelta);
    m_angularVelocity.setXYZ_0(localAngularDelta);
}
}   // namespace f4m_14174ef80

// @f4 0x14174f170
// hknpMotion::setAngularVelocity   hknpmotion.cpp:152
#pragma push_macro("g_vectorfConstants")
namespace f4m_14174f180 {
#define g_vectorfConstants g_vectorfConstants_f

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
    void setAngularVelocity(hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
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

// src: PC_PDB_2019 0x14174f180
void hknpMotion::setAngularVelocity(hkVector4f const& angVelocity){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angVelocity);
}
}   // namespace f4m_14174f180
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f200
// hknpMotion::setVelocities   hknpmotion.cpp:67
#pragma push_macro("g_vectorfConstants")
namespace f4m_14174f210 {
#define g_vectorfConstants g_vectorfConstants_f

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
    void setVelocities(hkVector4f const&,hkVector4f const&,hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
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

// src: PC_PDB_2019 0x14174f210
void hknpMotion::setVelocities(hkVector4f const& linearVelocity,hkVector4f const& angularVelocity,hkVector4f const& centerOfLinearVelocityInWorld){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angularVelocity);
 hkVector4f offset,correction;
 offset.setSub(centerOfLinearVelocityInWorld,m_centerOfMassAndMassFactor);
 correction.setCross(offset,angularVelocity);
 m_linearVelocity.setAdd(correction,linearVelocity);
}
}   // namespace f4m_14174f210
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f2b0
// hknpMotion::setPreviousStepVelocities   hknpmotion.cpp:77
#pragma push_macro("g_vectorfConstants")
namespace f4m_14174f2c0 {
// The 0.5 constant the quaternion rotate uses lives at DAT_143828570 in the game;
// g_vectorfConstants[HK_QUADREAL_INV_2] = base + 0x120 lands exactly on it.
#define g_vectorfConstants g_143828450

// src: PC_PDB_2019 0x14174f2c0
// hknpMotion::setPreviousStepVelocities

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x00
    hkQuaternionf m_orientation;              // 0x10
    char m_pad[0x40];                         // 0x20..0x5f
    hkVector4f m_previousStepLinearVelocity;  // 0x60
    hkVector4f m_previousStepAngularVelocity; // 0x70
    void setPreviousStepVelocities(const hkVector4f& linearVelocity,
                                   const hkVector4f& angularVelocity,
                                   const hkVector4f& centerOfLinearVelocityInWorld);
};

void hknpMotion::setPreviousStepVelocities(const hkVector4f& linearVelocity,
                                           const hkVector4f& angularVelocity,
                                           const hkVector4f& centerOfLinearVelocityInWorld)
{
    // previous-step angular velocity = inverse-rotate angularVelocity by orientation
    hkVector4f ang;
    ang._setRotatedInverseDir(m_orientation, angularVelocity);
    m_previousStepAngularVelocity = ang;

    // previous-step linear velocity = (center - centerOfMass) x angularVelocity + linearVelocity
    hkVector4f diff;
    diff.setSub(centerOfLinearVelocityInWorld, m_centerOfMassAndMassFactor);
    hkVector4f lin;
    lin.setCross(diff, angularVelocity);
    lin.add(linearVelocity);
    m_previousStepLinearVelocity = lin;
}
}   // namespace f4m_14174f2c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f360
// hknpMotion::reintegrate   hknpmotion.cpp:230
namespace f4m_14174f370 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkQuaternionf {
public:
    __m128 m_vec;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

struct hkHalf {
    int16_t m_value;
};

class hknpMotion {
public:
    void reintegrate(const hkSimdFloat32& t, const hkSimdFloat32& deltaTime);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint32_t m_firstAttachedBodyId;
    uint32_t m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    uint16_t m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    uint8_t m_cellIndex;
    uint8_t m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionUtil {
    static void integrateMotionTransform(
        const hkVector4f& linVel,
        const hkVector4f& angVel,
        const hkSimdFloat32& deltaTime,
        hknpMotion* __restrict motion);
};

// src: PC_PDB_2019 0x14174f370
void hknpMotion::reintegrate(const hkSimdFloat32& t, const hkSimdFloat32& deltaTime) {
    hkVector4f linVel = m_previousStepLinearVelocity;
    hkVector4f angVel = m_previousStepAngularVelocity;

    union {
        int i;
        float f;
    } u;
    u.i = static_cast<int>(m_integrationFactor.m_value) << 16;
    __m128 factor = _mm_set_ss(u.f);
    factor = _mm_shuffle_ps(factor, factor, 0);
    __m128 scaled = _mm_mul_ps(factor, t.m_real);
    __m128i s = _mm_srai_epi32(_mm_castps_si128(scaled), 16);
    __m128i p = _mm_packs_epi32(s, s);
    float outF;
    _mm_store_ss(&outF, _mm_castsi128_ps(p));
    m_integrationFactor.m_value = *reinterpret_cast<const int16_t*>(&outF);

    hkSimdFloat32 tCopy = t;
    hkSimdFloat32 reverseTime;
    reverseTime.m_real = _mm_sub_ps(_mm_mul_ps(deltaTime.m_real, tCopy.m_real), deltaTime.m_real);

    m_previousStepLinearVelocity.m_quad = _mm_mul_ps(linVel.m_quad, tCopy.m_real);
    m_previousStepAngularVelocity.m_quad = _mm_mul_ps(angVel.m_quad, tCopy.m_real);

    hknpMotionUtil::integrateMotionTransform(linVel, angVel, reverseTime, this);
}
}   // namespace f4m_14174f370

// @f4 0x14174f710
// hknpMotion::reduceKineticEnergy   hknpmotion.cpp:205
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14174f720 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

class hknpMotion
{
public:
    void reduceKineticEnergy(const hkSimdFloat32& energyToRemove);

private:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    char m_motionProperties[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

// src: PC_PDB_2019
void hknpMotion::reduceKineticEnergy(const hkSimdFloat32& energyToRemove)
{
    hkVector4f inverseInertiaAndMass, inertiaAndMass, angularMomentum;
    inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
    inertiaAndMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(inverseInertiaAndMass);
    angularMomentum.setMul(m_angularVelocity, inertiaAndMass);

    const hkSimdFloat32 twiceEnergy =
        m_linearVelocity.lengthSquared<3>() * inertiaAndMass.getComponent<3>() +
        angularMomentum.dot<3>(m_angularVelocity);
    const hkSimdFloat32 twiceEnergyToRemove = energyToRemove + energyToRemove;
    if (!twiceEnergyToRemove.isGreaterEqual(twiceEnergy)) {
        hkSimdFloat32 removedFraction;
        removedFraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(twiceEnergyToRemove, twiceEnergy);
        const hkSimdFloat32 speedScale = (twiceEnergy - removedFraction).sqrt();
        m_linearVelocity.mul(speedScale);
        m_angularVelocity.mul(speedScale);
    } else {
        m_linearVelocity.setZero();
        m_angularVelocity.setZero();
    }
}
}   // namespace f4m_14174f720
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14174f870
// hknpMotion::_getPointVelocity   hknpmotion.inl:42
#pragma push_macro("g_vectorfConstants")
namespace f4m_14174f880 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpSolverIdDiscriminant
{
};

struct hknpMotionPropertiesId
{
    unsigned short m_value;
};

class hknpMotion
{
public:
    void _getPointVelocity(hkVector4f const& position, hkVector4f& velOut) const;

    hkVector4f m_centerOfMassAndMassFactor;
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

// src: PC_PDB_2019 0x14174f880
void hknpMotion::_getPointVelocity(hkVector4f const& position, hkVector4f& velOut) const
{
    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f worldAngVel;
    worldAngVel._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f vel;
    vel.setCross(worldAngVel, relPos);
    velOut.setAdd(vel, m_linearVelocity);
}
}   // namespace f4m_14174f880
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14174f920
// hkMatrix3f::_invertSymmetric   hkmatrix3f.inl:236
namespace f4m_14174f930 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkMatrix3f::*force_emit)() = &hkMatrix3f::_invertSymmetric;
}   // namespace f4m_14174f930
