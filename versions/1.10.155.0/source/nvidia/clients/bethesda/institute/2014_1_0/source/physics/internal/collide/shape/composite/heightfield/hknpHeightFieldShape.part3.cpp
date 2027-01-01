#include "f4_common.h"
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1414e6240
// hknpHeightFieldShape::buildSurfaceGeometry   hknpheightfieldshape.cpp:890
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414e6250 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector, Common/Base/Types/Geometry/Aabb
// (the shared hkPlanarPrelude.h carries the hkVector4f, hkSimdFloat32,
// hkVector4fComparison, hkAabb and hkArray declarations used below)

// src: PDB 1.10.155 (class, member, method, parameter and enumeration names and layouts)


struct hknpCdBody;
struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hknpShapeCollector;
struct hkDiagonalizedMassProperties;
struct hknpShapeKeyMask;
struct hknpSolverInfo;
class hkRefCountedProperties;
class hkcdVertex;
class hknpCollisionQueryCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
class hknpShapeSignals;
namespace hkcdGsk
{
struct Cache;
}

// src: PDB 1.10.155 (class, nested type, members)
struct hkGeometry : public hkReferencedObject
{
public:
	struct Triangle
	{
		// src: Havok 2014.1.0 hkGeometry.h:38, hkTraitIsPod.h:56 HK_DECLARE_POD_TYPE
		hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

		void set(int a, int b, int c, int material)
		{
			m_a = a;
			m_b = b;
			m_c = c;
			m_material = material;
		}

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

// src: PDB 1.10.155 (class template)
template <typename T>
struct hkBlockStream
{
	struct Writer;
};

// src: PDB 1.10.155 (class, enumeration name)
struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		HEIGHT_FIELD = 9,
		INVALID = 21,
	};
};

// src: PDB 1.10.155 (class, enumeration name)
struct hknpCollisionDispatchType
{
	enum Enum
	{
		DISPATCH_UNKNOWN = 0,
	};
};

// src: PDB 1.10.155 (class, base, virtual slots 4 to 29 in descending overload-group order, parameter names, members)
class hknpShape : public hkReferencedObject
{
public:
	struct SdfQuery;
	struct SdfContactPoint;
	struct GetShapeKeysConfig;
	struct MassConfig;
	enum ConvexRadiusDisplayMode
	{
		CONVEX_RADIUS_DISPLAY_NONE = 0,
		CONVEX_RADIUS_DISPLAY_PLANAR = 1,
		CONVEX_RADIUS_DISPLAY_ROUNDED = 2,
	};

	struct BuildSurfaceGeometryConfig
	{
		ConvexRadiusDisplayMode m_radiusMode;
		hkBool m_storeShapeKeyInTriangleMaterial;
		hknpShapeKeyMask* m_shapeKeyMask;
		int m_levelOfDetail;
	};

	enum FlagsEnum
	{
		FLAGS_UNKNOWN = 0,
	};

	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
	virtual hknpShapeSignals* getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, hkcdVertex* verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* vertexBufferOut) const;
	virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(const hknpShape::SdfQuery& query, hknpShape::SdfContactPoint* contactsOut) const;
	virtual int getSignedDistanceContacts(const hknpCdBody& body, float t, int a, hkBlockStream<hknpShape::SdfContactPoint>::Writer& writer) const;
	virtual hknpShapeKeyMask* createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const;
	virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const hknpPointQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;
	virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(const hknpShape::MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;
	virtual void checkConsistency() const;

	hkFlags<FlagsEnum, unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned __int64 unk28;
};

// src: PDB 1.10.155 (class, base, members)
class hknpCompositeShape : public hknpShape
{
public:
	unsigned __int64 unk30;
	unsigned __int64 unk38;
	unsigned __int64 unk40;
	unsigned __int64 unk48;
	unsigned __int64 unk50;
	unsigned int m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class, members)
struct hknpMinMaxQuadTree
{
	struct MinMaxLevel;

	hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
	hkVector4f m_offset;
	float m_multiplier;
	float m_invMultiplier;
	unsigned __int64 unk28;
};

// src: PDB 1.10.155 (class, base, virtual slots 30 to 31, parameter names, members)
class hknpHeightFieldShape : public hknpCompositeShape
{
public:
	virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, unsigned short* shapeTag, unsigned int* triangleFlip) const = 0;
	virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* minOut, hkVector4f* maxOut) const;
	hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;

	hkAabb m_aabb;
	hkVector4f m_floatToIntScale;
	hkVector4f m_intToFloatScale;
	int m_intSizeX;
	int m_intSizeZ;
	int m_numBitsX;
	int m_numBitsZ;
	hknpMinMaxQuadTree m_minMaxTree;
	int m_minMaxTreeCoarseness;
	hkBool m_includeShapeKeyInSdfContacts;
	unsigned __int64 unke8;
};

namespace hknpHeightFieldShapeUtils
{
// src: PDB 1.10.155 (class, members)
struct QuadTreeWalkerStackElement
{
	hkAabb m_aabb;
	int m_level;
	int m_x;
	int m_z;
	float m_minSquaredDist;
};

// src: PDB 1.10.155 (class, methods)
struct NoCacheT
{
	void clear() { }
	bool get(int, int, hkVector4f*, unsigned short*, unsigned int*) const { return false; }
	void put(int, int, const hkVector4f&, unsigned short, unsigned int) { }
};

// src: PDB 1.10.155 (class template, members, methods)
template <typename ShapeType, typename CacheType>
struct QuadCollector
{
	QuadCollector(const ShapeType* obj) : m_obj(obj) { }

	void collect4Heights(int x, int z, hkVector4f* heights, unsigned short* shapeTag, unsigned int* triangleFlip)
	{
		if (!m_cache.get(x, z, heights, shapeTag, triangleFlip))
		{
			m_obj->getQuadInfoAt(x, z, heights, shapeTag, triangleFlip);
			m_cache.put(x, z, *heights, *shapeTag, *triangleFlip);
		}
	}

	const ShapeType* m_obj;
	CacheType m_cache;
};

// src: PDB 1.10.155 (class template, base, members, methods)
template <typename ShapeType, typename CacheType>
struct TriangleEvaluator : QuadCollector<ShapeType, CacheType>
{
	TriangleEvaluator(const ShapeType* obj) : QuadCollector<ShapeType, CacheType>(obj) { }

	void gatherHeightsAndInfo(int x, int z)
	{
		this->collect4Heights(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
	}

	hkVector4f m_heights;
	unsigned short m_shapeTag;
	unsigned int m_triangleFlip;
};

}

namespace hknpHeightFieldShapeUtils
{
// src: PC_PDB_2019 (hknpHeightFieldShapeUtils::rayCastFindStartCell, the QuadTreeWalkerStackElement overload, inlined in
// QuadTreeWalker<0,0>::QuadTreeWalker 0x1414f8b20; locals x1, z1, x2, z2, leadingEqualBitsX/Z, level, x, z, gridSize)
// @f4-second-body 0x1414e7e20
__forceinline void rayCastFindStartCell(QuadTreeWalkerStackElement& element, const hkVector4f& posA, const hkVector4f& posB, int sizeX, int sizeZ, hkReal minY, hkReal maxY)
{
	int x1 = hkMath::clamp(int(posA(0)), 0, sizeX - 1);
	int z1 = hkMath::clamp(int(posA(2)), 0, sizeZ - 1);
	int x2 = hkMath::clamp(int(posB(0)), 0, sizeX - 1);
	int z2 = hkMath::clamp(int(posB(2)), 0, sizeZ - 1);
	unsigned int leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
	unsigned int leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
	int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
	int x = x1 >> level;
	int z = z1 >> level;
	int gridSize = 1 << level;
	element.m_level = level;
	element.m_x = x;
	element.m_z = z;
	element.m_aabb.m_min.set(hkReal(x * gridSize), minY, hkReal(z * gridSize), 0.0f);
	element.m_aabb.m_max.set(hkReal((x + 1) * gridSize), maxY, hkReal((z + 1) * gridSize), 0.0f);
}
}

// src: PC_PDB_2019 0x1417c4600 (name and signature; called by descendQuadTreeWithAabb<1> 0x1414f64b0)
class hknpQueryAabbNmpUtil
{
public:
	static hkBool32 checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& aabb, hkAabb* nmpInOut);
};

namespace hknpHeightFieldShapeUtils
{
// src: PC_PDB_2019 0x1414f51d0 (descendQuadTreeWithAabb<0>; parameter order from the listing, shape as the verified
// sibling descendQuadTreeWithRay, work\1414e7880\final.cpp)
// @f4-second-body 0x1414f51d0
template <int N>
__forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb, const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel, const hkAabb& intAabb, hkAabb* nmpInOut)
{
		(*stackSize)--;

		hkVector4f center;
		aabb.getCenter(center);

		hkVector4fComparison mask0; mask0.set(hkVector4ComparisonMask::MASK_NONE);
		hkVector4fComparison mask1; mask1.set(hkVector4ComparisonMask::MASK_X);
		hkVector4fComparison mask2; mask2.set(hkVector4ComparisonMask::MASK_XZ);
		hkVector4fComparison mask3; mask3.set(hkVector4ComparisonMask::MASK_Z);

		hkAabb aabb0;
		aabb0.m_min.setSelect(mask0, center, aabb.m_min);
		aabb0.m_max.setSelect(mask0, aabb.m_max, center);
		aabb0.m_min.setComponent<1>(minY.getComponent<0>());
		aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

		hkAabb aabb1;
		aabb1.m_min.setSelect(mask1, center, aabb.m_min);
		aabb1.m_max.setSelect(mask1, aabb.m_max, center);
		aabb1.m_min.setComponent<1>(minY.getComponent<1>());
		aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

		hkAabb aabb2;
		aabb2.m_min.setSelect(mask2, center, aabb.m_min);
		aabb2.m_max.setSelect(mask2, aabb.m_max, center);
		aabb2.m_min.setComponent<1>(minY.getComponent<2>());
		aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

		hkAabb aabb3;
		aabb3.m_min.setSelect(mask3, center, aabb.m_min);
		aabb3.m_max.setSelect(mask3, aabb.m_max, center);
		aabb3.m_min.setComponent<1>(minY.getComponent<3>());
		aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

		if (N)
		{
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb0, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb0;
			}
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb1, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb1;
			}
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb2, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb2;
			}
			if (hknpQueryAabbNmpUtil::checkOverlapWithNmp(intAabb, aabb3, nmpInOut))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb3;
			}
		}
		else
		{
			if (aabb0.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb0;
			}
			if (aabb1.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2;
				newElement.m_aabb = aabb1;
			}
			if (aabb2.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2 + 1;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb2;
			}
			if (aabb3.overlaps(intAabb))
			{
				QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
				newElement.m_level = nextlevel;
				newElement.m_x = x * 2;
				newElement.m_z = z * 2 + 1;
				newElement.m_aabb = aabb3;
			}
		}
	}
}

namespace
{
enum ENodeEval
{
	NODE_EMPTY = 0,
	NODE_INNER = 1,
	NODE_LEAF = 2,
};

// src: PDB 1.10.155 (class template, members, methods, parameter names)
template <int A, int B>
struct QuadTreeWalker
{
	QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4f& posA, const hkVector4f& posB);

	__forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top()
	{
		return m_stack[m_stackSize - 1];
	}

	// src: PC_PDB_2019 0x1414fa960
// @f4-second-body 0x1414fa960
	__forceinline ENodeEval evalTop()
	{
		if (top().m_level == 0)
		{
			if (top().m_x < m_hfShape->m_intSizeX && top().m_z < m_hfShape->m_intSizeZ)
			{
				m_eval.gatherHeightsAndInfo(top().m_x, top().m_z);
				m_cornerLeafHeights = m_eval.m_heights;
				m_shapeTag = m_eval.m_shapeTag;
				m_triangleFlip = m_eval.m_triangleFlip;
				return NODE_LEAF;
			}
			return NODE_EMPTY;
		}
		return NODE_INNER;
	}

	// src: PC_PDB_2019 0x1414fa340
// @f4-second-body 0x1414fa340
	__forceinline void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut)
	{
		minYOut->setAll(top().m_aabb.m_min.getComponent<1>());
		maxYOut->setAll(top().m_aabb.m_max.getComponent<1>());
		int nextlevel = top().m_level - 1;
		if (nextlevel >= m_hfShape->m_minMaxTreeCoarseness)
		{
			m_hfShape->getCoarseMinMax(nextlevel, top().m_x, top().m_z, minYOut, maxYOut);
			switch (rotOffset)
			{
			case 1:
				minYOut->setPermutation<hkVectorPermutation::YZWX>(*minYOut);
				maxYOut->setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
				break;
			case 2:
				minYOut->setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
				maxYOut->setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
				break;
			case 3:
				minYOut->setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
				maxYOut->setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
				break;
			}
		}
	}

	// src: PC_PDB_2019 0x1414fb8e0
// @f4-second-body 0x1414fb8e0
	__forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* getNextLeafAabb(const hkAabb& queryAabb, hkAabb* __restrict nmp)
	{
		hkVector4f maxY;
		hkVector4f minY;
		while (m_stackSize)
		{
			switch (evalTop())
			{
			case NODE_LEAF:
				m_stackSize--;
				return &m_stack[m_stackSize];
			case NODE_EMPTY:
				m_stackSize--;
				continue;
			case NODE_INNER:
				break;
			}
			calcNextMinMax(0, &minY, &maxY);
			hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(m_stack, &m_stackSize, top().m_aabb, minY, maxY, top().m_x, top().m_z, top().m_level - 1, queryAabb, nmp);
		}
		return 0;
	}

	hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];
	int m_stackSize;
	const hknpHeightFieldShape* m_hfShape;
	hkVector4f m_cornerLeafHeights;
	unsigned short m_shapeTag;
	unsigned int m_triangleFlip;
	hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_eval;
};
// src: PC_PDB_2019 0x1414f8b20
// @f4-second-body 0x1414f8b20
template <int A, int B>
QuadTreeWalker<A, B>::QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4f& posA, const hkVector4f& posB)
	: m_eval(shape)
{
	m_hfShape = shape;
	hkAabb intAabb;
	intAabb.m_min.setMul(m_hfShape->m_aabb.m_min, shape->m_floatToIntScale);
	intAabb.m_max.setMul(m_hfShape->m_aabb.m_max, shape->m_floatToIntScale);
	hknpHeightFieldShapeUtils::rayCastFindStartCell(m_stack[0], posA, posB, shape->m_intSizeX, shape->m_intSizeZ, intAabb.m_min.getComponent<1>(), intAabb.m_max.getComponent<1>());
	m_stack[0].m_minSquaredDist = 0.0f;
	m_stackSize = 1;
}
}

// src: PC_PDB_2019 0x1414e6250
hkResult hknpHeightFieldShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const
{

	hkVector4f m; m.set(hkReal(m_intSizeX), 0.0f, hkReal(m_intSizeZ), 0.0f);
	QuadTreeWalker<0, 0> quadTreeWalker(this, hkVector4f::getZero(), m);

	hkAabb testAabb;
	hkVector4fComparison mask[4];
	mask[0].set(hkVector4ComparisonMask::MASK_NONE);
	mask[1].set(hkVector4ComparisonMask::MASK_X);
	mask[2].set(hkVector4ComparisonMask::MASK_Z);
	mask[3].set(hkVector4ComparisonMask::MASK_XZ);

	testAabb.setFull();

	while (hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement* leaf = quadTreeWalker.getNextLeafAabb(testAabb, 0))
	{
		hkGeometry::Triangle tri;
		const int start = geometryOut->m_vertices.getSize();
		tri.m_a = start;
		for (int i = 0; i < 4; i++)
		{
			hkVector4f& v = geometryOut->m_vertices.expandOne();
			v.setSelect(mask[i], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
			v.setComponent<1>(quadTreeWalker.m_cornerLeafHeights.getComponent(i));
			v.mul(m_intToFloatScale);
		}
		if (quadTreeWalker.m_triangleFlip)
		{
			tri.m_b = start + 3; tri.m_c = start + 1; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
			tri.m_b = start + 2; tri.m_c = start + 3; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
		}
		else
		{
			tri.m_b = start + 2; tri.m_c = start + 1; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
			tri.m_a = start + 1; tri.m_b = start + 2; tri.m_c = start + 3; tri.m_material = quadTreeWalker.m_shapeTag;
			geometryOut->m_triangles.expandOne() = tri;
		}
	}
	return HK_SUCCESS;
}
}   // namespace f4m_1414e6250
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414e8510
// hknpHeightFieldShape_getCellMinMax   hknpheightfieldshape.cpp:383
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414e8520 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void *m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                             const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                             class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                                const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                               const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                               const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                               hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
  public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo &);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

struct hknpQueryAabbNmpUtil {
    static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child, hkAabb *nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb &query, const hkAabb &child, hkAabb *nmp) {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        hkVector4fComparison upper = child.m_min.lessEqual(query.m_max);
        hkVector4fComparison lower = query.m_min.lessEqual(child.m_max);
        hkVector4fComparison mask;
        mask.setAnd(lower, upper);
        return mask.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
__forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                                           const hkAabb &aabb, const hkVector4f &minY, const hkVector4f &maxY,
                                           int x, int z, int nextlevel, const hkAabb &intAabb,
                                           hkAabb *nmpInOut) {
    --stackSize;
    hkVector4f center;
    const hkVector4f lower = aabb.m_min;
    const hkVector4f upper = aabb.m_max;
    aabb.getCenter(center);
    hkVector4fComparison masks[4];
    hkAabb aabb0, aabb1, aabb2, aabb3;
    masks[3].set(hkVector4ComparisonMask::MASK_Z);
    masks[2].set(hkVector4ComparisonMask::MASK_XZ);
    masks[1].set(hkVector4ComparisonMask::MASK_X);
    masks[0].set(hkVector4ComparisonMask::MASK_NONE);
    aabb0.m_min.setSelect(masks[0], center, lower);
    aabb0.m_max.setSelect(masks[0], upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.setSelect(masks[1], center, lower);
    aabb1.m_max.setSelect(masks[1], upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.setSelect(masks[2], center, lower);
    aabb2.m_max.setSelect(masks[2], upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.setSelect(masks[3], center, lower);
    aabb3.m_max.setSelect(masks[3], upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut)) {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
template <int Mode, int Cache> struct QuadTreeWalker {
    __forceinline QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &queryAabb, hkAabb *nmp);
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape *shape;
        QuadInfo quad;
        inline const QuadInfo &get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

template <>
__forceinline QuadTreeWalkerStackElement *QuadTreeWalker<0, 0>::getNextLeafAabb(const hkAabb &queryAabb,
                                                                                hkAabb *nmp) {
    while (m_stackSize) {
        const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
                const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
                m_quad = quad;
                return &m_stack[--m_stackSize];
            }
            --m_stackSize;
            continue;
        }
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        const QuadTreeWalkerStackElement &current = (m_stack + m_stackSize)[-1];
        if (current.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
            m_shape->getMinMax(current.m_level - 1, current.m_x, current.m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, queryAabb, nmp);
    }
    return 0;
}

extern void QuadTreeWalker_ctor(QuadTreeWalker<0, 0> *, const hknpHeightFieldShape *, const hkVector4f &,
                          const hkVector4f &);

// src: REASONED height bounds for a height field cell
void hknpHeightFieldShape_getCellMinMax_f(const hknpHeightFieldShape *shape, int x, int z, int level, int gridSize,
                   hkSimdFloat32 &minHeight, hkSimdFloat32 &maxHeight) {
    QuadTreeWalker<0, 0> walker;
    {
        hkVector4f extent;
        extent.set(float(shape->m_intSizeX), 0.f, float(shape->m_intSizeZ), 0.f);
        QuadTreeWalker_ctor(&walker, shape, hkVector4f::getConstant<HK_QUADREAL_0>(), extent);
    }
    if (level >= 0) {
        walker.m_stack[walker.m_stackSize - 1].m_x = x;
        walker.m_stack[walker.m_stackSize - 1].m_z = z;
        walker.m_stack[walker.m_stackSize - 1].m_level = level;
        walker.m_stack[walker.m_stackSize - 1].m_aabb.m_min.set(x * float(gridSize), 0.f, z * float(gridSize),
                                                                0.f);
        walker.m_stack[walker.m_stackSize - 1].m_aabb.m_max.set((x + 1) * float(gridSize), 1.f,
                                                                (z + 1) * float(gridSize), 0.f);
    }
    minHeight = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    maxHeight = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkAabb query;
    query.setFull();
    while (walker.getNextLeafAabb(query, 0)) {
        const hkVector4f &heights = walker.m_quad.m_heights;
        minHeight.setMin(minHeight, heights.horizontalMin<4>());
        maxHeight.setMax(maxHeight, heights.horizontalMax<4>());
    }
}
}   // namespace f4m_1414e8520
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e8c40
// hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate<0>   hknpheightfieldshape.cpp:765
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414e8c50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f


struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  void *m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                unsigned int, hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &, const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                              const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &, const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *, hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
  virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape {
public:
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &bvToWorld, const hkAabb &aabb, hkAabb &aabbOut);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask;
  mask.m_mask =
      _mm_cmplt_ps(_mm_shuffle_ps(left.m_quad, left.m_quad, 0), _mm_shuffle_ps(right.m_quad, right.m_quad, 0));
  hkVector4f hi;
  hi.m_quad = _mm_or_ps(_mm_and_ps(mask.m_mask, right.m_quad), _mm_andnot_ps(mask.m_mask, left.m_quad));
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
                                const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
                                const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
                                const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  aabb.getCenter(center);
  const hkVector4f scale = intToFloatScale;
  for (int i = 0; i < 4; ++i) {
    hkVector4f childMin, childMax;
    childMin.setSelect(mask[i], center, aabb.m_min);
    childMax.setSelect(mask[i], aabb.m_max, center);
    childMin.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_min = childMin;
    childMax.setComponent<1>(maxY.getComponent(i));
    subAabb[i].m_max = childMax;
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, scale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, scale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.m_quad = _mm_add_ps(cvxHalfExtent.m_quad, scaledAabb.m_max.m_quad);
    hkVector4f nearest;
    nearest.setMin(upper, cvxCenter);
    nearest.setMax(scaledAabb.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  // Push the nearest child last so the next pop visits it first.
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA, const hkVector4f &posB);
  QuadTreeWalkerStackElement m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  struct QuadInfo {
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
  } m_quad;
  struct QuadCollector {
    const hknpHeightFieldShape *shape;
    QuadInfo quad;
    inline void get(int x, int z) {
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
    }
  } m_collector;
  enum NodeType { Outside, Internal, Leaf };
  __forceinline NodeType classify(const QuadTreeWalkerStackElement &node) {
    if (node.m_level == 0) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        m_collector.get(node.m_x, node.m_z);
        m_quad.m_heights = m_collector.quad.m_heights;
        m_quad.m_shapeTag = m_collector.quad.m_shapeTag;
        m_quad.m_flip = m_collector.quad.m_flip;
        return Leaf;
      } else {
        return Outside;
      }
    }
    return Internal;
  }

  __forceinline bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                                             const hkTransformf &heightfieldToWorld,
                                                             int minLevel, const hkVector4f &center,
                                                             const hkVector4f &halfExtent,
                                                             const hkSimdFloat32 &maxSquaredDist,
                                                             hkSimdFloat32 &distanceOut) {
    hkSimdFloat32 best = maxSquaredDist;
    bool found = false;
    while (m_stackSize) {
      const QuadTreeWalkerStackElement &node = m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1];
      const QuadTreeWalker::NodeType type = classify(node);
      if (type == QuadTreeWalker::Leaf || node.m_level <= minLevel) {
        hkAabb box = (m_stack + m_stackSize)[-1].m_aabb;
        if (type == QuadTreeWalker::Leaf) {
          box.m_min.setComponent<1>(m_quad.m_heights.horizontalMin<4>());
          box.m_max.setComponent<1>(m_quad.m_heights.horizontalMax<4>());
        }

        box.m_min.mul(intToFloatScale);
        box.m_max.mul(intToFloatScale);
        hkAabb world;
        if (Mode)
          hkAabbUtil::calcAabb(heightfieldToWorld, box, world);
        const hkAabb &chosen = Mode ? world : box;
        hkAabb expanded;
        expanded.m_min.setSub(chosen.m_min, halfExtent);
        expanded.m_max.setAdd(halfExtent, chosen.m_max);
        hkVector4f nearest;
        nearest.m_quad = _mm_min_ps(expanded.m_max.m_quad, center.m_quad);
        nearest.m_quad = _mm_max_ps(expanded.m_min.m_quad, nearest.m_quad);
        nearest.m_quad = _mm_sub_ps(nearest.m_quad, center.m_quad);
        hkSimdFloat32 distance = nearest.lengthSquared<3>();
        if (distance < best) {
          best = distance;
          found = true;
          if (distance.isLessEqualZero())
            break;
        }
        --m_stackSize;
      } else if (type == QuadTreeWalker::Outside) {
        --m_stackSize;
      } else {
        hkVector4f maxY, minY;
        minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
        maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
        if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
          m_shape->getMinMax(node.m_level - 1, m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_x,
                             m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_z, &minY, &maxY);
        const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
        hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<Mode>(
            m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
            parent.m_level - 1, best, halfExtent, center, intToFloatScale, heightfieldToWorld);
      }
    }
    distanceOut = best;
    return found;
  }
};

} // namespace
// src: REASONED height-field distance estimate with an identity transform
unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_f(const hknpHeightFieldShape *shape, const hkTransformf &heightfieldToWorld,
                       const hkAabb &bounds, int minLevel, const hkVector4f &center,
                       const hkVector4f &halfExtent, const hkSimdFloat32 &maxSquaredDist,
                       hkSimdFloat32 *distanceOut) {
  QuadTreeWalker<0, 0> walker(shape, bounds.m_min, bounds.m_max);
  return walker.calcClosestDistanceSquaredLowerEstimate(shape->m_intToFloatScale, heightfieldToWorld, minLevel,
                                                        center, halfExtent, maxSquaredDist, *distanceOut);
}
}   // namespace f4m_1414e8c50
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414e9320
// hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate<1>   hknpheightfieldshape.cpp:765
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414e9330 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();

    hkUint64 m_unk08, m_unk10, m_unk18, m_unk20, m_unk28, m_unk30, m_unk38, m_unk40, m_unk48, m_unk50, m_unk58;
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

    hkVector4 m_aabbMin;
    hkVector4 m_aabbMax;
    hkVector4 m_floatToIntScale;
    hkVector4 m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hkUint64 m_minMaxTree[6];
    int m_minMaxTreeCoarseness;
};

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minDistSq;
    };
}

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

namespace hknpHeightFieldShapeUtils
{
    __forceinline void pushChildren(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb* children, const hkVector4* distances,
        const hkSimdReal& maxDistSq, int level, int x, int z)
    {
        for (int i = 0; i < 4; i++)
        {
            hkSimdReal d; d = distances[i].getComponent<0>();
            if (d <= maxDistSq)
            {
                const int index = distances[i].getInt16W();
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                d.store<1, HK_IO_NATIVE_ALIGNED>(&e.m_minDistSq);
                e.m_level = level;

                const int offsetX = ((index + 1) >> 1) & 1;
                const int offsetZ = (index >> 1) & 1;
                e.m_x = x * 2 + offsetX;
                e.m_z = z * 2 + offsetZ;
                e.m_aabb.m_min = children[index].m_min;
                e.m_aabb.m_max = children[index].m_max;
            }
        }
    }

    __forceinline hkVector4Comparison lessX(const hkVector4& a, const hkVector4& b)
    {
        hkVector4Comparison mask;
        mask = a.getComponent<0>().less(b.getComponent<0>());
        return mask;
    }

    // Puts the vector with the larger x component first.
    __forceinline void sortPair(hkVector4& a, hkVector4& b)
    {
        const hkVector4 oldA = a;
        const hkVector4 oldB = b;
        hkVector4Comparison mask;
        mask = lessX(oldA, oldB);
        a.setSelect(mask, oldB, oldA);
        b.setSelect(mask, oldA, oldB);
    }

    // Sorts four vectors by their x component, largest first.
    __forceinline void sortDescending(hkVector4& a, hkVector4& b, hkVector4& c, hkVector4& d)
    {
        sortPair(a, c);
        sortPair(b, d);
        sortPair(a, b);
        sortPair(c, d);
        sortPair(b, c);
    }

    template <int N>
    __forceinline void descendQuadTreeWithClosestPoint(
        QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& parent,
        const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
        hkSimdRealParameter maxDistSq, hkVector4Parameter center, hkVector4Parameter halfExtents,
        const hkVector4& intToFloatScale, const hkTransform& shapeToWorld)
    {
        hkVector4Comparison mask[4];
        mask[0].set(hkVector4ComparisonMask::MASK_NONE);
        mask[1].set(hkVector4ComparisonMask::MASK_X);
        mask[2].set(hkVector4ComparisonMask::MASK_XZ);
        mask[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4 mid; mid.setAdd(parent.m_max, parent.m_min);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkAabb children[4];
        hkVector4 distances[4];
        for (int i = 0; i < 4; i++)
        {
            children[i].m_min.setSelect(mask[i], mid, parent.m_min);
            children[i].m_max.setSelect(mask[i], parent.m_max, mid);
            children[i].m_min.setComponent<1>(minY.getComponent(i));
            children[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaled;
            scaled.m_min = children[i].m_min;
            scaled.m_max = children[i].m_max;
            scaled.m_min.mul(intToFloatScale);
            scaled.m_max.mul(intToFloatScale);
            hkAabb transformed;
            hkAabbUtil::calcAabb(shapeToWorld, scaled, transformed);

            transformed.m_max.add(halfExtents);
            transformed.m_min.sub(halfExtents);
            hkVector4 closest;
            closest.setMin(transformed.m_max, center);
            closest.setMax(transformed.m_min, closest);
            closest.sub(center);

            distances[i].setAll(closest.lengthSquared<3>());
            distances[i].setInt24W(i);
        }

        // Farthest child first, so that the nearest one is on top of the stack.
        sortDescending(distances[0], distances[1], distances[2], distances[3]);

        pushChildren(stack, stackSize, children, distances, maxDistSq, level, x, z);
    }
}

namespace
{
    struct QuadEvaluator
    {
        void getQuadInfoAt(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_quadHeights, &m_quadShapeTag, &m_quadTriangleFlip);
        }

        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
    };

    template <int A, int B>
    class QuadTreeWalker
    {
    public:
        typedef hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement Element;

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);

        __forceinline void descend(const hkAabb& parent, const hkVector4& minY, const hkVector4& maxY, int level, int x, int z,
            const hkSimdReal& maxDistSq, const hkVector4& center, const hkVector4& halfExtents, const hkVector4& intToFloatScale,
            const hkTransform& shapeToWorld)
        {
            hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                m_stack, m_stackSize, parent, minY, maxY, level, x, z,
                maxDistSq, center, halfExtents, intToFloatScale, shapeToWorld);
        }

        void pop() { m_stackSize--; }
        Element& top() { return m_stack[m_stackSize - 1]; }

        int evalTop(hkLong offset, int& level)
        {
            level = hkAddByteOffsetConst(m_stack, offset)->m_level;
            if (level == 0)
            {
                if (hkAddByteOffsetConst(m_stack, offset)->m_x < m_shape->m_intSizeX && hkAddByteOffsetConst(m_stack, offset)->m_z < m_shape->m_intSizeZ)
                {
                    m_evaluator.getQuadInfoAt(hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z);
                    m_quadHeights = m_evaluator.m_quadHeights;
                    m_quadShapeTag = m_evaluator.m_quadShapeTag;
                    m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
                    return 2;
                }
                return 0;
            }
            return 1;
        }

        void calcNextMinMax(int level, hkLong offset, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, hkAddByteOffsetConst(m_stack, offset)->m_x, hkAddByteOffsetConst(m_stack, offset)->m_z, &minY, &maxY);
            }
        }

        // Byte offset of the top element in the stack.
        hkLong topOffset() const { return m_stackSize * sizeof(Element) - sizeof(Element); }

        __forceinline hkBool32 calcClosestDistanceSquaredLowerEstimate(const hkTransform& heightfieldToWorld, const hkVector4& intToFloatScale, int level,
            const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut)
        {
            hkSimdReal maxCurrentSquaredDist = maxSquaredDist;
            bool res = false;

            while (m_stackSize)
            {
                int nodeLevel;
                const int nodeEval = evalTop(topOffset(), nodeLevel);
                hkAabb scaledAabb;
                hkAabb scaledAabbWs;
                if (nodeEval == 2 || nodeLevel <= level)
                {
                    scaledAabb.m_min = top().m_aabb.m_min;
                    scaledAabb.m_max = top().m_aabb.m_max;
                    if (nodeEval == 2)
                    {
                        scaledAabb.m_min.setComponent<1>(m_quadHeights.horizontalMin<4>());
                        scaledAabb.m_max.setComponent<1>(m_quadHeights.horizontalMax<4>());
                    }
                    scaledAabb.m_min.mul(intToFloatScale);
                    scaledAabb.m_max.mul(intToFloatScale);
                    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
                    scaledAabbWs.m_max.add(queryHalfExtents);
                    scaledAabbWs.m_min.sub(queryHalfExtents);
                    hkVector4 closest;
                    closest.setMin(scaledAabbWs.m_max, queryCenter);
                    closest.setMax(scaledAabbWs.m_min, closest);
                    closest.sub(queryCenter);
                    const hkSimdReal dist = closest.lengthSquared<3>();
                    if (dist < maxCurrentSquaredDist)
                    {
                        maxCurrentSquaredDist = dist;
                        res = true;
                        if (dist.isLessEqualZero())
                        {
                            break;
                        }
                    }
                    pop();
                }
                else if (nodeEval == 0)
                {
                    pop();
                }
                else
                {
                    hkVector4 minY; minY.setBroadcast<1>(top().m_aabb.m_min);
                    hkVector4 maxY; maxY.setBroadcast<1>(top().m_aabb.m_max);

                    const int childLevel = nodeLevel - 1;
                    calcNextMinMax(childLevel, topOffset(), minY, maxY);

                    const int nextLevel = top().m_level - 1;
                    const int z = top().m_z;
                    const int x = top().m_x;
                    const hkAabb& parent = top().m_aabb;
                    pop();

                    descend(parent, minY, maxY, nextLevel, x, z, maxCurrentSquaredDist, queryCenter, queryHalfExtents,
                        intToFloatScale, heightfieldToWorld);
                }
            }
            *distSquaredOut = maxCurrentSquaredDist;
            return res;
        }

        Element m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
        QuadEvaluator m_evaluator;
    };
}

// src: PC_PDB_2019 0x1414e9330
template <int QUAD_TYPE>
static unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate(const hknpHeightFieldShape* heightfield, const hkTransform& heightfieldToWorld,
    const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents, const hkSimdReal& maxSquaredDist,
    hkSimdReal* distSquaredOut)
{
    QuadTreeWalker<QUAD_TYPE, 0> quadTreeWalker(heightfield, intAabb.m_min, intAabb.m_max);
    return quadTreeWalker.calcClosestDistanceSquaredLowerEstimate(heightfieldToWorld, heightfield->m_intToFloatScale, level, queryCenter, queryHalfExtents,
        maxSquaredDist, distSquaredOut);
}

template unsigned int hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate<1>(const hknpHeightFieldShape* heightfield,
    const hkTransform& heightfieldToWorld, const hkAabb& intAabb, int level, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hkSimdReal& maxSquaredDist, hkSimdReal* distSquaredOut);
}   // namespace f4m_1414e9330
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414f46b0
// hknpHeightFieldShape_queryAabb<hknpCollisionQueryCollector,0>   hknpheightfieldshapequeries.cxx:862
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414f46c0 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;
typedef hkUint32 hknpShapeKey;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];   // high-bit masks of a shape key path, by path size

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 serialAndIndex) : m_serialAndIndex(serialAndIndex) {}

    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }

    hkUint32 m_serialAndIndex;
};

class hknpShape;

class hknpBody
{
public:
    hkTransform m_transform;
    hkAabb16 m_aabb;
    const hknpShape* m_shape;
    hkUint32 m_flags;
    hkUint32 m_unk5c;
    hknpBodyId m_id;
};

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_unk0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkUint64 m_unk40;
    hkUint64 m_unk48;
    hkUint64 m_unk50;
    hkUint64 m_unk58;
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

    inline hknpShapeKey shapeKeyFromCoordinates(int x, int z, int triangleIndex) const
    {
        return (z << (m_numBitsX + 1)) + (x << 1) + triangleIndex;
    }

    hkVector4 m_aabbMin;
    hkVector4 m_aabbMax;
    hkVector4 m_floatToIntScale;
    hkVector4 m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hkUint64 m_minMaxTree[6];
    int m_minMaxTreeCoarseness;
};

struct hknpShapeKeyPath
{
    inline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        const hk_size_t shift = sizeof(hknpShapeKey) * 8 - (m_size + subKeySize);
        return (((subKey + 1) << shift) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    inline void operator=(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpShapeTagCodec
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void decode(hknpShapeTag shapeTag, int queryType, const hknpBody* body, const hknpShape* rootShape,
        const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual bool isCollisionEnabled(int queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQueryContext
{
    void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkAabb m_aabb;
};

class hknpQueryAabbNmpUtil
{
public:
    static unsigned int checkOverlapWithNmp(const hkAabb& a, const hkAabb& b, hkAabb* out);
};

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minDistSq;
    };

    __forceinline void hselAN(hkVector4f& out, const hkVector4fComparison& c, const hkVector4f& t, const hkVector4f& f)
    {
        __m128 a = _mm_and_ps(c.m_mask, t.m_quad);
        __m128 b = _mm_andnot_ps(c.m_mask, f.m_quad);
        out.m_quad = _mm_or_ps(a, b);
    }

    __forceinline hkBool32 ovl01(hkVector4f amin, hkVector4f amax, hkVector4f bmin, hkVector4f bmax)
    {
        hkVector4Comparison x = hkVector4Comparison::convert(_mm_cmple_ps(amin.m_quad, bmax.m_quad));
        hkVector4Comparison y = hkVector4Comparison::convert(_mm_cmple_ps(bmin.m_quad, amax.m_quad));
        hkVector4Comparison both; both.setAnd(x, y);
        return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    }

    template <int N>
    __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& aabb,
        const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level, const hkAabb& queryAabb, hkAabb* leafAabb)
    {
        --stackSize;

        hkVector4 mid; mid.setAdd(aabb.m_min, aabb.m_max);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkVector4Comparison quadrant00; quadrant00.set(hkVector4ComparisonMask::MASK_NONE);
        hkVector4Comparison quadrant10; quadrant10.set(hkVector4ComparisonMask::MASK_X);
        hkVector4Comparison quadrant11; quadrant11.set(hkVector4ComparisonMask::MASK_XZ);
        hkVector4Comparison quadrant01; quadrant01.set(hkVector4ComparisonMask::MASK_Z);

        hkAabb child00;
        hselAN(child00.m_min, quadrant00, mid, aabb.m_min);
        child00.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant00.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant00.m_mask, mid.m_quad));
        child00.m_min.setComponent<1>(minY.getComponent<0>());
        child00.m_max.setComponent<1>(maxY.getComponent<0>());

        hkAabb child10;
        hselAN(child10.m_min, quadrant10, mid, aabb.m_min);
        child10.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant10.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant10.m_mask, mid.m_quad));
        child10.m_min.setComponent<1>(minY.getComponent<1>());
        child10.m_max.setComponent<1>(maxY.getComponent<1>());

        hkAabb child11;
        hselAN(child11.m_min, quadrant11, mid, aabb.m_min);
        child11.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant11.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant11.m_mask, mid.m_quad));
        child11.m_min.setComponent<1>(minY.getComponent<2>());
        child11.m_max.setComponent<1>(maxY.getComponent<2>());

        hkAabb child01;
        hselAN(child01.m_min, quadrant01, mid, aabb.m_min);
        child01.m_max.m_quad = _mm_or_ps(_mm_and_ps(quadrant01.m_mask, aabb.m_max.m_quad), _mm_andnot_ps(quadrant01.m_mask, mid.m_quad));
        child01.m_min.setComponent<1>(minY.getComponent<3>());
        child01.m_max.setComponent<1>(maxY.getComponent<3>());

        if (N == 0 ? child00.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child00, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2;
                e.m_z = z * 2;
                e.m_aabb = child00;
            }
        if (N == 0 ? child10.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child10, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2 + 1;
                e.m_z = z * 2;
                e.m_aabb = child10;
            }
        hkVector4Comparison m11a = hkVector4Comparison::convert(_mm_cmple_ps(queryAabb.m_min.m_quad, child11.m_max.m_quad));
        hkVector4Comparison m11b = hkVector4Comparison::convert(_mm_cmple_ps(child11.m_min.m_quad, queryAabb.m_max.m_quad));
        hkVector4Comparison both11; both11.setAnd(m11a, m11b);
        if (N == 0 ? both11.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child11, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2 + 1;
                e.m_z = z * 2 + 1;
                e.m_aabb = child11;
            }
        if (N == 0 ? ovl01(queryAabb.m_min, queryAabb.m_max, child01.m_min, child01.m_max) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child01, leafAabb))
        {
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                e.m_level = level;
                e.m_x = x * 2;
                e.m_z = z * 2 + 1;
                e.m_aabb = child01;
            }
    }
}

namespace
{
    struct QuadEvaluator
    {
        __forceinline void getQuadInfoAt(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_quadHeights, &m_quadShapeTag, &m_quadTriangleFlip);
        }

        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
    };

    template <int A, int B>
    class QuadTreeWalker
    {
    public:
        typedef hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement Element;

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);   // __restrict as in the debug-info name

        Element& top() { return *(m_stack + m_stackSize - 1); }

        __forceinline void calcNextMinMax(int level, int x, int z, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, x, z, &minY, &maxY);
            }
        }

        // Q14: stand-in walker step (evaluate the leaf on top and pop it)
        __forceinline Element* evalTop()
        {
            m_evaluator.getQuadInfoAt(top().m_x, top().m_z);
            m_quadHeights = m_evaluator.m_quadHeights;
            m_quadShapeTag = m_evaluator.m_quadShapeTag;
            m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
            m_stackSize--;
            return &m_stack[m_stackSize];
        }

        // Q14: stand-in for the walker's next-leaf search against a box
        __forceinline Element* getNextLeafAabb(const hkAabb& aabb, hkAabb* __restrict leafAabb)
        {
            while (m_stackSize)
            {
                if (top().m_level == 0)
                {
                    if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
                    {
                        return evalTop();
                    }
                    m_stackSize--;
                    continue;
                }

                hkVector4 maxY; hkVector4 minY;
                minY.setBroadcast<1>((m_stack[m_stackSize - 1].m_aabb.m_min));
                maxY.setBroadcast<1>((m_stack[m_stackSize - 1].m_aabb.m_max));
                calcNextMinMax(top().m_level - 1, top().m_x, top().m_z, minY, maxY);

                hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, top().m_x, top().m_z, top().m_level - 1, aabb, leafAabb);
            }
            return 0;
        }

        Element m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
        QuadEvaluator m_evaluator;
    };
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    // Q14: stand-in constructor; the body ids and the hit's shape key are always set by the caller
    __forceinline hknpCollisionResult() { clear(); }

    __forceinline void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

// Q14: hit report without filter data (no shape tag codec)
__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpBody* queryBody, const hknpBody* targetBody, hknpShapeKey targetShapeKey)
{
    hknpCollisionResult hit;
    hit.m_queryType = 5;
    hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(hit);
}

// Q14: hit report with the decoded filter data
__forceinline void addHit(hknpCollisionQueryCollector* collector, const hknpBody* queryBody, const hknpBody* targetBody, hknpShapeKey targetShapeKey,
    const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData)
{
    hknpCollisionResult hit;
    hit.m_queryType = 5;
    hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
    collector->addHit(hit);
}

template <typename T, int N>
void hknpHeightFieldShape_queryAabb(const hknpCollisionQueryContext& queryContext, const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData, T* collector, hkAabb* nmp);

// src: PC_PDB_2019 0x1414f46c0
template <>
void hknpHeightFieldShape_queryAabb<hknpCollisionQueryCollector, 0>(const hknpCollisionQueryContext& queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector, hkAabb* nmp)
{
    typedef QuadTreeWalker<0, 0>::Element Element;
    QuadTreeWalker<0, 0> quadTreeWalker(targetShape, intAabb.m_min, intAabb.m_max);

    while (const Element* leaf = quadTreeWalker.getNextLeafAabb(intAabb, 0))
    {
        const hknpShapeKey primitiveKey0 = targetShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 0);
        const hknpShapeKey targetShapeKey0 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0, targetShape->m_numShapeKeyBits);
        const hknpShapeKey targetShapeKey1 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0 + 1, targetShape->m_numShapeKeyBits);

        if (queryContext.m_shapeTagCodec)
        {
            const hknpShapeTagCodec* shapeTagCodec = queryContext.m_shapeTagCodec;
            hknpQueryFilterData targetChildShapeFilterData0 = targetShapeFilterData;
            hknpQueryFilterData targetChildShapeFilterData1 = targetShapeFilterData;
            shapeTagCodec->decode(quadTreeWalker.m_quadShapeTag, 5, targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                targetShape, targetShapeKey0, nullptr, &targetChildShapeFilterData0);
            shapeTagCodec->decode(quadTreeWalker.m_quadShapeTag, 5, targetShapeInfo.m_body, targetShapeInfo.m_rootShape,
                targetShape, targetShapeKey1, nullptr, &targetChildShapeFilterData1);

            if (query.m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = query.m_filterData;
                shapeFilterInputA.m_body = queryShapeInfo.m_body;
                shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
                shapeFilterInputA.m_shape = nullptr;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_body = targetShapeInfo.m_body;
                shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                shapeFilterInputB.m_parentShape = targetShape;
                shapeFilterInputB.m_shape = nullptr;
                shapeFilterInputB.m_shapeKey = targetShapeKey0;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData0;
                if (!query.m_filter->isCollisionEnabled(5, true, shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }

                shapeFilterInputB.m_filterData = targetChildShapeFilterData1;
                shapeFilterInputB.m_shapeKey = targetShapeKey1;
                if (!query.m_filter->isCollisionEnabled(5, true, shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0, query.m_filterData, targetChildShapeFilterData0);
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1, query.m_filterData, targetChildShapeFilterData1);
        }
        else
        {
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0);
            addHit(collector, queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1);
        }
    }
}
}   // namespace f4m_1414f46c0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414f60f0
// hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>   hknpheightfieldshapeutils.inl:415
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414f6100 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4f ax, bx;
  bx.setBroadcast<0>(right);
  ax.setBroadcast<0>(left);
  hkVector4fComparison mask = bx.greater(ax);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a.setSelect(mask, right, left);
  b = lo;
}
static __forceinline void sortByX(hkVector4f *values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
void descendQuadTreeWithClosestPoint(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f6100
template <>
void descendQuadTreeWithClosestPoint<1>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld) {
  const hkVector4f &aabbMax = aabb.m_max;
  const hkVector4f &aabbMin = aabb.m_min;
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  center = aabbMax;
  center.add(aabbMin);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabbMin);
    subAabb[i].m_max.setSelect(mask[i], aabbMax, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    hkAabb scaledAabbWS;
    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWS);
    scaledAabbWS.m_min.sub(cvxHalfExtent);
    scaledAabbWS.m_max.add(cvxHalfExtent);
    hkVector4f nearest;
    nearest.setMin(scaledAabbWS.m_max, cvxCenter);
    nearest.setMax(scaledAabbWS.m_min, nearest);
    nearest.sub(cvxCenter);
    distSquared[i].setAll(nearest.lengthSquared<3>());
    distSquared[i].setInt24W(i);
  }
  sortByX(distSquared);
  for (int i = 0; i < 4; ++i) {
    hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
    if (distSq > maxSquaredDist)
      continue;
    int index = distSquared[i].getInt16W();
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils
}   // namespace f4m_1414f6100
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
