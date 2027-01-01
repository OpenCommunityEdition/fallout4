#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e320
// hkDiagonalizedMassProperties::pack   hkcompressedinertiatensor.cpp:60
namespace f4m_14174e330 {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;

    void pack(const hkMassProperties& mp);
};

extern "C" const __m128 DAT_142dc3ea0;
extern "C" const __m128 DAT_142dc3ec0;

extern "C" void hkInertiaTensorComputer_convertInertiaTensorToPrincipleAxis(hkMatrix3f* inertia, hkRotationf* principalAxis);
extern "C" void hkQuaternionf_set(hkQuaternionf* quaternion, const hkRotationf* principalAxis);

// src: PC_PDB_2019 0x14174e330
void hkDiagonalizedMassProperties::pack(const hkMassProperties& mp)
{
    m_centerOfMass = mp.m_centerOfMass;
    m_mass = mp.m_mass;
    m_volume = mp.m_volume;

    hkMatrix3f inertia = mp.m_inertiaTensor;
    hkRotationf principalAxis;
    hkInertiaTensorComputer_convertInertiaTensorToPrincipleAxis(&inertia, &principalAxis);

    m_inertiaTensor = inertia.getColumn<0>();

    hkVector4fComparison yAxis;
    yAxis.m_mask = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142dc3ea0));
    m_inertiaTensor.setSelect(yAxis, inertia.getColumn<1>(), m_inertiaTensor);

    hkVector4fComparison zAxis;
    zAxis.m_mask = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142dc3ec0));
    m_inertiaTensor.setSelect(zAxis, inertia.getColumn<2>(), m_inertiaTensor);
    const __m128 blend2 = m_inertiaTensor.m_quad;

    const __m128 volume = _mm_set1_ps(mp.m_volume);
    const __m128 blendCopy = blend2;
    const __m128 unpacked = _mm_unpackhi_ps(blendCopy, volume);
    m_inertiaTensor.m_quad = _mm_shuffle_ps(blend2, unpacked, 0xC4);

    hkQuaternionf_set(&m_majorAxisSpace, &principalAxis);
}
}   // namespace f4m_14174e330

// @f4 0x14174e490
// hkCompressedMassProperties::pack   hkcompressedinertiatensor.cpp:16
namespace f4m_14174e4a0 {
#define g_vectorfConstants g_vectorfConstants_f

extern "C" {
extern const __m128 DAT_142dc3ea0;
extern const __m128 DAT_142dc3ec0;
extern const __m128 DAT_142c67d70;
extern const hkUint32 hkPackedUnitVector_m_offset_f[4];
}

struct hkMassProperties {
    hkFloat32 m_mass;
    hkFloat32 m_volume;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer {
public:
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f& inertia, hkRotationf& majorAxisSpace);
};

struct hkCompressedMassProperties {
    void pack(const hkMassProperties& massProperties);

    struct PackedMajorAxis : hkPackedUnitVector<4> {
        void pack(const hkQuaternionf& rotation)
        {
            const hkVector4f scale = hkVector4f::getConstant<HK_QUADREAL_PACK16_UNIT_VEC>();
            const __m128 scaled = _mm_mul_ps(rotation.m_vec.m_quad, scale.m_quad);
            const __m128 positiveOverflow = _mm_cmpge_ps(scaled, DAT_142c67d70);
            const __m128i truncated = _mm_cvttps_epi32(scaled);
            hkIntVector signedLanes;
            signedLanes.m_quad = _mm_xor_si128(_mm_castps_si128(positiveOverflow), truncated);
            hkIntVector bias;
            bias.load<4>(hkPackedUnitVector_m_offset_f);
            hkIntVector biasedLanes;
            biasedLanes.setAddU32(bias, signedLanes);
            m_vec[0] = biasedLanes.getU16<1>();
            m_vec[1] = biasedLanes.getU16<3>();
            m_vec[2] = biasedLanes.getU16<5>();
            m_vec[3] = biasedLanes.getU16<7>();
        }
    };

    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertia;
    PackedMajorAxis m_majorAxisSpace;
    hkFloat32 m_volume;
    hkFloat32 m_mass;
};

// src: PC_PDB_2019 0x14174e4a0
void hkCompressedMassProperties::pack(const hkMassProperties& massProperties)
{
    m_centerOfMass.pack(massProperties.m_centerOfMass);
    m_volume = massProperties.m_volume;
    m_mass = massProperties.m_mass;

    hkMatrix3f inertiaTensor = massProperties.m_inertiaTensor;
    hkRotationf majorAxisSpace;
    hkInertiaTensorComputer::convertInertiaTensorToPrincipleAxis(inertiaTensor, majorAxisSpace);

    hkVector4f diagonal;
    const hkVector4fComparison yMask = hkVector4fComparison::convert(DAT_142dc3ea0);
    const hkVector4fComparison zMask = hkVector4fComparison::convert(DAT_142dc3ec0);
    diagonal.setSelect(yMask, inertiaTensor.getColumn<1>(), inertiaTensor.getColumn<0>());
    diagonal.setSelect(zMask, inertiaTensor.getColumn<2>(), diagonal);
    m_inertia.pack(diagonal);

    hkQuaternionf majorAxis;
    majorAxis.set(majorAxisSpace);
    m_majorAxisSpace.pack(majorAxis);
}
}   // namespace f4m_14174e4a0

// @f4 0x14174e630
// hkCompressedMassProperties::unpack   hkcompressedinertiatensor.cpp:42
namespace f4m_14174e640 {
extern const unsigned int hkPackedUnitVector_m_offset_f[4];

// The packed-vector bias and the SSE refinement constants live in the game's
// read-only data; bind them to their data symbols for this unit.
namespace hkMath
{
	extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
	extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];
}

#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


struct hkMassProperties
{
	float m_volume;
	float m_mass;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

struct hkCompressedMassProperties
{
	hkPackedVector3 m_centerOfMass;
	hkPackedVector3 m_inertia;
	hkPackedUnitVector<4> m_majorAxisSpace;
	float m_mass;
	float m_volume;

	void unpack(hkMassProperties& props) const;
};

// Unpacks the stored mass properties into their runtime form.
void hkCompressedMassProperties::unpack(hkMassProperties& props) const // src: PC_PDB_2019 0x14174e640
{
	hkVector4f inertia;
	m_inertia.unpack(inertia);

	hkQuaternionf q;
	m_majorAxisSpace.unpack(&q.m_vec);
	q.normalize();

	hkRotationf r;
	r.set(q);

	hkRotationf scaled;
	scaled.getColumn<0>().setMul(inertia.getComponent<0>(), r.getColumn<0>());
	scaled.getColumn<1>().setMul(inertia.getComponent<1>(), r.getColumn<1>());
	scaled.getColumn<2>().setMul(inertia.getComponent<2>(), r.getColumn<2>());
	props.m_inertiaTensor.setMulInverse(scaled, r);

	props.m_volume = m_volume;
	m_centerOfMass.unpack(props.m_centerOfMass);
	props.m_mass = m_mass;
}
}   // namespace f4m_14174e640

// @f4 0x14174e820
// hkIntVector::setBroadcast<3>   hksseintvector.inl:1119
namespace f4m_14174e830 {
// src: PC_PDB_2019 0x14174e830
// The helper has no name in the development build's symbols; it stores the
// fourth component of a four-float vector into every lane of another.

extern "C" void hkIntVector_setBroadcast(__m128i* out, const __m128i* a)
{
    *out = _mm_shuffle_epi32(*a, 0xFF);
}
}   // namespace f4m_14174e830

// @f4 0x14174e830
// hkMatrix3UtilImpl<float>::_getDiagonal   hkmatrix3util.inl:154
namespace f4m_14174e840 {
extern __declspec(align(16)) const float DAT_142dc3ea0[4];
extern __declspec(align(16)) const float DAT_142dc3ec0[4];

void hkMatrix3UtilImpl_getDiagonal(const __m128* src, __m128* dst)
{
    __m128 v0 = src[0];
    dst[0] = v0;

    __m128 mask0 = _mm_load_ps(DAT_142dc3ea0);
    __m128 v1 = _mm_and_ps(src[1], mask0);
    mask0 = _mm_andnot_ps(mask0, v0);
    v1 = _mm_or_ps(v1, mask0);
    dst[0] = v1;

    __m128 mask1 = _mm_load_ps(DAT_142dc3ec0);
    __m128 v2 = _mm_and_ps(src[2], mask1);
    mask1 = _mm_andnot_ps(mask1, v1);
    v2 = _mm_or_ps(v2, mask1);
    dst[0] = v2;
}
}   // namespace f4m_14174e840

// @f4 0x14174e870
// hkIntVector::storeAsFloat32BitRepresentation   hksseintvector.inl:54
namespace f4m_14174e880 {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkIntVector
{
    __m128i m_quad;

    void storeAsFloat32BitRepresentation(hkVector4f& out) const;
};

// src: PC_PDB_2019 0x14174e880
void hkIntVector::storeAsFloat32BitRepresentation(hkVector4f& out) const
{
    out.m_quad = *reinterpret_cast<__m128 const*>(&m_quad);
}
}   // namespace f4m_14174e880

// @f4 0x14174e880
// hkPackedVector3::unpack   hkpackedvector3.h:39
namespace f4m_14174e890 {
void hkPackedVector3_unpack(const void* src, __m128* out)
{
    __m128i packed = _mm_castpd_si128(_mm_load_sd((const double*)src));
    __m128i widened = _mm_unpacklo_epi16(_mm_setzero_si128(), packed);
    __m128 floats = _mm_cvtepi32_ps(widened);
    __m128i last = _mm_shuffle_epi32(widened, 0xff);
    *out = _mm_mul_ps(_mm_castsi128_ps(last), floats);
}
}   // namespace f4m_14174e890
