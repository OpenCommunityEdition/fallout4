#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1417b9ec0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1417b9ed0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1417b9ed0

// @f4 0x1417b9ee0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_1417b9ef0 {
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
}   // namespace f4m_1417b9ef0

// @f4 0x1417b9f10
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_1417b9f20 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad hkMath_quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x1417b9f20
hkQuad hkMath::hkMath_quadFabs(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_1417b9f20

// @f4 0x1417b9f30
// hkMath::equal   hkssemathfuncs.inl:737
namespace f4m_1417b9f40 {
extern const __m128 DAT_142dc27a0;

bool hkMath_equal(float x, float y)
{
    __m128 d = _mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y));
    d = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d), 1), 1));
    return _mm_ucomile_ss(d, DAT_142dc27a0) != 0;
}
}   // namespace f4m_1417b9f40

// @f4 0x1417b9f70
// hknpShapeUtil::buildAabbMassProperties   hknpshapeutil.cpp:231
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417b9f80 {
#define g_vectorfConstants g_vectorfConstants_f

struct hkDiagonalizedMassProperties {
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertia;
    hkQuaternionf m_majorAxisSpace;
};

class hkInertiaTensorComputer {
public:
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                                hkVector4f& inertia, float& volume);
};

class hknpShape {
public:
    struct MassConfig {
        enum Quality : int;
        Quality m_quality;
        float m_inertiaFactor;
        float m_mass;

        float calcMassFromVolume(float volume) const
        {
            return m_mass >= 0.0f ? m_mass : -(m_mass * volume);
        }
    };
};

class hknpShapeUtil {
public:
    static hkResult buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                            hkDiagonalizedMassProperties& massProperties);
};

// src: PC_PDB_2019 0x1417b9f80
hkResult hknpShapeUtil::buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                             hkDiagonalizedMassProperties& massProperties)
{
    hkVector4f halfExtents;
    aabb.getHalfExtents(halfExtents);
    hkVector4f minimumHalfExtents;
    minimumHalfExtents.setMul(hkVector4f::getConstant<HK_QUADREAL_4>(),
                              hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    minimumHalfExtents.zeroIfFalse(halfExtents.equalZero());
    halfExtents.add(minimumHalfExtents);
    hkInertiaTensorComputer::computeBoxVolumeMassPropertiesDiagonalized(
        halfExtents, 1.0f, massProperties.m_inertia, massProperties.m_volume);

    massProperties.m_centerOfMass.setInterpolate(aabb.m_max, aabb.m_min,
                                                 hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    massProperties.m_majorAxisSpace.setIdentity();
    const float mass = config.calcMassFromVolume(massProperties.m_volume);
    massProperties.m_inertia.mul(hkSimdFloat32::fromFloat(mass * config.m_inertiaFactor));
    massProperties.m_mass = mass;
    return HK_SUCCESS;
}
}   // namespace f4m_1417b9f80
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417ba070
// hknpShapeUtil::buildSphereMassProperties   hknpshapeutil.cpp:265
namespace f4m_1417ba080 {
// src: PC_PDB_2019 0x1417ba080
struct hkResult
{
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkVector4f
{
public:
    __m128 m_quad;
    void setAll(float a) { m_quad = _mm_set1_ps(a); }
    void setXYZ_0(const hkVector4f& v) { m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4)); }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};

class hkQuaternionf { public: hkVector4f m_vec; void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; } };

extern hkQuaternionf DAT_143828650; // identity quaternion

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    float pad[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        float m_inertiaFactor;
        float m_massOrNegativeDensity;
    };
};

class hknpShapeUtil
{
public:
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& center, float radius, hkDiagonalizedMassProperties& massPropertiesOut);
};

hkResult hknpShapeUtil::buildSphereMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& center, float radius, hkDiagonalizedMassProperties& massPropertiesOut)
{
    if (radius > 0.0f)
    {
        float volume = radius * 4.18879032f * radius * radius;
        massPropertiesOut.m_volume = volume;
        float mass = massConfig.m_massOrNegativeDensity;
        if (!(mass >= 0.0f))
            mass = -(mass * volume);
        massPropertiesOut.m_mass = mass;
        float inertia = radius * radius * 0.4f * mass * massConfig.m_inertiaFactor;
        massPropertiesOut.m_inertiaTensor.setAll(inertia);
        massPropertiesOut.m_centerOfMass.setXYZ_0(center);
        massPropertiesOut.m_majorAxisSpace = DAT_143828650;
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace f4m_1417ba080

// @f4 0x1417bade0
// hknpShapeUtil::buildShapeDisplayGeometries   hknpshapeutil.cpp:524
namespace f4m_1417badf0 {
void buildShapeDisplayGeometriesRecursive(void* a, void* b, void* c, void* d, uint8_t flag, void* extra);

void hknpShapeUtil_buildShapeDisplayGeometries(void* a, void* b, void* c, void* d, void* extra)
{
    buildShapeDisplayGeometriesRecursive(a, b, c, d, 0, extra);
}
}   // namespace f4m_1417badf0

// @f4 0x1417bb460
// hknpShapeUtil::calcScalingParameters   hknpshapeutil.cpp:653
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417bb470 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkcdVertex : public hkVector4f {};
struct hknpShapeType {
  enum Enum { SPHERE = 2, CAPSULE = 3 };
};
class hknpShape {
public:
  enum ScaleMode { SCALE_SURFACE = 0 };
};
class hknpShapeUtil {
public:
  static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex *__restrict, int,
                                    hknpShape::ScaleMode, hkVector4f *__restrict, float *__restrict,
                                    hkVector4f *__restrict);
};

// src: PC_PDB_2019 0x1417bb470
void hknpShapeUtil::calcScalingParameters(hknpShapeType::Enum shapeType,
                                          const hkcdVertex *__restrict vertices, int numVertices,
                                          hknpShape::ScaleMode mode, hkVector4f *__restrict scaleInOut,
                                          float *__restrict radiusInOut, hkVector4f *__restrict offsetOut) {
  hkVector4f minimumScale, scale;
  minimumScale.setAll(0.001f);
  scale.setMax(*scaleInOut, minimumScale);
  if (shapeType == hknpShapeType::SPHERE || shapeType == hknpShapeType::CAPSULE) {
    *radiusInOut *= scale(0);
    scale.setBroadcast<0>(scale);
    offsetOut->setZero();
  } else if (mode == hknpShape::SCALE_SURFACE && !hkMath::equal(*radiusInOut, 0.0f) &&
             !scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(),
                                hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    hkAabb bounds;
    bounds.setEmpty();
    for (int left = numVertices; left > 0; left -= 4, vertices += 4) {
      const hkVector4f &v0 = vertices[0];
      const hkVector4f &v1 = vertices[1];
      const hkVector4f &v2 = vertices[2];
      const hkVector4f &v3 = vertices[3];
      bounds.m_min.setMin(bounds.m_min, v0);
      bounds.m_min.setMin(bounds.m_min, v1);
      bounds.m_min.setMin(bounds.m_min, v2);
      bounds.m_min.setMin(bounds.m_min, v3);
      bounds.m_max.setMax(bounds.m_max, v0);
      bounds.m_max.setMax(bounds.m_max, v1);
      bounds.m_max.setMax(bounds.m_max, v2);
      bounds.m_max.setMax(bounds.m_max, v3);
    }
    hkVector4f center, halfExtents;
    bounds.getHalfExtents(halfExtents);
    bounds.getCenter(center);
    hkVector4f absScale, radius, scaled;
    absScale.setAbs(scale);
    radius.setAll(*radiusInOut);
    scaled.setAdd(radius, halfExtents);
    scaled.mul(absScale);
    hkVector4f newRadius;
    if (!radius.less(scaled).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
      newRadius.setAll(scaled.horizontalMin<3>());
    else
      newRadius = radius;
    hkVector4f &correction = absScale;
    correction.mul(radius);
    correction.setSub(correction, newRadius);
    correction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(correction, halfExtents);
    *radiusInOut = newRadius(0);
    hkVector4f cap;
    cap.setAll(100.0f);
    correction.setMin(correction, cap);
    scale.add(correction);
    scale.setMax(scale, minimumScale);
    center.setNeg<3>(center);
    offsetOut->setMul(center, correction);
  } else {
    offsetOut->setZero();
  }
  scaleInOut->setXYZ(scale);
}
}   // namespace f4m_1417bb470
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417bbaf0
// hknpShapeUtil::flattenIntoConvexShapes   hknpshapeutil.cpp:797
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417bbb00 {
#define g_vectorfConstants g_vectorfConstants_f

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;
};
class hknpConvexShape : public hknpShape {};
class hknpTriangleShape : public hknpConvexShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};


class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape* triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    hknpInplaceTriangleShape m_inplaceTriangle;
};


struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask* m_mask;
    int m_levelOfDetail;
    GetShapeKeysConfig() : m_mask(0), m_levelOfDetail(0) {}
};

struct hknpShapeKeyIterator {
    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned m_keys[256];
    int m_numKeys, m_index;
    explicit hknpShapeKeyIterator(const hknpShape* shape, const hknpShape::GetShapeKeysConfig& config = hknpShape::GetShapeKeysConfig())
        : m_shape(shape), m_config(config) { fetch(~0u); }
    void fetch(unsigned previous) {
        m_keys[0] = ~0u;
        m_numKeys = m_shape->getShapeKeys(m_keys, 256, previous, m_config);
        m_index = 0;
    }
    void next() {
        ++m_index;
        if (m_numKeys == 256 && m_index >= m_numKeys)
            fetch(m_keys[255]);
    }
};

class hknpShapeUtil {
public:
    static void flattenIntoConvexShapes(const hknpShape*, const hkTransformf&,
                                        hkArray<const hknpConvexShape*>&, hkArray<hkTransformf>&);
};

void hknpShapeUtil::flattenIntoConvexShapes(const hknpShape* shape, const hkTransformf& transform,
                                            hkArray<const hknpConvexShape*>& shapes, hkArray<hkTransformf>& transforms) {
    if (shape->m_flags & 1) {
        shapes.pushBack(static_cast<const hknpConvexShape*>(shape));
        transforms.pushBack(transform);
        return;
    }
    hknpShapeCollectorWithInplaceTriangle collector;
    for (hknpShapeKeyIterator it(shape); it.m_index < it.m_numKeys; it.next()) {
        collector.reset(transform, 10);
        shape->getLeafShapes(&it.m_keys[it.m_index], 1, &collector);
        collector.prepareShape(0);
        const hknpShape* leaf = collector.m_shapeOut;
        shapes.pushBack((leaf->m_flags & 1) ? static_cast<const hknpConvexShape*>(leaf) : 0);
        transforms.pushBack(collector.m_transformOut);
    }
}
}   // namespace f4m_1417bbb00
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417bc100
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1417bc110 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_1417bc110 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1417bc110
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_1417bc110
}   // namespace f4m_1417bc110

// @f4 0x1417bcb60
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1417bcb70 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1417bcb70
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_1417bcb70
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_1417bcb70
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1417bcb70* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1417bcb70
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1417bcb70
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_1417bcb70
{
    Context_1417bcb70(const Context_1417bcb70& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1417bcb70 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1417bcb70
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1417bcb70
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1417bcb70* shape,
                         unsigned int key, ChildShape_1417bcb70* child, void** queryData);
};

struct Walker_1417bcb70
{
    void* dispatcher;                       // 0x00
    ChildListener_1417bcb70* listener;      // 0x08
    ChildShape_1417bcb70* childShape;       // 0x10
};

struct ChildData_1417bcb70
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1417bcb70
{
    ChildData_1417bcb70 lower;
    ChildData_1417bcb70 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1417bcb70* child, ChildData_1417bcb70* data, ChildData_1417bcb70* out0,
                   ChildData_1417bcb70* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1417bcb70* walker, Query_1417bcb70* query, Context_1417bcb70* context,
                   const Filter_1417bcb70* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1417bcb70* walker, const Query_1417bcb70* query, const Context_1417bcb70* context,
                   const Filter_1417bcb70* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1417bcb70* shape = (Shape_1417bcb70*)query->shape;
    ChildCollection_1417bcb70* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1417bcb70 data;
        children->GetChild(i, &data);
        ChildShape_1417bcb70* child = walker->childShape;
        ChildBounds_1417bcb70 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1417bcb70 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1417bcb70 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_1417bcb70

// @f4 0x1417bcda0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_1417bcdb0 {
// sets the first transform to the one from the query space into the instance space (not bound yet)
extern void hkTransformf_setMul(hkTransformf* self, const hkTransformf& a, const hkTransformf& b);

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.getColumn(0).m_quad;
    const __m128 c1 = aTb.getColumn(1).m_quad;
    const __m128 c2 = aTb.getColumn(2).m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.getColumn(i);
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.getColumn(3).m_quad = _mm_add_ps(out.getColumn(3).m_quad, aTb.getColumn(3).m_quad);
}

extern const hkVector4f DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4f DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4f m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, int numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransformf queryToInstance;
        hkTransformf_setMul(&queryToInstance, queryToTarget, instance.m_transform);

        hkTransformf instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(instance.m_scale.m_quad, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = instance.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.getColumn(0).m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_1417bcdb0

// @f4 0x1417bd0e0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1417bd0f0 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_1417bd0f0

// @f4 0x1417be490
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1417be4a0 {
// src: PC_PDB_2019 0x1417be4a0

class hkVector4f_1417be4a0 {
public:
    __m128 m_quad;
    hkVector4f_1417be4a0() {}
    hkVector4f_1417be4a0(const hkVector4f_1417be4a0& o) : m_quad(o.m_quad) {}
    hkVector4f_1417be4a0& operator=(const hkVector4f_1417be4a0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1417be4a0 {
public:
    __m128 m_real;
    hkSimdFloat32_1417be4a0() {}
    hkSimdFloat32_1417be4a0(const hkSimdFloat32_1417be4a0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1417be4a0& operator=(const hkSimdFloat32_1417be4a0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1417be4a0 {
public:
    hkVector4f_1417be4a0 m_col0;
    hkVector4f_1417be4a0 m_col1;
    hkVector4f_1417be4a0 m_col2;
};

class hkTransformf_1417be4a0 {
public:
    hkMatrix3f_1417be4a0 m_rotation;
    hkVector4f_1417be4a0 m_translation;

    void setInverse(const hkTransformf_1417be4a0& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_1417be4a0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1417be4a0 {
    void* m_filter;
    hknpQueryFilterData_1417be4a0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1417be4a0;
class hknpBody_1417be4a0;
class hknpTriangleShape_1417be4a0;

struct hknpClosestPointsQuery_1417be4a0 : public hknpCollisionQuery_1417be4a0 {
    const hknpShape_1417be4a0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1417be4a0* m_body;
};

struct hknpShapeQueryInfo_1417be4a0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1417be4a0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1417be4a0* m_queryTriangle;
    hknpTriangleShape_1417be4a0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1417be4a0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1417be4a0 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape(
    hknpCollisionQueryContext_1417be4a0* queryContext,
    const hknpClosestPointsQuery_1417be4a0& query,
    const hknpShapeQueryInfo_1417be4a0& queryShapeInfo,
    const hknpShape_1417be4a0* targetShape,
    const hknpQueryFilterData_1417be4a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417be4a0& targetShapeInfo,
    const hkTransformf_1417be4a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1417be4a0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped(
    hknpCollisionQueryContext_1417be4a0* queryContext,
    const hknpClosestPointsQuery_1417be4a0& query,
    const hknpShapeQueryInfo_1417be4a0& queryShapeInfo,
    const hknpShape_1417be4a0* targetShape,
    const hknpQueryFilterData_1417be4a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417be4a0& targetShapeInfo,
    const hkTransformf_1417be4a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1417be4a0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1417be4a0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1417be4a0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1417be4a0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1417be4a0

// @f4 0x1417be6b0
// hkArray<hkVector4f,hkContainerTempAllocator>::hkArray<hkVector4f,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_1417be6c0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1417be6c0()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element_1417be6c0 {
    char bytes[0x10];
};

struct Array_1417be6c0 {
    Element_1417be6c0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1417be6c0 (hkArray<hkVector4f,hkContainerTempAllocator>::hkArray<hkVector4f,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1417be6c0* hkArray_ctor(Array_1417be6c0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1417be6c0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1417be6c0);
        data = (Element_1417be6c0*)getAllocator_1417be6c0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1417be6c0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1417be6c0

// @f4 0x1417be770
// hkArray<hkVector4f,hkContainerTempAllocator>::~hkArray<hkVector4f,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417be780 {
class hkVector4f
{
public:
	float v[4];
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417be780
template <>
hkArray<hkVector4f, hkContainerTempAllocator>::~hkArray()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_1417be780

// @f4 0x1417be7d0
// hkArray<hkcdVertex,hkContainerTempAllocator>::~hkArray<hkcdVertex,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417be7e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417be7e0)

struct hkMemoryAllocator_1417be7e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417be7e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417be7e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417be7e0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417be7e0<Elem_1417be7e0>;
}   // namespace f4m_1417be7e0

// @f4 0x1417be840
// hkDisplayCapsule::operator new   hkdisplaycapsule.h:17
namespace f4m_1417be850 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayCapsule_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be850

// @f4 0x1417be870
// hkDisplayConvex::operator new   hkdisplayconvex.h:17
namespace f4m_1417be880 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayConvex_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be880

// @f4 0x1417be8a0
// hkDisplaySphere::operator new   hkdisplaysphere.h:17
namespace f4m_1417be8b0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplaySphere_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be8b0

// @f4 0x1417be8d0
// hkDisplayWireframe::operator new   hkdisplaywireframe.h:17
namespace f4m_1417be8e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkDisplayWireframe_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be8e0

// @f4 0x1417be900
// hkGeometry::operator new   hkgeometry.h:30
namespace f4m_1417be910 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkGeometry_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be910

// @f4 0x1417be990
// hkArrayBase<hkDisplayGeometry *>::_pushBack   hkarray.inl:274
namespace f4m_1417be9a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkDisplayGeometry;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417be9a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkDisplayGeometry*>::_pushBack(hkMemoryAllocator& alloc, hkDisplayGeometry* const& t);
}   // namespace f4m_1417be9a0

// @f4 0x1417be9e0
// hkArrayBase<hknpConvexShape const *>::_pushBack   hkarray.inl:274
namespace f4m_1417be9f0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpConvexShape;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417be9f0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hknpConvexShape*>::_pushBack(hkMemoryAllocator& alloc, const hknpConvexShape* const& t);
}   // namespace f4m_1417be9f0

// @f4 0x1417bea30
// hkArrayBase<hkTransformf>::_pushBack   hkarray.inl:274
namespace f4m_1417bea40 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417bea40
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkTransformf>::_pushBack(hkMemoryAllocator& alloc, const hkTransformf& t);
}   // namespace f4m_1417bea40

// @f4 0x1417beaa0
// hkArrayBase<hkcdVertex>::_reserve   hkarray.inl:76
namespace f4m_1417beab0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417beab0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417beab0
template <>
hkResult hkArrayBase<Elem_1417beab0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417beab0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417beab0

// @f4 0x1417beb00
// hkArrayBase<hkcdVertex>::_setSize   hkarray.inl:310
namespace f4m_1417beb10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417beb10 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417beb10
template <>
void hkArrayBase<Elem_1417beb10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417beb10)));
    }
    m_size = n;
}
}   // namespace f4m_1417beb10

// @f4 0x1417beb90
// hkArray<hkVector4f,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417beba0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417beba0)

struct hkMemoryAllocator_1417beba0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417beba0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417beba0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417beba0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417beba0<Elem_1417beba0>;
}   // namespace f4m_1417beba0

// @f4 0x1417bebf0
// hkArray<hkcdVertex,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417bec00 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417bec00)

struct hkMemoryAllocator_1417bec00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417bec00 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417bec00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417bec00*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417bec00<Elem_1417bec00>;
}   // namespace f4m_1417bec00

// @f4 0x1417becb0
// hkArray<hkVector4f,hkContainerTempAllocator>::expandBy   hkarray.h:352
namespace f4m_1417becc0 {
// hkArray<hkVector4f, hkContainerTempAllocator>::expandBy  (PDB 1.10.155)
// src: PDB 1.10.155

class hkMemoryAllocator
{
public:
    int m_dummy;
};

struct hkResult
{
    hkResult() : m_result(0) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elementSize);
};

// hkContainerTempAllocator::Allocator
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

class hkVector4f
{
public:
    float x;
    float y;
    float z;
    float w;
};

class hkArray
{
public:
    hkVector4f* m_data;          // +0x00
    int m_size;                  // +0x08
    int m_capacityAndFlags;      // +0x0c
};

enum { CAPACITY_MASK = 0x3fffffff };

struct hkMath
{
    template <typename T>
    static T max2(T lhs, T rhs) { return lhs < rhs ? rhs : lhs; }
};

hkVector4f* hkArray_expandBy(hkArray* array, int n)
{
    const int oldSize = array->m_size;
    const int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & CAPACITY_MASK) < newSize)
    {
        const int newCapacity = hkMath::max2(newSize, (array->m_capacityAndFlags & CAPACITY_MASK) * 2);
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, &array->m_data, newCapacity, sizeof(hkVector4f));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace f4m_1417becc0

// @f4 0x1417beda0
// hkArray<hkDisplayGeometry *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417bedb0 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_1417bedb0

// @f4 0x1417bee00
// hkArray<hknpConvexShape const *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417bee10 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1417bee10

// @f4 0x1417bee60
// hkArray<hkTransformf,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417bee70 {
struct Object_1417bee70
{
    __m128 unk00;   
    __m128 unk10;   
    __m128 unk20;   
    __m128 unk30;   
};

struct EntryArray_1417bee70
{
    Object_1417bee70* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_3(EntryArray_1417bee70* array, const Object_1417bee70* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x40);

    Object_1417bee70* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk30 = entry->unk30;

    ++array->size;
}
}   // namespace f4m_1417bee70

// @f4 0x1417beed0
// hkArray<hkVector4f,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1417beee0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417beee0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_1417beee0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417beee0
template <>
hkResult hkArray<Elem_1417beee0, Alloc_1417beee0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417beee0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417beee0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417beee0

// @f4 0x1417bef50
// hkArray<hkcdVertex,hkContainerTempAllocator>::setSize   hkarray.h:348
namespace f4m_1417bef60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417bef60 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_1417bef60 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417bef60
template <>
void hkArray<Elem_1417bef60, Alloc_1417bef60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417bef60::get(), this, newCap, static_cast<int>(sizeof(Elem_1417bef60)));
    }
    m_size = n;
}
}   // namespace f4m_1417bef60
