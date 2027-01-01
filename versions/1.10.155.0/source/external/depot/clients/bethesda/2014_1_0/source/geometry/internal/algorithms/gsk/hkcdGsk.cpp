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

// @f4 0x14150ec30
// hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPoint<hkcdGsk::Cache>   hkcdgskimpl.inl:1109
namespace f4m_14150ec40 {
// src: PC_PDB_2019 0x14150ec40, 0x141517a30, 0x1415170e0, 0x14151a9b0, 0x14151c870 and 0x14151c8e0 hkcdGskImpl.inl
// src: Havok 2014.1 Geometry/Internal/Types/hkcdVertex.h
// src: Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.inl
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

extern const hkInt8 hkcdGskBase_maskToIndex[];
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_f[];
extern const int DAT_142dcaa40[];	// hkcdGskBase::dimToMaskY
extern const int DAT_142dcaa50[];	// hkcdGskBase::dimToMaskZ
extern unsigned long hkMonitorStream_m_instance;	// hkMonitorStream's thread-local slot
extern const char DAT_142c630d0[];	// "Et"

class hkcdVertex : public hkVector4
{
	public:
		__forceinline const hkcdVertex& operator=( const hkcdVertex& p ) { assign(p); return *this; }
		__forceinline void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGsk
{
	struct Cache
	{
		typedef hkUint8 VertexId;

		__forceinline int getDimA() const { return m_dimAb>>6; }
		__forceinline int getDimB() const { return m_dimAb&0x3; }

		const VertexId* getVertexIdsA() const { return m_vertexIds; }
		const VertexId* getVertexIdsB() const { return &m_vertexIds[getDimA()]; }

		// src: Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
		__forceinline void setDims( int dimA, int dimB, int userData ) { m_dimAb = (hkUint8)((dimA<<6)|dimB|(userData<<2)); }

		// src: PC_PDB_2019 0x14151c870
		// @f4-second-body 0x14151c870
		__forceinline void pack( int dimA, int dimB, int status, const hkcdVertex* __restrict verticesA, const hkcdVertex* __restrict verticesBinA )
		{
			VertexId a0 = VertexId( verticesA[0].getInt16W() );
			VertexId a1 = VertexId( verticesA[1].getInt16W() );
			VertexId a2 = VertexId( verticesA[2].getInt16W() );
			VertexId b0 = VertexId( verticesBinA[0].getInt16W() );
			VertexId b1 = VertexId( verticesBinA[1].getInt16W() );
			VertexId b2 = VertexId( verticesBinA[2].getInt16W() );

			m_vertexIds[3 & ( dimA + 2 )] = b2;
			m_vertexIds[0] = a0;
			m_vertexIds[1] = a1;
			m_vertexIds[2] = a2;
			m_vertexIds[dimA] = b0;
			m_vertexIds[dimA + 1] = b1;
			setDims( dimA, dimB, status );
		}

		VertexId m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	struct GetClosestPointInput
	{
		hkTransform m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdReal m_coreCollisionTolerance;
		hkPadSpu<hkReal> m_terminationGrowthRate;
	};

	struct GetClosestPointOutput
	{
		hkSimdReal m_distance;
		hkVector4 m_normalInA;
		hkVector4 m_pointAinA;
	};

	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING,
		STATUS_PD_OUT_OF_MEMORY,
		STATUS_OK_FLAG,
		STATUS_PD_DISTANCE_TOO_BIG,
		STATUS_PENETRATING,
		STATUS_PD_UNSOLVABLE,
	};
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// @f4-second-body 0x14151b7d0
__forceinline void hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, hkSimdReal& tOut, hkSimdReal& uOut )
{
	hkVector4 d12; d12.setSub( B, A );

	hkSimdReal R = dA.dot<3>( dB );
	hkSimdReal S1 = dA.dot<3>( d12 );
	hkSimdReal S2 = dB.dot<3>( d12 );
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();

	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax( denom, eps );

	hkSimdReal invDenom; invDenom.setReciprocal( denom );
	hkSimdReal invD2; invD2.setReciprocal( D2 );
	hkSimdReal invD1; invD1.setReciprocal( D1 );

	hkSimdReal t;
	{
		// Q14: segment numerator computed as t = S1 * D2 followed by t.subMul(S2, R) (statement split matching the listing's evaluation order).
		t = S1 * D2;
		t.subMul( S2, R );
		t.setClamped( t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom );
		t.mul( invDenom );
	}

	t.setSelect( denom.lessEqual( eps ), hkSimdReal::getConstant<HK_QUADREAL_1>(), t );

	hkSimdReal u;
	{
		u = t * ( invD2 * R ) - ( invD2 * S2 );
		u.setClampedZeroOne( u );
	}

	{
		t = u * ( invD1 * R ) + ( invD1 * S1 );
		t.setClampedZeroOne( t );
	}
	uOut = u;
	tOut = t;
}

// @f4-second-body 0x14151b530
__forceinline hkVector4Comparison hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut )
{
	hkSimdReal t, u;
	hkcdClosestPointSegmentSegment( A, dA, B, dB, t, u );

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB;
	closestPointB.setMul( dB, u );
	closestPointB.add( B );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );

	hkVector4 ttuu; ttuu.set( t, t, u, u );
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();

	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();

	return ttuu.equal( c1010 );
}

class hkcdGskBase
{
	public:
		enum ReduceDimensionResult
		{
			REDUCE_DIMENSION_OK,
			REDUCE_DIMENSION_STOP
		};

		class ShapeInterface
		{
			public:
				virtual ~ShapeInterface();
				virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const = 0;
		};

		enum NextCase
		{
			NEXT_CASE_POINT,
			NEXT_CASE_FAILED,
			NEXT_CASE_EDGE_EDGE,
			NEXT_CASE_DONE
		};

	protected:
		template <int SIGN>
		static __forceinline int process_point_edge( hkVector4* __restrict vertsA, hkVector4* __restrict vertsB, int dimB, hkVector4* __restrict supportOut );

		template <int N>
		__forceinline int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict tri, hkVector4* __restrict normalOut );

		static __forceinline int findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign );
		static __forceinline int findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticObjects );

		__forceinline NextCase _processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut );

		__forceinline ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects );
		hkcdGsk::GetClosestPointStatus handlePenetration( const ShapeInterface* shapeInterface, const void* shapeA, const void* shapeB, const hkTransform& aTb, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output, hkVector4* __restrict supportOut );

	public:
		hkVector4 m_checkTriangleDots;
		hkPadSpu<int> m_lastDimB;
		hkcdVertex m_verticesA[4];
		hkcdVertex m_verticesBinA[4];
		hkVector4 m_support;
		hkVector4 m_closestPointOnEdgeA;
};

// @f4-second-body 0x141515e70
// @f4-second-body 0x141515fa0
template <int SIGN>
__forceinline int hkcdGskBase::process_point_edge( hkVector4* __restrict vertsA, hkVector4* __restrict vertsB, int dimB, hkVector4* __restrict supportOut )
{
	hkVector4 edge; edge.setSub( vertsB[1], vertsB[0] );
	hkVector4 a; a.setSub( vertsB[1], *vertsA );
	hkVector4 b; b.setSub( vertsB[0], *vertsA );

	const hkSimdReal adot = a.dot<3>( edge );
	const hkSimdReal bdot = b.dot<3>( edge );

	if ( ( adot * bdot ).isLessZero() )
	{
		hkVector4 s; s.setMul( b, adot );
		const hkSimdReal edgeLen2 = edge.lengthSquared<3>();
		s.subMul( a, bdot );
		hkVector4 c; c.setCross( edge, s );
		hkSimdReal invEdgeLen2; invEdgeLen2.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>( edgeLen2 );

		if ( SIGN > 0 )
		{
			supportOut->setCross( edge, c );
		}
		else
		{
			supportOut->setCross( c, edge );
		}
		supportOut->mul( invEdgeLen2 );
		return 2;
	}
	else
	{
		hkVector4 newVertexB; newVertexB.setSelect( adot.lessEqualZero(), vertsB[1], vertsB[0] );
		if ( SIGN > 0 )
		{
			supportOut->setSub( *vertsA, newVertexB );
		}
		else
		{
			supportOut->setSub( newVertexB, *vertsA );
		}
		vertsB[0] = newVertexB;
		return 1;
	}
}

// @f4-second-body 0x14150e7d0
// @f4-second-body 0x14150e980
template <int N>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict tri, hkVector4* __restrict normalOut )
{
	hkVector4 e12; e12.setSub( tri[2], tri[1] );
	hkVector4 e20; e20.setSub( tri[0], tri[2] );
	hkVector4 e01; e01.setSub( tri[1], tri[0] );

	hkVector4 normal; normal.setCross( e12, e20 );

	hkVector4 am1; am1.setSub( a, tri[1] );
	hkVector4 am2; am2.setSub( a, tri[2] );
	hkVector4 am0; am0.setSub( a, tri[0] );

	hkVector4 c0; c0.setCross( am1, e12 );
	hkVector4 c1; c1.setCross( am2, e20 );
	hkVector4 c2; c2.setCross( am0, e01 );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( c0, normal, c1, normal, c2, normal, dots );

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	if ( N )
	{
		hkVector4 d; d.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( normal.dot<3>( d ).isLessZero() )
			{
				normal.setNeg<4>( normal );
				hkMath::swapAligned( tri[0], tri[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*normalOut = normal;
	}
	m_checkTriangleDots = dots;
	return mask;
}

// src: PC_PDB_2019 0x1415178b0 hkcdGskImpl.inl
// @f4-second-body 0x1415178b0
// Q14: findClosestTriangleBackup uses the PDB mask type with an explicit enum conversion after clearing a bit, keeps the four dot products in line-record order and uses isLess for the scalar comparison.
__forceinline int hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign )
{
	int i1 = 1;
	int i2 = 2;
	hkVector4ComparisonMask::Mask mask = oldDots.greaterEqualZero().getMask();

	for ( int i0 = 0; i0 < 3; i0++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( i0 ) & mask ) && ( hkVector4Comparison::getMaskForComponent( i1 ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[i0], tetra[i2] );
			hkVector4 edge1; edge1.setSub( tetra[i1], tetra[i2] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[i2] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[i2] );

			const hkSimdReal aDot0 = diffA0.dot<3>( edge0 );
			const hkSimdReal aDot1 = diffA0.dot<3>( edge1 );
			const hkSimdReal tDot0 = diffT3.dot<3>( edge0 );
			hkSimdReal tDot1;
			tDot1 = diffT3.dot<3>( edge1 );

			if ( ( aDot0 * tDot1 ).isLess( tDot0 * aDot1 ) )
			{
				mask = static_cast<hkVector4ComparisonMask::Mask>( mask & ~hkVector4Comparison::getMaskForComponent( i1 ) );
			}
			else
			{
				mask = static_cast<hkVector4ComparisonMask::Mask>( mask & ~hkVector4Comparison::getMaskForComponent( i0 ) );
			}
		}
		i1 = i2;
		i2 = i0;
	}
	if ( mask & 7 )
	{
		return hkVector4Comparison_maskToFirstIndex_f[mask];
	}
	return -1;
}

// src: PC_PDB_2019 0x141517420 hkcdGskImpl.inl
// @f4-second-body 0x141517420
// Q14: findClosestTriangle keeps the local return value bestTri and initialises isZero where it is used; the tetrahedron differences are reused as setCross destinations, and the third normal uses a separate d0.
__forceinline int hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticObjects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticObjects )
	{
		hkVector4 normal; normal.setCross( edge0, edge1 );
		hkVector4 am1; am1.setSub( a0, tetra[1] );
		hkVector4 am2; am2.setSub( a0, tetra[2] );
		hkVector4 am0; am0.setSub( a0, tetra[0] );

		hkVector4 c0; c0.setCross( am1, edge0 );
		hkVector4 c1; c1.setCross( am2, edge1 );
		hkVector4 c2; c2.setCross( am0, edge2 );

		hkVector4 inside;
		hkVector4Util::dot3_3vs3( c0, normal, c1, normal, c2, normal, inside );
		if ( !inside.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 n2; n2.setSub( tetra[3], tetra[0] );
	hkVector4 n0; n0.setSub( tetra[3], tetra[1] );
	hkVector4 n1; n1.setSub( tetra[3], tetra[2] );

	n0.setCross( edge0, n0 );
	n1.setCross( edge1, n1 );
	n2.setCross( edge2, n2 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( n0, relA, n1, relA, n2, relA, dots );
	hkVector4 normalLengths2;
	hkVector4Util::dot3_3vs3( n0, n0, n1, n1, n2, n2, normalLengths2 );

	hkVector4Comparison isZero;
	isZero = normalLengths2.equalZero();
	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );
	hkVector4 dotsSquared; dotsSquared.setAbs( dots );
	dotsSquared.mul( dots );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	const hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	// Q14: the squared epsilon is written 0.001f * 0.001f, which rounds to the listing's constant; the literal 1e-6f differs in the low bit.
	hkSimdReal eps; eps.setFromFloat( 0.001f * 0.001f );
	if ( bestDot.isLess( eps ) )
	{
		return -1;
	}

	hkSimdReal scale; scale.setFromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}
	const int bestTri = findClosestTriangleBackup( a0, tetra, dots, sign );
	return bestTri;
}

// src: Havok 2014.1 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
namespace hkcdTriangleUtil
{
	inline void calcNonUnitNormal( hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal )
	{
		hkVector4 vAB; vAB.setSub( vB, vA );
		hkVector4 vAC; vAC.setSub( vC, vA );
		normal.setCross( vAB, vAC );
	}
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// @f4-second-body 0x14151b9e0
__forceinline hkBool32 hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4Parameter vN, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vDots;
	{
		hkVector4 vPA; vPA.setSub( vA, vP );
		hkVector4 vPB; vPB.setSub( vB, vP );
		hkVector4 vPC; vPC.setSub( vC, vP );

		hkVector4 nPAB, nPBC, nPCA;
		hkVector4Util::cross_3vs1( vPB, vPC, vPA, vN, nPAB, nPBC, nPCA );
		hkVector4Util::dot3_3vs3( vPB, nPBC, vPC, nPCA, vPA, nPAB, vDots );
	}

	if ( baryOut )
	{
		hkSimdReal baryInvSum;
		baryInvSum.setReciprocal( vDots.horizontalAdd<3>() );
		baryOut->setMul( vDots, baryInvSum );
	}

	hkVector4 tolerance4; tolerance4.setAll( tolerance );
	return vDots.greater( tolerance4 ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// @f4-second-body 0x14151baf0
__forceinline hkBool32 hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vN;
	hkcdTriangleUtil::calcNonUnitNormal( vA, vB, vC, vN );

	return hkcdIntersectPointTriangle( vP, vA, vB, vC, vN, tolerance, baryOut );
}

// src: PC_PDB_2019 0x1415165b0, hkcdGskImpl.inl:383-518
// @f4-second-body 0x1415165b0
// Q14: _processEdgeTriangle passes &vertexB[0] to both boundary tests, uses separate closest-point and delta outputs and separate interpolation fractions, keeps the mask branch order with early returns, uses *vertexA for the point and indexed access for the edge, and copies the retained second vertex through newVertexB1 before committing the endpoints.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	hkSimdReal a;
	if ( comingFromEdgeEdge )
	{
		hkVector4 edge0; edge0.setSub( vertexB[1], vertexB[2] );
		hkVector4 edge1; edge1.setSub( vertexB[0], vertexB[2] );
		hkVector4 normal; normal.setCross( edge0, edge1 );
		hkVector4 diff0; diff0.setSub( *vertexA, vertexB[0] );
		hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );
		const hkSimdReal dot0 = normal.dot<3>( diff0 );
		const hkSimdReal dot1 = normal.dot<3>( diff1 );
		const hkSimdReal dot0Sqrd = dot0 * dot0;
		const hkSimdReal dot1Sqrd = dot1 * dot1;
		if ( ( dot0 * dot1 ).isLessZero() )
		{
			{
				a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( *vertexA, vertexA[1], a );
				hkSimdReal tolerance; tolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], tolerance, 0 ) )
				{
					return NEXT_CASE_FAILED;
				}
			}
		_edge_edge_case:
			hkVector4 edgeA; edgeA.setSub( vertexA[1], vertexA[0] );

			hkVector4 closestA, delta;
			hkSimdReal distSqr0;
			hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge0, closestA, delta, distSqr0 );
			hkSimdReal distSqr1;
			hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge1, closestA, delta, distSqr1 );

			hkVector4Comparison edge1Closer = distSqr0.greater( distSqr1 );
			hkVector4 newVertexB0; newVertexB0.setSelect( edge1Closer, vertexB[0], vertexB[1] );
			hkVector4 newVertexB1;
			newVertexB1 = vertexB[2];
			vertexB[0] = newVertexB0;
			vertexB[1] = newVertexB1;
			return NEXT_CASE_EDGE_EDGE;
		}
		else
		{
			hkVector4 closerVertexA; closerVertexA.setSelect( dot0Sqrd.less( dot1Sqrd ), *vertexA, vertexA[1] );
			int mask = _checkTriangleBoundaries<1>( closerVertexA, &vertexB[0], supportOut );
			if ( mask == hkVector4ComparisonMask::MASK_XYZ )
			{
				*vertexA = closerVertexA;
				return NEXT_CASE_POINT;
			}
			goto _edge_edge_case;
		}
	}

	const hkVector4 oldDots = m_checkTriangleDots;
	hkVector4 diff0; diff0.setSub( *vertexA, vertexB[0] );
	hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );
	const hkSimdReal dot0 = supportOut->dot<3>( diff0 );
	const hkSimdReal dot1 = supportOut->dot<3>( diff1 );
	if ( ( dot0 * dot1 ).isLessZero() )
	{
		a = dot0 / ( dot0 - dot1 );
		hkVector4 pointOnSurface; pointOnSurface.setInterpolate( *vertexA, vertexA[1], a );
		hkSimdReal tolerance; tolerance.setZero();
		if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], tolerance, 0 ) )
		{
			return NEXT_CASE_FAILED;
		}
	}

	int mask = _checkTriangleBoundaries<0>( vertexA[1], &vertexB[0], supportOut );
	if ( mask == hkVector4ComparisonMask::MASK_XYZ )
	{
		*vertexA = vertexA[1];
		return NEXT_CASE_POINT;
	}

	if ( mask == 6 )
	{
		goto _remove_b0;
	}
	if ( mask == 5 )
	{
		goto _remove_b1;
	}
	if ( mask == 3 )
	{
		goto _done_ee;
	}
	// Compare the two candidate edges as the point moves across the triangle.
	if ( mask == 1 )
	{
		const hkSimdReal o1 = oldDots.getComponent<1>();
		const hkSimdReal o2 = oldDots.getComponent<2>();
		const hkSimdReal n1 = m_checkTriangleDots.getComponent<1>() - o1;
		const hkSimdReal n2 = m_checkTriangleDots.getComponent<2>() - o2;
		if ( n1 * o2 > n2 * o1 )
		{
			goto _done_ee;
		}
		goto _remove_b1;
	}
	else if ( mask == 2 )
	{
		const hkSimdReal o2 = oldDots.getComponent<2>();
		const hkSimdReal o0 = oldDots.getComponent<0>();
		const hkSimdReal n2 = m_checkTriangleDots.getComponent<2>() - o2;
		const hkSimdReal n0 = m_checkTriangleDots.getComponent<0>() - o0;
		if ( n2 * o0 > n0 * o2 )
		{
			goto _remove_b0;
		}
		goto _done_ee;
	}
	else if ( mask == 4 )
	{
		const hkSimdReal o0 = oldDots.getComponent<0>();
		const hkSimdReal o1 = oldDots.getComponent<1>();
		const hkSimdReal n0 = m_checkTriangleDots.getComponent<0>() - o0;
		const hkSimdReal n1 = m_checkTriangleDots.getComponent<1>() - o1;
		if ( n0 * o1 > n1 * o0 )
		{
			goto _remove_b1;
		}
		goto _remove_b0;
	}
_remove_b0:
	vertexB[0] = vertexB[2];
	return NEXT_CASE_EDGE_EDGE;
_remove_b1:
	vertexB[1] = vertexB[2];
_done_ee:
	return NEXT_CASE_EDGE_EDGE;
}

// @f4-second-body 0x14151c8e0
// Q14: reduceDimension keeps the PDB case order and shared case labels, indexes the dropped vertex by the already reduced dimension of 2, uses the explicit XYZW mask, and splits the declaration and initialisation of comp.
__forceinline hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects )
{
	while ( 1 )
	{
		hkSimdReal factor;
		hkVector4 vertexA;
		hkVector4* vertsA;
		hkVector4* vertsB;

		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
			_case_point_point:
				supportOut.setSub( m_verticesA[0], m_verticesBinA[0] );
				goto _end;
			case ( 1 << 3 ) | 2:
			_case_point_edge:
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &supportOut );
				goto _end;
			case ( 2 << 3 ) | 1:
			_case_edge_point:
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &supportOut );
				goto _end;
			case ( 1 << 3 ) | 3:
			_case_point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], m_verticesBinA, &supportOut );
				if ( mask != hkVector4ComparisonMask::MASK_XYZ )
				{
					int CI = hkcdGskBase_maskToIndex[mask];
					dimB = 2;
					if ( CI < 0 )
					{
						CI += 8;
						if ( CI >= 3 )
						{
							dimA = 1;
							dimB = 1;
							goto _case_point_point;
						}
						m_verticesBinA[CI] = m_verticesBinA[2];
					}
					else
					{
						int LI = hkcdGskBase_vertexToEdgeLut[CI];
						int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];
						hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[CI] );
						hkVector4 ledge; ledge.setSub( m_verticesBinA[LI], m_verticesBinA[CI] );
						hkVector4 uedge; uedge.setSub( m_verticesBinA[UI], m_verticesBinA[CI] );
						if ( diff.dot<3>( ledge ).isLessZero() )
						{
							m_verticesBinA[LI] = m_verticesBinA[dimB];
							if ( diff.dot<3>( uedge ).isLessZero() )
							{
								if ( UI == dimB )
								{
									UI = LI;
								}
								dimB = 1;
								m_verticesBinA[UI] = m_verticesBinA[1];
								goto _case_point_point;
							}
						}
						else
						{
							m_verticesBinA[UI] = m_verticesBinA[dimB];
						}
					}
					goto _case_point_edge;
				}
				goto _end;
			}
			case ( 3 << 3 ) | 1:
			_case_triangle_point:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], m_verticesA, &supportOut );
				if ( mask != hkVector4ComparisonMask::MASK_XYZ )
				{
					int CI = hkcdGskBase_maskToIndex[mask];
					dimA = 2;
					if ( CI < 0 )
					{
						CI += 8;
						if ( CI >= 3 )
						{
							dimA = 1;
							dimB = 1;
							goto _case_point_point;
						}
						m_verticesA[CI] = m_verticesA[2];
					}
					else
					{
						int LI = hkcdGskBase_vertexToEdgeLut[CI];
						int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];
						hkVector4 diff; diff.setSub( m_verticesBinA[0], m_verticesA[CI] );
						hkVector4 ledge; ledge.setSub( m_verticesA[LI], m_verticesA[CI] );
						hkVector4 uedge; uedge.setSub( m_verticesA[UI], m_verticesA[CI] );
						if ( diff.dot<3>( ledge ).isLessZero() )
						{
							m_verticesA[LI] = m_verticesA[dimA];
							if ( diff.dot<3>( uedge ).isLessZero() )
							{
								if ( UI == dimA )
								{
									UI = LI;
								}
								dimA = 1;
								m_verticesA[UI] = m_verticesA[1];
								goto _case_point_point;
							}
						}
						else
						{
							m_verticesA[UI] = m_verticesA[dimA];
						}
					}
					goto _case_edge_point;
				}
				goto _end;
			}
			case ( 3 << 3 ) | 2:
				vertsA = m_verticesBinA;
				vertsB = m_verticesA;
				goto _process_edge_triangle;
			case ( 2 << 3 ) | 3:
				vertsA = m_verticesA;
				vertsB = m_verticesBinA;
			_process_edge_triangle:
				{
					NextCase nextCase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &supportOut );
					switch ( nextCase )
					{
						case NEXT_CASE_POINT:
							if ( dimA == 2 )
							{
								dimA = 1;
							}
							else
							{
								dimB = 1;
							}
							goto _end;
						case NEXT_CASE_FAILED:
							goto _penetration;
						case NEXT_CASE_EDGE_EDGE:
							dimA = 2;
							dimB = 2;
							break;
						default:
							goto _end;
					}
				}
			case ( 2 << 3 ) | 2:
				{
					hkVector4 a0 = m_verticesA[0];
					hkVector4 a1 = m_verticesA[1];
					hkVector4 b0 = m_verticesBinA[0];
					hkVector4 b1 = m_verticesBinA[1];
					hkVector4 edgeA; edgeA.setSub( a1, a0 );
					hkVector4 edgeB; edgeB.setSub( b1, b0 );

					supportOut.setCross( edgeA, edgeB );
					hkVector4 planeA; planeA.setCross( supportOut, edgeA );
					hkVector4 planeB; planeB.setCross( supportOut, edgeB );

					hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
					hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
					hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

					hkVector4 dots;
					hkVector4Util::dot3_4vs4( a0minusB0, planeB, b0minusA1, planeB, a0minusB0, planeA, b1minusA0, planeA, dots );
					const hkVector4Comparison comp = dots.greaterZero();
					if ( comp.getMask() == hkVector4ComparisonMask::MASK_XYZW )
					{
						const hkSimdReal a = dots.getComponent<0>();
						const hkSimdReal b = dots.getComponent<1>();
						const hkSimdReal r = a / ( a + b );
						supportOut.setFlipSign( supportOut, supportOut.dot<3>( a0minusB0 ) );
						m_closestPointOnEdgeA.setInterpolate( a0, a1, r );
						goto _end;
					}
					switch ( comp.getMask() )
					{
						case 0x7:
							m_verticesBinA[0] = m_verticesBinA[1];
						case 0xb:
							dimB = 1;
							goto _case_edge_point;
						case 0xd:
							m_verticesA[0] = m_verticesA[1];
						case 0xe:
							dimA = 1;
							goto _case_point_edge;
						default:
						{
							hkVector4 closestAminusClosestB;
							hkSimdReal distanceSquared;
							const hkVector4Comparison equal = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA, closestAminusClosestB, distanceSquared );
							int result = equal.getMask();
							if ( result == 0 )
							{
								supportOut.setFlipSign( supportOut, supportOut.dot<3>( a0minusB0 ) );
								goto _end;
							}
							if ( result & 1 )
							{
								m_verticesA[0] = m_verticesA[1];
								dimA = 1;
							}
							else if ( result & 2 )
							{
								dimA = 1;
							}
							if ( result & 4 )
							{
								m_verticesBinA[0] = m_verticesBinA[1];
								dimB = 1;
							}
							else if ( result & 8 )
							{
								dimB = 1;
							}
							break;
						}
					}
					continue;
				}
			case ( 1 << 3 ) | 4:
				factor = hkSimdReal::getConstant<HK_QUADREAL_1>();
				vertexA = m_verticesA[0];
				vertsB = m_verticesBinA;
				goto _case_tetra;
			case ( 4 << 3 ) | 1:
				factor = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
				vertexA = m_verticesBinA[0];
				vertsB = m_verticesA;
			_case_tetra:
			{
				int maxIndex = findClosestTriangle( vertexA, vertsB, factor, assumeStaticObjects );
				if ( maxIndex < 0 )
				{
					goto _penetration;
				}
				vertsB[maxIndex] = vertsB[3];
				if ( dimA == 4 )
				{
					dimA = 3;
					goto _case_triangle_point;
				}
				dimB = 3;
				goto _case_point_triangle;
			}
			default:
				goto _penetration;
		}
	_end:
		m_lastDimB = dimB;
		return REDUCE_DIMENSION_OK;
	}
_penetration:
	return REDUCE_DIMENSION_STOP;
}

// src: Havok 2014.1 Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
struct hkMonitorStream
{
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;

	struct Command
	{
		const char* m_commandAndMonitor;
	};
	struct TimerCommand : public Command
	{
		hkUint32 m_time0;
		hkUint32 m_time1;

		__forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }
	};

	__forceinline char* getEnd() { return m_end.val(); }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
};

// src: PC_PDB_2019 hkcdGsk.cpp:35 and 0x1415170e0
// Furthest vertices of two point clouds along directionA (A) and -directionA (B, in B's space).
// src: Havok 2014.1.0 Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl:294 (hkcdSupportingVertexPoints2), verbatim
__forceinline void hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	hkVector4Parameter directionA, const hkTransform& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4* __restrict vertexBinAOut)
{
	hkVector4 negDir; negDir.setNeg<4>(directionA);
	hkVector4 directionB; directionB._setRotatedInverseDir(aTb.getRotation(), negDir);

	hk4xVector4 bestVertA; bestVertA.moveLoad(fvA);
	hk4xVector4 bestVertB; bestVertB.moveLoad(fvB);

	hk4xSingle directionAVec; directionAVec.setVector(directionA);
	hk4xSingle directionBVec; directionBVec.setVector(directionB);

	hk4xReal bestDotA; bestDotA.setDot<3>(directionAVec, bestVertA);
	hk4xReal bestDotB; bestDotB.setDot<3>(directionBVec, bestVertB);

	fvA += 4;
	fvB += 4;

	int a = numVerticesA - 4;
	int b = numVerticesB - 4;

	int maxNum = hkMath::min2(a, b);

	while (maxNum > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xVector4 vertB; vertB.moveLoad(fvB);

		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);

		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);

		hk4xMask compA; dotA.greater(bA, compA);
		hk4xMask compB; dotB.greater(bB, compB);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while (a > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xMask compA; dotA.greater(bA, compA);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);

		fvA += 4;
		a -= 4;
	}

	while (b > 0)
	{
		hk4xVector4 vertB; vertB.moveLoad(fvB);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);
		hk4xMask compB; dotB.greater(bB, compB);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvB += 4;
		b -= 4;
	}

	hkVector4 bestA;
	{
		hkVector4Comparison cmp1gt0 = bestDotA.getReal<1>().greater(bestDotA.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotA.getReal<3>().greater(bestDotA.getReal<2>());

		hkSimdReal bestDotA01; bestDotA01.setSelect(cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>());
		hkVector4 bestVertA01; bestVertA01.setSelect(cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>());
		hkSimdReal bestDotA23; bestDotA23.setSelect(cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>());
		hkVector4 bestVertA23; bestVertA23.setSelect(cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>());

		hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
		bestA.setSelect(a01GTa23, bestVertA01, bestVertA23);
	}
	hkVector4 bestB;
	{
		hkVector4Comparison cmp1gt0 = bestDotB.getReal<1>().greater(bestDotB.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotB.getReal<3>().greater(bestDotB.getReal<2>());

		hkSimdReal bestDotB01; bestDotB01.setSelect(cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>());
		hkVector4 bestVertB01; bestVertB01.setSelect(cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>());
		hkSimdReal bestDotB23; bestDotB23.setSelect(cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>());
		hkVector4 bestVertB23; bestVertB23.setSelect(cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>());

		hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
		bestB.setSelect(b01GTb23, bestVertB01, bestVertB23);
	}

	vertexBinAOut->_setTransformedPos(aTb, bestB);
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}


struct hkcdGsk_Vector4Shape
{
	__forceinline void convertVertexIdsToVertices( const hkUint8* ids, int numVerts, hkcdVertex* verticesOut ) const
	{
		do
		{
			const int index = *ids++;
			*verticesOut++ = m_vertices[index];
		}
		while ( --numVerts );
	}

	const hkcdVertex* m_vertices;
	int m_numVertices;
};

struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
	// @f4-second-body 0x1415170e0
	__forceinline void _unpackCache( const void* __restrict cacheIn, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA, hkcdVertex* verticesA, hkPadSpu<int>& dimB, hkcdVertex* verticesB ) const
	{
		const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
		const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
		const hkcdGsk::Cache* cache = (const hkcdGsk::Cache*)cacheIn;
		dimA = cache->getDimA();
		dimB = cache->getDimB();
		a->convertVertexIdsToVertices( cache->getVertexIdsA(), dimA, verticesA );
		b->convertVertexIdsToVertices( cache->getVertexIdsB(), dimB, verticesB );
	}

	// @f4-second-body 0x14151a9b0
	__forceinline virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const
	{
		const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
		const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
		hkcdSupportingVertexPoints2( a->m_vertices, a->m_numVertices, b->m_vertices, b->m_numVertices, directionA, aTb, vertexAinAOut, vertexBinBOut, vertexBinAOut );
	}
};

template <class SHAPE_INTERFACE>
struct hkcdGskImpl : public hkcdGskBase
{
	public:
		template <class CACHE>
		hkcdGsk::GetClosestPointStatus getClosestPoint( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, CACHE* __restrict cache, hkcdGsk::GetClosestPointOutput& output );
	protected:
		__forceinline hkcdGsk::GetClosestPointStatus getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict verticesBinB, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output );
};

// src: PC_PDB_2019 (Geometry/Internal/Algorithms/Gsk/hkcdGskImpl.inl)
template <class SHAPE_INTERFACE>
// Q14: getClosestPointImpl (inlined here) uses a named transform reference, restores vertex ids 0 and 1 with setXYZ_W and id 2 with setW (uniform forms lose this caller's match), and computes the final separation by copying then subtracting. Inlined into this caller, this text differs from the separately verified 0x141517a30 source.
__forceinline hkcdGsk::GetClosestPointStatus hkcdGskImpl<SHAPE_INTERFACE>::getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict verticesBinB, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = dimAInOut;
	hkPadSpu<int> dimB = dimBInOut;

	hkVector4 closestPointSupport; closestPointSupport.setZero();

	// Transform B's simplex into A's space and preserve the vertex id in w.
	// src: Havok 2014.1 Common/Base/Math/Vector/hkVector4Util.inl
	hkVector4Util::transformPoints( input.m_aTb, verticesBinB, dimB, m_verticesBinA );
	m_verticesBinA[0].setXYZ_W( m_verticesBinA[0], verticesBinB[0] );
	m_verticesBinA[1].setXYZ_W( m_verticesBinA[1], verticesBinB[1] );
	m_verticesBinA[2].setW( verticesBinB[2] );

	hkSimdReal terminationEps; terminationEps.setFromFloat( 1e-5f );

	hkcdGsk::GetClosestPointStatus result = hkcdGsk::STATUS_OK_NOT_PENTRATING;

	while ( 1 )
	{
		const hkSimdReal terminationGrowthRate = hkSimdReal::fromFloat( input.m_terminationGrowthRate );
		terminationEps.mul( terminationGrowthRate );

		ReduceDimensionResult reduceDimensionResult = reduceDimension( dimA, dimB, closestPointSupport, true );

		{
			hkSimdReal supportLengthSquared;
			supportLengthSquared.setDot<3>( closestPointSupport, closestPointSupport );
			const hkSimdReal invSupportLength = supportLengthSquared.sqrtInverse();

			hkVector4 diff = m_verticesA[0];
			diff.sub( m_verticesBinA[0] );
			hkSimdReal projection;
			projection.setDot<3>( diff, closestPointSupport );
			closestPointSupport.mul( invSupportLength );
			hkSimdReal dist;
			dist.setMul( projection, invSupportLength );

			hkSimdReal terminationEpsQuad;
			terminationEpsQuad.setMul( terminationEps, terminationEps );
			hkSimdReal terminationEps4;
			terminationEps4.setMul( terminationEpsQuad, terminationEpsQuad );

			if ( reduceDimensionResult != REDUCE_DIMENSION_OK || dist < terminationEps || supportLengthSquared < terminationEps4 )
			{
				if ( input.m_handlePenetration.val() )
				{
					hkMonitorStream& stream = *(hkMonitorStream*)TlsGetValue( hkMonitorStream_m_instance );
					if ( stream.memoryAvailable() )
					{
						hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>( stream.getEnd() );
						h->m_commandAndMonitor = "TtPenetration";
						h->setTime();
						stream.m_end = reinterpret_cast<char*>( h + 1 );
					}
					hkVector4 handlePenetrationSupportOut;
					result = handlePenetration( shapeInterface, shapeA, shapeB, input.m_aTb, dimA, dimB, output, &handlePenetrationSupportOut );
					if ( stream.memoryAvailable() )
					{
						hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>( stream.getEnd() );
						h->m_commandAndMonitor = DAT_142c630d0;
						h->setTime();
						stream.m_end = reinterpret_cast<char*>( h + 1 );
					}
				}
				else
				{
					// The cache holds at most four vertex ids.
					if ( dimA + dimB > 4 )
					{
						if ( dimA > dimB )
						{
							dimA = 3;
							dimB = 1;
						}
						else
						{
							dimA = 1;
							dimB = 3;
						}
					}
					result = hkcdGsk::STATUS_PENETRATING;
				}
				goto END_AND_EXPORT_CACHE;
			}
		}

		hkVector4 supportA; supportA.setNeg<4>( closestPointSupport );

		hkcdVertex newVertexA;
		hkcdVertex newVertexBinB;
		hkcdVertex newVertexBinA;
		shapeInterface->hkcdGsk_Vector4ShapeInterface::getSupportingVertices( shapeA, supportA, shapeB, input.m_aTb, &newVertexA, &newVertexBinB, &newVertexBinA );
		newVertexBinA.setW( newVertexBinB );

		hkVector4 ref; ref.set( input.m_coreCollisionTolerance, terminationEps, terminationEps, terminationEps );

		hkVector4 diff = newVertexA;
		diff.sub( newVertexBinA );
		hkVector4 diffA0 = newVertexA;
		diffA0.sub( m_verticesA[0] );
		hkVector4 diffA1 = newVertexA;
		diffA1.sub( m_verticesA[1] );
		hkVector4 diffA2 = newVertexA;
		diffA2.sub( m_verticesA[2] );
		hkVector4 diffB0 = newVertexBinA;
		diffB0.sub( m_verticesBinA[0] );
		hkVector4 diffB1 = newVertexBinA;
		diffB1.sub( m_verticesBinA[1] );
		hkVector4 diffB2 = newVertexBinA;
		diffB2.sub( m_verticesBinA[2] );

		hkVector4 dots;
		hkVector4Util::dot3_3vs3( closestPointSupport, diff, supportA, diffA0, closestPointSupport, diffB0, dots );
		hkVector4 dots2;
		hkVector4Util::dot3_4vs4( supportA, diffA1, supportA, diffA2, closestPointSupport, diffB1, closestPointSupport, diffB2, dots2 );

		const int mask = dots.greater( ref ).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hkVector4 ref2; ref2.setAll( terminationEps );
		const hkVector4Comparison shouldIgnore = dots2.less( ref2 );

		switch ( mask )
		{
			case 1:
			case 3:
			case 5:
			case 7:
			{
				output.m_distance = dots.getComponent<0>();
				output.m_normalInA = closestPointSupport;
				result = hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG;
				goto END_AND_EXPORT_CACHE;
			}
			case 6:
			{
				if ( dots.getComponent<2>() > dots.getComponent<1>() )
				{
					goto addVertexB;
				}
			}
			case 2:
			{
				if ( shouldIgnore.anyIsSet( (hkVector4ComparisonMask::Mask)DAT_142dcaa40[dimA] ) )
				{
					goto done;
				}
				m_verticesA[dimA].assign( newVertexA );
				++dimA;
				break;
			}
			case 4:
			{
			addVertexB:
				if ( shouldIgnore.anyIsSet( (hkVector4ComparisonMask::Mask)DAT_142dcaa50[dimB] ) )
				{
					goto done;
				}
				m_verticesBinA[dimB].assign( newVertexBinA );
				++dimB;
				break;
			}
			default:
			{
			done:
				hkVector4 diff = m_verticesA[0];
				diff.sub( m_verticesBinA[0] );
				const hkSimdReal dist = diff.dot<3>( closestPointSupport );
				output.m_normalInA = closestPointSupport;
				output.m_distance = dist;
				hkVector4 pointAinA;
				if ( dimA == 1 )
				{
					pointAinA = m_verticesA[0];
				}
				else if ( dimB == 1 )
				{
					hkVector4 offset;
					offset.setMul( closestPointSupport, dist );
					pointAinA.setAdd( m_verticesBinA[0], offset );
				}
				else
				{
					pointAinA = m_closestPointOnEdgeA;
				}
				output.m_pointAinA = pointAinA;
				goto END_AND_EXPORT_CACHE;
			}
		}
	}

END_AND_EXPORT_CACHE:
	dimAInOut = dimA;
	dimBInOut = dimB;
	return result;
}

template <class SHAPE_INTERFACE>
template <class CACHE>
// Q14: getClosestPoint keeps the PDB order unpack (line 1114), inlined core (1116), pack (1118), with named projection, distance and tolerance locals and in-place subtractions.
hkcdGsk::GetClosestPointStatus hkcdGskImpl<SHAPE_INTERFACE>::getClosestPoint( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, CACHE* __restrict cache, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = 0;
	hkPadSpu<int> dimB = 0;
	hkcdVertex verticesBinB[3];

	shapeInterface->_unpackCache( cache, shapeA, shapeB, dimA, m_verticesA, dimB, verticesBinB );

	hkcdGsk::GetClosestPointStatus status = getClosestPointImpl( shapeInterface, shapeA, shapeB, input, verticesBinB, dimA, dimB, output );

	cache->pack( dimA, dimB, status, m_verticesA, m_verticesBinA );
	return status;
}

template hkcdGsk::GetClosestPointStatus hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPoint<hkcdGsk::Cache>( const hkcdGsk_Vector4ShapeInterface*, const void*, const void*, const hkcdGsk::GetClosestPointInput&, hkcdGsk::Cache* __restrict, hkcdGsk::GetClosestPointOutput& );
}   // namespace f4m_14150ec40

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

// @f4 0x141516190
// hkLocalArray<hkcdVertex>::hkLocalArray<hkcdVertex>   hklocalarray.h:35
namespace f4m_1415161a0 {
// src: PC_PDB_2019 0x1415161a0
// hkLocalArray<hkcdVertex>::hkLocalArray(int)

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

class hkcdVertex
{
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkLifoAllocator
{
public:
    char m_pad0[0x10];
    int m_stackCapacity;       // +0x10
    char m_pad14[4];
    char* m_stackPointer;      // +0x18
    char* m_stackEnd;          // +0x20
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, int size);

template <class T>
class hkLocalArray
{
public:
    T* m_data;                  // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c
    T* m_localMemory;           // +0x10
    int m_initialCapacity;      // +0x18

    hkLocalArray(int capacity);
};

template <class T>
hkLocalArray<T>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    T* mem = 0;
    if (capacity)
    {
        hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = capacity * sizeof(T);
        int aligned = (bytes + 0x7f) & ~0x7f;
        char* top = alloc->m_stackPointer;
        char* newTop = top + aligned;
        if (aligned <= alloc->m_stackCapacity && newTop <= alloc->m_stackEnd)
        {
            alloc->m_stackPointer = newTop;
        }
        else
        {
            top = (char*)hkLifoAllocator_allocateFromNewSlab(alloc, aligned);
        }
        mem = (T*)top;
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | 0x80000000;
}

template hkLocalArray<hkcdVertex>::hkLocalArray(int);
}   // namespace f4m_1415161a0

// @f4 0x141516270
// hkArray<hkcdVertex,hkContainerHeapAllocator>::~hkArray<hkcdVertex,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141516280 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141516280
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, int bytes);
};

extern Object_141516280 hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Element_141516280
{
    float components[4];
};

// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2_141516280
{
    Element_141516280* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void hkArray_dtor(Object2_141516280* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_141516280);
        Object_141516280* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141516280

// @f4 0x1415162e0
// hkLocalArray<hkcdVertex>::~hkLocalArray<hkcdVertex>   hklocalarray.h:54
namespace f4m_1415162f0 {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_1415162f0 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_1415162f0();
};
hkLocalArrayStub_1415162f0::~hkLocalArrayStub_1415162f0()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415162f0

// @f4 0x1415163c0
// hkcdGskBase::RayCastShapeInterface<hkcdGsk_Vector4Shape>::operator delete   hkcdgskimpl.h:94
namespace f4m_1415163d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdGskBase_RayCastShapeInterface_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1415163d0

// @f4 0x141516400
// hkcdGskBase::ShapeInterface::operator delete   hkcdgskimpl.h:84
namespace f4m_141516410 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdGskBase_ShapeInterface_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141516410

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

// @f4 0x1415164c0
// hkcdGskBase::ShapeInterface::`scalar deleting destructor'
namespace f4m_1415164d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142dbd3f8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGskBase_ShapeInterface_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142dbd3f8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1415164d0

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

// @f4 0x141516540
// hkArrayBase<hkcdVertex>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141516550 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141516550)

struct hkMemoryAllocator_141516550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141516550 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141516550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141516550& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141516550<Elem_141516550>;
}   // namespace f4m_141516550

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

// @f4 0x141517230
// hkArray<hkcdVertex,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141517240 {
// src: PC_PDB_2019 0x140060630 (twin 0x141517240)

struct hkMemoryAllocator_141517240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141517240 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141517240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141517240*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141517240<Elem_141517240>;
}   // namespace f4m_141517240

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

// @f4 0x141517a20
// hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPointImpl   hkcdgskimpl.inl:881
namespace f4m_141517a30 {
// src: PC_PDB_2019 0x141517a30, 0x14151a9b0, 0x1419061e0 and 0x14151c8e0 hkcdGskImpl.inl
// src: Havok 2014.1 Geometry/Internal/Types/hkcdVertex.h
// src: Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.inl
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

extern const hkInt8 hkcdGskBase_maskToIndex[];
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_f[];
extern const int DAT_142dcaa40[];	// hkcdGskBase::dimToMaskY
extern const int DAT_142dcaa50[];	// hkcdGskBase::dimToMaskZ
extern unsigned long hkMonitorStream_m_instance;	// hkMonitorStream's thread-local slot
extern const char DAT_142c630d0[];	// "Et"

class hkcdVertex : public hkVector4
{
	public:
		__forceinline const hkcdVertex& operator=( const hkcdVertex& p ) { assign(p); return *this; }
		__forceinline void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGsk
{
	struct GetClosestPointInput
	{
		hkTransform m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdReal m_coreCollisionTolerance;
		hkPadSpu<hkReal> m_terminationGrowthRate;
	};

	struct GetClosestPointOutput
	{
		hkSimdReal m_distance;
		hkVector4 m_normalInA;
		hkVector4 m_pointAinA;
	};

	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING,
		STATUS_PD_OUT_OF_MEMORY,
		STATUS_OK_FLAG,
		STATUS_PD_DISTANCE_TOO_BIG,
		STATUS_PENETRATING,
		STATUS_PD_UNSOLVABLE,
	};
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// @f4-second-body 0x14151b7d0
__forceinline void hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, hkSimdReal& tOut, hkSimdReal& uOut )
{
	hkVector4 d12; d12.setSub( B, A );

	hkSimdReal R = dA.dot<3>( dB );
	hkSimdReal S1 = dA.dot<3>( d12 );
	hkSimdReal S2 = dB.dot<3>( d12 );
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();

	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax( denom, eps );

	hkSimdReal invDenom; invDenom.setReciprocal( denom );
	hkSimdReal invD2; invD2.setReciprocal( D2 );
	hkSimdReal invD1; invD1.setReciprocal( D1 );

	hkSimdReal t;
	{
		// Q14: segment numerator computed as t = S1 * D2 followed by t.subMul(S2, R) (statement split matching the listing's evaluation order).
		t = S1 * D2;
		t.subMul( S2, R );
		t.setClamped( t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom );
		t.mul( invDenom );
	}

	t.setSelect( denom.lessEqual( eps ), hkSimdReal::getConstant<HK_QUADREAL_1>(), t );

	hkSimdReal u;
	{
		u = t * ( invD2 * R ) - ( invD2 * S2 );
		u.setClampedZeroOne( u );
	}

	{
		t = u * ( invD1 * R ) + ( invD1 * S1 );
		t.setClampedZeroOne( t );
	}
	uOut = u;
	tOut = t;
}

// @f4-second-body 0x14151b530
__forceinline hkVector4Comparison hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut )
{
	hkSimdReal t, u;
	hkcdClosestPointSegmentSegment( A, dA, B, dB, t, u );

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB;
	closestPointB.setMul( dB, u );
	closestPointB.add( B );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );

	hkVector4 ttuu; ttuu.set( t, t, u, u );
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();

	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();

	return ttuu.equal( c1010 );
}

class hkcdGskBase
{
	public:
		enum ReduceDimensionResult
		{
			REDUCE_DIMENSION_OK,
			REDUCE_DIMENSION_STOP
		};

		class ShapeInterface
		{
			public:
				virtual ~ShapeInterface();
				virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const = 0;
		};

		enum NextCase
		{
			NEXT_CASE_POINT,
			NEXT_CASE_FAILED,
			NEXT_CASE_EDGE_EDGE,
			NEXT_CASE_DONE
		};

	protected:
		template <int SIGN>
		static __forceinline int process_point_edge( hkVector4* __restrict vertsA, hkVector4* __restrict vertsB, int dimB, hkVector4* __restrict supportOut );

		template <int N>
		__forceinline int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict tri, hkVector4* __restrict normalOut );

		static __forceinline int findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign );
		static __forceinline int findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticObjects );

		__forceinline NextCase _processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut );

		__forceinline ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects );
		hkcdGsk::GetClosestPointStatus handlePenetration( const ShapeInterface* shapeInterface, const void* shapeA, const void* shapeB, const hkTransform& aTb, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output, hkVector4* __restrict supportOut );

	public:
		hkVector4 m_checkTriangleDots;
		hkPadSpu<int> m_lastDimB;
		hkcdVertex m_verticesA[4];
		hkcdVertex m_verticesBinA[4];
		hkVector4 m_support;
		hkVector4 m_closestPointOnEdgeA;
};

// @f4-second-body 0x141515e70
// @f4-second-body 0x141515fa0
template <int SIGN>
__forceinline int hkcdGskBase::process_point_edge( hkVector4* __restrict vertsA, hkVector4* __restrict vertsB, int dimB, hkVector4* __restrict supportOut )
{
	hkVector4 edge; edge.setSub( vertsB[1], vertsB[0] );
	hkVector4 a; a.setSub( vertsB[1], *vertsA );
	hkVector4 b; b.setSub( vertsB[0], *vertsA );

	const hkSimdReal adot = a.dot<3>( edge );
	const hkSimdReal bdot = b.dot<3>( edge );

	if ( ( adot * bdot ).isLessZero() )
	{
		hkVector4 s; s.setMul( b, adot );
		const hkSimdReal edgeLen2 = edge.lengthSquared<3>();
		s.subMul( a, bdot );
		hkVector4 c; c.setCross( edge, s );
		hkSimdReal invEdgeLen2; invEdgeLen2.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>( edgeLen2 );

		if ( SIGN > 0 )
		{
			supportOut->setCross( edge, c );
		}
		else
		{
			supportOut->setCross( c, edge );
		}
		supportOut->mul( invEdgeLen2 );
		return 2;
	}
	else
	{
		hkVector4 newVertexB; newVertexB.setSelect( adot.lessEqualZero(), vertsB[1], vertsB[0] );
		if ( SIGN > 0 )
		{
			supportOut->setSub( *vertsA, newVertexB );
		}
		else
		{
			supportOut->setSub( newVertexB, *vertsA );
		}
		vertsB[0] = newVertexB;
		return 1;
	}
}

// @f4-second-body 0x14150e7d0
// @f4-second-body 0x14150e980
template <int N>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict tri, hkVector4* __restrict normalOut )
{
	hkVector4 e12; e12.setSub( tri[2], tri[1] );
	hkVector4 e20; e20.setSub( tri[0], tri[2] );
	hkVector4 e01; e01.setSub( tri[1], tri[0] );

	hkVector4 normal; normal.setCross( e12, e20 );

	hkVector4 am1; am1.setSub( a, tri[1] );
	hkVector4 am2; am2.setSub( a, tri[2] );
	hkVector4 am0; am0.setSub( a, tri[0] );

	hkVector4 c0; c0.setCross( am1, e12 );
	hkVector4 c1; c1.setCross( am2, e20 );
	hkVector4 c2; c2.setCross( am0, e01 );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( c0, normal, c1, normal, c2, normal, dots );

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	if ( N )
	{
		hkVector4 d; d.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( normal.dot<3>( d ).isLessZero() )
			{
				normal.setNeg<4>( normal );
				hkMath::swapAligned( tri[0], tri[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*normalOut = normal;
	}
	m_checkTriangleDots = dots;
	return mask;
}

// src: PC_PDB_2019 0x1415178b0 hkcdGskImpl.inl
// @f4-second-body 0x1415178b0
// Q14: findClosestTriangleBackup uses the PDB mask type with an explicit enum conversion after clearing a bit, keeps the four dot products in line-record order and uses isLess for the scalar comparison.
__forceinline int hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign )
{
	int i1 = 1;
	int i2 = 2;
	hkVector4ComparisonMask::Mask mask = oldDots.greaterEqualZero().getMask();

	for ( int i0 = 0; i0 < 3; i0++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( i0 ) & mask ) && ( hkVector4Comparison::getMaskForComponent( i1 ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[i0], tetra[i2] );
			hkVector4 edge1; edge1.setSub( tetra[i1], tetra[i2] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[i2] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[i2] );

			const hkSimdReal aDot0 = diffA0.dot<3>( edge0 );
			const hkSimdReal aDot1 = diffA0.dot<3>( edge1 );
			const hkSimdReal tDot0 = diffT3.dot<3>( edge0 );
			hkSimdReal tDot1;
			tDot1 = diffT3.dot<3>( edge1 );

			if ( ( aDot0 * tDot1 ).isLess( tDot0 * aDot1 ) )
			{
				mask = static_cast<hkVector4ComparisonMask::Mask>( mask & ~hkVector4Comparison::getMaskForComponent( i1 ) );
			}
			else
			{
				mask = static_cast<hkVector4ComparisonMask::Mask>( mask & ~hkVector4Comparison::getMaskForComponent( i0 ) );
			}
		}
		i1 = i2;
		i2 = i0;
	}
	if ( mask & 7 )
	{
		return hkVector4Comparison_maskToFirstIndex_f[mask];
	}
	return -1;
}

// src: PC_PDB_2019 0x141517420 hkcdGskImpl.inl
// @f4-second-body 0x141517420
// Q14: findClosestTriangle keeps the local return value bestTri and initialises isZero where it is used; the tetrahedron differences are reused as setCross destinations, and the third normal uses a separate d0.
__forceinline int hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticObjects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticObjects )
	{
		hkVector4 normal; normal.setCross( edge0, edge1 );
		hkVector4 am1; am1.setSub( a0, tetra[1] );
		hkVector4 am2; am2.setSub( a0, tetra[2] );
		hkVector4 am0; am0.setSub( a0, tetra[0] );

		hkVector4 c0; c0.setCross( am1, edge0 );
		hkVector4 c1; c1.setCross( am2, edge1 );
		hkVector4 c2; c2.setCross( am0, edge2 );

		hkVector4 inside;
		hkVector4Util::dot3_3vs3( c0, normal, c1, normal, c2, normal, inside );
		if ( !inside.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 n2; n2.setSub( tetra[3], tetra[0] );
	hkVector4 n0; n0.setSub( tetra[3], tetra[1] );
	hkVector4 n1; n1.setSub( tetra[3], tetra[2] );

	n0.setCross( edge0, n0 );
	n1.setCross( edge1, n1 );
	n2.setCross( edge2, n2 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( n0, relA, n1, relA, n2, relA, dots );
	hkVector4 normalLengths2;
	hkVector4Util::dot3_3vs3( n0, n0, n1, n1, n2, n2, normalLengths2 );

	hkVector4Comparison isZero;
	isZero = normalLengths2.equalZero();
	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );
	hkVector4 dotsSquared; dotsSquared.setAbs( dots );
	dotsSquared.mul( dots );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	const hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	// Q14: the squared epsilon is written 0.001f * 0.001f, which rounds to the listing's constant; the literal 1e-6f differs in the low bit.
	const hkSimdReal eps = hkSimdReal::fromFloat( 0.001f * 0.001f );
	if ( bestDot.isLess( eps ) )
	{
		return -1;
	}

	const hkSimdReal scale = hkSimdReal::fromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}
	const int bestTri = findClosestTriangleBackup( a0, tetra, dots, sign );
	return bestTri;
}

// src: Havok 2014.1 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
namespace hkcdTriangleUtil
{
	inline void calcNonUnitNormal( hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal )
	{
		hkVector4 vAB; vAB.setSub( vB, vA );
		hkVector4 vAC; vAC.setSub( vC, vA );
		normal.setCross( vAB, vAC );
	}
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// @f4-second-body 0x14151b9e0
__forceinline hkBool32 hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4Parameter vN, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vDots;
	{
		hkVector4 vPA; vPA.setSub( vA, vP );
		hkVector4 vPB; vPB.setSub( vB, vP );
		hkVector4 vPC; vPC.setSub( vC, vP );

		hkVector4 nPAB, nPBC, nPCA;
		hkVector4Util::cross_3vs1( vPB, vPC, vPA, vN, nPAB, nPBC, nPCA );
		hkVector4Util::dot3_3vs3( vPB, nPBC, vPC, nPCA, vPA, nPAB, vDots );
	}

	if ( baryOut )
	{
		hkSimdReal baryInvSum;
		baryInvSum.setReciprocal( vDots.horizontalAdd<3>() );
		baryOut->setMul( vDots, baryInvSum );
	}

	hkVector4 tolerance4; tolerance4.setAll( tolerance );
	return vDots.greater( tolerance4 ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// @f4-second-body 0x14151baf0
__forceinline hkBool32 hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vN;
	hkcdTriangleUtil::calcNonUnitNormal( vA, vB, vC, vN );

	return hkcdIntersectPointTriangle( vP, vA, vB, vC, vN, tolerance, baryOut );
}

// src: PC_PDB_2019 0x1415165b0, hkcdGskImpl.inl:383-518
// @f4-second-body 0x1415165b0
// Q14: _processEdgeTriangle passes &vertexB[0] to both boundary tests, uses separate closest-point and delta outputs and separate interpolation fractions, keeps the mask branch order with early returns, uses *vertexA for the point and indexed access for the edge, and copies the retained second vertex through newVertexB1 before committing the endpoints.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	if ( comingFromEdgeEdge )
	{
		hkVector4 edge0; edge0.setSub( vertexB[1], vertexB[2] );
		hkVector4 edge1; edge1.setSub( vertexB[0], vertexB[2] );
		hkVector4 normal; normal.setCross( edge0, edge1 );
		hkVector4 diff0; diff0.setSub( *vertexA, vertexB[0] );
		hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );
		const hkSimdReal dot0 = normal.dot<3>( diff0 );
		const hkSimdReal dot1 = normal.dot<3>( diff1 );
		const hkSimdReal dot0Sqrd = dot0 * dot0;
		const hkSimdReal dot1Sqrd = dot1 * dot1;
		if ( ( dot0 * dot1 ).isLessZero() )
		{
			{
				const hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( *vertexA, vertexA[1], a );
				hkSimdReal tolerance; tolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], tolerance, 0 ) )
				{
					return NEXT_CASE_FAILED;
				}
			}
		_edge_edge_case:
			hkVector4 edgeA; edgeA.setSub( vertexA[1], vertexA[0] );

			hkVector4 closestA, delta;
			hkSimdReal distSqr0;
			hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge0, closestA, delta, distSqr0 );
			hkSimdReal distSqr1;
			hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge1, closestA, delta, distSqr1 );

			hkVector4Comparison edge1Closer = distSqr0.greater( distSqr1 );
			hkVector4 newVertexB0; newVertexB0.setSelect( edge1Closer, vertexB[0], vertexB[1] );
			hkVector4 newVertexB1;
			newVertexB1 = vertexB[2];
			vertexB[0] = newVertexB0;
			vertexB[1] = newVertexB1;
			return NEXT_CASE_EDGE_EDGE;
		}
		else
		{
			hkVector4 closerVertexA; closerVertexA.setSelect( dot0Sqrd.less( dot1Sqrd ), *vertexA, vertexA[1] );
			int mask = _checkTriangleBoundaries<1>( closerVertexA, &vertexB[0], supportOut );
			if ( mask == hkVector4ComparisonMask::MASK_XYZ )
			{
				*vertexA = closerVertexA;
				return NEXT_CASE_POINT;
			}
			goto _edge_edge_case;
		}
	}

	hkVector4 oldDots; oldDots = m_checkTriangleDots;
	hkVector4 diff0; diff0.setSub( *vertexA, vertexB[0] );
	hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );
	const hkSimdReal dot0 = supportOut->dot<3>( diff0 );
	const hkSimdReal dot1 = supportOut->dot<3>( diff1 );
	if ( ( dot0 * dot1 ).isLessZero() )
	{
		hkSimdReal a; a = dot0 / ( dot0 - dot1 );
		hkVector4 pointOnSurface; pointOnSurface.setInterpolate( *vertexA, vertexA[1], a );
		hkSimdReal tolerance; tolerance.setZero();
		if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], tolerance, 0 ) )
		{
			return NEXT_CASE_FAILED;
		}
	}

	int mask = _checkTriangleBoundaries<0>( vertexA[1], &vertexB[0], supportOut );
	if ( mask == hkVector4ComparisonMask::MASK_XYZ )
	{
		*vertexA = vertexA[1];
		return NEXT_CASE_POINT;
	}

	if ( mask == 6 )
	{
		goto _remove_b0;
	}
	if ( mask == 5 )
	{
		goto _remove_b1;
	}
	if ( mask == 3 )
	{
		goto _done_ee;
	}
	// Compare the two candidate edges as the point moves across the triangle.
	if ( mask == 1 )
	{
		const hkSimdReal o1 = oldDots.getComponent<1>();
		const hkSimdReal o2 = oldDots.getComponent<2>();
		const hkSimdReal n1 = m_checkTriangleDots.getComponent<1>() - o1;
		const hkSimdReal n2 = m_checkTriangleDots.getComponent<2>() - o2;
		if ( n1 * o2 > n2 * o1 )
		{
			goto _done_ee;
		}
		goto _remove_b1;
	}
	else if ( mask == 2 )
	{
		const hkSimdReal o2 = oldDots.getComponent<2>();
		const hkSimdReal o0 = oldDots.getComponent<0>();
		const hkSimdReal n2 = m_checkTriangleDots.getComponent<2>() - o2;
		const hkSimdReal n0 = m_checkTriangleDots.getComponent<0>() - o0;
		if ( n2 * o0 > n0 * o2 )
		{
			goto _remove_b0;
		}
		goto _done_ee;
	}
	else if ( mask == 4 )
	{
		const hkSimdReal o0 = oldDots.getComponent<0>();
		const hkSimdReal o1 = oldDots.getComponent<1>();
		const hkSimdReal n0 = m_checkTriangleDots.getComponent<0>() - o0;
		const hkSimdReal n1 = m_checkTriangleDots.getComponent<1>() - o1;
		if ( n0 * o1 > n1 * o0 )
		{
			goto _remove_b1;
		}
		goto _remove_b0;
	}
_remove_b0:
	vertexB[0] = vertexB[2];
	return NEXT_CASE_EDGE_EDGE;
_remove_b1:
	vertexB[1] = vertexB[2];
_done_ee:
	return NEXT_CASE_EDGE_EDGE;
}

// @f4-second-body 0x14151c8e0
// Q14: reduceDimension keeps the PDB case order and shared case labels, indexes the dropped vertex by the already reduced dimension of 2, uses the explicit XYZW mask, and splits the declaration and initialisation of comp.
__forceinline hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects )
{
	while ( 1 )
	{
		hkSimdReal factor;
		hkVector4 vertexA;
		hkVector4* vertsA;
		hkVector4* vertsB;

		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
			_case_point_point:
				supportOut.setSub( m_verticesA[0], m_verticesBinA[0] );
				goto _end;
			case ( 1 << 3 ) | 2:
			_case_point_edge:
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &supportOut );
				goto _end;
			case ( 2 << 3 ) | 1:
			_case_edge_point:
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &supportOut );
				goto _end;
			case ( 1 << 3 ) | 3:
			_case_point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], m_verticesBinA, &supportOut );
				if ( mask != hkVector4ComparisonMask::MASK_XYZ )
				{
					int CI = hkcdGskBase_maskToIndex[mask];
					dimB = 2;
					if ( CI < 0 )
					{
						CI += 8;
						if ( CI >= 3 )
						{
							dimA = 1;
							dimB = 1;
							goto _case_point_point;
						}
						m_verticesBinA[CI] = m_verticesBinA[2];
					}
					else
					{
						int LI = hkcdGskBase_vertexToEdgeLut[CI];
						int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];
						hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[CI] );
						hkVector4 ledge; ledge.setSub( m_verticesBinA[LI], m_verticesBinA[CI] );
						hkVector4 uedge; uedge.setSub( m_verticesBinA[UI], m_verticesBinA[CI] );
						if ( diff.dot<3>( ledge ).isLessZero() )
						{
							m_verticesBinA[LI] = m_verticesBinA[dimB];
							if ( diff.dot<3>( uedge ).isLessZero() )
							{
								if ( UI == dimB )
								{
									UI = LI;
								}
								dimB = 1;
								m_verticesBinA[UI] = m_verticesBinA[1];
								goto _case_point_point;
							}
						}
						else
						{
							m_verticesBinA[UI] = m_verticesBinA[dimB];
						}
					}
					goto _case_point_edge;
				}
				goto _end;
			}
			case ( 3 << 3 ) | 1:
			_case_triangle_point:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], m_verticesA, &supportOut );
				if ( mask != hkVector4ComparisonMask::MASK_XYZ )
				{
					int CI = hkcdGskBase_maskToIndex[mask];
					dimA = 2;
					if ( CI < 0 )
					{
						CI += 8;
						if ( CI >= 3 )
						{
							dimA = 1;
							dimB = 1;
							goto _case_point_point;
						}
						m_verticesA[CI] = m_verticesA[2];
					}
					else
					{
						int LI = hkcdGskBase_vertexToEdgeLut[CI];
						int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];
						hkVector4 diff; diff.setSub( m_verticesBinA[0], m_verticesA[CI] );
						hkVector4 ledge; ledge.setSub( m_verticesA[LI], m_verticesA[CI] );
						hkVector4 uedge; uedge.setSub( m_verticesA[UI], m_verticesA[CI] );
						if ( diff.dot<3>( ledge ).isLessZero() )
						{
							m_verticesA[LI] = m_verticesA[dimA];
							if ( diff.dot<3>( uedge ).isLessZero() )
							{
								if ( UI == dimA )
								{
									UI = LI;
								}
								dimA = 1;
								m_verticesA[UI] = m_verticesA[1];
								goto _case_point_point;
							}
						}
						else
						{
							m_verticesA[UI] = m_verticesA[dimA];
						}
					}
					goto _case_edge_point;
				}
				goto _end;
			}
			case ( 3 << 3 ) | 2:
				vertsA = m_verticesBinA;
				vertsB = m_verticesA;
				goto _process_edge_triangle;
			case ( 2 << 3 ) | 3:
				vertsA = m_verticesA;
				vertsB = m_verticesBinA;
			_process_edge_triangle:
				{
					NextCase nextCase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &supportOut );
					switch ( nextCase )
					{
						case NEXT_CASE_POINT:
							if ( dimA == 2 )
							{
								dimA = 1;
							}
							else
							{
								dimB = 1;
							}
							goto _end;
						case NEXT_CASE_FAILED:
							goto _penetration;
						case NEXT_CASE_EDGE_EDGE:
							dimA = 2;
							dimB = 2;
							break;
						default:
							goto _end;
					}
				}
			case ( 2 << 3 ) | 2:
				{
					hkVector4 a0 = m_verticesA[0];
					hkVector4 a1 = m_verticesA[1];
					hkVector4 b0 = m_verticesBinA[0];
					hkVector4 b1 = m_verticesBinA[1];
					hkVector4 edgeA; edgeA.setSub( a1, a0 );
					hkVector4 edgeB; edgeB.setSub( b1, b0 );

					supportOut.setCross( edgeA, edgeB );
					hkVector4 planeA; planeA.setCross( supportOut, edgeA );
					hkVector4 planeB; planeB.setCross( supportOut, edgeB );

					hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
					hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
					hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

					hkVector4 dots;
					hkVector4Util::dot3_4vs4( a0minusB0, planeB, b0minusA1, planeB, a0minusB0, planeA, b1minusA0, planeA, dots );
					hkVector4Comparison comp;
					comp = dots.greaterZero();
					if ( comp.getMask() == hkVector4ComparisonMask::MASK_XYZW )
					{
						const hkSimdReal a = dots.getComponent<0>();
						const hkSimdReal b = dots.getComponent<1>();
						const hkSimdReal r = a / ( a + b );
						supportOut.setFlipSign( supportOut, supportOut.dot<3>( a0minusB0 ) );
						m_closestPointOnEdgeA.setInterpolate( a0, a1, r );
						goto _end;
					}
					switch ( comp.getMask() )
					{
						case 0x7:
							m_verticesBinA[0] = m_verticesBinA[1];
						case 0xb:
							dimB = 1;
							goto _case_edge_point;
						case 0xd:
							m_verticesA[0] = m_verticesA[1];
						case 0xe:
							dimA = 1;
							goto _case_point_edge;
						default:
						{
							hkVector4 closestAminusClosestB;
							hkSimdReal distanceSquared;
							const hkVector4Comparison equal = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA, closestAminusClosestB, distanceSquared );
							int result = equal.getMask();
							if ( result == 0 )
							{
								supportOut.setFlipSign( supportOut, supportOut.dot<3>( a0minusB0 ) );
								goto _end;
							}
							if ( result & 1 )
							{
								m_verticesA[0] = m_verticesA[1];
								dimA = 1;
							}
							else if ( result & 2 )
							{
								dimA = 1;
							}
							if ( result & 4 )
							{
								m_verticesBinA[0] = m_verticesBinA[1];
								dimB = 1;
							}
							else if ( result & 8 )
							{
								dimB = 1;
							}
							break;
						}
					}
					continue;
				}
			case ( 1 << 3 ) | 4:
				factor = hkSimdReal::getConstant<HK_QUADREAL_1>();
				vertexA = m_verticesA[0];
				vertsB = m_verticesBinA;
				goto _case_tetra;
			case ( 4 << 3 ) | 1:
				factor = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
				vertexA = m_verticesBinA[0];
				vertsB = m_verticesA;
			_case_tetra:
			{
				int maxIndex = findClosestTriangle( vertexA, vertsB, factor, assumeStaticObjects );
				if ( maxIndex < 0 )
				{
					goto _penetration;
				}
				vertsB[maxIndex] = vertsB[3];
				if ( dimA == 4 )
				{
					dimA = 3;
					goto _case_triangle_point;
				}
				dimB = 3;
				goto _case_point_triangle;
			}
			default:
				goto _penetration;
		}
	_end:
		m_lastDimB = dimB;
		return REDUCE_DIMENSION_OK;
	}
_penetration:
	return REDUCE_DIMENSION_STOP;
}

// src: Havok 2014.1 Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
struct hkMonitorStream
{
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;

	struct Command
	{
		const char* m_commandAndMonitor;
	};
	struct TimerCommand : public Command
	{
		hkUint32 m_time0;
		hkUint32 m_time1;

		__forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }
	};

	__forceinline char* getEnd() { return m_end.val(); }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
};

// src: PC_PDB_2019 hkcdGsk.cpp:35 and 0x1415170e0
// Furthest vertices of two point clouds along directionA (A) and -directionA (B, in B's space).
// src: Havok 2014.1.0 Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl:294 (hkcdSupportingVertexPoints2), verbatim
__forceinline void hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	hkVector4Parameter directionA, const hkTransform& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4* __restrict vertexBinAOut)
{
	hkVector4 negDir; negDir.setNeg<4>(directionA);
	hkVector4 directionB; directionB._setRotatedInverseDir(aTb.getRotation(), negDir);

	hk4xVector4 bestVertA; bestVertA.moveLoad(fvA);
	hk4xVector4 bestVertB; bestVertB.moveLoad(fvB);

	hk4xSingle directionAVec; directionAVec.setVector(directionA);
	hk4xSingle directionBVec; directionBVec.setVector(directionB);

	hk4xReal bestDotA; bestDotA.setDot<3>(directionAVec, bestVertA);
	hk4xReal bestDotB; bestDotB.setDot<3>(directionBVec, bestVertB);

	fvA += 4;
	fvB += 4;

	int a = numVerticesA - 4;
	int b = numVerticesB - 4;

	int maxNum = hkMath::min2(a, b);

	while (maxNum > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xVector4 vertB; vertB.moveLoad(fvB);

		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);

		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);

		hk4xMask compA; dotA.greater(bA, compA);
		hk4xMask compB; dotB.greater(bB, compB);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while (a > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xMask compA; dotA.greater(bA, compA);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);

		fvA += 4;
		a -= 4;
	}

	while (b > 0)
	{
		hk4xVector4 vertB; vertB.moveLoad(fvB);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);
		hk4xMask compB; dotB.greater(bB, compB);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvB += 4;
		b -= 4;
	}

	hkVector4 bestA;
	{
		hkVector4Comparison cmp1gt0 = bestDotA.getReal<1>().greater(bestDotA.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotA.getReal<3>().greater(bestDotA.getReal<2>());

		hkSimdReal bestDotA01; bestDotA01.setSelect(cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>());
		hkVector4 bestVertA01; bestVertA01.setSelect(cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>());
		hkSimdReal bestDotA23; bestDotA23.setSelect(cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>());
		hkVector4 bestVertA23; bestVertA23.setSelect(cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>());

		hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
		bestA.setSelect(a01GTa23, bestVertA01, bestVertA23);
	}
	hkVector4 bestB;
	{
		hkVector4Comparison cmp1gt0 = bestDotB.getReal<1>().greater(bestDotB.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotB.getReal<3>().greater(bestDotB.getReal<2>());

		hkSimdReal bestDotB01; bestDotB01.setSelect(cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>());
		hkVector4 bestVertB01; bestVertB01.setSelect(cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>());
		hkSimdReal bestDotB23; bestDotB23.setSelect(cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>());
		hkVector4 bestVertB23; bestVertB23.setSelect(cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>());

		hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
		bestB.setSelect(b01GTb23, bestVertB01, bestVertB23);
	}

	vertexBinAOut->_setTransformedPos(aTb, bestB);
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}


struct hkcdGsk_Vector4Shape
{
	__forceinline void convertVertexIdsToVertices( const hkUint8* ids, int numVerts, hkcdVertex* verticesOut ) const
	{
		do
		{
			const int index = *ids++;
			*verticesOut++ = m_vertices[index];
		}
		while ( --numVerts );
	}

	const hkcdVertex* m_vertices;
	int m_numVertices;
};

struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
	// @f4-second-body 0x14151a9b0
	__forceinline virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const
	{
		const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
		const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
		hkcdSupportingVertexPoints2( a->m_vertices, a->m_numVertices, b->m_vertices, b->m_numVertices, directionA, aTb, vertexAinAOut, vertexBinBOut, vertexBinAOut );
	}
};

template <class SHAPE_INTERFACE>
struct hkcdGskImpl : public hkcdGskBase
{
	protected:
		hkcdGsk::GetClosestPointStatus getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict verticesBinB, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output );
};

// src: PC_PDB_2019 (Geometry/Internal/Algorithms/Gsk/hkcdGskImpl.inl)
template <class SHAPE_INTERFACE>
// Q14: getClosestPointImpl keeps the handlePenetration call inside the failure branch at PDB lines 945-968 (before the 979-985 support call), transforms the simplex through a const transform reference, and computes the final distance by copying vertex A and then subtracting B.
hkcdGsk::GetClosestPointStatus hkcdGskImpl<SHAPE_INTERFACE>::getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict verticesBinB, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output )
{
	const hkTransform& aTb = input.m_aTb;
	hkPadSpu<int> dimA = dimAInOut.val();
	hkPadSpu<int> dimB = dimBInOut.val();

	hkVector4 closestPointSupport; closestPointSupport.setZero();

	// Transform B's simplex into A's space and preserve the vertex id in w.
	// src: Havok 2014.1 Common/Base/Math/Vector/hkVector4Util.inl
	hkVector4Util::transformPoints( aTb, verticesBinB, dimB, m_verticesBinA );
	m_verticesBinA[0].setXYZ_W( m_verticesBinA[0], verticesBinB[0] );
	m_verticesBinA[1].setXYZ_W( m_verticesBinA[1], verticesBinB[1] );
	m_verticesBinA[2].setXYZ_W( m_verticesBinA[2], verticesBinB[2] );

	hkSimdReal terminationEps = hkSimdReal::fromFloat( 1e-5f );

	hkcdGsk::GetClosestPointStatus result = hkcdGsk::STATUS_OK_NOT_PENTRATING;

	while ( 1 )
	{
		const hkSimdReal terminationGrowthRate = hkSimdReal::fromFloat( input.m_terminationGrowthRate );
		terminationEps.mul( terminationGrowthRate );

		ReduceDimensionResult reduceDimensionResult = reduceDimension( dimA, dimB, closestPointSupport, true );

		{
			const hkSimdReal supportLengthSquared = closestPointSupport.dot<3>( closestPointSupport );
			const hkSimdReal invSupportLength = supportLengthSquared.sqrtInverse();

			hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
			hkSimdReal dist = diff.dot<3>( closestPointSupport );
			closestPointSupport.mul( invSupportLength );
			dist.mul( invSupportLength );

			hkSimdReal terminationEpsQuad;
			terminationEpsQuad.setMul( terminationEps, terminationEps );
			terminationEpsQuad.mul( terminationEpsQuad );

			if ( reduceDimensionResult != REDUCE_DIMENSION_OK || dist < terminationEps || supportLengthSquared < terminationEpsQuad )
			{
				if ( input.m_handlePenetration.val() )
				{
					hkMonitorStream& stream = *(hkMonitorStream*)TlsGetValue( hkMonitorStream_m_instance );
					if ( stream.memoryAvailable() )
					{
						hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>( stream.getEnd() );
						h->m_commandAndMonitor = "TtPenetration";
						h->setTime();
						stream.m_end = reinterpret_cast<char*>( h + 1 );
					}
					hkVector4 handlePenetrationSupportOut;
					result = handlePenetration( shapeInterface, shapeA, shapeB, aTb, dimA, dimB, output, &handlePenetrationSupportOut );
					if ( stream.memoryAvailable() )
					{
						hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>( stream.getEnd() );
						h->m_commandAndMonitor = DAT_142c630d0;
						h->setTime();
						stream.m_end = reinterpret_cast<char*>( h + 1 );
					}
				}
				else
				{
					// The cache holds at most four vertex ids.
					if ( dimA + dimB > 4 )
					{
						if ( dimA > dimB )
						{
							dimA = 3;
							dimB = 1;
						}
						else
						{
							dimA = 1;
							dimB = 3;
						}
					}
					result = hkcdGsk::STATUS_PENETRATING;
				}
				goto END_AND_EXPORT_CACHE;
			}
		}

		hkVector4 supportA; supportA.setNeg<4>( closestPointSupport );

		hkcdVertex newVertexA;
		hkcdVertex newVertexBinB;
		hkcdVertex newVertexBinA;
		shapeInterface->hkcdGsk_Vector4ShapeInterface::getSupportingVertices( shapeA, supportA, shapeB, aTb, &newVertexA, &newVertexBinB, &newVertexBinA );
		newVertexBinA.setW( newVertexBinB );

		hkVector4 ref; ref.set( input.m_coreCollisionTolerance, terminationEps, terminationEps, terminationEps );

		hkVector4 diff; diff.setSub( newVertexA, newVertexBinA );
		hkVector4 diffA0; diffA0.setSub( newVertexA, m_verticesA[0] );
		hkVector4 diffA1; diffA1.setSub( newVertexA, m_verticesA[1] );
		hkVector4 diffA2; diffA2.setSub( newVertexA, m_verticesA[2] );
		hkVector4 diffB0; diffB0.setSub( newVertexBinA, m_verticesBinA[0] );
		hkVector4 diffB1; diffB1.setSub( newVertexBinA, m_verticesBinA[1] );
		hkVector4 diffB2; diffB2.setSub( newVertexBinA, m_verticesBinA[2] );

		hkVector4 dots;
		hkVector4Util::dot3_3vs3( closestPointSupport, diff, supportA, diffA0, closestPointSupport, diffB0, dots );
		hkVector4 dots2;
		hkVector4Util::dot3_4vs4( supportA, diffA1, supportA, diffA2, closestPointSupport, diffB1, closestPointSupport, diffB2, dots2 );

		const int mask = dots.greater( ref ).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hkVector4 ref2; ref2.setAll( terminationEps );
		hkVector4Comparison shouldIgnore = dots2.less( ref2 );

		switch ( mask )
		{
			case 1:
			case 3:
			case 5:
			case 7:
			{
				output.m_distance = dots.getComponent<0>();
				output.m_normalInA = closestPointSupport;
				result = hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG;
				goto END_AND_EXPORT_CACHE;
			}
			case 6:
			{
				if ( dots.getComponent<2>() > dots.getComponent<1>() )
				{
					goto addVertexB;
				}
			}
			case 2:
			{
				if ( shouldIgnore.anyIsSet( (hkVector4ComparisonMask::Mask)DAT_142dcaa40[dimA] ) )
				{
					goto done;
				}
				m_verticesA[dimA] = newVertexA;
				dimA++;
				break;
			}
			case 4:
			{
			addVertexB:
				if ( shouldIgnore.anyIsSet( (hkVector4ComparisonMask::Mask)DAT_142dcaa50[dimB] ) )
				{
					goto done;
				}
				m_verticesBinA[dimB] = newVertexBinA;
				dimB++;
				break;
			}
			default:
			{
			done:
				hkVector4 diff = m_verticesA[0];
				diff.sub( m_verticesBinA[0] );
				const hkSimdReal dist = diff.dot<3>( closestPointSupport );
				output.m_normalInA = closestPointSupport;
				output.m_distance = dist;
				hkVector4 pointAinA;
				if ( dimA == 1 )
				{
					pointAinA = m_verticesA[0];
				}
				else if ( dimB == 1 )
				{
					pointAinA.setAddMul( m_verticesBinA[0], closestPointSupport, dist );
				}
				else
				{
					pointAinA = m_closestPointOnEdgeA;
				}
				output.m_pointAinA = pointAinA;
				goto END_AND_EXPORT_CACHE;
			}
		}
	}

END_AND_EXPORT_CACHE:
	dimAInOut = dimA;
	dimBInOut = dimB;
	return result;
}

template hkcdGsk::GetClosestPointStatus hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPointImpl(const hkcdGsk_Vector4ShapeInterface*, const void*, const void*, const hkcdGsk::GetClosestPointInput&, const hkVector4* __restrict, hkPadSpu<int>&, hkPadSpu<int>&, hkcdGsk::GetClosestPointOutput&);
}   // namespace f4m_141517a30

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

// @f4 0x14151a9a0
// hkcdGsk_Vector4ShapeInterface::getSupportingVertices   hkcdgsk.cpp:47
namespace f4m_14151a9b0 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// A position with a 16-bit id in .w.
// src: Havok 2014.1.0 Geometry/Internal/Types/hkcdVertex.h (class hkcdVertex); PC_PDB_2019
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline const hkcdVertex& operator=( const hkcdVertex& p ) { assign(p); return *this; }
		__forceinline void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGskBase
{
// Interface the GSK algorithm queries for support vertices. src: PC_PDB_2019
class ShapeInterface
{
public:
	virtual ~ShapeInterface();
};
}

// A point cloud given as vertices padded to a multiple of four. src: PC_PDB_2019
struct hkcdGsk_Vector4Shape
{
	const hkcdVertex* m_vertices;
	int m_numVertices;
};

// src: PC_PDB_2019
struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
	virtual void getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA,
		const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut,
		hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const;
};

// Furthest vertices of two point clouds along directionA (A) and -directionA (B, in B's space).
// src: Havok 2014.1.0 Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl:294 (hkcdSupportingVertexPoints2), verbatim
__forceinline void hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	hkVector4Parameter directionA, const hkTransform& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4* __restrict vertexBinAOut)
{
	hkVector4 negDir; negDir.setNeg<4>(directionA);
	hkVector4 directionB; directionB._setRotatedInverseDir(aTb.getRotation(), negDir);

	hk4xVector4 bestVertA; bestVertA.moveLoad(fvA);
	hk4xVector4 bestVertB; bestVertB.moveLoad(fvB);

	hk4xSingle directionAVec; directionAVec.setVector(directionA);
	hk4xSingle directionBVec; directionBVec.setVector(directionB);

	hk4xReal bestDotA; bestDotA.setDot<3>(directionAVec, bestVertA);
	hk4xReal bestDotB; bestDotB.setDot<3>(directionBVec, bestVertB);

	fvA += 4;
	fvB += 4;

	int a = numVerticesA - 4;
	int b = numVerticesB - 4;

	int maxNum = hkMath::min2(a, b);

	while (maxNum > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xVector4 vertB; vertB.moveLoad(fvB);

		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);

		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);

		hk4xMask compA; dotA.greater(bA, compA);
		hk4xMask compB; dotB.greater(bB, compB);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while (a > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xMask compA; dotA.greater(bA, compA);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);

		fvA += 4;
		a -= 4;
	}

	while (b > 0)
	{
		hk4xVector4 vertB; vertB.moveLoad(fvB);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);
		hk4xMask compB; dotB.greater(bB, compB);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvB += 4;
		b -= 4;
	}

	hkVector4 bestA;
	{
		hkVector4Comparison cmp1gt0 = bestDotA.getReal<1>().greater(bestDotA.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotA.getReal<3>().greater(bestDotA.getReal<2>());

		hkSimdReal bestDotA01; bestDotA01.setSelect(cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>());
		hkVector4 bestVertA01; bestVertA01.setSelect(cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>());
		hkSimdReal bestDotA23; bestDotA23.setSelect(cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>());
		hkVector4 bestVertA23; bestVertA23.setSelect(cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>());

		hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
		bestA.setSelect(a01GTa23, bestVertA01, bestVertA23);
	}
	hkVector4 bestB;
	{
		hkVector4Comparison cmp1gt0 = bestDotB.getReal<1>().greater(bestDotB.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotB.getReal<3>().greater(bestDotB.getReal<2>());

		hkSimdReal bestDotB01; bestDotB01.setSelect(cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>());
		hkVector4 bestVertB01; bestVertB01.setSelect(cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>());
		hkSimdReal bestDotB23; bestDotB23.setSelect(cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>());
		hkVector4 bestVertB23; bestVertB23.setSelect(cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>());

		hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
		bestB.setSelect(b01GTb23, bestVertB01, bestVertB23);
	}

	vertexBinAOut->_setTransformedPos(aTb, bestB);
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}

// src: PC_PDB_2019 0x14151a9b0
void hkcdGsk_Vector4ShapeInterface::getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA,
	const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const
{
	const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
	const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
	hkcdSupportingVertexPoints2(a->m_vertices, a->m_numVertices, b->m_vertices, b->m_numVertices,
		directionA, aTb, vertexAinAOut, vertexBinBOut, vertexBinAout);
}
}   // namespace f4m_14151a9b0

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
