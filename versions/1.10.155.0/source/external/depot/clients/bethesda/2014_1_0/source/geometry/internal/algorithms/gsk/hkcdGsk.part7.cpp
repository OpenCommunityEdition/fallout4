#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x14150e5c0
// hkcdGsk::linearCast   hkcdgsk.cpp:99
namespace f4m_14150e5d0 {
// src: RTTI hkcdGsk_Vector4ShapeInterface
extern void* DAT_142dbd410[];

// src: RTTI hkcdGsk_Vector4ShapeInterface
struct ShapeInterface {
    void** vtable;
    ShapeInterface() { vtable = DAT_142dbd410; }
};

// A vertex list.  src: reasoned name
struct Shape {
    const void* vertices;
    int32_t count;
};

// src: reasoned name
struct Result {
    char unknown000[0xb8];
};

// src: reasoned name
struct Output {
    char unknown000[0x10];
    char normal[0x10];
};

void hkcdGskImpl_linearCast(Result* result, ShapeInterface* shape, Shape* a, Shape* b, void* transform,
                   void* cache, Output* output, void* normal);

// Runs GSK between two vertex lists.  src: reasoned name
void hkcdGsk_linearCast(const void* verticesA, int32_t countA, const void* verticesB, int32_t countB,
                   void* transform, void* cache, Output* output)
{
    ShapeInterface shape;
    Shape a = { verticesA, countA };
    Shape b = { verticesB, countB };
    Result result;
    hkcdGskImpl_linearCast(&result, &shape, &a, &b, transform, cache, output, output->normal);
}
}   // namespace f4m_14150e5d0

// @f4 0x14150e640
// hkcdGsk::rayCast   hkcdgsk.cpp:110
namespace f4m_14150e650 {
struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkcdGskBase_castRay(void*, void*, void*, Object*);

void hkcdGsk_rayCast(void* apArg1, int apArg2, void* apArg3, Object* apArg4)
{
    StackObj20 tmp;
    tmp.m0 = apArg1;
    tmp.m8 = apArg2;
    hkcdGskBase_castRay(&tmp, apArg3, &apArg4->m10, apArg4);
}
}   // namespace f4m_14150e650

// @f4 0x14150e970
// hkcdGskBase::_checkTriangleBoundaries<0>   hkcdgskimpl.inl:79
namespace f4m_14150e980 {
class hkcdGskBase
{
protected:
    template <int Variant>
    int _checkTriangleBoundaries(const hkVector4f& a, hkVector4f* __restrict b, hkVector4f* __restrict supportOut);

private:
    hkVector4f m_checkTriangleDots;
};

// src: PC_PDB_2019 0x14150e980
template <>
int hkcdGskBase::_checkTriangleBoundaries<0>(const hkVector4f& a, hkVector4f* __restrict b, hkVector4f* __restrict)
{
    hkVector4f edge0, edge1, edge2;
    edge0.setSub(b[2], b[1]);
    edge1.setSub(b[0], b[2]);
    edge2.setSub(b[1], b[0]);

    hkVector4f support;
    support.setCross(edge0, edge1);

    hkVector4f a0, a1, a2;
    a0.setSub(a, b[1]);
    a1.setSub(a, b[2]);
    a2.setSub(a, b[0]);

    hkVector4f pt0, pt1, pt2;
    pt0.setCross(a0, edge0);
    pt1.setCross(a1, edge1);
    pt2.setCross(a2, edge2);

    hkVector4f dots;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(pt0, support, pt1, support, pt2, support, dots);
    m_checkTriangleDots = dots;
    return dots.lessZero().getMask(hkVector4ComparisonMask::MASK_XYZ);
}
}   // namespace f4m_14150e980

// @f4 0x14150eaf0
// hkcdGskBase::castRay<hkcdGsk_Vector4Shape>   hkcdgskimpl.inl:1164
namespace f4m_14150eb00 {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };

struct hkcdVertex { unsigned char m_pad[16]; };
struct hkTransformf { unsigned char m_pad[64]; };
struct hkPadSpuInt { int m_value; unsigned char m_pad[12]; };

namespace hkcdGsk {
struct LinearCastInput { unsigned char m_pad[112]; };
struct RayCastInput : LinearCastInput { };
}

struct hkcdGsk_Vector4Shape {
    const hkcdVertex* m_vertices;
    int m_numVertices;
};

class hkcdGskBase {
public:
    hkVector4f m_checkTriangleDots;
    hkPadSpuInt m_lastDimB;
    hkcdVertex m_verticesA[4];
    hkcdVertex m_verticesBinA[4];
    hkVector4f m_support;
    hkVector4f m_closestPointOnEdgeA;

    template <typename SHAPE>
    struct RayCastShapeInterface {
        virtual void getSupportingVertices(const void*, const hkVector4f&, const hkVector4f&, const hkTransformf&, unsigned int*, hkcdVertex*, void*, void*) const;
        int m_x;
        unsigned char m_y;
    };

    template <typename SHAPE>
    static bool castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input, hkSimdFloat32& fractionInOut, hkVector4f& normalOut);
};

template <typename IFACE>
class hkcdGskImpl : public hkcdGskBase {
public:
    template <typename I>
    bool linearCast(const I* iface, const void* shapeA, const void* shapeB,
                    const hkcdGsk::LinearCastInput& input,
                    I* __restrict outIface,
                    hkSimdFloat32& fraction, hkVector4f& normal);
};

// src: PC_PDB_2019 0x14150eb00
template <typename SHAPE>
bool hkcdGskBase::castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input,
                          hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
{
    typedef RayCastShapeInterface<SHAPE> Interface;
    hkcdGskImpl<Interface> gsk;
    Interface iface;
    iface.m_x = 0;
    iface.m_y = 0x41;

    bool hit = gsk.linearCast<Interface>(&iface, shape, 0, input, &iface, fractionInOut, normalOut);
    return hit && (_mm_ucomineq_ss(fractionInOut.m_real, _mm_setzero_ps()) != 0);
}

template bool hkcdGskBase::castRay<hkcdGsk_Vector4Shape>(const hkcdGsk_Vector4Shape*, const hkcdGsk::RayCastInput&, hkSimdFloat32&, hkVector4f&);
}   // namespace f4m_14150eb00

// @f4 0x141515e60
// hkcdGskBase::process_point_edge<1>   hkcdgskimpl.inl:335
namespace f4m_141515e70 {
class hkcdGskBase
{
protected:
    template <int Sign>
    static int process_point_edge(hkVector4f* __restrict point, hkVector4f* __restrict vertices, int vertexCount,
                                  hkVector4f* __restrict direction);
};

// src: PC_PDB_2019 0x141515e70
template <>
int hkcdGskBase::process_point_edge<1>(hkVector4f* __restrict point, hkVector4f* __restrict vertices, int,
                                       hkVector4f* __restrict direction)
{
    const hkVector4f end = vertices[1];
    const hkVector4f origin = *point;
    const hkVector4f start = vertices[0];
    hkVector4f edge;
    edge.setSub(end, start);
    hkVector4f fromPointToEnd;
    fromPointToEnd.setSub(end, origin);
    hkVector4f fromPointToStart;
    fromPointToStart.setSub(start, origin);
    const hkSimdFloat32 endProjection = fromPointToEnd.dot<3>(edge);
    const hkSimdFloat32 startProjection = fromPointToStart.dot<3>(edge);
    int count;

    if ((startProjection * endProjection).isLessZero()) {
        const hkSimdFloat32 lengthSquared = edge.lengthSquared<3>();
        hkVector4f fromStart;
        fromStart.setMul(fromPointToStart, endProjection);
        hkVector4f fromEnd;
        fromEnd.setMul(fromPointToEnd, startProjection);
        hkVector4f difference;
        difference.setSub(fromStart, fromEnd);
        hkVector4f tangent;
        tangent.setCross(edge, difference);
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(lengthSquared);
        hkVector4f normal;
        normal.setCross(edge, tangent);
        direction->setMul(normal, invLengthSquared);
        count = 2;
    } else {
        hkVector4f closest;
        closest.setSelect(endProjection.lessEqualZero(), end, start);
        vertices[0] = closest;
        direction->setSub(origin, closest);
        count = 1;
    }
    return count;
}
}   // namespace f4m_141515e70

// @f4 0x141515f90
// hkcdGskBase::process_point_edge<-1>   hkcdgskimpl.inl:335
namespace f4m_141515fa0 {
class hkcdGskBase {
protected:
    template <int Direction>
    static int process_point_edge(hkVector4f* __restrict point,
                                  hkVector4f* __restrict edge, int numVertices,
                                  hkVector4f* __restrict closest);
};

// src: PC_PDB_2019 0x141515fa0
template <>
int hkcdGskBase::process_point_edge<-1>(hkVector4f* __restrict point,
                                      hkVector4f* __restrict edge, int,
                                      hkVector4f* __restrict closest)
{
    const hkVector4f end = edge[1];
    const hkVector4f start = edge[0];
    hkVector4f direction;
    direction.setSub(end, start);
    hkVector4f toEnd;
    toEnd.setSub(end, point[0]);
    hkVector4f toStart;
    toStart.setSub(start, point[0]);
    const hkSimdFloat32 endProjection = toEnd.dot<3>(direction);
    const hkSimdFloat32 startProjection = toStart.dot<3>(direction);

    int result;
    if ((endProjection * startProjection).isLessZero()) {
        const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
        toEnd.mul(startProjection);
        toStart.mul(endProjection);
        toStart.sub(toEnd);
        hkVector4f normal;
        normal.setCross(direction, toStart);
        hkSimdFloat32 inverseLengthSquared;
        inverseLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(lengthSquared);
        closest->setCross(normal, direction);
        closest->mul(inverseLengthSquared);
        result = 2;
    } else {
        hkVector4f selected;
        selected.setSelect(endProjection.lessEqualZero(), end, start);
        hkVector4f distance;
        distance.setSub(selected, point[0]);
        *closest = distance;
        edge[0] = selected;
        result = 1;
    }
    return result;
}
}   // namespace f4m_141515fa0

// @f4 0x141516480
// hkcdGskBase::RayCastShapeInterface<hkcdGsk_Vector4Shape>::`scalar deleting destructor'
namespace f4m_141516490 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGskBase_RayCastShapeInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141516490

// @f4 0x141516500
// hkcdGsk_Vector4ShapeInterface::`scalar deleting destructor'
namespace f4m_141516510 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGsk_Vector4ShapeInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141516510

// @f4 0x1415170d0
// hkcdGsk_Vector4ShapeInterface::_unpackCache   hkcdgsk.cpp:58
namespace f4m_1415170e0 {
// src: Havok (hkVector4f: one SIMD quad)
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkcdVertex: a hkVector4f with the vertex id in w)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (hkPadSpu<T>)
template <class T> class hkPadSpu
{
public:
    void operator=(const T& t) { m_storage = t; }
    operator T() const { return m_storage; }

    T m_storage;
};

namespace hkcdGsk
{
    // src: Havok (hkcdGsk::Cache: the simplex vertex ids, then the packed dimensions)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 00
        unsigned char m_dimAb;          // 04
    };
}

// src: reasoned (the shapes this interface reads are vertex arrays)
struct hkcdGskVertexShape
{
    const hkcdVertex* m_vertices;   // 00
};

namespace hkcdGskBase
{
    // src: PC_PDB_2019 (hkcdGskBase::ShapeInterface)
    struct ShapeInterface
    {
        virtual ~ShapeInterface();
    };
}

// src: PC_PDB_2019 (hkcdGsk_Vector4ShapeInterface)
struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
    void _unpackCache(const void* gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
                      hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

// src: PC_PDB_2019 0x1415170e0
void hkcdGsk_Vector4ShapeInterface::_unpackCache(const void* gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
                                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const
{
    const hkcdGsk::Cache* cache = static_cast<const hkcdGsk::Cache*>(gskCache);
    const hkcdGskVertexShape* a = static_cast<const hkcdGskVertexShape*>(shapeA);
    const hkcdGskVertexShape* b = static_cast<const hkcdGskVertexShape*>(shapeB);

    const unsigned int dims = cache->m_dimAb;
    dimA = dims >> 6;
    dimB = dims & 3;
    {
        int n = dimA;
        hkcdVertex* dst = verticesOfAinA;
        const unsigned char* ids = cache->m_vertexIds;
        do
        {
            int id = *ids++;
            *dst++ = a->m_vertices[id];
        } while (--n);
    }
    {
        const unsigned char* ids = cache->m_vertexIds + (dims >> 6);
        hkcdVertex* dst = verticesOfBinB;
        int n = dimB;
        do
        {
            int id = *ids++;
            *dst++ = b->m_vertices[id];
        } while (--n);
    }
}
}   // namespace f4m_1415170e0

// @f4 0x1415172c0
// hkVector4UtilImpl<float>::cross_3vs1   hkvector4util.inl:1477
namespace f4m_1415172d0 {
// src: PC_PDB_2019 0x1415172d0

static auto s_fn = &hkVector4UtilImpl<float>::cross_3vs1;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1415172d0

// @f4 0x1415178a0
// hkcdGskBase::findClosestTriangleBackup   hkcdgskimpl.inl:31
namespace f4m_1415178b0 {
extern const unsigned char hkVector4Comparison_maskToFirstIndex_f[];

class hkcdGskBase
{
protected:
    static int findClosestTriangleBackup(const hkVector4f& point, const hkVector4f* vertices,
                                         const hkVector4f& edgeTests, const hkSimdFloat32& tolerance);
};

// src: PC_PDB_2019 0x1415178b0
int hkcdGskBase::findClosestTriangleBackup(const hkVector4f& point, const hkVector4f* vertices,
                                          const hkVector4f& edgeTests, const hkSimdFloat32&)
{
    const hkLong vertexStride = sizeof(hkVector4f);
    int mask = edgeTests.greaterEqualZero().getMask();
    unsigned secondBit = 2;
    hkLong thirdOffset = 2 * vertexStride;
    unsigned firstBit = 1;
    unsigned thirdBit = 4;
    hkLong secondOffset = vertexStride;
    hkLong firstOffset = 0;

    for (int pass = 0; pass != 3; ++pass)
    {
        if ((mask & firstBit) && (mask & secondBit))
        {
            const hkVector4f& origin = *hkAddByteOffsetConst(vertices, thirdOffset);
            hkVector4f firstEdge;
            firstEdge.setSub(*hkAddByteOffsetConst(vertices, firstOffset), origin);
            hkVector4f secondEdge;
            secondEdge.setSub(*hkAddByteOffsetConst(vertices, secondOffset), origin);
            hkVector4f toPoint;
            toPoint.setSub(point, origin);
            hkVector4f toOpposite;
            toOpposite.setSub(vertices[3], origin);

            // Compare the projected directions without dividing by either projection.
            const hkSimdFloat32 firstPoint = toPoint.dot<3>(firstEdge);
            const hkSimdFloat32 secondPoint = toPoint.dot<3>(secondEdge);
            const hkSimdFloat32 firstOpposite = toOpposite.dot<3>(firstEdge);
            const hkSimdFloat32 secondOpposite = toOpposite.dot<3>(secondEdge);
            hkSimdFloat32 firstProduct;
            firstProduct.setMul(firstPoint, secondOpposite);
            hkSimdFloat32 secondProduct;
            secondProduct.setMul(firstOpposite, secondPoint);
            if (firstProduct.isLess(secondProduct))
                mask &= ~secondBit;
            else
                mask &= ~firstBit;
        }

        secondBit = thirdBit;
        thirdBit = firstBit;
        firstBit = _rotl(firstBit, 1);
        secondOffset = thirdOffset;
        thirdOffset = firstOffset;
        firstOffset += vertexStride;
    }

    if (mask & 7)
        return hkVector4Comparison_maskToFirstIndex_f[mask];
    return -1;
}
}   // namespace f4m_1415178b0

// @f4 0x14151a8e0
// hkcdGsk_Vector4Shape::getSupportingVertex   hkcdgsk.cpp:25
namespace f4m_14151a8f0 {
static inline void Help_1(__m128& v1019, __m128& v1018, __m128& v1020, __m128& v1021)
{
    v1019 = (__m128)(v1018);
    v1020 = (__m128)(v1018);
    v1021 = _mm_shuffle_ps(v1019, v1018, (int)85);
}

__forceinline void Help_2(__int64& v1005, __int64& v1003, __int64& v1015, __int64& v1002, __int64& v1016, __m128& v1017, __m128& v1001, __m128& v1018, __m128& v1019, __m128& v1020, __m128& v1021, __m128& v1022, __m128& v1023, __m128& v1024, __m128& v1025, float& t5001, float& t5002, __m128& v1014, unsigned int& v1006)
{
    if (v1005 < v1003) {
        v1015 = (__int64)(v1002 + (__int64)16);
        v1016 = (__int64)(v1003 - (__int64)1);
        do {
            v1017 = (__m128)(v1001);
            v1018 = _mm_mul_ps(v1017, *(__m128*)((char*)(v1015)));
            Help_1(v1019, v1018, v1020, v1021);
            v1022 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1021, v1022);
            v1025 = _mm_add_ps(v1024, v1023);
            t5001 = _mm_cvtss_f32(v1025);
            t5002 = _mm_cvtss_f32(v1014);
            if (_mm_ucomigt_ss(v1025, v1014)) {
                v1006 = (unsigned int)((unsigned int)(v1005));
                v1014 = (__m128)(v1025);
            }
            v1005 = (unsigned int)((unsigned int)(v1005) + (int)1);
            v1015 = (__int64)(v1015 + (__int64)16);
            v1016 = (__int64)(v1016 - (__int64)1);
        } while (v1016 != (__int64)0);
    }
}

__int64 hkcdGsk_Vector4Shape_getSupportingVertex(__int64 a0, __int64 a1, __int64 a2)
{
    __m128 v1001;
    __int64 v1002;
    __int64 v1003;
    __m128 v1004;
    __int64 v1005;
    unsigned int v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __int64 v1015;
    __int64 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    float t5002;
    __int64 v1026;
    __int64 v1027;
    __m128 v1025;
    {
      float t5001;
      __m128 v1028;
      v1004 = (__m128)(*(__m128*)((char*)((__int64)(a1))));
      v1001 = (__m128)(v1004);
      v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
      v1003 = (__int64)(*(int*)((char*)((__int64)(a0)) + 8));
      v1005 = (unsigned int)((int)1);
      v1006 = (unsigned int)((unsigned int)0);
      v1007 = _mm_mul_ps(v1004, *(__m128*)((char*)(v1002)));
      v1008 = (__m128)(v1007);
      v1009 = (__m128)(v1007);
      __m128 v1010;
      v1010 = _mm_shuffle_ps(v1008, v1007, (int)85);
      __m128 v1011 = _mm_shuffle_ps(v1009, v1007, (int)0);
      v1012 = _mm_shuffle_ps(v1007, v1007, (int)170);
      v1013 = _mm_add_ps(v1010, v1011);
      v1014 = _mm_add_ps(v1013, v1012);
      Help_2(v1005, v1003, v1015, v1002, v1016, v1017, v1001, v1018, v1019, v1020, v1021, v1022, v1023, v1024, v1025, t5001, t5002, v1014, v1006);
      v1026 = (__int64)((int)(v1006));
      v1027 = (__int64)(v1026 + v1026);
      v1028 = (__m128)(*(__m128*)((char*)(v1002) + (v1027)*8));
      *(__m128*)((char*)((__int64)(a2))) = (__m128)(v1028);
    }
    return (__int64)(v1027);
}
}   // namespace f4m_14151a8f0

// @f4 0x14151a970
// hkcdGskBase::RayCastShapeInterface<hkcdGsk_Vector4Shape>::getSupportingVertices   hkcdgskimpl.inl:1130
namespace f4m_14151a980 {
// src: PC_PDB_2019 0x14151a980

class hkVector4f
{
public:
	__m128 m_quad;

	void setZero() { m_quad = _mm_setzero_ps(); }
};

class hkcdVertex : public hkVector4f
{
};

class hkTransformf
{
public:
	hkVector4f m_rotation[3];
	hkVector4f m_translation;
};

class hkcdGsk_Vector4Shape
{
public:
	void getSupportingVertex(const hkVector4f& direction, hkcdVertex& vertexOut) const;
};

class RayCastTarget
{
public:
	void hkcdGskBase_RayCastShapeInterface_getSupportingVertices(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
	                   const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
	                   hkVector4f* vertexBinAout) const;
};

void RayCastTarget::hkcdGskBase_RayCastShapeInterface_getSupportingVertices(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
                                  const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
                                  hkVector4f* vertexBinAout) const
{
	vertexBinBOut->setZero();
	vertexBinAout->setZero();
	static_cast<const hkcdGsk_Vector4Shape*>(shapeA)->getSupportingVertex(directionA, *vertexAinAOut);
}
}   // namespace f4m_14151a980

// @f4 0x14151b520
// hkcdClosestPointSegmentSegment   hkcdclosestpointsegmentsegment.inl:61
namespace f4m_14151b530 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

__forceinline void hkcdClosestPointSegmentSegment(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB,
                   hkSimdReal& tOut, hkSimdReal& uOut)
{
	hkVector4 d12; d12.setSub(B,A);
	hkSimdReal R = dA.dot<3>(dB);
	hkSimdReal S1 = dA.dot<3>(d12);
	hkSimdReal S2 = dB.dot<3>(d12);
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();
	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax(denom, eps);

	hkSimdReal invDenom; invDenom.setReciprocal(denom);
	hkSimdReal invD2; invD2.setReciprocal(D2);
	hkSimdReal invD1; invD1.setReciprocal(D1);

	hkSimdReal t;
	{
		t = (S1 * D2 - S2 * R);
		t.setClamped(t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom);
		t.mul( invDenom );
	}

	t.setSelect(denom.lessEqual(eps), hkSimdReal::getConstant<HK_QUADREAL_1>(), t);

	hkSimdReal u;
	{
		u = t * (invD2*R) - (invD2*S2);
		u.setClampedZeroOne(u);
	}

	{
		t = u * (invD1*R) + (invD1*S1);
		t.setClampedZeroOne(t);
	}

	uOut = u;
	tOut = t;
}

// The closest points of two segments, their difference and its squared length; the mask is set where t == 1, u == 0.
// src: PC_PDB_2019 0x14151b530
hkVector4Comparison hkcdClosestPointSegmentSegment(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB,
		hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut)
{
	hkSimdReal t,u;
	hkcdClosestPointSegmentSegment(A,dA,B,dB, t,u);

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB; closestPointB.setAddMul( B, dB, u );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );
	hkVector4 ttuu; ttuu.set(t,t,u,u);
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();
	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();
	return ttuu.equal(c1010);
}
}   // namespace f4m_14151b530

// @f4 0x14151b9d0
// hkcdIntersectPointTriangle   hkcdintersectpointtriangle.inl:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14151b9e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14151b9e0
unsigned int hkcdIntersectPointTriangle(
    const hkVector4f& vP,
    const hkVector4f& vA,
    const hkVector4f& vB,
    const hkVector4f& vC,
    const hkVector4f& vN,
    const hkSimdFloat32& tolerance,
    hkVector4f* __restrict baryOut)
{
    hkVector4f vPA; vPA.setSub(vA, vP);
    hkVector4f vPB; vPB.setSub(vB, vP);
    hkVector4f vPC; vPC.setSub(vC, vP);

    hkVector4f nPAB, nPBC, nPCA;
    hkVector4fUtil::cross_3vs1(vPC, vPA, vPB, vN, nPBC, nPCA, nPAB);

    hkVector4f vDots;
    hkVector4fUtil::dot3_3vs3(nPBC, vPB, nPCA, vPC, nPAB, vPA, vDots);

    if (baryOut)
    {
        hkSimdFloat32 baryInvSum;
        baryInvSum.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(vDots.horizontalAdd<3>());
        baryOut->setMul(vDots, baryInvSum);
    }

    hkVector4f tolVec;
    tolVec.setAll(tolerance);
    return vDots.greater(tolVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}
}   // namespace f4m_14151b9e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14151bae0
// hkcdIntersectPointTriangle   hkcdintersectpointtriangle.inl:54
namespace f4m_14151baf0 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

__forceinline unsigned int hkcdIntersectPointTriangle(const hkVector4f& point, const hkVector4f& vertexA,
                                                      const hkVector4f& vertexB, const hkVector4f& vertexC,
                                                      const hkVector4f& normal, const hkSimdFloat32& tolerance,
                                                      hkVector4f* __restrict barycentric)
{
    hkVector4f c;
    c.setSub(vertexC, point);
    const hkVector4f planeNormal = normal;
    hkVector4f a, b;
    a.setSub(vertexA, point);
    b.setSub(vertexB, point);

    hkVector4f crossC, crossA, crossB;
    hkVector4f cYzx, cZxy, aYzx, aZxy, bYzx, bZxy, normalYzx, normalZxy;
    cZxy.setPermutation<hkVectorPermutation::ZXYW>(c);
    cYzx.setPermutation<hkVectorPermutation::YZXW>(c);
    aYzx.setPermutation<hkVectorPermutation::YZXW>(a);

    normalZxy.setPermutation<hkVectorPermutation::ZXYW>(planeNormal);
    normalYzx.setPermutation<hkVectorPermutation::YZXW>(planeNormal);
    crossC.setMul(cYzx, normalZxy);
    crossA.setMul(aYzx, normalZxy);
    crossC.subMul(cZxy, normalYzx);
    aZxy.setPermutation<hkVectorPermutation::ZXYW>(a);
    crossA.subMul(aZxy, normalYzx);
    bZxy.setPermutation<hkVectorPermutation::ZXYW>(b);
    bYzx.setPermutation<hkVectorPermutation::YZXW>(b);
    crossB.setMul(bYzx, normalZxy);
    crossB.subMul(bZxy, normalYzx);

    hkVector4f weights;
    hkVector4fUtil::dot3_3vs3(crossC, b, crossA, c, crossB, a, weights);
    if (barycentric) {
        hkSimdFloat32 inverseSum;
        inverseSum.setReciprocal<HK_ACC_MID, HK_DIV_IGNORE>(weights.horizontalAdd<3>());
        barycentric->setMul(inverseSum, weights);
    }

    hkVector4f threshold;
    threshold.setAll(tolerance);
    return threshold.less(weights).allAreSet(hkVector4ComparisonMask::MASK_XYZ);
}

// src: PC_PDB_2019 0x14151baf0
unsigned int hkcdIntersectPointTriangle(const hkVector4f& point, const hkVector4f& vertexA,
                                        const hkVector4f& vertexB, const hkVector4f& vertexC,
                                        const hkSimdFloat32& tolerance, hkVector4f* __restrict barycentric)
{
    hkVector4f ab, ac, normal;
    ab.setSub(vertexB, vertexA);
    ac.setSub(vertexC, vertexA);
    normal.setCross(ab, ac);
    return hkcdIntersectPointTriangle(point, vertexA, vertexB, vertexC, normal, tolerance, barycentric);
}
}   // namespace f4m_14151baf0

// @f4 0x14151c860
// hkcdGsk::Cache::pack   hkcdgskdata.inl:33
namespace f4m_14151c870 {
void hkcdGsk_Cache_pack(uint8_t *argument1,int argument2,uint8_t argument3,uint8_t argument4,int64_t argument5, int64_t argument6)
{
  argument1[argument2 - 2U & 3] = *(uint8_t *)(argument6 + 0x2c);
  *argument1 = *(uint8_t *)(argument5 + 0xc);
  argument1[1] = *(uint8_t *)(argument5 + 0x1c);
  argument1[2] = *(uint8_t *)(argument5 + 0x2c);
  argument1[argument2] = *(uint8_t *)(argument6 + 0xc);
  argument1[(int64_t)argument2 + 1] = *(uint8_t *)(argument6 + 0x1c);
  argument1[4] = ((((char)argument2 << 4) | argument4) << 2) | argument3;
  return;
}
}   // namespace f4m_14151c870
