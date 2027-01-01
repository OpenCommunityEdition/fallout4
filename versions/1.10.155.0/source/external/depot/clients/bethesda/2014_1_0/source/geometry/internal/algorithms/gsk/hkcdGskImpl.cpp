#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1417fe1f0
// hkcdConvexPenetrationUtil::_getPointForSimplex   hkcdconvexpenetrationutil.h:265
namespace f4m_1417fe200 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 unknown000;
};

struct hkcdConvexPenetrationUtil;

struct Solver
{
    virtual void unknown000();
    virtual void unknown008(uint64_t second, const hkVector4f& point,
                            uint64_t fourth, hkcdConvexPenetrationUtil* fifth,
                            hkVector4f* sixth, hkVector4f* seventh,
                            hkVector4f* eighth);
};

struct hkcdConvexPenetrationUtil
{
    uint8_t unknown000[0x50];
    Solver* unknown050;
    uint8_t unknown058[0x18];
    uint64_t unknown070;
    uint64_t unknown078;
};

namespace hkcdWingedEdge
{
    struct Vertex
    {
        hkVector4f unknown000;
        hkVector4f unknown010;
        hkVector4f unknown020;
    };
}

void hkcdConvexPenetrationUtil_getPointForSimplex(hkcdConvexPenetrationUtil* object, const hkVector4f& point,
                   hkcdWingedEdge::Vertex* vertex)
{
    hkVector4f firstPoint;
    hkVector4f secondPoint;
    object->unknown050->unknown008(object->unknown070, point, object->unknown078,
                                   object, &vertex->unknown010, &secondPoint,
                                   &firstPoint);
    vertex->unknown000.unknown000 = _mm_sub_ps(vertex->unknown010.unknown000,
                                               firstPoint.unknown000);
    vertex->unknown020.unknown000 = _mm_shuffle_ps(
        firstPoint.unknown000,
        _mm_unpackhi_ps(firstPoint.unknown000, secondPoint.unknown000),
        0xc4);
}
}   // namespace f4m_1417fe200

// @f4 0x1417fe260
// hkcdWingedEdge::allocateTriangles   hkcdwingededge.inl:201
namespace f4m_1417fe270 {
class hkcdWingedEdge
{
public:
    struct Triangle
    {
        float m_normal[4];
        uint8_t m_edge[96];
        float m_distanceToOrigin;
        int m_state;
        int m_pad0;
        int m_pad1;
    };

protected:
    void allocateTriangles(int numRequired, Triangle** newTrianglesBuffer);

    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    uint32_t m_pad14;
    uint64_t m_pad18;
    uint8_t m_vertex[3520];
    Triangle* m_freeTriangle[100];
    Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1417fe270
void hkcdWingedEdge::allocateTriangles(int numRequired, Triangle** newTrianglesBuffer)
{
    int numTriangles = 0;
    for (int i = m_numFreeTriangle - 1; numRequired != 0 && i >= 0; --i)
    {
        newTrianglesBuffer[numTriangles++] = m_freeTriangle[i];
        m_numFreeTriangle = m_numFreeTriangle - 1;
        --numRequired;
    }

    for (int t = 0; t < numRequired; ++t)
    {
        int idx = m_numTriangles;
        m_numTriangles = idx + 1;
        newTrianglesBuffer[numTriangles++] = &m_triangles[idx];
    }
}
}   // namespace f4m_1417fe270

// @f4 0x1417fecf0
// hkcdTriangleUtil::calcBarycentricCoordinatesNonDegenerate   hkcdtriangleutil.inl:119
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417fed00 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

namespace hkcdTriangleUtil
{
    void calcBarycentricCoordinatesNonDegenerate(hkVector4fParameter vP,
        hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
        hkVector4f& result);
}

// src: PC_PDB_2019 0x1417fed00
void hkcdTriangleUtil::calcBarycentricCoordinatesNonDegenerate(hkVector4fParameter vP,
    hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
    hkVector4f& result)
{
    hkVector4f vN;
    {
        hkVector4f vBA, vCA;
        vBA.m_quad = _mm_sub_ps(vB.m_quad, vA.m_quad);
        vCA.m_quad = _mm_sub_ps(vC.m_quad, vA.m_quad);
        vN.setCross(vBA, vCA);
    }

    hkVector4f vPA, vPB, vPC;
    vPA.setSub(vA, vP);
    vPB.setSub(vB, vP);
    vPC.setSub(vC, vP);

    hkVector4f nPC, nPA, nPB;
    hkVector4UtilImpl<hkFloat32>::cross_3vs1(vPC, vPA, vPB, vN, nPC, nPA, nPB);

    hkVector4f bary;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(nPC, vPB, nPA, vPC, nPB, vPA, bary);

    hkVector4f barySum;
    {
        const __m128 s0 = _mm_shuffle_ps(bary.m_quad, bary.m_quad, 0x00);
        const __m128 s2 = _mm_shuffle_ps(bary.m_quad, bary.m_quad, 0xaa);
        const __m128 s1 = _mm_shuffle_ps(bary.m_quad, bary.m_quad, 0x55);
        barySum.m_quad = _mm_add_ps(_mm_add_ps(s1, s0), s2);
    }

    hkVector4f baryInvSum;
    baryInvSum.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(barySum);
    result.setMul(bary, baryInvSum);
}
}   // namespace f4m_1417fed00
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418004e0
// hkcdWingedEdge::Triangle::calculateTriangleDataWithCheck   hkcdwingededge.inl:232
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418004f0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkcdWingedEdge
{
public:
    struct Triangle;
    struct WingedEdgeVertex { hkVector4f m_position; };
    struct Edge
    {
        WingedEdgeVertex* m_start;
        Edge* m_twin;
        Triangle* m_triangle;
        Edge* m_next;
    };
    struct Triangle
    {
        hkResult calculateTriangleDataWithCheck(const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3);
        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
    };
};

// src: PC_PDB_2019 0x1418004f0
hkResult hkcdWingedEdge::Triangle::calculateTriangleDataWithCheck(
    const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3)
{
    hkVector4f a;
    a.setSub(v1, v2);
    hkVector4f b;
    b.setSub(v2, v3);
    hkVector4f normal;
    normal.setCross(a, b);
    if (normal.lengthSquared<3>().isLessEqualZero())
    {
        return HK_FAILURE;
    }
    normal.normalize<3>();
    normal.dot<3>(v1).store<1>(&m_distanceToOrigin);
    m_normal = normal;
    return HK_SUCCESS;
}

}   // namespace f4m_1418004f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418007a0
// hkcdConvexPenetrationUtil::case1To2   hkcdconvexpenetrationutil.h:172
namespace f4m_1418007b0 {
// src: PC_PDB_2019 0x1418007b0

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f& operator=(const hkVector4f& o) {
        m_quad = o.m_quad;
        return *this;
    }
};

namespace hkcdWingedEdge {
struct Vertex {
    hkVector4f pos;
    hkVector4f q10;
    hkVector4f q20;
    hkVector4f q30;
};
}

struct hkSimplexPoint1418007b0 {
    hkVector4f pos;
    hkVector4f out10;
};

class hkcdConvexPenetrationUtil {
public:
    char f00[0x88];
    hkSimplexPoint1418007b0* p88; // 0x88
    hkSimplexPoint1418007b0* p90; // 0x90
    hkSimplexPoint1418007b0* p98; // 0x98
    int m_numVertices;            // 0xa0

    void getPointForSimplex(const hkVector4f& dir, hkcdWingedEdge::Vertex* __restrict out);

protected:
    void case1To2();
};

void hkcdConvexPenetrationUtil::case1To2() {
    const hkVector4f& dir0 = p98->pos;
    hkcdWingedEdge::Vertex v1;
    getPointForSimplex(dir0, &v1);
    __m128 d1 = _mm_sub_ps(v1.pos.m_quad, p98->pos.m_quad);
    __m128 d1sq = _mm_mul_ps(d1, d1);

    hkVector4f neg;
    neg.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)), dir0.m_quad);

    hkcdWingedEdge::Vertex v2;
    getPointForSimplex(neg, &v2);
    __m128 d2 = _mm_sub_ps(v2.pos.m_quad, p98->pos.m_quad);
    __m128 d2sq = _mm_mul_ps(d2, d2);

    __m128 len1 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d1sq, d1sq, 0x55), _mm_shuffle_ps(d1sq, d1sq, 0x00)), _mm_shuffle_ps(d1sq, d1sq, 0xaa));
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d2sq, d2sq, 0x55), _mm_shuffle_ps(d2sq, d2sq, 0x00)), _mm_shuffle_ps(d2sq, d2sq, 0xaa));
    if (!_mm_ucomilt_ss(len1, len2)) {
        p98->out10 = v1.pos;
        p88->out10 = v1.q10;
        p90->out10 = v1.q20;
    } else {
        p98->out10 = v2.pos;
        p88->out10 = v2.q10;
        p90->out10 = v2.q20;
    }
    m_numVertices = 2;
}
}   // namespace f4m_1418007b0

// @f4 0x1418008d0
// hkcdConvexPenetrationUtil::case2To3   hkcdconvexpenetrationutil.h:204
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418008e0 {
// Bind the reciprocal-square-root constants used by this geometry unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkcdWingedEdge
{
public:
    struct Vertex;
};

struct hkcdWingedEdge::Vertex
{
    hkVector4f m_position;
    hkVector4f m_supportA;
    hkVector4f m_supportB;
    hkUint64 m_topologyData;
};

class hkcdConvexPenetrationUtil
{
public:
    hkSimdFloat32 findBestProjection(const hkVector4f& direction, const hkVector4f& origin,
                                     hkcdWingedEdge::Vertex& vertex);

protected:
    void case2To3();

private:
    hkUint8 m_queryState[0x88];
    hkVector4f* m_supportA;
    hkVector4f* m_supportB;
    hkVector4f* m_simplex;
    int m_numVertices;
};

// src: PC_PDB_2019 0x1418008e0
void hkcdConvexPenetrationUtil::case2To3()
{
    hkVector4f edge;
    edge.setSub(m_simplex[0], m_simplex[1]);

    hkVector4f perpendicular;
    hkVector4fUtil::calculatePerpendicularVector(edge, perpendicular);
    hkVector4f cross;
    cross.setCross(edge, perpendicular);
    perpendicular.normalize<3>();
    cross.normalize<3>();

    hkcdWingedEdge::Vertex perpendicularVertex;
    hkcdWingedEdge::Vertex crossVertex;
    const hkSimdFloat32 perpendicularProjection = findBestProjection(perpendicular, m_simplex[0], perpendicularVertex);
    const hkSimdFloat32 crossProjection = findBestProjection(cross, m_simplex[0], crossVertex);

    if (crossProjection.isLess(perpendicularProjection)) {
        m_simplex[2] = perpendicularVertex.m_position;
        m_supportA[2] = perpendicularVertex.m_supportA;
        m_supportB[2] = perpendicularVertex.m_supportB;
    } else {
        m_simplex[2] = crossVertex.m_position;
        m_supportA[2] = crossVertex.m_supportA;
        m_supportB[2] = crossVertex.m_supportB;
    }
    m_numVertices = 3;
}
}   // namespace f4m_1418008e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141800b10
// hkcdConvexPenetrationUtil::case3To4   hkcdconvexpenetrationutil.h:252
namespace f4m_141800b20 {
struct Node_141800b20 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    __m128 unk30;            
};

struct Context_141800b20 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    __m128 unk40;            
    uint64_t unk50;          
    uint64_t unk58;          
    uint64_t unk60;          
    uint64_t unk68;          
    uint64_t unk70;          
    uint64_t unk78;          
    uint64_t unk80;          
    Node_141800b20* unk88;   
    Node_141800b20* unk90;   
    Node_141800b20* unk98;   
    uint32_t count;          
};

void hkcdConvexPenetrationUtil_findBestProjection(Context_141800b20* context, __m128* distance, void* tag, Node_141800b20* node, __m128* results);

int* hkcdConvexPenetrationUtil_case3To4(Context_141800b20* context, int* result, void* tag)
{
    Node_141800b20* node = context->unk98;
    __m128 distance;
    __m128 results[4];

    hkcdConvexPenetrationUtil_findBestProjection(context, &distance, tag, node, results);

    if (_mm_ucomilt_ss(distance, _mm_shuffle_ps(context->unk40, context->unk40, 0)))
    {
        *result = 1;
    }
    else
    {
        Node_141800b20* first = context->unk98;
        *result = 0;
        first->unk30 = results[0];
        context->unk88->unk30 = results[1];
        context->unk90->unk30 = results[2];
        context->count = 4;
    }
    return result;
}
}   // namespace f4m_141800b20

// @f4 0x141801260
// hkcdCvxCvxDistByHeuristicSampling   hkcdcvxcvxdistbyheuristicsampling.h:65
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141801270 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};

class hkcdGskBase {
public:
    class ShapeInterface {
    public:
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(const void* shapeA, const hkVector4f& directionA,
                                           const void* shapeB, const hkTransformf& bToA,
                                           hkcdVertex* supportA, hkcdVertex* supportB,
                                           hkcdVertex* supportBInA) const = 0;
    };
};

namespace hkcdGsk {
struct GetClosestPointOutput {
    hkSimdFloat32 m_distance;
    hkVector4f m_normal;
    hkVector4f m_position;
};
}

// src: PC_PDB_2019 0x141801270
void hkcdCvxCvxDistByHeuristicSampling(const hkcdGskBase::ShapeInterface* shapeInterface,
                                     const void* shapeA, const void* shapeB, const hkTransformf& bToA,
                                     hkcdVertex* closestA, hkcdVertex* closestB,
                                     hkcdGsk::GetClosestPointOutput& output)
{
    hkVector4f direction0 = hkVector4f::getConstant<HK_QUADREAL_1000>();
    hkVector4f direction1 = hkVector4f::getConstant<HK_QUADREAL_0100>();
    hkVector4f direction2 = hkVector4f::getConstant<HK_QUADREAL_0010>();
    hkVector4f direction3 = hkVector4f::getConstant<HK_QUADREAL_MINUS1>();
    direction3.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkVector4f bestDirection = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
    hkcdVertex bestA, bestB;
    bestA.setZero();
    bestB.setZero();

    const __m128 directionSignBits = _mm_castsi128_ps(_mm_shuffle_epi32(
        _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), _MM_SHUFFLE(0, 0, 0, 0)));
    for (int refinement = 0;; ++refinement) {
        for (int sample = 0; sample < 4; ++sample) {
            hkVector4f supportDirection;
            supportDirection.m_quad = _mm_xor_ps(directionSignBits, direction0.m_quad);
            hkcdVertex supportA, supportBInA, supportB;
            shapeInterface->getSupportingVertices(shapeA, supportDirection, shapeB, bToA,
                                                  &supportA, &supportB, &supportBInA);
            hkVector4f separation;
            separation.setSub(supportA, supportBInA);
            const hkSimdFloat32 distance = separation.dot<3>(direction0);
            if (distance > bestDirection.getComponent<3>()) {
                bestB = supportB;
                bestDirection.setXYZ_W(direction0, distance);
                bestA = supportA;
            }
            direction0 = direction1;
            direction1 = direction2;
            direction2 = direction3;
        }
        if (refinement >= 20) {
            break;
        }

        // Use the longer of the two perpendiculars in the XY and XZ planes.
        hkVector4f xyz;
        xyz.setXYZ_0(bestDirection);
        hkVector4f inXZ, inXY;
        inXY.setPermutation<hkVectorPermutation::YXWW>(xyz);
        inXZ.setPermutation<hkVectorPermutation::ZWXW>(xyz);
        const hkSimdFloat32 xyLength = bestDirection.lengthSquared<2>();
        const hkSimdFloat32 xzLength = inXZ.lengthSquared<4>();
        const hkVector4fComparison useXZ = xyLength.less(xzLength);
        const __m128 xSignBit = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
        inXZ.m_quad = _mm_xor_ps(xSignBit, inXZ.m_quad);
        inXY.m_quad = _mm_xor_ps(xSignBit, inXY.m_quad);
        hkVector4f tangent;
        tangent.setSelect(useXZ, inXZ, inXY);
        tangent.normalize<3>();
        hkVector4f bitangent;
        bitangent.setCross(bestDirection, tangent);
        tangent.mul(step);
        bitangent.mul(step);
        direction0.setAdd(tangent, bestDirection);
        direction1.setSub(bestDirection, tangent);
        direction2.setAdd(bitangent, bestDirection);
        direction3.setSub(bestDirection, bitangent);
        const hkSimdFloat32 inverseLength = direction0.lengthInverse<3>();
        step.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        direction0.mul(inverseLength);
        direction1.mul(inverseLength);
        direction2.mul(inverseLength);
        direction3.mul(inverseLength);
    }

    *closestA = bestA;
    *closestB = bestB;
    output.m_normal = bestDirection;
    output.m_position = bestA;
    output.m_distance = bestDirection.getComponent<3>();
}
}   // namespace f4m_141801270
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418016c0
// hkcdWingedEdge::init   hkcdwingededge.inl:145
namespace f4m_1418016d0 {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	struct Triangle;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_vertexA;
		hkcdVertex m_vertexB;
		Triangle* m_triangle;
	};

	void init(const hkcdVertex* AinA, const hkcdVertex* BinA, const hkVector4f* simplex);

protected:
	void addTetrahedron();

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
};

// src: PC_PDB_2019 0x1418016d0
void hkcdWingedEdge::init(const hkcdVertex* AinA, const hkcdVertex* BinA, const hkVector4f* simplex)
{
	m_numVertices = 4;
	Vertex* __restrict v = m_vertex;
	for (int i = 0; i < 4; i++)
	{
		v[i].m_vertexA = AinA[i];
		v[i].m_vertexB = BinA[i];
		v[i].m_position = simplex[i];
		v[i].m_triangle = nullptr;
	}
	addTetrahedron();
	m_numFreeTriangle = 0;
}
}   // namespace f4m_1418016d0

// @f4 0x141801790
// hkcdWingedEdge::initializePolytopeExpansion   hkcdwingededge.inl:253
namespace f4m_1418017a0 {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	enum WingedEdgeStatus
	{
		WINGED_EDGE_OK = 0,
		WINGED_EDGE_FAILED = 2
	};

	struct Triangle;
	struct Edge;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_pointAinA;
		hkcdVertex m_pointBinX;
		Edge* m_referee;
	};

	struct Edge
	{
		Vertex* m_vertex;
		Edge* m_next;
		Edge* m_neighbour;
		Triangle* m_triangle;
	};

	struct Triangle
	{
		enum TriangleState
		{
			TRIANGLE_STATE_NONE = 0
		};

		hkVector4f m_normal;
		Edge m_edge[3];
		float m_distanceToOrigin;
		TriangleState m_state;
		hkUint8 m_pad78[0x80 - 0x78];
	};

protected:
	WingedEdgeStatus initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v);

	__forceinline hkBool32 calculateTriangleDataWithCheck(Triangle* t, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2)
	{
		hkVector4f e0; e0.setSub(p0, p1);
		hkVector4f e1; e1.setSub(p1, p2);
		hkVector4f normal; normal.setCross(e0, e1);
		if (normal.lengthSquared<3>().isGreaterZero())
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			const hkSimdFloat32 d = p0.dot<3>(normal);
			d.store<1>(&t->m_distanceToOrigin);
			t->m_normal = normal;
			return true;
		}
		return false;
	}

	__forceinline void resetTriangleAndVertexStates()
	{
		for (int i = 0; i < m_numTriangles; i++)
		{
			m_triangles[i].m_state = Triangle::TRIANGLE_STATE_NONE;
		}
		for (int i = 0; i < m_numVertices; i++)
		{
			m_vertex[i].m_referee = nullptr;
		}
	}

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
	Triangle* m_freeTriangle[100];
	Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1418017a0
hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
{
	Edge* currentEdge = edgeChain;
	for (int i = 0; i < numTriangles; i++)
	{
		if (!currentEdge)
		{
			return WINGED_EDGE_FAILED;
		}
		Triangle* currentT = newTriangles[i];
		Triangle* nextT = (i + 1 < numTriangles) ? newTriangles[i + 1] : newTriangles[0];

		currentT->m_edge[0].m_triangle = currentT;
		currentT->m_edge[0].m_next = &currentT->m_edge[1];
		currentT->m_edge[1].m_triangle = currentT;
		currentT->m_edge[1].m_next = &currentT->m_edge[2];
		currentT->m_edge[2].m_triangle = currentT;
		currentT->m_edge[2].m_next = &currentT->m_edge[0];

		Vertex* v1 = currentEdge->m_next->m_vertex;
		Vertex* v2 = currentEdge->m_vertex;
		Vertex* v3 = v;
		currentT->m_edge[0].m_vertex = v1;
		currentT->m_edge[1].m_vertex = v2;
		currentT->m_edge[2].m_vertex = v3;

		currentEdge->m_neighbour = &currentT->m_edge[0];
		currentT->m_edge[0].m_neighbour = currentEdge;
		nextT->m_edge[1].m_neighbour = &currentT->m_edge[2];
		currentT->m_edge[2].m_neighbour = &nextT->m_edge[1];

		if (!calculateTriangleDataWithCheck(currentT, v1->m_position, v2->m_position, v3->m_position))
		{
			return WINGED_EDGE_FAILED;
		}

		Edge* nextEdge = currentEdge->m_next->m_vertex->m_referee;
		currentEdge->m_next->m_vertex->m_referee = nullptr;
		currentEdge = nextEdge;
	}

	resetTriangleAndVertexStates();
	return (edgeChain != currentEdge) ? WINGED_EDGE_FAILED : WINGED_EDGE_OK;
}
}   // namespace f4m_1418017a0

// @f4 0x1418019c0
// hkcdWingedEdge::patchInBoundaryToPointOfViewExpansion   hkcdwingededge.inl:327
namespace f4m_1418019d0 {
class hkcdVertex : public hkVector4f
{
};

class hkcdWingedEdge
{
public:
	enum WingedEdgeStatus
	{
		WINGED_EDGE_OK = 0,
		WINGED_EDGE_FAILED = 2
	};

	struct Triangle;
	struct Edge;

	struct Vertex
	{
		hkVector4f m_position;
		hkcdVertex m_pointAinA;
		hkcdVertex m_pointBinX;
		Edge* m_referee;
	};

	struct Edge
	{
		Vertex* m_vertex;
		Edge* m_next;
		Edge* m_neighbour;
		Triangle* m_triangle;
	};

	struct Triangle
	{
		enum TriangleState
		{
			TRIANGLE_STATE_NONE = 0
		};

		hkVector4f m_normal;
		Edge m_edge[3];
		float m_distanceToOrigin;
		TriangleState m_state;
		hkUint8 m_pad78[0x80 - 0x78];
	};

public:
	WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView);

	__forceinline WingedEdgeStatus initializePolytopeExpansion(Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
{
		Edge* currentEdge = edgeChain;
		for (int i = 0; i < numTriangles; i++)
		{
			if (!currentEdge)
			{
				return WINGED_EDGE_FAILED;
			}
			Triangle* currentT = newTriangles[i];
			Triangle* nextT = (i + 1 < numTriangles) ? newTriangles[i + 1] : newTriangles[0];
	
			currentT->m_edge[0].m_triangle = currentT;
			currentT->m_edge[0].m_next = &currentT->m_edge[1];
			currentT->m_edge[1].m_triangle = currentT;
			currentT->m_edge[1].m_next = &currentT->m_edge[2];
			currentT->m_edge[2].m_triangle = currentT;
			currentT->m_edge[2].m_next = &currentT->m_edge[0];
	
			Vertex* v1 = currentEdge->m_next->m_vertex;
			Vertex* v2 = currentEdge->m_vertex;
			Vertex* v3 = v;
			currentT->m_edge[0].m_vertex = v1;
			currentT->m_edge[1].m_vertex = v2;
			currentT->m_edge[2].m_vertex = v3;
	
			currentEdge->m_neighbour = &currentT->m_edge[0];
			currentT->m_edge[0].m_neighbour = currentEdge;
			nextT->m_edge[1].m_neighbour = &currentT->m_edge[2];
			currentT->m_edge[2].m_neighbour = &nextT->m_edge[1];
	
			if (!calculateTriangleDataWithCheck(currentT, v1->m_position, v2->m_position, v3->m_position))
			{
				return WINGED_EDGE_FAILED;
			}
	
			Edge* nextEdge = currentEdge->m_next->m_vertex->m_referee;
			currentEdge->m_next->m_vertex->m_referee = nullptr;
			currentEdge = nextEdge;
		}
	
		resetTriangleAndVertexStates();
		return (edgeChain != currentEdge) ? WINGED_EDGE_FAILED : WINGED_EDGE_OK;
	}

	__forceinline void allocateTriangles(Triangle** triangles, int numTriangles)
	{
		int numAllocated = 0;
		for (int f = m_numFreeTriangle - 1; numTriangles && f >= 0; f--)
		{
			triangles[numAllocated] = m_freeTriangle[f];
			m_numFreeTriangle--;
			numAllocated++;
			numTriangles--;
		}
		for (int j = 0; j < numTriangles; j++)
		{
			const int idx = m_numTriangles++;
			triangles[numAllocated++] = &m_triangles[idx];
		}
	}

	__forceinline hkBool32 calculateTriangleDataWithCheck(Triangle* t, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2)
	{
		hkVector4f e0; e0.setSub(p0, p1);
		hkVector4f e1; e1.setSub(p1, p2);
		hkVector4f normal; normal.setCross(e0, e1);
		if (normal.lengthSquared<3>().isGreaterZero())
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
			const hkSimdFloat32 d = p0.dot<3>(normal);
			d.store<1>(&t->m_distanceToOrigin);
			t->m_normal = normal;
			return true;
		}
		return false;
	}

	__forceinline void resetTriangleAndVertexStates()
	{
		for (int i = 0; i < m_numTriangles; i++)
		{
			m_triangles[i].m_state = Triangle::TRIANGLE_STATE_NONE;
		}
		for (int i = 0; i < m_numVertices; i++)
		{
			m_vertex[i].m_referee = nullptr;
		}
	}

public:
	float m_toleranceBorder;
	float m_previousMinimumDistance;
	int m_numVertices;
	int m_numFreeTriangle;
	int m_numTriangles;
	hkUint8 m_pad14[0x20 - 0x14];
	Vertex m_vertex[55];
	Triangle* m_freeTriangle[100];
	Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1418019d0
hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView)
{
	Triangle* newTriangles[100];
	allocateTriangles(newTriangles, chainLength);
	WingedEdgeStatus status = initializePolytopeExpansion(newTriangles, chainLength, edgeChain, pointOfView);
	return status;
}
}   // namespace f4m_1418019d0

// @f4 0x141801c70
// hkcdCvxCvxDistByHeuristicSamplingSample::performSample   hkcdcvxcvxdistbyheuristicsampling.h:38
namespace f4m_141801c80 {
class Quad_141801c80
{
public:
    void operator=(const Quad_141801c80& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class SupportPoint_141801c80 : public Quad_141801c80
{
};

class Transform_141801c80;

class ShapeInterface_141801c80
{
public:
    virtual void unk00() const = 0;
    virtual void unk08(const void* shapeA, const Quad_141801c80& directionA, const void* shapeB,
                                       const Transform_141801c80& aTb, SupportPoint_141801c80& vertexAinA,
                                       SupportPoint_141801c80& vertexBinB, Quad_141801c80& vertexBinA) const = 0;
};

struct Sample_141801c80
{
    SupportPoint_141801c80 m_vertexAinA;
    SupportPoint_141801c80 m_vertexBinB;
    Quad_141801c80 m_separatingNormalA;
};

// src: PC_PDB_2019 0x141801c80
void hkcdCvxCvxDistByHeuristicSamplingSample_performSample(Sample_141801c80* self, const ShapeInterface_141801c80* shapeInterface, const void* shapeA,
                   const void* shapeB, const Transform_141801c80& aTb, const Quad_141801c80& direction)
{
    Quad_141801c80 negDir;
    negDir.m_quad = _mm_xor_ps(direction.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));
    SupportPoint_141801c80 vertexAinA;
    SupportPoint_141801c80 vertexBinB;
    Quad_141801c80 vertexBinA;
    shapeInterface->unk08(shapeA, negDir, shapeB, aTb, vertexAinA, vertexBinB, vertexBinA);
    __m128 diffInA = _mm_sub_ps(vertexAinA.m_quad, vertexBinA.m_quad);
    __m128 x2 = _mm_mul_ps(diffInA, direction.m_quad);
    __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
    __m128 z = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 dist = _mm_add_ps(z, xySum);
    __m128 w = _mm_shuffle_ps(self->m_separatingNormalA.m_quad, self->m_separatingNormalA.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    if (_mm_ucomigt_ss(dist, w))
    {
        self->m_separatingNormalA.m_quad = _mm_shuffle_ps(direction.m_quad, _mm_unpackhi_ps(direction.m_quad, dist), _MM_SHUFFLE(3, 0, 1, 0));
        self->m_vertexAinA = vertexAinA;
        self->m_vertexBinB = vertexBinB;
    }
}
}   // namespace f4m_141801c80
