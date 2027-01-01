#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include <cstdint>

// @f4 0x141765230
// hkMassProperties::scaleToDensity   hkinertiatensorcomputer.cpp:1656
namespace f4m_141765240 {
// src: PC_PDB_2019 0x141765240

class hkSimdFloat32
{
public:
	__m128 m_real;

	hkSimdFloat32() {}
	hkSimdFloat32(hkSimdFloat32 const& o) : m_real(o.m_real) {}
	hkSimdFloat32(float x) { m_real = _mm_shuffle_ps(_mm_set_ss(x), _mm_set_ss(x), 0); }

	void setMul(hkSimdFloat32 const& r, hkSimdFloat32 const& v) { m_real = _mm_mul_ps(r.m_real, v.m_real); }
};

class hkVector4f
{
public:
	__m128 m_quad;
};

class hkMatrix3f
{
public:
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
};

class hkMassProperties
{
public:
	void scaleToDensity(hkSimdFloat32 const& density);
	void scaleToMass(hkSimdFloat32 const& mass);

	float m_volume;
	float m_mass;
	uint32_t m_unkC;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

void hkMassProperties::scaleToDensity(hkSimdFloat32 const& density)
{
	hkSimdFloat32 newMass;
	newMass.setMul(m_volume, density);
	scaleToMass(newMass);
}
}   // namespace f4m_141765240

// @f4 0x141765260
// hkMassProperties::scaleToMass   hkinertiatensorcomputer.cpp:1647
namespace f4m_141765270 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkSimdFloat32
{
public:
    __m128 value;
};

class hkMatrix3f
{
public:
    void mul(const hkSimdFloat32& scale);
};

class hkMassProperties
{
public:
    uint8_t unknown000[4];
    float mass;
    uint8_t unknown008[0x18];
    hkMatrix3f inertia;
};

void hkMassProperties_scaleToMass(hkMassProperties* object, const hkSimdFloat32& scale)
{
    __m128 mass = _mm_load_ss(&object->mass);
    __m128 normalized = _mm_div_ps(scale.value, _mm_shuffle_ps(mass, mass, 0));
    object->mass = _mm_cvtss_f32(scale.value);
    hkSimdFloat32 factor;
    factor.value = normalized;
    object->inertia.mul(factor);
}
}   // namespace f4m_141765270

// @f4 0x1417652a0
// hkInertiaTensorComputer::computeSphereVolumeMassProperties   hkinertiatensorcomputer.cpp:38
namespace f4m_1417652b0 {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result);
};

// src: PC_PDB_2019 0x1417652b0
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result)
{
    const hkSimdFloat32 massSimd(mass);
    if (massSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 radiusSimd(radius);
    if (radiusSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 inertia = radiusSimd * massSimd * radiusSimd * hkSimdFloat32::fromFloat(0.4f);
    hkVector4f diagonal;
    diagonal.setAll(inertia);
    hkVector4f column0;
    column0.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_1000>());
    hkVector4f column1;
    column1.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0100>());
    hkVector4f column2;
    column2.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0010>());
    result.m_inertiaTensor.setCols(column0, column1, column2);
    result.m_centerOfMass.setZero();
    const hkSimdFloat32 volume = radiusSimd * hkSimdFloat32::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * radiusSimd * radiusSimd;
    volume.store<1>(&result.m_volume);
    result.m_mass = mass;
    return HK_SUCCESS;
}

}   // namespace f4m_1417652b0

// @f4 0x141765370
// hkInertiaTensorComputer::computeBoxVolumeMassProperties   hkinertiatensorcomputer.cpp:383
namespace f4m_141765380 {
// src: PC_PDB_2019 0x141765380 (Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp)
// Mass properties of a solid box: the diagonalized inertia goes on the diagonal of the result's inertia tensor.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0010])
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;

// src: PC_PDB_2019 (hkMatrix3f)
class hkMatrix3f
{
public:
    void setDiagonal(const hkVector4f& d)
    {
        __m128 c0 = _mm_mul_ps(DAT_143828620.m_quad, d.m_quad);
        __m128 c1 = _mm_mul_ps(DAT_143828630.m_quad, d.m_quad);
        __m128 c2 = _mm_mul_ps(DAT_143828640.m_quad, d.m_quad);
        m_col0.m_quad = c0;
        m_col1.m_quad = c1;
        m_col2.m_quad = c2;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 (hkMassProperties)
struct hkMassProperties
{
    float m_volume;                 // 00
    float m_mass;                   // 04
    hkVector4f m_centerOfMass;      // 10
    hkMatrix3f m_inertiaTensor;     // 20
};

// src: PC_PDB_2019 (hkResultEnum / hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkInertiaTensorComputer)
class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                               hkVector4f& inertiaDiagonal, float& volume);
};

hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass,
                                                                 hkMassProperties& result)
{
    result.m_mass = mass;
    result.m_centerOfMass.setZero();
    hkVector4f diagInertia;
    diagInertia.setZero();
    hkResult res = computeBoxVolumeMassPropertiesDiagonalized(halfExtents, mass, diagInertia, result.m_volume);
    result.m_inertiaTensor.setDiagonal(diagInertia);
    return res;
}
}   // namespace f4m_141765380

// @f4 0x1417653f0
// hkInertiaTensorComputer::computeBoxVolumeMassPropertiesDiagonalized   hkinertiatensorcomputer.cpp:396
namespace f4m_141765400 {
extern "C" {
    extern __m128 DAT_143828480;
    extern __m128 DAT_1438284f0;
    extern __m128 DAT_143828580;
}

int* hkInertiaTensorComputer_computeBoxVolumeMassPropertiesDiagonalized(int* status, const __m128* v, float scale, __m128* out, float* scalarOut)
{
    __m128 scaleVec = _mm_set1_ps(scale);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(scaleVec, zero))
    {
        *status = 1;
        return status;
    }

    __m128 source = *v;
    float* result = scalarOut;
    *status = 0;

    __m128 squared = source;
    squared = _mm_mul_ps(squared, squared);
    __m128 horizontal = squared;
    horizontal = _mm_shuffle_ps(horizontal, squared, 0x5a);
    squared = _mm_shuffle_ps(squared, squared, 0x41);
    horizontal = _mm_add_ps(horizontal, squared);

    __m128 factor = DAT_143828580;
    factor = _mm_mul_ps(factor, scaleVec);
    horizontal = _mm_mul_ps(horizontal, factor);
    *out = horizontal;

    __m128 mixed = horizontal;
    mixed = _mm_unpackhi_ps(mixed, DAT_143828480);
    horizontal = _mm_shuffle_ps(horizontal, mixed, 0xc4);
    *out = horizontal;

    __m128 tail = *v;
    __m128 lane1 = tail;
    __m128 lane0 = tail;
    lane1 = _mm_shuffle_ps(lane1, tail, 0x55);
    lane0 = _mm_shuffle_ps(lane0, tail, 0);
    tail = _mm_shuffle_ps(tail, tail, 0xaa);
    lane1 = _mm_mul_ps(lane1, lane0);
    lane1 = _mm_mul_ps(lane1, tail);
    lane1 = _mm_mul_ps(lane1, DAT_1438284f0);
    *result = _mm_cvtss_f32(lane1);

    return status;
}
}   // namespace f4m_141765400

// @f4 0x141766030
// hkInertiaTensorComputer::computeBoxSurfaceMassProperties   hkinertiatensorcomputer.cpp:126
namespace f4m_141766040 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_quad;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void sub(const hkMatrix3f& other);
    void mul(const hkSimdFloat32& scale);
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

enum hkResultEnum
{
    HK_FAILURE = 1,
    HK_SUCCESS = 0
};

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) {}
};

extern "C" {
extern const __m128 DAT_1438284f0;
void hkMatrix3f_sub(hkMatrix3f* dst, const hkMatrix3f* src);
}

class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result);
};

// src: PC_PDB_2019 0x141766040
hkResult hkInertiaTensorComputer::computeBoxSurfaceMassProperties(
    const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 massSimd = _mm_set1_ps(mass);
    if (!_mm_ucomigt_ss(massSimd, zero))
        return hkResult(HK_FAILURE);

    const __m128 thicknessSimd = _mm_set1_ps(surfaceThickness);
    const __m128 he = halfExtents.m_quad;
    if ((_mm_movemask_ps(_mm_cmplt_ps(thicknessSimd, he)) & 7) != 7)
        return hkResult(HK_FAILURE);
    if (_mm_movemask_ps(_mm_cmple_ps(thicknessSimd, zero)) != 0)
        return hkResult(HK_FAILURE);

    hkMassProperties resultSmall;
    hkMassProperties resultBig;
    hkVector4f halfExtentsSmall;

    resultSmall.m_volume = 0.0f;
    resultSmall.m_mass = 0.0f;
    resultSmall.m_centerOfMass.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col0.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col1.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col2.m_quad = zero;

    resultBig.m_volume = 0.0f;
    resultBig.m_mass = 0.0f;
    resultBig.m_centerOfMass.m_quad = zero;
    resultBig.m_inertiaTensor.m_col0.m_quad = zero;
    resultBig.m_inertiaTensor.m_col1.m_quad = zero;
    resultBig.m_inertiaTensor.m_col2.m_quad = zero;

    const __m128 heX = _mm_shuffle_ps(he, he, 0);
    const __m128 heY = _mm_shuffle_ps(he, he, 0x55);
    const __m128 heZ = _mm_shuffle_ps(he, he, 0xaa);
    halfExtentsSmall.m_quad = _mm_sub_ps(he, thicknessSimd);

    const __m128 smallX = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0);
    const __m128 smallY = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0x55);
    const __m128 smallZ = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0xaa);

    const __m128 bigVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(heX, heY), heZ), DAT_1438284f0);
    const __m128 smallVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(smallX, smallY), smallZ), DAT_1438284f0);

    if (computeBoxVolumeMassProperties(halfExtents, _mm_cvtss_f32(bigVolume), resultSmall).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    if (computeBoxVolumeMassProperties(halfExtentsSmall, _mm_cvtss_f32(smallVolume), resultBig).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    _mm_store_ps(reinterpret_cast<float*>(&result.m_centerOfMass), zero);
    result.m_inertiaTensor.m_col0.m_quad = resultSmall.m_inertiaTensor.m_col0.m_quad;
    result.m_inertiaTensor.m_col1.m_quad = resultSmall.m_inertiaTensor.m_col1.m_quad;
    result.m_inertiaTensor.m_col2.m_quad = resultSmall.m_inertiaTensor.m_col2.m_quad;
    hkMatrix3f_sub(&result.m_inertiaTensor, &resultBig.m_inertiaTensor);

    result.m_mass = resultSmall.m_mass - resultBig.m_mass;
    result.m_volume = resultSmall.m_volume - resultBig.m_volume;

    const __m128 massDelta = _mm_sub_ps(bigVolume, smallVolume);
    massSimd = _mm_div_ps(massSimd, massDelta);
    const __m128 storedMass = _mm_load_ss(&result.m_mass);
    const __m128 scaledMass = _mm_mul_ps(_mm_shuffle_ps(storedMass, storedMass, 0), massSimd);
    result.m_inertiaTensor.mul(reinterpret_cast<const hkSimdFloat32&>(massSimd));
    result.m_mass = _mm_cvtss_f32(scaledMass);

    return hkResult(HK_SUCCESS);
}
}   // namespace f4m_141766040

// @f4 0x141766d70
// hkInertiaTensorComputer::computeConvexHullMassProperties   hkinertiatensorcomputer.cpp:811
namespace f4m_141766d80 {
extern void* hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;

uint32_t __stdcall hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();

struct OutputSlot_141766d80 {
    uint32_t value;
};

OutputSlot_141766d80* hkInertiaTensorComputer_computeConvexHullMassProperties(OutputSlot_141766d80* output)
{
    void* local[2];
    void* (*getter)(void*) = (void* (*)(void*))hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;
    if (getter != 0) {
        uint32_t result = *(uint32_t*)getter(&local[0]);
        output->value = result;
    } else {
        hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();
    }
    return output;
}
}   // namespace f4m_141766d80

// @f4 0x141766db0
// hkInertiaTensorComputer::computeApproximateConvexHullMassProperties   hkinertiatensorcomputer.cpp:1666
namespace f4m_141766dc0 {
struct hkStridedVertices
{
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    float m_padding[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor[3];
};

struct InternalInertiaTensorComputer
{
    static void compGeometryAabb(const float* vertices, int numVertices, int striding,
                                 hkVector4f& aabbCenter, hkVector4f& aabbExtents);
};

struct hkInertiaTensorComputer
{
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float density,
                                                   hkMassProperties& result);
    static hkResult computeApproximateConvexHullMassProperties(const hkStridedVertices& vertices,
                                                               float radius, hkMassProperties& result);
};

extern __declspec(align(16)) const float DAT_143828570[4];
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x141766dc0
hkResult hkInertiaTensorComputer::computeApproximateConvexHullMassProperties(
    const hkStridedVertices& vertices, float radius, hkMassProperties& result)
{
    hkVector4f aabbCenter;
    hkVector4f paddedHalfExtents;

    InternalInertiaTensorComputer::compGeometryAabb(vertices.m_vertices, vertices.m_numVertices,
                                                    vertices.m_striding, aabbCenter,
                                                    paddedHalfExtents);

    __m128 scale = _mm_load_ps(DAT_143828570);
    __m128 offset = _mm_set1_ps(radius);
    paddedHalfExtents.m_quad = _mm_add_ps(_mm_mul_ps(scale, paddedHalfExtents.m_quad), offset);

    hkResult status = hkInertiaTensorComputer::computeBoxVolumeMassProperties(
        paddedHalfExtents, DAT_142c48d60, result);
    result.m_mass = 1.0f;
    result.m_centerOfMass = aabbCenter;
    return status;
}
}   // namespace f4m_141766dc0

// @f4 0x141766e50
// hkInertiaTensorComputer::computeVertexHullVolumeMassProperties   hkinertiatensorcomputer.cpp:419
namespace f4m_141766e60 {
struct hkResult
{
    int m_value;
};

struct hkSimdFloat32
{
    __m128 m_value;
};

class hkMassProperties
{
};

struct hkStridedVertices
{
    char m_padding[8];
    const float* m_vertices;
    int m_count;
    int m_stride;
};

extern "C" void hkInertiaTensorComputer_computeConvexHullMassProperties(hkResult* result, const float** vertices, float scale, hkMassProperties* mass);
extern "C" void hkMassProperties_scaleToMass(hkMassProperties* mass, const hkSimdFloat32& density);

struct Frame
{
    hkResult local;
    char m_padding1[4];
    const float* vertices;
    int count;
    int stride;
    char m_padding2[8];
    hkSimdFloat32 packed;
};

// src: PC_PDB_2019 0x141766e60
hkResult& hkInertiaTensorComputer_computeVertexHullVolumeMassProperties(hkResult& result, const float* vertices, int stride, int count, float density, hkMassProperties& mass)
{
    Frame frame;
    frame.packed.m_value = _mm_shuffle_ps(_mm_load_ss(&density), _mm_load_ss(&density), 0);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(frame.packed.m_value, zero))
    {
        result.m_value = 1;
        return result;
    }
    if (count < 1)
    {
        result.m_value = 1;
        return result;
    }
    frame.vertices = vertices;
    frame.count = count;
    frame.stride = stride;
    hkInertiaTensorComputer_computeConvexHullMassProperties(&frame.local, &frame.vertices, 0.0f, &mass);
    hkMassProperties_scaleToMass(&mass, frame.packed);
    result.m_value = frame.local.m_value;
    return result;
}
}   // namespace f4m_141766e60

// @f4 0x141767bc0
// hkInertiaTensorComputer::combineMassProperties   hkinertiatensorcomputer.cpp:936
#pragma push_macro("g_vectorfConstants")
namespace f4m_141767bd0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkMassProperties {
    float m_volume, m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};
struct hkMassElement {
    hkMassProperties m_properties;
    hkTransformf m_transform;
};
class hkInertiaTensorComputer {
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
    static void shiftInertiaFromCom(const hkVector4f&, const hkSimdFloat32&, hkMatrix3f&);
};
extern void hkMatrix3f_add(hkMatrix3f*, const hkMatrix3f&);

// src: PC_PDB_2019 0x141767bd0
hkResult hkInertiaTensorComputer::combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result) {
    hkSimdFloat32 totalMass, totalVolume;
    hkVector4f center;
    center.setZero();
    totalMass.setZero();
    totalVolume.setZero();

    for (int i = 0; i < elements.getSize(); ++i) {
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        hkVector4f position;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        center.addMul(mass, position);
        totalMass.add(mass);
        hkSimdFloat32 volume; volume.load<1>(&elements[i].m_properties.m_volume);
        totalVolume.add(volume);
    }
    if (!totalMass.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 invMass;
    invMass.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(totalMass);
    center.mul(invMass);
    result.m_centerOfMass = center;
    totalMass.store<1>(&result.m_mass);
    totalVolume.store<1>(&result.m_volume);
    result.m_inertiaTensor.setZero();
    for (int i = 0; i < elements.getSize(); ++i) {
        hkMatrix3f inertiaTensorInCommonSpace = elements[i].m_properties.m_inertiaTensor;
        inertiaTensorInCommonSpace.changeBasis(elements[i].m_transform.getRotation());
        hkVector4f position, shift;
        position._setTransformedPos(elements[i].m_transform, elements[i].m_properties.m_centerOfMass);
        hkSimdFloat32 mass = hkSimdFloat32::fromFloat(elements[i].m_properties.m_mass);
        shift.setSub(position, center);
        shiftInertiaFromCom(shift, mass, inertiaTensorInCommonSpace);
        hkMatrix3f_add(&result.m_inertiaTensor, inertiaTensorInCommonSpace);
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141767bd0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417680c0
// hkInertiaTensorComputer::shiftInertiaFromCom   hkinertiatensorcomputer.cpp:1039
namespace f4m_1417680d0 {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

void hkInertiaTensorComputer_shiftInertiaToCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia);

// src: PC_PDB_2019 0x1417680d0
void hkInertiaTensorComputer_shiftInertiaFromCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia)
{
    hkSimdFloat32 negatedMass;
    negatedMass.m_real = _mm_sub_ps(_mm_setzero_ps(), arMass.m_real);
    hkInertiaTensorComputer_shiftInertiaToCom(arShift, negatedMass, arInertia);
}
}   // namespace f4m_1417680d0

// @f4 0x1417680f0
// scaleMassProperties   hkinertiatensorcomputer.cpp:27
namespace f4m_141768100 {
struct VectorSource_141768100 {
    __m128 values;              
};

struct ScalarTarget_141768100 {
    uint32_t unk00;             
    float scalar;               
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
};

void hkMatrix3f_mul(void* target, VectorSource_141768100* source);

void scaleMassProperties_f(VectorSource_141768100* source, ScalarTarget_141768100* target)
{
    __m128 factor = _mm_set1_ps(target->scalar);
    __m128 product = _mm_mul_ps(factor, source->values);
    hkMatrix3f_mul(&target->unk20, source);
    _mm_store_ss(&target->scalar, product);
}
}   // namespace f4m_141768100

// @f4 0x141768c40
// InternalInertiaTensorComputer::compGeometryAabb   hkinertiatensorcomputer.cpp:1427
namespace f4m_141768c50 {
class hkVector4f {
public:
    __m128 m_quad;

    void setZero() {
        m_quad = _mm_setzero_ps();
    }

    void setNeg4(const hkVector4f& v) {
        __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
        m_quad = _mm_xor_ps(v.m_quad, signMask);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }

    void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    void mul(const hkVector4f& a) {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    void setInterpolate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& t) {
        __m128 diff = _mm_sub_ps(b.m_quad, a.m_quad);
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(diff, t.m_quad));
    }
};

extern const hkVector4f DAT_143828660;
extern const hkVector4f DAT_143828570;

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty() {
        m_min.m_quad = DAT_143828660.m_quad;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point) {
        m_min.setMin(point, m_min);
        m_max.setMax(point, m_max);
    }

    void getCenter(hkVector4f& centerOut) const {
        centerOut.setInterpolate(m_min, m_max, DAT_143828570);
    }

    void getExtents(hkVector4f& extentsOut) const {
        extentsOut.setSub(m_max, m_min);
    }
};

struct InternalInertiaTensorComputer {
    static void compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut);
};

// src: PC_PDB_2019 0x141768c50
void InternalInertiaTensorComputer::compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut) {
    centerOut.setZero();
    aabbExtentsOut.setZero();

    hkAabb aabb;
    aabb.setEmpty();

    const char* pVert = reinterpret_cast<const char*>(vertices);
    for (int i = 0; i < numVerts; ++i) {
        hkVector4f v;
        v.m_quad = _mm_load_ps(reinterpret_cast<const float*>(pVert));
        pVert += striding;
        aabb.includePoint(v);
    }

    if (numVerts != 0) {
        aabb.getCenter(centerOut);
        aabb.getExtents(aabbExtentsOut);
    }
}
}   // namespace f4m_141768c50
