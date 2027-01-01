#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "hkAabb16.h"

// @f4 0x141580790
// hknpCompressedMeshShapeUtil::getClosestPointsToConvex   hknpcompressedmeshshape.cpp:900
#pragma push_macro("g_vectorfConstants")
namespace f4m_1415807a0 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
struct hknpQueryFilterData;
struct hknpCollisionQueryContext {
  void *m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  virtual int getType() const;
  virtual int calcSize() const;
  virtual void calcAabb(const hkTransformf &, hkAabb &) const;
};
class hknpConvexShape : public hknpShape {};
struct hknpClosestPointsQuery {
  char m_collisionQuery[32];
  const hknpShape *m_shape;
};
struct hknpShapeQueryInfo {
  const void *m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void getScaledTransform(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
  char m_sectionsAndVertices[0xa0 - 0x38];
};
class hkcdSimdTree : public hkBaseObject {
public:
  struct Node {
    hkVector4f m_bounds[6];
    hkIntVector m_data;
  };
  hkArray<Node> m_nodes;
  template <class Query>
  void closestFromAabb(const hkAabb &, const hkSimdFloat32 &, Query &,
                       unsigned) const;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
  hkcdSimdTree m_simdTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector {
public:
  void *m_virtualTable;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f DAT_14382ab70;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = &tree;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_sharedParms[1] = _mm_sub_ps(m_mesh->m_domain.m_max.m_quad,
                                  m_mesh->m_domain.m_min.m_quad);
    m_sharedParms[0] = m_mesh->m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70.m_quad);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const hknpShapeKeyMask *m_mask;
};
struct GetClosestPointsToConvexQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpConvexShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget;
  bool m_queryAndTargetSwapped, m_isQueryShapePoint;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToConvexQueryUnscaled
    : GetClosestPointsToConvexQueryBase {};
struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
  hkTransformf m_targetToWorldWithScale;
  hkAabb m_queryAabb;
  int m_selectResult;
};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Tree, class Query>
  static hkSimdFloat32 closest(const Tree &, const hkAabb &, Query &,
                               const hkSimdFloat32 &);
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToConvex(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x1415807a0
void hknpCompressedMeshShapeUtil::getClosestPointsToConvex(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpConvexShape *convexQueryShape =
      query.m_shape->m_flags & 1
          ? static_cast<const hknpConvexShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &tree = targetShape->m_data->m_meshTree;
  if (!targetShapeInfo.m_shapeIsScaled) {
    hkAabb aabb;
    {
      hkTransformf transform;
      queryShapeInfo.getScaledTransform(queryToTarget, transform);
      query.m_shape->calcAabb(transform, aabb);
    }
    GetClosestPointsToConvexQueryUnscaled cmsQuery;
    cmsQuery.m_decoder.initialize(tree);
    cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = convexQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_isQueryShapePoint =
        targetShape->m_convexRadius == 0 &&
        aabb.m_min.equal(aabb.m_max)
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    hkSimdFloat32 threshold = collector->m_earlyOutThreshold;
    const hkcdSimdTree::Node *nodes =
        targetShape->m_data->m_simdTree.m_nodes.begin();
    hkSimdFloat32 maxDistSquared = threshold * threshold;
    if (nodes[1].m_bounds[0].lessEqual(nodes[1].m_bounds[1]).anyIsSet())
      targetShape->m_data->m_simdTree.closestFromAabb(aabb, maxDistSquared,
                                                      cmsQuery, 1);
    else
      MeshQueries::closest(tree, aabb, cmsQuery, maxDistSquared);
  } else {
    GetClosestPointsToConvexQueryScaled cmsQuery;
    cmsQuery.m_decoder.initialize(tree);
    cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = convexQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_isQueryShapePoint = false;
    hkTransformf queryToWorld;
    queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                      queryToWorld);
    query.m_shape->calcAabb(queryToWorld, cmsQuery.m_queryAabb);
    targetShapeInfo.getScaledTransform(*targetShapeInfo.m_shapeToWorld,
                                       cmsQuery.m_targetToWorldWithScale);
    hkcdTreeQueriesStacks::Dynamic<
        64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
        stack;
    MeshQueries::unary(tree, stack, cmsQuery);
  }
}
}   // namespace f4m_1415807a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141583770
// hkcdSimdTree::aabbCast<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>   hkcdsimdtree.inl:1119
namespace f4m_141583780 {
// Q14: the game's Havok library was built with these switches, which leave the math classes without constructors; kept for the bytes.
// 7272 B with them (exact); without the first 7272 B with 141 bytes differing, without the second 7272 B with 127, without the third 7264 B with 2434.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];       // shape key masks, by the number of bits in use
extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4]; // child order, by the outcome of the six comparisons

class hknpBody;
class hknpWorld;
class hkRefCountedProperties;
class hknpCompressedMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpCollisionResult;

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155
struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4,
		COMPRESSED_MESH = 5,
		EXTERN_MESH = 6,
		STATIC_COMPOUND = 7,
		DYNAMIC_COMPOUND = 8,
		HEIGHT_FIELD = 9,
		COMPRESSED_HEIGHT_FIELD = 10,
		SCALED_CONVEX = 11,
		MASKED = 12,
		MASKED_COMPOUND = 13,
		LOD = 14,
		DUMMY = 15,
		USER_0 = 16,
		USER_1 = 17,
		USER_2 = 18,
		USER_3 = 19,
		NUM_SHAPE_TYPES = 20,
		INVALID = 21
	};
};

// src: PDB 1.10.155
struct hknpCollisionDispatchType
{
	enum Enum
	{
		NONE = 0,
		CONVEX = 1,
		COMPOSITE = 2,
		DISTANCE_FIELD = 3,
		USER = 4,
		NUM_TYPES = 5
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkRelArray
{
public:
	hkUint16 getSize() const { return m_size; }
	T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
	void _setSize(int size) { m_size = hkUint16(size); }
	void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

// src: PDB 1.10.155 (class and members)
class hkcdVertex : public hkVector4f
{
public:
	const hkcdVertex& operator=(const hkcdVertex& p) { assign(p); return *this; }
	void assign(const hkVector4f& p) { m_quad = p.m_quad; }
};

// src: PDB 1.10.155 (struct and members)
template <typename STORAGE>
struct hkBitFieldStorage
{
	int getSize() const { return m_numBits; }

	STORAGE m_words;
	int m_numBits;
};

// src: PDB 1.10.155 (class and members)
template <typename STORAGE>
class hkBitFieldBase
{
public:
	int getSize() const { return m_storage.getSize(); }
	int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	STORAGE m_storage;
};

// src: PDB 1.10.155 (class)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
};

// src: PDB 1.10.155 (class and members)
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1,
		IS_CONVEX_POLYTOPE_SHAPE = 2,
		IS_COMPOSITE_SHAPE = 4,
		IS_HEIGHT_FIELD_SHAPE = 8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	enum ScaleMode
	{
		SCALE_SURFACE = 0,
		SCALE_VERTICES = 1
	};

	hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: the alignment of the shape stands on its first member, as in the shared header, kept for the bytes; 7272 B with it (exact), 7272 B without it with 268 bytes differing
	__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;

protected:
	void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_dispatchType = dispatchType;
		m_numShapeKeyBits = 0;
		m_userData = 0;
		m_convexRadius = 0.0f;
		m_flags.clear();
	}

public:
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexShape : public hknpShape
{
public:
	virtual ~hknpConvexShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6920 B with plain inline with 6612 bytes differing
	static __forceinline hknpConvexShape* createInPlace(int numVertices, hkReal radius, hkUint8* buffer, int bufferSize, int sizeOfBaseClass)
	{
		hknpConvexShape* convex = new (buffer) hknpConvexShape(numVertices, radius, sizeOfBaseClass);
		convex->setMemorySizeAndFlags(0);
		return convex;
	}

	const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
	hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7144 B with plain inline with 6826 bytes differing
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}

	void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass) - hkGetByteOffsetInt(this, &m_vertices));
		m_vertices._setSize(numVertices);
	}

public:
	hkRelArray<hkcdVertex> m_vertices;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	virtual ~hknpConvexPolytopeShape();
	virtual hknpShapeType::Enum getType() const;

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7224 B with plain inline with 2056 bytes differing
	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7272 B with plain inline with 3298 bytes differing
	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE);
		if (numFaces < 256)
		{
			m_flags.orWith(USE_SMALL_FACE_INDICES);
		}

		const int numPaddedFaces = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const hkUint16 verticesOffset = HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass);
		const hkUint16 planesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, verticesOffset + numVertices * sizeof(hkcdVertex)));
		const hkUint16 facesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, planesOffset + numPaddedFaces * sizeof(hkVector4f)));
		const hkUint16 indicesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, facesOffset + numFaces * sizeof(Face)));

		m_planes._setOffset(planesOffset - hkGetByteOffsetInt(this, &m_planes));
		m_planes._setSize(numPaddedFaces);
		m_faces._setOffset(facesOffset - hkGetByteOffsetInt(this, &m_faces));
		m_faces._setSize(numFaces);
		m_indices._setOffset(indicesOffset - hkGetByteOffsetInt(this, &m_indices));
		m_indices._setSize(numIndices);
	}

public:
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and members)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6964 B with plain inline with 6510 bytes differing
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
	{
		// Q14: no byte of aabbCast needs __restrict on these locals, but without it this helper is 315 bytes, not the 355 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = d;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(3);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6992 B with plain inline with 5147 bytes differing
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		// Q14: no byte of aabbCast needs __restrict on these locals, but without it this helper is 310 bytes, not the 349 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = a;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(0);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

	void convertToSingleTriangle()
	{
		hkcdVertex* verts = m_vertices.begin();
		verts[3] = verts[0];
	}
};

// src: PDB 1.10.155 (class and members)
class hknpSphereShape : public hknpConvexShape
{
public:
	virtual ~hknpSphereShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7132 B with plain inline with 5565 bytes differing
	static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter center, hkReal radius, hkUint8* buffer, int bufferSize)
	{
		hknpSphereShape* sphere = new (buffer) hknpSphereShape(center, radius);
		sphere->setMemorySizeAndFlags(0);
		return sphere;
	}

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7132 B with plain inline with 5566 bytes differing
	__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		: hknpConvexShape(4, radius, sizeof(hknpSphereShape))
	{
		init(center);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7208 B with plain inline with 4539 bytes differing
	__forceinline void init(hkVector4fParameter center)
	{
		m_flags = hkUint16(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES);
		// Q14: no byte of aabbCast needs __restrict on this local, but without it this helper is 76 bytes, not the 67 of the game's copy
		hkVector4f* __restrict vertices = m_vertices.begin();
		vertices[0] = center;
		vertices[1] = center;
		vertices[2] = center;
		vertices[3] = center;
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(0);
		vertices[2].setInt24W(0);
		vertices[3].setInt24W(0);
	}
};

// src: PDB 1.10.155 (class and members)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	virtual ~hknpCapsuleShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7176 B with plain inline with 2054 bytes differing
	static __forceinline hknpCapsuleShape* createInPlace(hkVector4fParameter posA, hkVector4fParameter posB, hkReal radius, hkUint8* buffer, int bufferSize)
	{
		hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(posA, posB, radius);
		capsule->setMemorySizeAndFlags(0);
		return capsule;
	}

protected:
	void init(const hkVector4f& a, const hkVector4f& b);

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7176 B with plain inline with 2046 bytes differing
	__forceinline hknpCapsuleShape(hkVector4fParameter posA, hkVector4fParameter posB, hkReal radius)
		: hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
	{
		init(posA, posB);
	}

public:
	hkVector4f m_a;
	hkVector4f m_b;
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7240 B with plain inline with 4511 bytes differing
	__forceinline hkBool32 isTrianglePartOfQuad(hkUint32 primitiveKey) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(primitiveKey >> 1);
	}

	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	enum Preset { INVALID = 0xffff, PRESET_DEFAULT = 0 };
	hknpMaterialId(Preset preset) { m_value = (hkUint16)preset; }
	hknpMaterialId() {}
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	hknpShapeKeyPath() { reset(); }
	void reset() { m_key = 0xffffffff; m_size = 0; }
	void appendSubKey(hkUint32 subkey, int sizeInBits)
	{
		m_key = makeKey(subkey, sizeInBits);
		m_size += sizeInBits;
	}
	hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}
	hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
	virtual int calcSize() const = 0;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7168 B with plain inline with 6690 bytes differing
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* source) { setFromInfo(*source); }

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7164 B with plain inline with 6549 bytes differing
	__forceinline void setFromInfo(const hknpShapeQueryInfo& source)
	{
		m_body = source.m_body;
		m_rootShape = source.m_rootShape;
		m_parentShape = source.m_parentShape;
		m_shapeKeyPath = source.m_shapeKeyPath;
		m_shapeToWorld = source.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = source.m_shapeIsScaled;
		m_shapeScaleMode = source.m_shapeScaleMode;
		m_shapeScale = source.m_shapeScale;
		m_shapeScaleOffset = source.m_shapeScaleOffset;
		m_shapeConvexRadius = source.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<hkReal> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type { TYPE_NULL = 0, TYPE_MATERIAL_PALETTE = 1, TYPE_UFM = 2, TYPE_USER = 3 };

	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type { TYPE_UNKNOWN = 0, TYPE_CONSTRAINT = 1, TYPE_GROUP = 2, TYPE_PAIR = 3, TYPE_USER = 4 };

	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<hkReal> m_accuracy;
	hkPadSpu<hkReal> m_startTolerance;
	hkPadSpu<hkReal> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (class and member)
class hknpCollisionQueryDispatcherBase
{
public:
	void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeUtil
{
	// __restrict in the parameter lists here and below is part of the names of the game's copies of these helpers
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scale, hkReal* __restrict radius, hkVector4f* __restrict offset);

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7200 B with plain inline with 6817 bytes differing
	static __forceinline void calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut, hkReal* __restrict radiusInOut, hkVector4f* __restrict offsetOut)
	{
		const hkRelArray<hkcdVertex>& vertices = convexShape.getVertices();
		calcScalingParameters(convexShape.getType(), vertices.begin(), vertices.getSize(), mode, scaleInOut, radiusInOut, offsetOut);
	}
};

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parentAabb, const Codec3Axis& codec, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool32 isInternal() const { return m_data & 1; }
		int getData() const { return m_data >> 1; }
		int getDelta() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename NODE>
	class DynamicStorage
	{
	public:
		const NODE* getNode(int index, bool) const { return &m_nodes[index]; }

		hkArray<NODE, hkContainerHeapAllocator> m_nodes;
	};

	// src: PDB 1.10.155 (class)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		int findLeafByValue(int value) const
		{
			for (int i = 0; i < this->m_nodes.getSize(); ++i)
			{
				if (!this->m_nodes[i].isInternal())
				{
					if (value == this->m_nodes[i].getData())
					{
						return i;
					}
				}
			}
			return -1;
		}
		void getDomain(hkAabb& aabb) const { aabb = m_domain; }

		void getNodeAabb(int node, hkAabb& aabb) const
		{
			hkAabb currentAabb;
			int currentNode = 0;
			getDomain(currentAabb);
			while (currentNode != node)
			{
				hkAabb childAabb;
				const int childrenIndex[2] = { currentNode + 1, currentNode + this->getNode(currentNode, true)->getDelta() };
				Codec3Axis::unpack(currentAabb, *this->getNode(childrenIndex[node >= childrenIndex[1]], true), childAabb);
				currentNode = childrenIndex[node >= childrenIndex[1]];
				currentAabb = childAabb;
			}
			aabb = currentAabb;
		}

		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// The static invBitScalesBuffer of VertexCODEC<hkUint32, 11, 11>::setupParameters and of VertexCODEC<hkUint16, 5, 5>::setupParameters.
// The shared map has no name for them, so each stands under its address.
// Q14: the 16-byte alignment is kept for the bytes; 7272 B with it on both (exact), 7272 B without it with 186 bytes differing.
extern __declspec(align(16)) hkReal DAT_14382ab80[4];
extern __declspec(align(16)) hkReal DAT_14382ab90[4];

// src: PDB 1.10.155 (struct and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	enum CompressionMode
	{
		CM_GLOBAL = 0,
		CM_LOCAL_4 = 1,
		CM_LOCAL_2 = 2,
		CM_AUTO = 3
	};

	// src: PDB 1.10.155 (struct and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
		void load(const hkReal data[6])
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum { BITS_Z = 8 * sizeof(T) - BITS_X - BITS_Y };

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			const hkReal* invBitScalesBuffer = sizeof(T) == sizeof(hkUint16) ? DAT_14382ab90 : DAT_14382ab80;
			hkVector4f invBitScales = *(hkVector4f*)&invBitScalesBuffer[0];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(invBitScales);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6692 B with plain inline with 6257 bytes differing
		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			// Q14: the three masks are 16-byte aligned, kept for the bytes; 7272 B with it (exact), 7336 B without it with 2660 bytes differing
			static __declspec(align(16)) const hkUint32 maskX[4] = { (1 << BITS_X) - 1, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, (1 << BITS_Y) - 1, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, (1 << BITS_Z) - 1, 0 };

			hkVector4f rv;
			if (sizeof(T) == sizeof(hkUint32))
			{
				hkIntVector a; a.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(a); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(a); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint64))
			{
				hkIntVector a; a.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector y; y.setShiftRight128<2>(a); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector z; z.setShiftRight32<10>(a); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else
			{
				hkIntVector iv;
				iv.set(int(vertex & ((1 << BITS_X) - 1)), int((vertex >> BITS_X) & ((1 << BITS_Y) - 1)), int(vertex >> (BITS_X + BITS_Y)), 0);
				iv.convertS32ToF32(rv);
			}
			output.setAddMul(config.m_origin, rv, config.m_scale);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename VALUE_TYPE>
	struct PrimitiveDataRunBase
	{
		const VALUE_TYPE& getValue() const { return m_value; }
		int getIndex() const { return m_index; }
		int getCount() const { return m_count; }

		VALUE_TYPE m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		// src: PDB 1.10.155 (struct and members)
		struct SharedVertices
		{
			hkUint32 getFirstShared() const { return m_data >> 8; }
			hkUint32 getFirstLocal() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct Primitives
		{
			hkUint32 getFirst() const { return m_data >> 8; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			hkUint32 getCount() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7228 B with plain inline with 5538 bytes differing
		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7164 B with plain inline with 5477 bytes differing
		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (struct and members)
	struct ExpandedPrimitiveKey
	{
		ExpandedPrimitiveKey(hkUint32 primitiveKey) { setPrimitiveKey(primitiveKey); }
		void setPrimitiveKey(hkUint32 primitiveKey)
		{
			m_section = primitiveKey >> 8;
			m_primitive = (primitiveKey >> 1) & 0x7f;
			m_triangle = primitiveKey & 1;
		}

		int m_section;
		int m_primitive;
		int m_triangle;
	};

	template <typename T, typename STORAGE>
	static int fetchIndex(int i)
	{
		const int count = sizeof(STORAGE) / sizeof(T);
		return (i & ~(count - 1)) + (count - 1) - (i & (count - 1));
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (struct)
template <typename PACKED, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
	typedef PACKED PackedVertex;
	typedef SHARED SharedVertex;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<PACKED, BITS_PACKED, BITS_PACKED> PackedVertexCodec;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<SHARED, BITS_SHARED, BITS_SHARED> SharedVertexCodec;
};

// src: PDB 1.10.155 (struct and members)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	typedef typename CONFIG::PackedVertex PackedVertex;
	typedef typename CONFIG::SharedVertex SharedVertex;

	// src: PDB 1.10.155 (struct and members)
	struct Decoder
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6992 B with plain inline with 5559 bytes differing
		__forceinline void setSection(int section, bool requireSectionTree)
		{
			if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
			{
				m_section = &m_mesh->m_sections[section];
				m_nodeSectionIndex = section;
				m_sectionIndex = section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
				m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
				m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
				m_packedParms.load(m_section->m_codecParms);
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6516 B with plain inline with 6121 bytes differing
		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				CONFIG::SharedVertexCodec::decode(m_sharedParms, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				CONFIG::PackedVertexCodec::decode(m_packedParms, m_packedVertices[localIndex], vertexOut);
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6496 B with plain inline with 6121 bytes differing
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& primitive = m_primitives[localIndex];
			decodeVertex(primitive.m_indices[0], verticesOut[0]);
			decodeVertex(primitive.m_indices[1], verticesOut[1]);
			decodeVertex(primitive.m_indices[2], verticesOut[2]);
			decodeVertex(primitive.m_indices[3], verticesOut[3]);
			return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
		}

		const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7200 B with plain inline with 5573 bytes differing
		__forceinline typename Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }
		hkUint32 getPrimitiveKey(int localIndex, int triangle) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (localIndex << 1) | triangle;
		}

		int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3); }
		int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }

		template <typename T>
		const T& getCustomPrimitiveTag(int localIndex, int tagIndex) const
		{
			return reinterpret_cast<const T&>(m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2 + tagIndex]);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6292 B with plain inline with 5955 bytes differing
		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < numVertices; ++i)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 5760 B with plain inline with 5421 bytes differing
		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 firstShared = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
			case CM_GLOBAL:
				decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms, numVertices, m_sharedVertices + firstShared, verticesOut);
				break;
			case CM_LOCAL_4:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(codecParameters, numVertices, reinterpret_cast<const hkUint32*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			case CM_LOCAL_2:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(codecParameters, numVertices, reinterpret_cast<const hkUint16*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 0x1f3))
					{
						__debugbreak();
					}
				}
			}
			return numVertices;
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7088 B with plain inline with 6545 bytes differing
		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DATARUN* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRunData* data = 0;
			int searchBounds[2] = { 0, int(m_section->m_dataRuns.getCount()) - 1 };
			for (;;)
			{
				const int count = searchBounds[1] - searchBounds[0] + 1;
				if (count > 4)
				{
					const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
					const int delta = localIndex - runs[midPoint].getIndex();
					if (delta >= 0)
					{
						if (delta < runs[midPoint].getCount())
						{
							data = &runs[midPoint].getValue();
							break;
						}
						searchBounds[0] = midPoint + 1;
					}
					else
					{
						searchBounds[1] = midPoint;
					}
				}
				else
				{
					runs += searchBounds[0];
					for (int i = 0; i < count; ++i, ++runs)
					{
						const int delta = localIndex - runs->getIndex();
						if (delta >= 0 && delta < runs->getCount())
						{
							data = &runs->getValue();
							break;
						}
					}
					break;
				}
			}
			return *data;
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7204 B with plain inline with 5878 bytes differing
		__forceinline void getPrimitiveAabb(int localIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(localIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[localIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(localIndex), aabbOut);
			}
		}

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const PackedVertex* m_packedVertices;
		const SharedVertex* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	// src: PDB 1.10.155 (struct and member)
	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<PackedVertex, hkContainerHeapAllocator> m_packedVertices;
	hkArray<SharedVertex, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	enum CustomPrimitiveType
	{
		CUSTOM_PRIMITIVE_SPHERE = 0,
		CUSTOM_PRIMITIVE_CAPSULE = 1,
		CUSTOM_PRIMITIVE_CONVEX = 2,
		NUM_CUSTOM_PRIMITIVE_TYPES = 3
	};

	// src: PDB 1.10.155 (union and members)
	union F32I32
	{
		hkReal m_f32;
		int m_i32;
	};

	static hkReal decode16(const hkInt16& valueI16)
	{
		F32I32 value;
		value.m_i32 = int(valueI16) << 16;
		return value.m_f32;
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7240 B with plain inline with 4511 bytes differing
	static __forceinline hkBool32 isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, hkUint32 primitiveKey)
	{
		return shape->isTrianglePartOfQuad(primitiveKey);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 4656 B with plain inline with 4474 bytes differing
	__forceinline hknpConvexShape* decodeCustomPrimitive(hknpCompressedMeshShapeTree::Decoder& decoder, int primitiveIndex, hkVector4fParameter scale, hkUint8* buffer, int bufferSize) const
	{
		hkReal convexRadius;
		if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
		{
			convexRadius = decode16(decoder.getCustomPrimitiveTag<hkInt16>(primitiveIndex, 0));
		}
		else
		{
			convexRadius = m_convexRadius;
		}

		hkAabb aabb;
		if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == hkcdStaticMeshTreeBase::CM_GLOBAL)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
		int numVerticesPadded = HK_NEXT_MULTIPLE_OF(4, numVertices);
		const int primitiveType = decoder.getCustomPrimitiveType(primitiveIndex);

		hknpConvexShape* convexShape;
		hkcdVertex vertexBuffer[2];
		hkcdVertex* vertices;
		if (primitiveType == CUSTOM_PRIMITIVE_CONVEX)
		{
			convexShape = hknpConvexShape::createInPlace(numVerticesPadded, convexRadius, buffer, bufferSize, sizeof(hknpConvexShape));
			vertices = convexShape->accessVertices().begin();
		}
		else
		{
			convexShape = 0;
			convexRadius *= scale(0);
			vertices = vertexBuffer;
		}

		decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertices, numVertices);

		if (primitiveType == CUSTOM_PRIMITIVE_SPHERE)
		{
			convexShape = hknpSphereShape::createInPlace(vertices[0], convexRadius, buffer, bufferSize);
		}
		else if (primitiveType == CUSTOM_PRIMITIVE_CAPSULE)
		{
			convexShape = hknpCapsuleShape::createInPlace(vertices[0], vertices[1], convexRadius, buffer, bufferSize);
			numVertices = numVerticesPadded = 8;
		}

		vertices = convexShape->accessVertices().begin();
		for (int i = 0; i < numVertices; ++i)
		{
			vertices[i].mul(scale);
			vertices[i].setInt24W(i);
		}
		for (int i = numVertices; i < numVerticesPadded; ++i)
		{
			vertices[i] = vertices[numVertices - 1];
		}
		return convexShape;
	}

	// src: PDB 1.10.155 (struct and members)
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
	};

	// src: PDB 1.10.155 (struct and members)
	struct BaseUnaryQuery : public hknpCompressedMeshShapeTree::BaseUnaryQuery
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7248 B with plain inline with 1712 bytes differing
		__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hkUint32 key) const
		{
			return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6964 B with plain inline with 5717 bytes differing
		__forceinline int prepareSimdTreeLeaf(hkUint32 key, hkAabb* leafAabb)
		{
			hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
			m_decoder.setSection(expKey.m_section, true);
			if (leafAabb)
			{
				if (m_decoder.getPrimitiveType(expKey.m_primitive) == hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					m_decoder.getPrimitiveAabb(expKey.m_primitive, *leafAabb);
				}
				else
				{
					leafAabb->setEmpty();
				}
			}
			return expKey.m_primitive;
		}

		int m_bitsShift;
		const KeyMask* m_mask;
	};

	// src: PDB 1.10.155 (struct and members)
	struct ShapeCastQueryBase : public BaseUnaryQuery
	{
		hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 1788 B with plain inline with 1726 bytes differing
		__forceinline void processLeaf(const int primitiveIndex)
		{
			hkcdStaticMeshTreeBase::Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
			if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
			{
				return;
			}

			hkBool32 isTriangleOrQuad = (pType == hkcdStaticMeshTreeBase::Primitive::TRIANGLE || pType == hkcdStaticMeshTreeBase::Primitive::QUAD);

			hknpConvexShape* targetShape;
			hkVector4f vertices[4];
			int numKeys = 1;
			hkUint8 shapeBuffer[2048];

			if (isTriangleOrQuad)
			{
				m_decoder.decodePrimitive(primitiveIndex, vertices);

				hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
				targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
				targetShape = targetTriangleShape;

				if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
				{
					hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, 0);
					const hknpCompressedMeshShape* cmpShape = static_cast<const hknpCompressedMeshShape*>(m_targetShape);
					if (!isTrianglePartOfQuad(cmpShape, primitiveKey))
					{
						targetTriangleShape->convertToSingleTriangle();
						numKeys = 2;
					}
				}
			}
			else
			{
				const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();
				targetShape = static_cast<const hknpCompressedMeshShapeInternals*>(m_targetShape)->decodeCustomPrimitive(m_decoder, primitiveIndex, scale, shapeBuffer, sizeof(shapeBuffer));
			}

			const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);
			for (int i = 0; i < numKeys; ++i)
			{
				hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
				if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, primitiveKey))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
					targetTriangleShape->_setVertices(vertices[0], vertices[2], vertices[3]);
					targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
				}

				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

				hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
				targetChildShapeInfo.m_parentShape = m_targetShape;
				targetChildShapeInfo.m_shapeKeyPath.appendSubKey(primitiveKey, m_decoder.m_mesh->m_bitsPerKey);
				targetChildShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, targetChildShapeInfo.m_shapeKeyPath.getKey(), targetShape, &targetChildShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput shapeFilterInputA;
						shapeFilterInputA.m_filterData = m_query->m_filterData;
						shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
						shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
						shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
						shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						shapeFilterInputA.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput shapeFilterInputB;
						shapeFilterInputB.m_filterData = targetChildShapeFilterData;
						shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
						shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
						shapeFilterInputB.m_parentShape = m_targetShape;
						shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
						shapeFilterInputB.m_shape = targetShape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					hknpShapeUtil::calcScalingParameters(*targetShape, hknpShape::ScaleMode(hkUint32(targetChildShapeInfo.m_shapeScaleMode)), &targetChildShapeInfo.m_shapeScale, &targetChildShapeInfo.m_shapeConvexRadius.ref(), &targetChildShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetShape, targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector, m_startCollector);
			}
		}

		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startCollector;
	};

	// src: PDB 1.10.155 (struct and members)
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 1548 B with plain inline with 1485 bytes differing
		__forceinline bool processSimdTreeLeaf(hkUint32 key, const hkcdRay&, hkVector4fParameter halfExtents)
		{
			const int primitiveIndex = prepareSimdTreeLeaf(key, 0);
			processLeaf(primitiveIndex);
			return m_collector->hasHit();
		}
	};
};

// src: PDB 1.10.155 (struct and members)
struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

// src: PDB 1.10.155 (struct and members)
struct hkcdSimdTree : public hkBaseObject
{
	// src: PDB 1.10.155 (struct and members)
	struct Node : public hkcdFourAabb
	{
		template <int INDEX>
		hkUint32 getChildData() const { return m_data[INDEX]; }
		hkUint32 getChildData(int index) const { return m_data[index]; }

		hkUint32 m_data[4];
	};

	// src: PDB 1.10.155 (struct and members)
	struct TransposedPoint
	{
		TransposedPoint(hkVector4fParameter point) { splat(point); }
		void splat(hkVector4fParameter point)
		{
			m_x.setBroadcast<0>(point);
			m_y.setBroadcast<1>(point);
			m_z.setBroadcast<2>(point);
		}

		hkVector4f m_x;
		hkVector4f m_y;
		hkVector4f m_z;
	};

	template <typename QUERY>
	void aabbCast(const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query, bool stopAtFirstHit, hkUint32 root) const;

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// src: PDB 1.10.155 (function and parameter names)
	inline int sortVector(hkVector4fParameter xyzw)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(xyzw);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(xyzw);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(xyzw);
		const int m0 = xyzw.less(yzwx).getMask() & 7;
		const int m1 = xyzw.less(zwxy).getMask() & 3;
		const int m2 = xyzw.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	// src: PDB 1.10.155 (function and parameter names)
	template <int CHILD_A, int CHILD_B>
	inline hkUint32 sortPushTwo(hkVector4fParameter fractions, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		if (fractions(CHILD_A) < fractions(CHILD_B))
		{
			*stack++ = node->getChildData<CHILD_B>();
			return node->getChildData<CHILD_A>();
		}
		else
		{
			*stack++ = node->getChildData<CHILD_A>();
			return node->getChildData<CHILD_B>();
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	// Q14: forced inline, kept for the carried copy of the sortPush below and not for aabbCast (7272 B, exact, either way); without it that copy is 540 B, the game's is 616 B
	template <int MASK>
	__forceinline hkUint32 sortPush(hkVector4fParameter fractions, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(fractions, stack, node);
		case 5: return sortPushTwo<0, 2>(fractions, stack, node);
		case 9: return sortPushTwo<0, 3>(fractions, stack, node);
		case 6: return sortPushTwo<1, 2>(fractions, stack, node);
		case 10: return sortPushTwo<1, 3>(fractions, stack, node);
		case 12: return sortPushTwo<2, 3>(fractions, stack, node);
		default:
			{
				const signed char* order = hkcdSimdTreeUtils_Tables_g_orderingTable[sortVector(fractions)];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(order[3]); }
				if (count > 2) { *stack++ = node->getChildData(order[2]); }
				if (count > 1) { *stack++ = node->getChildData(order[1]); }
				return node->getChildData(order[0]);
			}
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6415 B with plain inline with 6195 bytes differing
	__forceinline hkUint32 sortPush(hkVector4fParameter fractions, int mask, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPush<1>(fractions, stack, node);
		case 2: return sortPush<2>(fractions, stack, node);
		case 3: return sortPush<3>(fractions, stack, node);
		case 4: return sortPush<4>(fractions, stack, node);
		case 5: return sortPush<5>(fractions, stack, node);
		case 6: return sortPush<6>(fractions, stack, node);
		case 7: return sortPush<7>(fractions, stack, node);
		case 8: return sortPush<8>(fractions, stack, node);
		case 9: return sortPush<9>(fractions, stack, node);
		case 10: return sortPush<10>(fractions, stack, node);
		case 11: return sortPush<11>(fractions, stack, node);
		case 12: return sortPush<12>(fractions, stack, node);
		case 13: return sortPush<13>(fractions, stack, node);
		case 14: return sortPush<14>(fractions, stack, node);
		default: return sortPush<15>(fractions, stack, node);
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	inline hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT, const hkcdSimdTree::TransposedPoint& invDirT, hkVector4fParameter fractionsIn, const hkcdFourAabb* node, hkVector4f* __restrict fractionsOut)
	{
		hkVector4f lx; lx.setSub(node->m_lx, orgT.m_x);
		hkVector4f hx; hx.setSub(node->m_hx, orgT.m_x);
		hkVector4f nearXt; nearXt.setMul(lx, invDirT.m_x);
		hkVector4f farXt; farXt.setMul(hx, invDirT.m_x);

		hkVector4f ly; ly.setSub(node->m_ly, orgT.m_y);
		hkVector4f hy; hy.setSub(node->m_hy, orgT.m_y);
		hkVector4f nearYt; nearYt.setMul(ly, invDirT.m_y);
		hkVector4f farYt; farYt.setMul(hy, invDirT.m_y);

		hkVector4f lz; lz.setSub(node->m_lz, orgT.m_z);
		hkVector4f hz; hz.setSub(node->m_hz, orgT.m_z);
		hkVector4f nearZt; nearZt.setMul(lz, invDirT.m_z);
		hkVector4f farZt; farZt.setMul(hz, invDirT.m_z);

		hkVector4f nearX; nearX.setMin(nearXt, farXt);
		hkVector4f farX; farX.setMax(nearXt, farXt);

		hkVector4f nearY; nearY.setMin(nearYt, farYt);
		hkVector4f farY; farY.setMax(nearYt, farYt);

		hkVector4f nearZ; nearZ.setMin(nearZt, farZt);
		hkVector4f farZ; farZ.setMax(nearZt, farZt);

		hkVector4f nearMax; nearMax.setMax(nearX, nearY); nearMax.setMax(nearMax, nearZ); nearMax.setMax(nearMax, hkVector4f::getZero());
		hkVector4f farMin; farMin.setMin(farX, farY); farMin.setMin(farMin, farZ); farMin.setMin(farMin, fractionsIn);

		hkVector4fComparison hit = nearMax.lessEqual(farMin);
		hkVector4fComparison valid = node->m_lx.lessEqual(node->m_hx);
		hit.setAnd(hit, valid);
		*fractionsOut = nearMax;
		return hit;
	}
}

// src: PC_PDB_2019 0x141583780
template <>
void hkcdSimdTree::aabbCast<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>(
	const hkcdRay& ray, const hkVector4f& halfExtents, hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled& query, bool stopAtFirstHit, hkUint32 root) const
{
	const hkVector4f invalids = hkVector4f::getConstant<HK_QUADREAL_MAX>();
	TransposedPoint halfExtentsT(halfExtents);
	TransposedPoint orgT(ray.m_origin);
	TransposedPoint invDirT(ray.m_invDirection);

	hkUint32 buffer[256];
	buffer[255] = 0xcf213844;
	hkUint32* stack = buffer;
	*stack++ = root << 1;

	hkVector4f maxFractions;
	maxFractions.setAll(query.getFraction());

	do
	{
		hkUint32 nodeData = *--stack;
		for (;;)
		{
			if (0 == (nodeData & 1))
			{
				const Node* node = &m_nodes[nodeData >> 1];

				hkcdFourAabb sum;
				sum.m_lx.setSub(node->m_lx, halfExtentsT.m_x);
				sum.m_hx.setAdd(node->m_hx, halfExtentsT.m_x);
				sum.m_ly.setSub(node->m_ly, halfExtentsT.m_y);
				sum.m_hy.setAdd(node->m_hy, halfExtentsT.m_y);
				sum.m_lz.setSub(node->m_lz, halfExtentsT.m_z);
				sum.m_hz.setAdd(node->m_hz, halfExtentsT.m_z);

				hkVector4f hitFractions;
				hkVector4fComparison hit = hkcdSimdTreeUtils::rayCastFourAabbs(ray, orgT, invDirT, maxFractions, &sum, &hitFractions);
				if (hit.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
				{
					hitFractions.setSelect(hit, hitFractions, invalids);
					nodeData = hkcdSimdTreeUtils::sortPush(hitFractions, hit.getMask(), stack, node);
					continue;
				}
				break;
			}
			else
			{
				query.processSimdTreeLeaf(nodeData >> 1, ray, halfExtents);
				hkVector4f newFractions;
				newFractions.setAll(query.getFraction());
				if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet())
				{
					return;
				}
				maxFractions = newFractions;
				break;
			}
		}
	}
	while (stack != buffer);

	if (buffer[255] != 0xcf213844)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Stack overflow";
		if (hkError::messageError(0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x493))
		{
			__debugbreak();
		}
	}
}
}   // namespace f4m_141583780

// @f4 0x14158c890
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Utilities::buildStep12<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<uns   hkcdstaticmeshtreebuilder.inl:25
namespace f4m_14158c8a0 {
// Q14: the game's Havok library was built with these switches, kept for the bytes; 8995 B with them (exact). Without the first 8947 B with 7307 bytes differing, without the second 8995 B with 479,
// without the third 8995 B with 11, without the fourth 8995 B with 47.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_AABB_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// The function's own table: the corner a quad starts from, by the side its first triangle shares.
extern const hkUint8 DAT_14382aba0[];

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <typename StorageT>
struct hkBitFieldStorage
{
	hkBitFieldStorage() : m_words(0), m_numBits(0) {}
	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8838 B with plain inline with 7741 bytes differing
	__forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
	{
		m_words.setSize((numBits + 31) >> 5);
	}

	int getOffset() const { return 0; }

	StorageT m_words;
	int m_numBits;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
struct hkBitFieldValue
{
	enum Initialized { ZERO = 0, ONE = 1 };
	enum Uninitialized { UNINITIALIZED };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and hkBitField.inl
template <class StorageT>
class hkBitFieldBase
{
public:
	hkBitFieldBase() : m_storage() {}
	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8806 B with plain inline with 7736 bytes differing
	__forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue) : m_storage(0, numBits)
	{
		assignAll(initialValue);
	}
	inline ~hkBitFieldBase() {}

	void assignAll(int bitVal)
	{
		hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
	}

	int get(int index) const
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
	}

	void set(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}

	void clear(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] &= ~(1 << (index & 31));
	}

protected:
	StorageT m_storage;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > >
{
public:
	typedef hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > > Base;

	hkBitField() : Base() {}
	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8806 B with plain inline with 7732 bytes differing
	__forceinline hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity) : m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	hkBool wasReallocated() const { return m_localMemory != this->m_data; }

	// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8858 B with plain inline with 6241 bytes differing
	__forceinline ~hkLocalArray()
	{
		if (wasReallocated() != true)
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h
template <typename T, int Capacity>
class hkFixedInplaceArray
{
public:
	hkFixedInplaceArray() : m_size(0) {}

	T m_data[Capacity];
	int m_size;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
	template <typename T>
	class less
	{
	public:
		hkBool32 operator()(const T& a, const T& b) { return (a < b); }
	};

	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
	template <typename T, typename L>
	inline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}

	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
	template <typename T>
	inline void quickSort(T* pArr, int iSize)
	{
		quickSort(pArr, iSize, less<T>());
	}
}

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
public:
	struct IVertices
	{
		virtual ~IVertices() {}
		virtual int getNumVertices() const = 0;
		virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
		virtual bool isWeldingAllowed(int vertexA, int vertexB) const { return true; }
	};

	static int weldVerticesVirtual(const IVertices* vertices, hkArray<int>& remap, hkReal threshold);
};

// src: Havok 2014.1.0 SDK, Common/Internal/Math/hkVector4UtilInternal.h and hkVector4UtilInternal.inl
namespace hkVector4UtilInternal
{
	// src: Havok 2014.1.0 SDK, Common/Internal/Math/hkVector4UtilInternal.h and hkVector4UtilInternal.inl
	static inline hkSimdReal surfaceArea(const hkAabb& aabb)
	{
		hkVector4 l, u;
		l.setSub(aabb.m_max, aabb.m_min);
		u.setPermutation<hkVectorPermutation::YZXW>(l);
		return l.dot<3>(u);
	}
}

namespace hkcdTriangleUtil
{
	// src: Havok 2014.1.0 SDK, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
	hkBool32 isDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, const hkSimdReal& tolerance);
}

namespace hkcdDynamicTree
{
	// src: PDB 1.10.155 (class and members)
	template <typename IndexT>
	struct CodecRaw
	{
		typedef IndexT Index;
		CodecRaw() {}

		void getAabb(hkAabb& aabb) const { aabb = m_aabb; }
		void setAabb(const hkAabb& aabb) { m_aabb = aabb; }
		Index getChild(int index) const { return m_children[index]; }
		void setChild(int index, Index value) { m_children[index] = value; }
		Index getData() const { return getChild(1); }
		Index getParent() const { return m_parent; }
		void setParent(Index value) { m_parent = value; }
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		void merge(const hkAabb& x, const hkAabb& y) { m_aabb.setUnion(x, y); }
		void include(const hkAabb& x) { m_aabb.includeAabb(x); }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecRawUlong : public CodecRaw<hkUlong> {};

	// src: PDB 1.10.155 (class and members)
	struct AnisotropicMetric
	{
		// src: PDB 1.10.155 (class and members)
		struct MetricData
		{
			hkVector4 m_center;
			hkVector4 m_extent;
		};

		template <typename BoxT>
		void metricInitialize(const BoxT& aabb, MetricData& metricOut) const
		{
			aabb.getCenter2(metricOut.m_center);
			aabb.getExtents(metricOut.m_extent);
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8515 B with plain inline with 8033 bytes differing
		template <typename NodeT>
		__forceinline int metricSelect(const MetricData& metricData, const NodeT* x, const NodeT* y) const
		{
			hkAabb b[2]; x->getAabb(b[0]); y->getAabb(b[1]);
			hkVector4 cx; b[0].getCenter2(cx); hkVector4 cy; b[1].getCenter2(cy);
			hkVector4 ex; b[0].getExtents(ex); hkVector4 ey; b[1].getExtents(ey);

			cx.sub(metricData.m_center); cy.sub(metricData.m_center);
			ex.add(metricData.m_extent); ey.add(metricData.m_extent);

			return cx.lengthSquared<3>() * ex.horizontalAdd<3>() > cy.lengthSquared<3>() * ey.horizontalAdd<3>() ? 1 : 0;
		}
	};

	// src: PDB 1.10.155 (class and members)
	template <int StorageKind, typename MetricT, typename CodecT>
	struct DynamicStorage : public MetricT
	{
		typedef CodecT Node;
		typedef typename CodecT::Index Index;

		Node* getNodesBuffer() { return m_nodes.begin(); }
		const Node* getNodesBuffer() const { return m_nodes.begin(); }

		hkResult reserveLeaves(int count) { return reserveNodes(count * 2); }
		hkResult reserveNodes(int count);

		Index allocateNode()
		{
			if (m_firstFree == 0) reserveNodes(1);

			Index newNode = m_firstFree;
			m_firstFree = reinterpret_cast<const Index&>(m_nodes[(int)m_firstFree]);

			return newNode;
		}

		hkArray<Node> m_nodes;
		Index m_firstFree;
	};

	template <int StorageKind, typename MetricT, typename CodecT>
	hkResult DynamicStorage<StorageKind, MetricT, CodecT>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			hkResult reserved;
			const int firstNew = hkMath::max2(1, m_nodes.getSize());
			if (StorageKind) reserved = m_nodes.reserveExactly(m_nodes.getSize() + numNodes);
			else reserved = m_nodes.reserve(m_nodes.getSize() + numNodes + 1);
			if (reserved != HK_SUCCESS) return HK_FAILURE;

			const int prevSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - m_nodes.getSize());
			hkString::memSet(m_nodes.begin() + prevSize, 0, (m_nodes.getSize() - prevSize) * sizeof(Node));
			for (int i = firstNew, last = m_nodes.getSize() - 1; i <= last; ++i)
			{
				reinterpret_cast<Index&>(m_nodes[i]) = i < last ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = firstNew;
		}
		return HK_SUCCESS;
	}

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CodecT> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;
		typedef typename StorageT::Index Index;

		static void operator delete(void* p, hk_size_t nbytes)
		{
			if (p)
			{
				hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Tree));
			}
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 7215 B with plain inline with 6432 bytes differing
		template <typename T>
		__forceinline Index insert(const hkAabb& aabb, T data)
		{
			Index newLeafIndex = this->allocateNode();
			Node* newLeaf = getNode(newLeafIndex);

			newLeaf->setChild(0, 0);
			newLeaf->setChild(1, (Index)data);
			newLeaf->setAabb(aabb);
			internalInsert(newLeafIndex, m_root);
			++m_numLeaves;

			return newLeafIndex;
		}

		void getDomain(hkAabb& aabbOut) const
		{
			if (m_root) getNode(m_root, false)->getAabb(aabbOut);
			else aabbOut.setEmpty();
		}

		hkResult rebuildSAH(int flags, int numBins, int bottomUpThreshold)
		{
			hkResult rebuildRes = rebuildBranchSAH(m_root, (flags & 1) ? true : false, numBins, bottomUpThreshold);
			if (rebuildRes != HK_SUCCESS) return HK_FAILURE;
			if (flags & 2) compactIndices();
			return HK_SUCCESS;
		}
		hkResult rebuildBranchSAH(Index branch, hkBool minimize, int numBins, int bottomUpThreshold);
		void rebuildGlobalSAH(int minBins, int maxBins, int step);
		void compactIndices();
		void attachBranch(const Tree& branch, Index node);
		void balance(int count, Index root);
		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8995 B with plain inline with 221 bytes differing
		__forceinline void collectLeaves(Index node, hkArray<Index>& indices) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						if (!getNode(node, false)->isInternal()) indices.pushBack(node);
					}
				}
				else
				{
					indices.pushBack(node);
				}
			}
		}

		const Node* getNode(Index node, bool useCache) const { return this->getNodesBuffer() + node; }
		Node* getNode(Index node) { return this->getNodesBuffer() + node; }
		Index getIndex(const Node* node) const { return (Index)(node - this->getNodesBuffer()); }

		int getLevel(Index node) const
		{
			int level = 0;
			while (getNode(node, false)->getParent())
			{
				++level;
				node = getNode(node, false)->getParent();
			}
			return level;
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8466 B with plain inline with 7097 bytes differing
		__forceinline int getHeight(Index node) const
		{
			int maxHeight = 0;
			if (node)
			{
				const int baseLevel = getLevel(node);
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						if (!getNode(node, false)->isInternal())
						{
							maxHeight = hkMath::max2(maxHeight, getLevel(node) - baseLevel);
						}
					}
				}
				else
				{
					maxHeight = hkMath::max2(maxHeight, getLevel(node) - baseLevel);
				}
			}
			return maxHeight;
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8831 B with plain inline with 819 bytes differing
		__forceinline int countLeaves(Index node) const
		{
			int count = 0;
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						count += getNode(node, false)->isInternal() ? 0 : 1;
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		Index getRoot() const { return m_root; }

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8726 B with plain inline with 7223 bytes differing
		__forceinline Index nextLeftNode(Index node, Index root) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					return getNode(node, false)->getChild(0);
				}
				else
				{
					return nextRightNode(node, root);
				}
			}
			return 0;
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8906 B with plain inline with 1692 bytes differing
		__forceinline Index nextRightNode(Index node, Index root) const
		{
			if (node)
			{
				Index parent = getNode(node, false)->getParent();
				while (parent != root && internalIndex(parent, node))
				{
					node = parent;
					parent = getNode(node, false)->getParent();
				}
				Index rightNode = parent ? getNode(parent, false)->getChild(1) : node;
				if (parent != root || rightNode != node)
				{
					return rightNode;
				}
			}
			return 0;
		}

		int internalIndex(Index node, Index child) const
		{
			return getNode(node, false)->getChild(1) == child ? 1 : 0;
		}

	protected:

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 7555 B with plain inline with 5912 bytes differing
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = getNode(this->allocateNode());
				Node* sibling = getNode(insertionPoint);
				if (sibling->isInternal())
				{
					typename StorageT::MetricData metric; this->metricInitialize(leafAabb, metric);
					do
					{
						Node* children[2] = { getNode(sibling->getChild(0)), getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					}
					while (sibling->isInternal());
				}

				Index newParentIndex = getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				getNode(leafIndex)->setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				getNode(leafIndex)->setParent(0);
			}
		}

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 7427 B with plain inline with 5788 bytes differing
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint)
		{
			hkAabb leafAabb; getNode(leafIndex)->getAabb(leafAabb);
			internalInsert(leafIndex, insertionPoint, leafAabb);
		}

		void replaceChild(Index node, Index child, Index newChild)
		{
			getNode(node)->setChild(internalIndex(node, child), newChild);
		}

	public:

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};
}

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DynamicStorage
	{
		hkArray<CodecT> m_nodes;
	};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (class and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// src: PDB 1.10.155 (class and members)
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	// src: PDB 1.10.155 (class and members)
	struct Primitive
	{
		enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

		static Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b) return CUSTOM;
				else return TRIANGLE;
			}
			else if (a == 0xDE && b == 0xAD && c == 0xDE && d == 0xAD)
			{
				return INVALID;
			}
			else
			{
				return QUAD;
			}
		}

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (class and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices { hkUint32 m_data; };
		struct Primitives { hkUint32 m_data; };
		struct DataRuns { hkUint32 m_data; };

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildConfig
	{
		enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
		enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

		hkBool m_globalOptimizations;
		hkBool m_compactData;
		hkBool m_forceConvexQuads;
		hkBool m_preserveVertexOrder;
		hkBool m_vertexHasFlags;
		int m_balanceThreshold;
		Vrp m_vrp;
		Pbd m_pbd;
		int m_verbosity;
		hkBool m_weldVertices;
		hkReal m_weldTolerance;
		hkReal m_convexRadius;
		hkReal m_degenerateTolerance;
		hkReal m_maxCompressionError;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildMapping
	{
		hkArray<hkUint32> m_triangleIndexToKey;
		hkArray<hkUint32> m_customIndexToKey;
		hkArray<hkUint8> m_triangleVertexRotations;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(3.40282e+38f), m_compression(CM_LOCAL_4)
		{
			m_aabb.setEmpty();
		}

		hkAabb m_aabb;
		int m_numVertices;
		int m_customType;
		hkUint8 m_layerData;
		hkFixedInplaceArray<hkUint16, 3> m_tags;
		hkReal m_maxError;
		CompressionMode m_compression;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (class and members)
template <typename KeyT, typename SharedVertexT, int PrimitiveBits, int SectionBits>
struct hkcdStaticMeshTreeCommonConfig {};

// src: PDB 1.10.155 (class and members)
template <typename ConfigT, typename DataRunT>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// src: PDB 1.10.155 (class and members)
	struct EdgeBase
	{
		EdgeBase() {}
		EdgeBase(int t, int s) : m_t(t), m_s(s) {}

		int t() const { return m_t; }
		int s(int i) const { return (int(m_s) + i) % 3; }
		int s() const { return m_s; }

		hkUint32 m_t : 30;
		hkUint32 m_s : 2;
	};

	// src: PDB 1.10.155 (class and members)
	struct HalfEdge
	{
		HalfEdge() {}
		HalfEdge(int a, int b, int t, int s) : m_va(hkMath::min2(a, b)), m_vb(hkMath::max2(a, b)), m_e(t, s) {}

		bool operator<(const HalfEdge& other) const { return compare(other) < 0; }
		bool operator==(const HalfEdge& other) const { return compare(other) == 0; }
		int compare(const HalfEdge& other) const
		{
			if (m_va < other.m_va) return -1;
			if (m_va > other.m_va) return 1;
			if (m_vb < other.m_vb) return -1;
			if (m_vb > other.m_vb) return 1;
			return 0;
		}

		int m_va;
		int m_vb;
		EdgeBase m_e;
	};

	// src: PDB 1.10.155 (class and members)
	struct Quad
	{
		Quad() {}

		hkBool32 operator<(const Quad& other) const { return m_value < other.m_value; }

		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8563 B with plain inline with 6529 bytes differing
		template <typename ProviderT>
		__forceinline int index(const ProviderT& provider, int i) const
		{
			switch (i)
			{
				case 0: return provider.getIndex(m_edges[0].t(), m_edges[0].s(1));
				case 1: return provider.getIndex(m_edges[0].t(), m_edges[0].s(2));
				case 2: return provider.getIndex(m_edges[1].t(), m_edges[1].s(1));
				case 3: return provider.getIndex(m_edges[1].t(), m_edges[1].s(2));
			}
			return -1;
		}

		EdgeBase m_edges[2];
		hkReal m_value;
	};

	// src: PDB 1.10.155 (class and members)
	struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> {};

	// src: PDB 1.10.155 (class and members)
	struct SubTree
	{
		SubTree() {}
		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8824 B with plain inline with 817 bytes differing
		__forceinline SubTree(const DynamicTree& tree, hkUlong node, int layer)
			: m_node(node), m_layer(layer), m_numLeaves(tree.countLeaves(node)), m_numVertices(-1)
		{
		}

		hkUlong m_node;
		int m_layer;
		int m_numLeaves;
		int m_numVertices;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename ProviderT>
	struct BuildGeometryProvider : public hkGeometryUtils::IVertices
	{
		void overrideDomain(hkAabb& domain) const { m_provider.overrideDomain(domain); }
		virtual int getNumVertices() const { return m_provider.getNumVertices(); }
		int getNumTriangles() const { return m_provider.getNumTriangles(); }
		virtual void getVertex(int vi, hkVector4& vertexOut) const { m_provider.getVertex(vi, vertexOut); }
		void getIndices(int ti, int* indices) const
		{
			m_provider.getIndices(ti, indices);
			indices[0] = m_vMap[indices[0]];
			indices[1] = m_vMap[indices[1]];
			indices[2] = m_vMap[indices[2]];
		}
		hkUint8 getTriangleLayerData(int ti) const { return m_provider.getTriangleLayerData(ti); }
		template <typename T>
		void getTriangleData(int ti, T& data) const { m_provider.getTriangleData(ti, data); }
		int getNumCustomPrimitives() const { return m_provider.getNumCustomPrimitives(); }
		void getCustomPrimitiveInfos(int cpi, BuildCustomInfos& infos) const { m_provider.getCustomPrimitiveInfos(cpi, infos); }
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { m_provider.getCustomPrimitiveVertex(cpi, vi, vertexOut); }
		// Q14: forced inline, kept for the bytes; 8995 B with it (exact), 8909 B with plain inline with 6330 bytes differing
		__forceinline void getVertices(int ti, hkVector4* verticesOut) const
		{
			int i[3]; getIndices(ti, i);
			getVertex(i[0], verticesOut[0]);
			getVertex(i[1], verticesOut[1]);
			getVertex(i[2], verticesOut[2]);
		}
		// Q14: forced inline, kept for the carried copy of Quad::index and not for the target (8995 B, exact, either way); without it that copy is 112 B, the game's is 532 B
		__forceinline int getIndex(int ti, int vi) const { int i[3]; getIndices(ti, i); return i[vi]; }
		int isValid(int ti) const { return m_validTriangles.get(ti); }
		void clrValid(int ti) { m_validTriangles.clear(ti); }

		const ProviderT& m_provider;
		hkArray<int> m_vMap;
		hkBitField m_validTriangles;
	};

	struct Utilities
	{
		template <typename ProviderT>
		static bool buildStep12(const BuildConfig& config, ProviderT& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree);
	};

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DataRunT> m_primitiveDataRuns;
};

struct hknpShapeInstance;

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShapeCinfo
{
public:
	virtual ~hknpCompressedMeshShapeCinfo();
	virtual int getNumVertices() const = 0;
	virtual int getNumTriangles() const = 0;
	virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
	virtual void getIndices(int index, int* indices) const = 0;
	virtual hkUint16 getTriangleShapeTag(int index) const;
	virtual int getNumConvexShapes() const = 0;
	virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
	virtual hkUint16 getConvexShapeTag(int index) const;

	hkReal m_convexRadius;
	hkBool m_mergeCoplanarTriangles;
	hkReal m_mergeCoplanarTrianglesTolerance;
	hkBool m_flagInteriorTriangles;
	hkReal m_triangleDegeneracyTolerance;
	hkReal m_maxConvexShapeError;
	hkBool m_preserveVertexOrder;
	hkBool m_optimizeForSpeed;
	hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;
	hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	hknpCompressedMeshShapeTreeDataRunData() {}
	hknpCompressedMeshShapeTreeDataRunData(hkUint16 data) : m_data(data) {}
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

namespace hknpCompressedMeshShapeInternals
{
	// src: PDB 1.10.155 (class and members)
	struct GeometryProvider
	{
		// src: PDB 1.10.155 (class and members)
		struct PrimitiveCache
		{
			hkAabb m_aabb;
			hkArray<hkVector4> m_vertices;
		};

		void overrideDomain(hkAabb& domain) const {}
		int getNumVertices() const { return m_cInfo.getNumVertices(); }
		int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
		void getVertex(int vi, hkVector4& vertexOut) const { m_cInfo.getVertex(vi, vertexOut); }
		void getIndices(int ti, int* indices) const { m_cInfo.getIndices(ti, indices); }
		hkUint8 getTriangleLayerData(int ti) const { return 0; }
		void getTriangleData(int ti, hknpCompressedMeshShapeTreeDataRunData& data) const { data = m_cInfo.getTriangleShapeTag(ti); }
		int getNumCustomPrimitives() const { return m_cInfo.getNumConvexShapes(); }
		void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos& infos) const;
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { vertexOut = m_primitiveCaches[cpi]->m_vertices[vi]; }

		const hknpCompressedMeshShapeCinfo& m_cInfo;
		hkArray<PrimitiveCache*> m_primitiveCaches;
	};
}

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> MeshProvider;

// src: PC_PDB_2019 0x14158c8a0
template <>
template <>
bool MeshTree::Utilities::buildStep12<MeshProvider>(const BuildConfig& config, MeshProvider& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree)
{
	const int numTriangles = provider.getNumTriangles();

	mapping.m_triangleIndexToKey.clearAndDeallocate();
	mapping.m_triangleVertexRotations.clearAndDeallocate();
	mapping.m_customIndexToKey.clearAndDeallocate();
	mapping.m_triangleIndexToKey.setSize(numTriangles, hkUint32(-1));
	mapping.m_customIndexToKey.setSize(provider.getNumCustomPrimitives(), hkUint32(-1));
	mapping.m_triangleVertexRotations.setSize(numTriangles, 0);

	// Weld the vertices.
	if (config.m_weldVertices)
	{
		hkGeometryUtils::weldVerticesVirtual(&provider, provider.m_vMap, config.m_weldTolerance);
	}

	// Drop the degenerated triangles.
	int numDegeneratedTriangles = 0;
	if (config.m_degenerateTolerance >= 0)
	{
		hkSimdReal tolerance; tolerance.setFromFloat(config.m_degenerateTolerance);

		for (int i = 0; i < numTriangles; ++i)
		{
			if (provider.isValid(i))
			{
				int indices[3]; provider.getIndices(i, indices);
				const bool hasArea = Primitive::getType(indices[0], indices[1], indices[2], indices[2]) == Primitive::TRIANGLE;
				hkVector4 vertices[3]; provider.getVertices(i, vertices);
				if (!hasArea || hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
				{
					numDegeneratedTriangles++;
					provider.clrValid(i);
				}
			}
		}
	}

	if ((config.m_verbosity & 1) && numDegeneratedTriangles)
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Found " << numDegeneratedTriangles << " degenerated triangles in the input geometry, removing them.";
		hkError::messageReport(0, reportBuf, 0, 0);
	}

	// Pair the triangles that share an edge into quads.
	hkBitField quadTriangles(numTriangles, hkBitFieldValue::ZERO);
	{
		hkArray<HalfEdge> edges; edges.reserve(numTriangles * 3);
		for (int i = 0; i < numTriangles; ++i)
		{
			if (provider.isValid(i))
			{
				int indices[3];
				provider.getIndices(i, indices);
				edges.pushBackUnchecked(HalfEdge(indices[0], indices[1], i, 0));
				edges.pushBackUnchecked(HalfEdge(indices[1], indices[2], i, 1));
				edges.pushBackUnchecked(HalfEdge(indices[2], indices[0], i, 2));
			}
		}
		hkAlgorithm::quickSort(edges.begin(), edges.getSize());

		// Every pair of equal edges whose triangles carry the same data is a candidate.
		quads.reserve(numTriangles + 1);
		for (int ei = 0, ne = edges.getSize() - 1; ei < ne; ++ei)
		{
			const HalfEdge& edge = edges[ei];
			const int index0 = edge.m_e.t();
			hknpCompressedMeshShapeTreeDataRunData data0; provider.getTriangleData(index0, data0);
			const hkUint8 edgeLayer = provider.getTriangleLayerData(index0);
			int indices0[3]; provider.getIndices(index0, indices0);

			for (int nei = ei + 1; nei < ne && edge == edges[nei]; ++nei)
			{
				const HalfEdge& twin = edges[nei];
				const int index1 = twin.m_e.t();
				hknpCompressedMeshShapeTreeDataRunData twinData; provider.getTriangleData(index1, twinData);
				const hkUint8 twinLayer = provider.getTriangleLayerData(index1);
				if (data0 == twinData && edgeLayer == twinLayer)
				{
					int indices1[3]; provider.getIndices(index1, indices1);
					const int qv[4] = { indices0[edge.m_e.s(2)], indices0[edge.m_e.s()], indices1[twin.m_e.s(2)], indices1[twin.m_e.s()] };
					if (qv[1] == indices1[twin.m_e.s(1)] && qv[3] == indices0[edge.m_e.s(1)] && qv[0] != qv[2])
					{
						int quadEdges[2] = { ei, nei };
						bool makeQuad = true;
						if (config.m_forceConvexQuads)
						{
							hkVector4 vertices[4];
							provider.getVertex(qv[1], vertices[0]);
							provider.getVertex(qv[3], vertices[1]);
							provider.getVertex(qv[0], vertices[2]);
							provider.getVertex(qv[2], vertices[3]);

							hkVector4 a; a.setSub(vertices[1], vertices[0]);
							hkVector4 b; b.setSub(vertices[2], vertices[0]);
							hkVector4 c; c.setSub(vertices[3], vertices[0]);
							vertices[0].setCross(a, b);
							makeQuad = vertices[0].dot<3>(c) > -hkSimdReal::getConstant<HK_QUADREAL_EPS>();
						}

						if (makeQuad && config.m_preserveVertexOrder)
						{
							if (edge.m_e.s() != 2 || twin.m_e.s() != 0)
							{
								if (twin.m_e.s() != 2 || edge.m_e.s() != 0)
								{
									makeQuad = false;
								}
								else
								{
									hkMath::swap(quadEdges[0], quadEdges[1]);
								}
							}
						}

						if (makeQuad)
						{
							hkVector4 verts0[3]; provider.getVertices(index0, verts0);
							hkVector4 verts1[3]; provider.getVertices(index1, verts1);
							hkAabb box0; box0.setFromTriangle(verts0[0], verts0[1], verts0[2]);
							hkAabb box1; box1.setFromTriangle(verts1[0], verts1[1], verts1[2]);
							const hkSimdReal sa0 = hkVector4UtilInternal::surfaceArea(box0);
							const hkSimdReal sa1 = hkVector4UtilInternal::surfaceArea(box1);
							hkAabb compoundAabb = box0; compoundAabb.includeAabb(box1);
							const hkSimdReal csa = hkVector4UtilInternal::surfaceArea(compoundAabb);
							Quad& q = quads.expandOne();
							q.m_edges[0] = edges[quadEdges[0]].m_e;
							q.m_edges[1] = edges[quadEdges[1]].m_e;
							q.m_value = ((csa - sa0) + (csa - sa1)).getReal();

							// The indices of a quad must not read as those of another primitive type.
							if (Primitive::getType(q.index(provider, 0), q.index(provider, 1), q.index(provider, 2), q.index(provider, 3)) != Primitive::QUAD)
							{
								quads.popBack();
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		}

		// Keep the quads with the least empty space first, each triangle in one quad only.
		if (quads.getSize())
		{
			int numQuads = 0;
			hkAlgorithm::quickSort(quads.begin(), quads.getSize());
			for (int i = 0; i < quads.getSize(); ++i)
			{
				const Quad q = quads[i];
				const EdgeBase first = q.m_edges[0];
				const EdgeBase second = q.m_edges[1];
				if ((quadTriangles.get(first.t()) | quadTriangles.get(second.t())) == 0)
				{
					quads[numQuads++] = q;
					quadTriangles.set(first.t());
					quadTriangles.set(second.t());

					mapping.m_triangleVertexRotations[q.m_edges[0].t()] = DAT_14382aba0[q.m_edges[0].s()];
					mapping.m_triangleVertexRotations[q.m_edges[1].t()] = DAT_14382aba0[(q.m_edges[1].s() + 2) % 3];
				}
			}
			quads.setSize(numQuads);
		}
	}

	// One tree per layer; this mesh has one layer, whose tree is the master tree.
	hkPointerMap<int, int> layersMap;
	hkPointerMap<int, int> layersRevMap;
	hkLocalArray<DynamicTree*> layersTree(256);
	int numTrees = 1;
	layersTree.setSize(numTrees, 0);
	layersTree[0] = &masterTree;

	hkSimdReal convexRadius; convexRadius.load<1>(&config.m_convexRadius);
	int base = 0;
	masterTree.reserveLeaves(quads.getSize() + numTriangles);

	// Insert the quads.
	for (int i = 0; i < quads.getSize(); ++i)
	{
		hkAabb aabb; aabb.setEmpty();
		const int slot = layersMap.getWithDefault(provider.getTriangleLayerData(quads[i].m_edges[0].t()), 0);
		for (int j = 0; j < 4; ++j)
		{
			hkVector4 x; provider.getVertex(quads[i].index(provider, j), x);
			aabb.includePoint(x);
		}
		aabb.m_min.setSub(aabb.m_min, convexRadius);
		aabb.m_max.setAdd(aabb.m_max, convexRadius);

		layersTree[slot]->insert(aabb, hkUlong(base + i));
	}

	// Insert the triangles that are left.
	base += quads.getSize();
	for (int i = 0; i < numTriangles; ++i)
	{
		if (provider.isValid(i) && !quadTriangles.get(i))
		{
			hkVector4 vertices[3]; provider.getVertices(i, vertices);
			hkAabb aabb; aabb.setFromTriangle(vertices[0], vertices[1], vertices[2]);
			const int slot = layersMap.getWithDefault(provider.getTriangleLayerData(i), 0);
			aabb.m_min.setSub(aabb.m_min, convexRadius);
			aabb.m_max.setAdd(aabb.m_max, convexRadius);
			layersTree[slot]->insert(aabb, hkUlong(base + i));
		}
	}

	// Insert the custom primitives.
	base += numTriangles;
	for (int i = 0, ni = provider.getNumCustomPrimitives(); i < ni; ++i)
	{
		BuildCustomInfos bci; provider.getCustomPrimitiveInfos(i, bci);
		hkAabb aabb = bci.m_aabb;
		const int slot = layersMap.getWithDefault(bci.m_layerData, 0);
		if (aabb.isEmpty())
		{
			for (int j = 0; j < bci.m_numVertices; ++j)
			{
				hkVector4 x; provider.getCustomPrimitiveVertex(i, j, x);
				aabb.includePoint(x);
			}
			aabb.m_min.setSub(aabb.m_min, convexRadius);
			aabb.m_max.setAdd(aabb.m_max, convexRadius);
		}
		layersTree[slot]->insert(aabb, hkUlong(base + i));
	}

	// Optimize the tree of each layer.
	for (int treeIndex = 0; treeIndex < numTrees; ++treeIndex)
	{
		DynamicTree* tree = layersTree[treeIndex];

		if (config.m_globalOptimizations)
			tree->rebuildGlobalSAH(32, 128, 1);
		else
			tree->rebuildBranchSAH(tree->m_root, true, 32, 16);

		if (config.m_balanceThreshold > 0)
		{
			int currentHeight = tree->getHeight(tree->m_root);
			for (;;)
			{
				tree->balance(config.m_balanceThreshold, 0);
				const int balancedHeight = tree->getHeight(tree->m_root);
				if (balancedHeight < currentHeight)
				{
					currentHeight = balancedHeight;
				}
				else break;
			}
			tree->compactIndices();
		}

		if (numTrees > 1)
		{
			hkAabb layerBox; tree->getDomain(layerBox);
			masterTree.insert(layerBox, treeIndex);
		}
	}

	// Join the layers under the master tree. With one layer the compiler removes this part, but only after it has expanded
	// collectLeaves here, and that moves the registers of the code above.
	// Q14: kept for the bytes; 8995 B with it (exact), 8995 B with collectLeaves as plain inline, which is not expanded here, with 221 bytes differing.
	if (numTrees > 1)
	{
		hkArray<hkUlong> layerNodes; layerNodes.reserve(numTrees);
		masterTree.rebuildSAH(3, 32, 16);
		masterTree.collectLeaves(masterTree.getRoot(), layerNodes);
		for (int i = 0; i < layerNodes.getSize(); ++i)
		{
			const int treeIndex = (int)masterTree.getNode(layerNodes[i])->getData();
			masterTree.attachBranch(*layersTree[treeIndex], layerNodes[i]);
			delete layersTree[treeIndex];
			layersTree[treeIndex] = 0;
			roots.pushBack(SubTree(masterTree, layerNodes[i], layersRevMap.getWithDefault(treeIndex, -1)));
		}
	}
	else
	{
		roots.pushBack(SubTree(masterTree, masterTree.m_root, 0));
	}

	if (masterTree.m_numLeaves > 0)
	{
		hkAabb baseDomain; masterTree.getDomain(baseDomain);
		hkAabb widened = baseDomain; provider.overrideDomain(widened);
		masterTree.getNode(masterTree.getRoot())->setAabb(widened);
	}
	else
	{
		return false;
	}

	return true;
}
}   // namespace f4m_14158c8a0

// @f4 0x141597f60
// hkcdSimdTree::closestFromAabb<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>   hkcdsimdtree.inl:1405
namespace f4m_141597f70 {
// src: PC_PDB_2019 0x141597f70

extern "C" { extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4]; }

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	enum
	{
		UNARY_STACK_SIZE = 256
	};

	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }

		__forceinline hkUint32 getChildData(int i) const { return m_data[i]; }
	};

	struct TransposedAabb : hkcdFourAabb
	{
		__forceinline TransposedAabb() {}
		__forceinline TransposedAabb(const hkAabb& aabb)
		{
			splat(aabb);
		}

		__forceinline void splat(const hkAabb& aabb)
		{
			m_lx.setBroadcast<0>(aabb.m_min);
			m_ly.setBroadcast<1>(aabb.m_min);
			m_lz.setBroadcast<2>(aabb.m_min);
			m_hx.setBroadcast<0>(aabb.m_max);
			m_hy.setBroadcast<1>(aabb.m_max);
			m_hz.setBroadcast<2>(aabb.m_max);
		}
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void closestFromAabb(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, QUERY& query, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	__forceinline int sortVector(const hkVector4f& v)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(v);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(v);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(v);
		const int m0 = v.less(yzwx).getMask() & 7;
		const int m1 = v.less(zwxy).getMask() & 3;
		const int m2 = v.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	template <int A, int B>
	__forceinline unsigned int sortPushTwo(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		if (values(A) < values(B))
		{
			*stack++ = node->getChildData<B>();
			return node->getChildData<A>();
		}
		else
		{
			*stack++ = node->getChildData<A>();
			return node->getChildData<B>();
		}
	}

	template <int MASK>
	__forceinline unsigned int sortPushT(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(values, stack, node);
		case 5: return sortPushTwo<0, 2>(values, stack, node);
		case 9: return sortPushTwo<0, 3>(values, stack, node);
		case 6: return sortPushTwo<1, 2>(values, stack, node);
		case 10: return sortPushTwo<1, 3>(values, stack, node);
		case 12: return sortPushTwo<2, 3>(values, stack, node);
		default:
			{
				const int order = sortVector(values);
				const signed char* indices = hkcdSimdTreeUtils_Tables_g_orderingTable[order];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(indices[3]); }
				if (count > 2) { *stack++ = node->getChildData(indices[2]); }
				if (count > 1) { *stack++ = node->getChildData(indices[1]); }
				return node->getChildData(indices[0]);
			}
		}
	}

	__forceinline unsigned int sortPush(const hkVector4f& values, int mask, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPushT<1>(values, stack, node);
		case 2: return sortPushT<2>(values, stack, node);
		case 3: return sortPushT<3>(values, stack, node);
		case 4: return sortPushT<4>(values, stack, node);
		case 5: return sortPushT<5>(values, stack, node);
		case 6: return sortPushT<6>(values, stack, node);
		case 7: return sortPushT<7>(values, stack, node);
		case 8: return sortPushT<8>(values, stack, node);
		case 9: return sortPushT<9>(values, stack, node);
		case 10: return sortPushT<10>(values, stack, node);
		case 11: return sortPushT<11>(values, stack, node);
		case 12: return sortPushT<12>(values, stack, node);
		case 13: return sortPushT<13>(values, stack, node);
		case 14: return sortPushT<14>(values, stack, node);
		default: return sortPushT<15>(values, stack, node);
		}
	}
}

struct hkcdStaticMeshTreeBase_Section
{
	unsigned char _pad0[0x30];
	hkReal m_codecParms[6];           // +0x30 (offset[3], scale[3])
	hkUint32 m_firstPackedVertex;     // +0x48
	hkUint32 m_sharedVerticesData;    // +0x4c: low 8 = numPackedVertices, high 24 = sharedVerticesIndex offset
	hkUint32 m_primitivesData;        // +0x50: high 24 = primitives offset
	hkUint32 m_dataRunsData;          // +0x54: high 24 = dataRuns offset
	hkUint32 m_unused58;              // +0x58
	hkUint8 m_page;                   // +0x5c
	hkUint8 _pad5d[3];                // +0x5d..0x5f (sizeof == 0x60)
};

struct hkcdStaticMeshTreeBase_Tree
{
	unsigned char _pad0[0x40];
	hkArray<hkcdStaticMeshTreeBase_Section, hkContainerHeapAllocator> m_sections;      // +0x40
	hkArray<hkUint32, hkContainerHeapAllocator> m_primitives;                          // +0x50
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;                 // +0x60
	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;                      // +0x70
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;                      // +0x80
	hkArray<hkUint32, hkContainerHeapAllocator> m_dataRuns;                            // +0x90
};

struct hknpCollisionQueryCollector_Min
{
	unsigned char _pad0[0x10];
	hkSimdFloat32 m_earlyOutThreshold; // +0x10
};

namespace hknpCompressedMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryBase
	{
		unsigned char _pad0[0x20];
		hkVector4f m_offset;                                  // +0x20
		hkVector4f m_scale;                                   // +0x30
		const hkcdStaticMeshTreeBase_Tree* m_tree;            // +0x40
		const hkcdStaticMeshTreeBase_Section* m_section;      // +0x48
		const hkUint32* m_primitives;                         // +0x50
		const hkUint32* m_packedVertices;                     // +0x58
		const hkUint64* m_sharedVertices;                     // +0x60
		const hkUint16* m_sharedVerticesIndex;                // +0x68
		const hkUint32* m_dataRuns;                           // +0x70
		hkUint32 m_numPackedVertices;                         // +0x78
		int m_sectionIdx;                                     // +0x7c
		int m_cachedSectionIdx;                               // +0x80
		unsigned char _pad84[0x128 - 0x84];
		hknpCollisionQueryCollector_Min* m_collector;         // +0x128

		unsigned int processLeaf(int primIdx);

		__forceinline void setSection(int sectionIdx)
		{
			if (sectionIdx != m_sectionIdx || m_cachedSectionIdx != sectionIdx)
			{
				const hkcdStaticMeshTreeBase_Tree* tree = m_tree;
				m_section = &tree->m_sections[sectionIdx];
				m_cachedSectionIdx = sectionIdx;
				m_sectionIdx = sectionIdx;
				const hkcdStaticMeshTreeBase_Section* section = m_section;
				m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
				m_sharedVertices = &tree->m_sharedVertices[(int)((unsigned int)section->m_page << 16)];
				m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + ((hk_size_t)section->m_sharedVerticesData >> 8);
				m_dataRuns = tree->m_dataRuns.begin() + ((hk_size_t)section->m_dataRunsData >> 8);
				m_numPackedVertices = section->m_sharedVerticesData & 0xff;
				m_primitives = tree->m_primitives.begin() + ((hk_size_t)section->m_primitivesData >> 8);
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - (hk_size_t)(m_section->m_sharedVerticesData & 0xff);
			}
		}
	};

	struct GetClosestPointsToConvexQueryUnscaled : GetClosestPointsToConvexQueryBase
	{
		__forceinline unsigned int processLeaf(int leafKey, hkSimdFloat32& maxDistanceSquared)
		{
			int sectionIdx = (int)((unsigned int)leafKey >> 8);
			int primIdx = ((unsigned int)leafKey >> 1) & 0x7f;
			setSection(sectionIdx);
			unsigned int ret = GetClosestPointsToConvexQueryBase::processLeaf(primIdx);
			hkSimdFloat32 d;
			d.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistanceSquared = d * d;
			return ret;
		}
	};
}

template <>
void hkcdSimdTree::closestFromAabb<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>(
	const hkAabb& aabb,
	const hkSimdFloat32& maxDistanceSquared,
	hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
	unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	hkVector4f maxDist2;
	maxDist2.setAll(maxDistanceSquared);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
	*top++ = root << 1;
	const hkVector4f zero = hkVector4f::getZero();
	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkVector4f dx, dy, dz;
				dx.setSub(aabbT.m_lx, node.m_hx); dx.setMax(zero, dx);
				hkVector4f dx1; dx1.setSub(aabbT.m_hx, node.m_lx); dx.setMin(dx, dx1);
				dy.setSub(aabbT.m_ly, node.m_hy); dy.setMax(zero, dy);
				hkVector4f dy1; dy1.setSub(aabbT.m_hy, node.m_ly); dy.setMin(dy, dy1);
				dz.setSub(aabbT.m_lz, node.m_hz); dz.setMax(zero, dz);
				hkVector4f dz1; dz1.setSub(aabbT.m_hz, node.m_lz); dz.setMin(dz, dz1);
				hkVector4f dist2; dist2.setMul(dx, dx); dist2.addMul(dy, dy); dist2.addMul(dz, dz);
				hkVector4fComparison valid = node.m_lx.lessEqual(node.m_hx);
				hkVector4fComparison hit; hit.setAnd(valid, dist2.lessEqual(maxDist2));
				const int mask = hit.getMask();
				if (mask)
				{
					cur = hkcdSimdTreeUtils::sortPush(dist2, mask, top, &node);
					continue;
				}
				break;
			}
			else
			{
				hkSimdFloat32 d = maxDist2.getComponent<0>();
				query.processLeaf((int)(cur >> 1), d);
				maxDist2.setAll(d);
				break;
			}
		}
	}
	while (top != stack);

	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x5a9))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace f4m_141597f70

// @f4 0x14159fd20
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > >   hkcdstatictree.inl:300
namespace f4m_14159fd30 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};
// Index real vertices first. The decoder writes only the vector base of each vertex.
static_assert(__is_standard_layout(hkcdVertex), "vertex base layout");
static_assert(sizeof(hkcdVertex) == sizeof(hkVector4f), "vertex stride");
static_assert(__alignof(hkcdVertex) == __alignof(hkVector4f), "vertex alignment");

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{

			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			hkVector4f scale; scale.m_quad = _mm_load_ps(invBitScalesBuffer);
			config.m_scale.mul(scale);
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(const hkcdVertex& a, const hkcdVertex& b, const hkcdVertex& c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;
			vertices[3] = a;
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = _mm_load_ps(rayIn.m_origin.m_quad.m128_f32);
	ray.m_direction.m_quad = _mm_load_ps(directionIn.m_quad.m128_f32);
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.m_quad = _mm_mul_ps(_mm_load_ps(directionIn.m_quad.m128_f32), tailFraction.m_real);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(v0, axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(_mm_load_ps(v0.m_quad.m128_f32), isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkcdVertex* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], reinterpret_cast<hkVector4f&>(verticesOut[0]));
			decodeVertex(p.m_indices[1], reinterpret_cast<hkVector4f&>(verticesOut[1]));
			decodeVertex(p.m_indices[2], reinterpret_cast<hkVector4f&>(verticesOut[2]));
			decodeVertex(p.m_indices[3], reinterpret_cast<hkVector4f&>(verticesOut[3]));
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkcdVertex* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], reinterpret_cast<hkVector4f&>(verticesOut[i]));
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], reinterpret_cast<hkVector4f&>(verticesOut[i + 1]));
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], reinterpret_cast<hkVector4f&>(verticesOut[j]));
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkcdVertex* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ef770
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkcdVertex quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius; simdRadius.setFromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					const hkcdRay& capsuleRay = m_query->m_ray;
					hitResult = hkcdRayCastCapsule(capsuleRay, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


namespace hkcdTreeQueriesStacks
{
	template <int N, typename SLOT>
	struct Dynamic {};
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE>
		__forceinline void processLeaf(const NODE& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdTree4;
typedef hkcdTreeQueriesDynamic64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > MeshRay;

// src: PC_PDB_2019 0x14159fd30
template void hkcdTree4::processLeaf<MeshRay>(MeshRay& q, const hkcdTree4::NodeContext& leaf) const;
}   // namespace f4m_14159fd30

// @f4 0x1415a22b0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > >   hkcdstatictree.inl:300
namespace f4m_1415a22c0 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			if (q.isActive())
			{
				q.processLeaf(leaf);
			}
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

// src: PC_PDB_2019 hknpClosestHitCollector and hknpAllHitsCollector virtual methods
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = _mm_load_ps(rayIn.m_origin.m_quad.m128_f32);
	ray.m_direction.m_quad = _mm_load_ps(directionIn.m_quad.m128_f32);
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, directionIn);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(axisDir, v0);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(v0.m_quad, isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ed1f0, 0x1415eac50
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


namespace hkcdTreeQueriesStacks
{
	template <int N, typename SLOT>
	struct Dynamic {};
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct VisibilityWrapper : public BaseWrapper<QUERY>
	{
		__forceinline bool isActive() const { return m_visible; }

		template <typename NODE>
		__forceinline void processLeaf(const NODE& leaf)
		{
			// Once a leaf blocks the ray, the query stays occluded.
			m_visible = m_visible && (this->m_query->processLeaf(leaf, m_ray) != 0);
		}

		hkcdRay m_ray;
		bool m_visible;
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdTree4;
typedef hkcdTreeQueriesDynamic64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > MeshVisibility;
static_assert(sizeof(hkcdTree4) == 48, "Tree storage and domain");
static_assert(sizeof(hkcdTree4::NodeContext) == 64, "Bounds and leaf node");
static_assert(sizeof(MeshVisibility) == 80, "Query, ray and visibility");

// src: PC_PDB_2019 0x1415a22c0
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > >(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> >& q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext const& leaf) const;
}   // namespace f4m_1415a22c0

// @f4 0x1415a6e30
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Nod   hkcdtreequeriesinternals.inl:883
namespace f4m_1415a6e40 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};
// Index real vertices first. The decoder writes only the vector base of each vertex.
static_assert(__is_standard_layout(hkcdVertex), "vertex base layout");
static_assert(sizeof(hkcdVertex) == sizeof(hkVector4f), "vertex stride");
static_assert(__alignof(hkcdVertex) == __alignof(hkVector4f), "vertex alignment");

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{

			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			hkVector4f scale; scale.m_quad = _mm_load_ps(invBitScalesBuffer);
			config.m_scale.mul(scale);
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(const hkcdVertex& a, const hkcdVertex& b, const hkcdVertex& c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;
			vertices[3] = a;
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = _mm_load_ps(rayIn.m_origin.m_quad.m128_f32);
	ray.m_direction.m_quad = _mm_load_ps(directionIn.m_quad.m128_f32);
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.m_quad = _mm_mul_ps(_mm_load_ps(directionIn.m_quad.m128_f32), tailFraction.m_real);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(v0, axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(_mm_load_ps(v0.m_quad.m128_f32), isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkcdVertex* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], reinterpret_cast<hkVector4f&>(verticesOut[0]));
			decodeVertex(p.m_indices[1], reinterpret_cast<hkVector4f&>(verticesOut[1]));
			decodeVertex(p.m_indices[2], reinterpret_cast<hkVector4f&>(verticesOut[2]));
			decodeVertex(p.m_indices[3], reinterpret_cast<hkVector4f&>(verticesOut[3]));
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkcdVertex* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], reinterpret_cast<hkVector4f&>(verticesOut[i]));
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], reinterpret_cast<hkVector4f&>(verticesOut[i + 1]));
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], reinterpret_cast<hkVector4f&>(verticesOut[j]));
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkcdVertex* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ef770
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkcdVertex quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius; simdRadius.setFromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					const hkcdRay& capsuleRay = m_query->m_ray;
					hitResult = hkcdRayCastCapsule(capsuleRay, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


namespace hkcdTreeQueriesStacks
{
	template <int N, typename SLOT>
	struct Dynamic {};
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE>
		__forceinline void processLeaf(const NODE& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdTree4;
typedef hkcdTreeQueriesDynamic64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > MeshRay;

// src: PC_PDB_2019 0x1415a6e40
template void MeshRay::processLeaf<hkcdTree4::NodeContext>(const hkcdTree4::NodeContext& leaf) const;
}   // namespace f4m_1415a6e40

// @f4 0x1415a93c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> >::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeCont   hkcdtreequeriesinternals.inl:737
namespace f4m_1415a93d0 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			if (q.isActive())
			{
				q.processLeaf(leaf);
			}
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

// src: PC_PDB_2019 hknpClosestHitCollector and hknpAllHitsCollector virtual methods
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = _mm_load_ps(rayIn.m_origin.m_quad.m128_f32);
	ray.m_direction.m_quad = _mm_load_ps(directionIn.m_quad.m128_f32);
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.m_quad = _mm_mul_ps(directionIn.m_quad, tailFraction.m_real);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(axisDir, v0);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(v0.m_quad, isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ed1f0, 0x1415eac50
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


namespace hkcdTreeQueriesStacks
{
	template <int N, typename SLOT>
	struct Dynamic {};
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct VisibilityWrapper : public BaseWrapper<QUERY>
	{
		__forceinline bool isActive() const { return m_visible; }

		template <typename NODE>
		__forceinline void processLeaf(const NODE& leaf)
		{
			// Once a leaf blocks the ray, the query stays occluded.
			// Q14: keep the traversal guard separate from the accumulated visibility result.
			if (isActive())
			{
				m_visible = m_visible && (this->m_query->processLeaf(leaf, m_ray) != 0);
			}
		}

		hkcdRay m_ray;
		bool m_visible;
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdTree4;
typedef hkcdTreeQueriesDynamic64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > MeshVisibility;
static_assert(sizeof(hkcdTree4) == 48, "Tree storage and domain");
static_assert(sizeof(hkcdTree4::NodeContext) == 64, "Bounds and leaf node");
static_assert(sizeof(MeshVisibility) == 80, "Query, ray and visibility");

// src: PC_PDB_2019 0x1415a93d0
template void MeshVisibility::processLeaf<hkcdTree4::NodeContext>(const hkcdTree4::NodeContext& leaf);
}   // namespace f4m_1415a93d0

// @f4 0x1415af340
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynami   hkcdtreequeriesinternals.inl:319
namespace f4m_1415af350 {
// Q14: the game's Havok library was built with these switches, which leave the math classes without constructors and give
// hkSimdFloat32 its comparisons as members. Without them, in this order, 2903, 2045, 12, 1788 and 5443 bytes differ.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// src: PDB 1.10.155 (struct and members); the shared header has no getDirection()
struct hkcdRay
{
	const hkVector4f& getDirection() const { return m_direction; }
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];       // shape key masks, by the number of bits in use
extern const signed char hkcdRayCastTriangle_flagsToRayResultTable[64];     // ray cast results, by the query flags and the outcome of the edge tests
extern hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;             // the tolerance added around every triangle

class hknpBody;
class hknpWorld;
class hkRefCountedProperties;
class hknpCompressedMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpBodyIdPair;
struct hknpCollisionResult;

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155
struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4,
		COMPRESSED_MESH = 5,
		EXTERN_MESH = 6,
		STATIC_COMPOUND = 7,
		DYNAMIC_COMPOUND = 8,
		HEIGHT_FIELD = 9,
		COMPRESSED_HEIGHT_FIELD = 10,
		SCALED_CONVEX = 11,
		MASKED = 12,
		MASKED_COMPOUND = 13,
		LOD = 14,
		DUMMY = 15,
		USER_0 = 16,
		USER_1 = 17,
		USER_2 = 18,
		USER_3 = 19,
		NUM_SHAPE_TYPES = 20,
		INVALID = 21
	};
};

// src: PDB 1.10.155
struct hknpCollisionDispatchType
{
	enum Enum
	{
		NONE = 0,
		CONVEX = 1,
		COMPOSITE = 2,
		DISTANCE_FIELD = 3,
		USER = 4,
		NUM_TYPES = 5
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkRelArray
{
public:
	hkUint16 getSize() const { return m_size; }
	T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

// src: PDB 1.10.155 (class and members)
class hkcdVertex : public hkVector4f
{
public:
	const hkcdVertex& operator=(const hkcdVertex& v) { assign(v); return *this; }
	void assign(const hkVector4f& v) { m_quad = v.m_quad; }
};

// src: PDB 1.10.155 (struct and members)
template <typename STORAGE>
struct hkBitFieldStorage
{
	int getSize() const { return m_numBits; }

	STORAGE m_words;
	int m_numBits;
};

// src: PDB 1.10.155 (class and members)
template <typename STORAGE>
class hkBitFieldBase
{
public:
	int getSize() const { return m_storage.getSize(); }
	int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	STORAGE m_storage;
};

// src: PDB 1.10.155 (class)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
};

// src: PDB 1.10.155 (struct and members)
struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 2,
		ENABLE_INSIDE_HITS = 4,
		ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8
	};

	static void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

// src: PDB 1.10.155 (struct and members)
struct hkcdRayCastResult
{
	enum Enum
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	hkcdRayCastResult() {}
	hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
	explicit hkcdRayCastResult(int i) { m_value = (hkUint32)i; }
	hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

// src: PDB 1.10.155
enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE = 0,
	HK_CD_RAY_CAPSULE_CAP0 = 1,
	HK_CD_RAY_CAPSULE_CAP1 = 2,
	HK_CD_RAY_CAPSULE_BODY = 3
};

namespace hkcdRayCastTriangle
{
	// src: PDB 1.10.155 (function, parameter and local names)
	// Q14: forced inline; without it 8007 bytes differ (the function is 8625 bytes)
	template <bool ENABLE_DYNAMIC_TOLERANCE, bool SORT_EDGES, bool ENABLE_BEVEL_PLANE_CHECK>
	__forceinline hkcdRayCastResult _rayTriangleImpl(const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vCA; vCA.setSub(vA, vC);

		hkVector4f vN; vN.setCross(vAB, vCA);
		hkVector4f vAP; vAP.setSub(ray.m_origin, vA);
		hkVector4f end0; end0.setAddMul(vAP, ray.getDirection(), fractionInOut);

		const hkSimdFloat32 d = vN.dot<3>(vAP);
		const hkSimdFloat32 e = vN.dot<3>(end0);

		if ((d * e).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(d, d - e);
		nonUnitNormalOut.setFlipSign(vN, d);

		hkVector4f vBC; vBC.setSub(vC, vB);

		hkVector4f c0; c0.setCross(vAB, ray.getDirection());
		hkVector4f c1; c1.setCross(vBC, ray.getDirection());
		hkVector4f c2; c2.setCross(vCA, ray.getDirection());

		fractionInOut = fraction * fractionInOut;

		int side;
		hkVector4f dots;
		hkVector4f eps4;
		hkVector4f edgeLengths;
		{
			hkVector4f edgeLenSqrd;
			if (ENABLE_DYNAMIC_TOLERANCE)
			{
				hkVector4Util::dot3_4vs4(vAB, vAB, vBC, vBC, vCA, vCA, ray.getDirection(), ray.getDirection(), edgeLenSqrd);
			}
			side = d.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;

			hkVector4f r0, r1, r2;
			if (SORT_EDGES)
			{
				r0.setAdd(vA, vB);
				r1.setAdd(vB, vC);
				r2.setAdd(vC, vA);
				hkVector4f o2; o2.setAdd(ray.m_origin, ray.m_origin);
				r0.setSub(o2, r0);
				r1.setSub(o2, r1);
				r2.setSub(o2, r2);
			}
			else
			{
				r0.setSub(ray.m_origin, vA);
				r1.setSub(ray.m_origin, vB);
				r2.setSub(ray.m_origin, vC);
			}

			if (ENABLE_DYNAMIC_TOLERANCE)
			{
				edgeLengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(edgeLenSqrd);
				const hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
				const hkSimdFloat32 rayLength = edgeLengths.getW();
				hkVector4f crossMag; crossMag.setMul(edgeLengths, rayLength);

				hkSimdFloat32 eps; eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
				if (SORT_EDGES)
				{
					eps.add(eps);
				}
				eps4.setMul(crossMag, eps);
			}

			hkVector4Util::dot3_3vs3(c0, r0, c1, r1, c2, r2, dots);
		}

		if (!ENABLE_DYNAMIC_TOLERANCE)
		{
			const hkVector4fComparison notOutside = dots.lessZero();
			const int mask = notOutside.getMask();
			const int maskIndex = ((flags.get() & 3) << 4) + mask;
			return hkcdRayCastResult(hkcdRayCastTriangle_flagsToRayResultTable[maskIndex]);
		}

		hkVector4f negEps; negEps.setNeg<4>(eps4);
		const hkVector4fComparison notInside = dots.greater(eps4);
		const hkVector4fComparison notOutside = dots.less(negEps);
		const int imask = notInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		const int omask = notOutside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		const int hit = (side >> imask) | (side >> omask);
		const int invFlags = flags.get() ^ (hkcdRayQueryFlags::DISABLE_BACK_FACING_TRIANGLE_HITS | hkcdRayQueryFlags::DISABLE_FRONT_FACING_TRIANGLE_HITS);
		const int check = side & invFlags;
		const int isHit = hit & check;

		if (!ENABLE_BEVEL_PLANE_CHECK)
		{
			return hkcdRayCastResult(isHit);
		}

		if (!flags.anyIsSet(hkcdRayQueryFlags::ENABLE_EXTRA_TRIANGLE_BEVELPLANES))
		{
			return hkcdRayCastResult(isHit);
		}

		const hkSimdFloat32 maxEdgeLen = edgeLengths.horizontalMax<3>();
		const hkSimdFloat32 areaSqrd = vN.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
		if (maxEdgeLen * maxEdgeLen < areaSqrd * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>()))
		{
			return hkcdRayCastResult(isHit);
		}

		hkVector4f edgePlaneLenSqrd; hkVector4Util::dot3_3vs3(c0, c0, c1, c1, c2, c2, edgePlaneLenSqrd);
		hkVector4f edgePlaneLenInv; edgePlaneLenInv.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(edgePlaneLenSqrd);

		hkVector4f c0S; c0S.setMul(c0, edgePlaneLenInv.getComponent<0>());
		hkVector4f c1S; c1S.setMul(c1, edgePlaneLenInv.getComponent<1>());
		hkVector4f c2S; c2S.setMul(c2, edgePlaneLenInv.getComponent<2>());

		hkVector4f b0; b0.setAdd(c2S, c0S);
		hkVector4f b1; b1.setAdd(c0S, c1S);
		hkVector4f b2; b2.setAdd(c1S, c2S);
		hkVector4f bcrossLenSqrd; hkVector4Util::dot3_4vs4(b0, b0, b1, b1, b2, b2, ray.getDirection(), ray.getDirection(), bcrossLenSqrd);

		hkVector4f beps;
		hkVector4f bdots;
		{
			hkVector4f r0; r0.setSub(ray.m_origin, vA);
			hkVector4f r1; r1.setSub(ray.m_origin, vB);
			hkVector4f r2; r2.setSub(ray.m_origin, vC);

			hkVector4f bcrossMag; bcrossMag.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(bcrossLenSqrd);
			const hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			const hkSimdFloat32 rayLength = bcrossMag.getW();

			hkSimdFloat32 eps; eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_2>());
			beps.setMul(bcrossMag, eps);

			hkVector4Util::dot3_3vs3(b0, r0, b1, r1, b2, r2, bdots);
		}

		bdots.setFlipSign(bdots, d);
		const hkVector4fComparison notBInside = bdots.greater(beps);
		const int bimask = notBInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		if (bimask)
		{
			return hkcdRayCastResult::NO_HIT;
		}
		return hkcdRayCastResult(isHit);
	}
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 8409 bytes differ (the function is 9344 bytes)
static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* __restrict projectionOut = 0)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
	fraction.setClampedZeroOne(fraction);

	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	hkSimdFloat32 projLengthSqrd = projection.lengthSquared<3>();
	if (projectionOut)
	{
		hkVector4f projectionOnLine; projectionOnLine.setAdd(point, projection);
		projectionOut->setXYZ_W(projectionOnLine, fraction);
	}
	return projLengthSqrd;
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 8610 bytes differ (the function is 9296 bytes)
__forceinline hkBool32 hkcdClosestPointLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f d12; d12.setSub(B, A);

	hkSimdFloat32 R = dA.dot<3>(dB);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = dB.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = dB.dot<3>(dB);

	hkSimdFloat32 numer = (S1 * D2 - S2 * R);
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

	hkVector4fComparison mask = denom.greater(epsilon);
	t.setDiv(numer, denom);
	t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	u = (t * R - S2) / D2;
	return mask.anyIsSet();
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 8018 bytes differ (the function is 8732 bytes)
__forceinline hkcdRayCastResult hkcdRayCastSphere(const hkcdRay& ray, hkVector4fParameter spherePosAndRadius, hkSimdFloat32* __restrict hitFractionInOut, hkVector4f* __restrict normalOut, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.getDirection();
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	// The closest point of the ray's line to the centre keeps the quadratic's terms close together.
	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_MID, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);
	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);
	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	hkSimdFloat32 hitFraction = *hitFractionInOut;
	if (t.isLessZero() | t.isGreaterEqual(a * hitFraction))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.getDirection(), t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;

	int isInsideHitMask = isInsideHit.getMask();
	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 6447 bytes differ (the function is 6882 bytes)
__forceinline hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, hkVector4fParameter vertex0, hkVector4fParameter vertex1, hkSimdFloat32Parameter radius, hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.getDirection();
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f dB; dB.setSub(vertex1, vertex0);
	hkSimdFloat32 radiusSq = radius * radius;
	hkSimdFloat32 fraction = *fractionInOut;
	hkVector4fComparison isInverseRay; isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkVector4fComparison isInsideComparison;
	hkcdRayCastResult success = hkcdRayCastResult::FRONT_FACE_HIT;

	{
		hkSimdFloat32 sToCylDistSq = hkcdPointSegmentDistanceSquared(ray.m_origin, vertex0, vertex1);
		isInsideComparison = sToCylDistSq.less(radiusSq);
		if (isInsideComparison.allAreSet())
		{
			success = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
			if (!insideHits.allAreSet())
			{
				return hkcdRayCastResult::NO_HIT;
			}
			else
			{
				// The ray starts inside: cast a shortened, reversed ray that starts outside the capsule.
				hkVector4f endPoint; endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
				hkSimdFloat32 sToCylDistSq2 = hkcdPointSegmentDistanceSquared(endPoint, vertex0, vertex1);
				isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
				hkSimdFloat32 inRaySize = ray.getDirection().length<3>();
				hkSimdFloat32 invRayMaxSize = dB.length<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
				hkSimdFloat32 invRaySize; invRaySize.setMin(invRayMaxSize, inRaySize * (*fractionInOut));
				invScale.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(invRaySize, inRaySize);

				ray.m_direction.setMul(rayIn.m_direction, invScale);
				ray.m_direction.setNeg<3>(ray.m_direction);
				ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);

				fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
				if (sToCylDistSq2 < radiusSq)
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
	}

	hkSimdFloat32 infInfDistSquared;
	hkSimdFloat32 t, u;
	{
		hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);
		hkVector4f p, q;
		p.setAddMul(ray.m_origin, dA, t);
		q.setAddMul(vertex0, dB, u);
		hkVector4f diff; diff.setSub(p, q);
		infInfDistSquared = diff.lengthSquared<3>();
		if (infInfDistSquared > (radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 axisLength;
	hkVector4f axis;
	hkSimdFloat32 ipT;
	{
		axis = dB;
		{
			hkSimdFloat32 axisLengthSqrd = axis.lengthSquared<3>();
			hkVector4fComparison mask = axisLengthSqrd.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
			axisLength = axis.normalizeWithLength<3, HK_ACC_MID, HK_SQRT_IGNORE>();
			axisLength.zeroIfFalse(mask);
			axis.zeroIfFalse(mask);
		}

		// flatDir is the ray's direction in the plane across the axis; it is zero when the two are parallel.
		hkSimdFloat32 component = dA.dot<3>(axis);
		hkVector4f flatDir; flatDir.setAddMul(dA, axis, -component);
		hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();
		hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
		hkSimdFloat32 d = (radius * radius - infInfDistSquared) / flatDirLengthSquared3;
		ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), t - d.sqrt());
	}

	if (ipT >= fraction)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 ptHeight;
	hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);
	hkVector4f intersectPt; intersectPt.setAddMul(ray.m_origin, ray.getDirection(), ipT);
	hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
	ptHeight = ptProj - pointAProj;

	if (ipT.isGreaterEqualZero())
	{
		if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength))
		{
			hkVector4f projPtOnAxis; projPtOnAxis.setInterpolate(vertex0, vertex1, ptHeight / axisLength);
			hkVector4f normal; normal.setSub(intersectPt, projPtOnAxis);
			normal.normalize<3>();
			*normalOut = normal;

			hkSimdFloat32 invIpT; invIpT.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ipT);
			invIpT.setMul(invIpT, invScale);
			fractionInOut->setSelect(isInverseRay, invIpT, ipT);
			*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
			return success;
		}
	}

	{
		hkSimdFloat32 fromLocalProj = ray.m_origin.dot<3>(axis);
		hkSimdFloat32 projParam = fromLocalProj - pointAProj;
		hkVector4f fromPtProjAxis; fromPtProjAxis.setInterpolate(vertex0, vertex1, projParam / axisLength);
		hkVector4f axisToRayStart; axisToRayStart.setSub(ray.m_origin, fromPtProjAxis);
		if (ipT.isLessZero() && axisToRayStart.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}

		// Only the cap on the side of the intersection point can be hit.
		hkVector4f capEnd;
		hkVector4fComparison mask = ptHeight.lessEqualZero();
		capEnd.setSelect(mask, vertex0, vertex1);
		capEnd.setW(radius);
		if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
		{
			hkSimdFloat32 invFraction; invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
			invFraction.setMul(invFraction, invScale);
			fractionInOut->setSelect(isInverseRay, invFraction, fraction);
			*hitTypeOut = mask.anyIsSet() ? HK_CD_RAY_CAPSULE_CAP0 : HK_CD_RAY_CAPSULE_CAP1;
			return success;
		}
		return hkcdRayCastResult::NO_HIT;
	}
}

namespace hkcdGsk
{
	// src: PDB 1.10.155 (struct and members)
	struct LinearCastInput
	{
		LinearCastInput(hkReal convexRadiusA, hkReal convexRadiusB, hkReal eps = 0.001f)
		{
			const hkReal radiusAB = convexRadiusA + convexRadiusB;
			const hkReal tol = radiusAB + eps;
			const hkReal tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct RayCastInput : public LinearCastInput
	{
		RayCastInput(hkReal convexRadiusA, hkReal eps = 0.001f) : LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	// src: PDB 1.10.155 (struct and members)
	struct RayCastOutput
	{
		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

// src: PDB 1.10.155 (class and members)
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1,
		IS_CONVEX_POLYTOPE_SHAPE = 2,
		IS_COMPOSITE_SHAPE = 4,
		IS_HEIGHT_FIELD_SHAPE = 8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: the alignment of the shape stands on its first member, as in the shared header; without it 4 bytes differ
	__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;

protected:

public:
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexShape : public hknpShape
{
public:
	virtual ~hknpConvexShape();
	virtual hknpShapeType::Enum getType() const;

protected:

public:
	hkRelArray<hkcdVertex> m_vertices;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	virtual ~hknpConvexPolytopeShape();
	virtual hknpShapeType::Enum getType() const;

protected:

public:
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and members)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	// Q14: forced inline; without it 8867 bytes differ (the function is 9406 bytes)
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		// Q14: no byte of processLeaf needs __restrict on these locals, but without it this helper is 310 bytes, not the 349 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = a;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(0);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	enum Preset { INVALID = 0xffff, PRESET_DEFAULT = 0 };
	hknpMaterialId(Preset preset) { m_value = (hkUint16)preset; }
	// Q14: forced inline; without it 5443 bytes differ (the function is 9617 bytes)
	__forceinline hknpMaterialId() {}
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct and members)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	enum Preset { INVALID = 0x7fffffff, PRESET_WORLD = 0 };
	hknpBodyId() {}
	hknpBodyId(Preset preset) { m_value = (hkUint32)preset; }
	hknpBodyId(const hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct)
struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};

// src: PDB 1.10.155 (struct)
struct hknpBodyQualityId : public hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};

// src: PDB 1.10.155 (struct)
struct hknpCollisionFlags : public hkFlags<void, int> {};

// src: PDB 1.10.155 (class and members)
class hknpBody
{
public:
	enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };

	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	hkUint64 m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
	virtual int calcSize() const = 0;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<hkReal> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type { TYPE_NULL = 0, TYPE_MATERIAL_PALETTE = 1, TYPE_UFM = 2, TYPE_USER = 3 };

	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type { TYPE_UNKNOWN = 0, TYPE_CONSTRAINT = 1, TYPE_GROUP = 2, TYPE_PAIR = 3, TYPE_USER = 4 };

	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionResult
{
	// src: PDB 1.10.155 (struct and members)
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	// Q14: forced inline; without it 4826 bytes differ (the function is 9488 bytes)
	__forceinline hknpCollisionResult() { clear(); }
	// Q14: forced inline; without it 4826 bytes differ (the function is 9488 bytes)
	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parentAabb, const Codec3Axis& codec, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool32 isInternal() const { return m_data & 1; }
		int getData() const { return m_data >> 1; }
		int getDelta() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename NODE>
	class DynamicStorage
	{
	public:
		const NODE* getNode(int index, bool) const { return &m_nodes[index]; }

		hkArray<NODE, hkContainerHeapAllocator> m_nodes;
	};

	// src: PDB 1.10.155 (class)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		// src: PDB 1.10.155 (struct and members)
		struct Slot
		{
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// src: PDB 1.10.155 (struct and member)
		struct NodeContext : public Slot
		{
			const Codec3Axis4* operator->() const { return m_node; }

			const Codec3Axis4* m_node;
		};

		// Q14: forced inline; without it 11 bytes differ (the function is 11 bytes)
		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const { q.processLeaf(leaf); }

		int findLeafByValue(int value) const
		{
			for (int i = 0; i < this->m_nodes.getSize(); ++i)
			{
				if (!this->m_nodes[i].isInternal())
				{
					if (value == this->m_nodes[i].getData())
					{
						return i;
					}
				}
			}
			return -1;
		}
		void getDomain(hkAabb& aabb) const { aabb = m_domain; }

		void getNodeAabb(int node, hkAabb& aabb) const
		{
			hkAabb currentAabb;
			int currentNode = 0;
			getDomain(currentAabb);
			while (currentNode != node)
			{
				hkAabb childAabb;
				const int childrenIndex[2] = { currentNode + 1, currentNode + this->getNode(currentNode, true)->getDelta() };
				Codec3Axis::unpack(currentAabb, *this->getNode(childrenIndex[node >= childrenIndex[1]], true), childAabb);
				currentNode = childrenIndex[node >= childrenIndex[1]];
				currentAabb = childAabb;
			}
			aabb = currentAabb;
		}

		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// The steps of one vertex code unit, for the 11/11/10 and the 5/5/6 bit codes, loaded as whole vectors.
// Q14: aligned as the game's data is; without it 537 and 306 bytes differ
extern __declspec(align(16)) hkReal DAT_14382ab80[4];
extern __declspec(align(16)) hkReal DAT_14382ab90[4];

// src: PDB 1.10.155 (struct and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	enum CompressionMode
	{
		CM_GLOBAL = 0,
		CM_LOCAL_4 = 1,
		CM_LOCAL_2 = 2,
		CM_AUTO = 3
	};

	// src: PDB 1.10.155 (struct and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
		void load(const hkReal data[6])
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum { BITS_Z = 8 * sizeof(T) - BITS_X - BITS_Y };

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			const hkReal* invBitScalesBuffer = sizeof(T) == sizeof(hkUint16) ? DAT_14382ab90 : DAT_14382ab80;
			hkVector4f invBitScales = *(hkVector4f*)&invBitScalesBuffer[0];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(invBitScales);
		}

		static void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			// Q14: the masks are loaded as whole vectors; without the alignment 4, 34 and 39 bytes differ
			static __declspec(align(16)) const hkUint32 maskX[4] = { (1 << BITS_X) - 1, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, (1 << BITS_Y) - 1, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, (1 << BITS_Z) - 1, 0 };

			hkVector4f rv;
			if (sizeof(T) == sizeof(hkUint32))
			{
				hkIntVector a; a.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(a); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(a); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint64))
			{
				hkIntVector a; a.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector y; y.setShiftRight128<2>(a); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector z; z.setShiftRight32<10>(a); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint16))
			{
				hkIntVector iv;
				iv.set(int(vertex & ((1 << BITS_X) - 1)), int((vertex >> BITS_X) & ((1 << BITS_Y) - 1)), int((vertex >> (BITS_X + BITS_Y)) & ((1 << BITS_Z) - 1)), 0);
				iv.convertS32ToF32(rv);
			}
			output.setAddMul(config.m_origin, rv, config.m_scale);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename RUN_DATA>
	struct PrimitiveDataRunBase
	{
		const RUN_DATA& getValue() const { return m_value; }
		int getIndex() const { return m_index; }
		int getCount() const { return m_count; }

		RUN_DATA m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		// src: PDB 1.10.155 (struct and members)
		struct SharedVertices
		{
			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct Primitives
		{
			hkUint32 getFirst() const { return m_data >> 8; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			hkUint32 getCount() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		static Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}
		Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		hkUint8 m_indices[4];
	};

	template <typename T, typename STORAGE>
	static int fetchIndex(int i)
	{
		const int count = sizeof(STORAGE) / sizeof(T);
		return (i & ~(count - 1)) + (count - 1) - (i & (count - 1));
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (struct)
template <typename PACKED, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
	typedef PACKED PackedVertex;
	typedef SHARED SharedVertex;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<PACKED, BITS_PACKED, BITS_PACKED> PackedVertexCodec;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<SHARED, BITS_SHARED, BITS_SHARED> SharedVertexCodec;
};

// src: PDB 1.10.155 (struct and members)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	typedef typename CONFIG::PackedVertex PackedVertex;
	typedef typename CONFIG::SharedVertex SharedVertex;

	// src: PDB 1.10.155 (struct and members)
	struct Decoder
	{
		// Q14: forced inline; without it 8427 bytes differ (the function is 8956 bytes)
		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				CONFIG::SharedVertexCodec::decode(m_sharedParms, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				CONFIG::PackedVertexCodec::decode(m_packedParms, m_packedVertices[localIndex], vertexOut);
			}
		}

		// Q14: forced inline; without it 8260 bytes differ (the function is 8858 bytes)
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& primitive = *getPrimitive(localIndex);
			decodeVertex(primitive.m_indices[0], verticesOut[0]);
			decodeVertex(primitive.m_indices[1], verticesOut[1]);
			decodeVertex(primitive.m_indices[2], verticesOut[2]);
			decodeVertex(primitive.m_indices[3], verticesOut[3]);
			return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
		}

		const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		typename Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }
		hkUint32 getPrimitiveKey(int localIndex, int triangle) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (localIndex << 1) | triangle;
		}

		int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] & 0xf; }
		CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] >> 4) & 3); }
		int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] >> 6) & 3; }
		int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] >> 8; }

		template <typename T>
		const T& getCustomPrimitiveTag(int localIndex, int tagIndex) const
		{
			return reinterpret_cast<const T&>(m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0] + 2 + tagIndex]);
		}

		// Q14: forced inline; without it 8030 bytes differ (the function is 8612 bytes)
		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < numVertices; ++i)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
			}
		}

		// Q14: forced inline; without it 7641 bytes differ (the function is 8144 bytes)
		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 firstShared = m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
			case CM_GLOBAL:
				decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms, numVertices, m_sharedVertices + firstShared, verticesOut);
				break;
			case CM_LOCAL_4:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(codecParameters, numVertices, reinterpret_cast<const hkUint32*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			case CM_LOCAL_2:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(codecParameters, numVertices, reinterpret_cast<const hkUint16*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 0x1f3))
					{
						__debugbreak();
					}
				}
			}
			return numVertices;
		}

		// Q14: forced inline; without it 8962 bytes differ (the function is 9511 bytes)
		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DATARUN* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRunData* data = 0;
			int searchBounds[2] = { 0, int(m_section->m_dataRuns.getCount()) - 1 };
			for (;;)
			{
				const int count = searchBounds[1] - searchBounds[0] + 1;
				if (count > 4)
				{
					const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
					const int delta = localIndex - runs[midPoint].getIndex();
					if (delta >= 0)
					{
						if (delta < runs[midPoint].getCount())
						{
							data = &runs[midPoint].getValue();
							break;
						}
						searchBounds[0] = midPoint + 1;
					}
					else
					{
						searchBounds[1] = midPoint;
					}
				}
				else
				{
					runs += searchBounds[0];
					for (int i = 0; i < count; ++i, ++runs)
					{
						const int delta = localIndex - runs->getIndex();
						if (delta >= 0 && delta < runs->getCount())
						{
							data = &runs->getValue();
							break;
						}
					}
					break;
				}
			}
			return *data;
		}

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const PackedVertex* m_packedVertices;
		const SharedVertex* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	// src: PDB 1.10.155 (struct and member)
	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<PackedVertex, hkContainerHeapAllocator> m_packedVertices;
	hkArray<SharedVertex, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	enum CustomPrimitiveType
	{
		CUSTOM_PRIMITIVE_SPHERE = 0,
		CUSTOM_PRIMITIVE_CAPSULE = 1,
		CUSTOM_PRIMITIVE_CONVEX = 2,
		NUM_CUSTOM_PRIMITIVE_TYPES = 3
	};

	// src: PDB 1.10.155 (union and members)
	union F32I32
	{
		hkReal m_f32;
		int m_i32;
	};

	static hkReal decode16(const hkInt16& valueI16)
	{
		F32I32 value;
		value.m_i32 = int(valueI16) << 16;
		return value.m_f32;
	}

	// src: PDB 1.10.155 (struct and members)
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
	};

	// src: PDB 1.10.155 (struct and members)
	struct BaseUnaryQuery : public hknpCompressedMeshShapeTree::BaseUnaryQuery
	{
		bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hkUint32 key) const
		{
			return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
		}

		int m_bitsShift;
		const KeyMask* m_mask;
	};

	// src: PDB 1.10.155 (struct and members)
	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_queryFlags;

		hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
	};

	// src: PDB 1.10.155 (struct)
	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		// Q14: forced inline; without it 28 bytes differ (the function is 28 bytes)
		__forceinline hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
		{
			const hkcdStaticMeshTreeBase::Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
			if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
			{
				return 1;
			}

			hkVector4f quadVertices[4];
			hkVector4f normal; normal.setZero();

			int numTriangles = 1;
			for (int i = 0; i < numTriangles; ++i)
			{
				const hknpShape* targetShape = 0;
				hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
				hkSimdFloat32 fraction = getFraction();

				if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					if (i == 0)
					{
						numTriangles = pType;
						m_decoder.decodePrimitive(primitiveIndex, quadVertices);
					}

					hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
					if (!hitResult.isHit())
					{
						continue;
					}
					targetShape = m_queryContext->m_targetTriangle;
				}

				const hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
				if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, primitiveKey))
				{
					continue;
				}

				const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_decoder.m_mesh->m_bitsPerKey);
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex);
					if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
					{
						hknpTriangleShape* targetTriangle = m_queryContext->m_targetTriangle;
						targetTriangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
						targetTriangle->m_convexRadius = m_targetShape->m_convexRadius;
					}

					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, targetShape, &targetChildShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput shapeFilterInputA;
						shapeFilterInputA.m_filterData = m_query->m_filterData;
						shapeFilterInputA.m_body = 0;
						shapeFilterInputA.m_rootShape = 0;
						shapeFilterInputA.m_parentShape = 0;
						shapeFilterInputA.m_shapeKey = 0xffffffff;
						shapeFilterInputA.m_shape = 0;

						hknpCollisionFilter::FilterInput shapeFilterInputB;
						shapeFilterInputB.m_filterData = targetChildShapeFilterData;
						shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
						shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
						shapeFilterInputB.m_parentShape = m_targetShape;
						shapeFilterInputB.m_shapeKey = shapeKey;
						shapeFilterInputB.m_shape = targetShape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
						{
							continue;
						}
					}
				}

				if (pType == hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					hkcdVertex vertices[112];
					hkReal convexRadius;
					const int numTags = m_decoder.getCustomPrimitiveNumTags(primitiveIndex);
					if (numTags > 0)
					{
						convexRadius = decode16(m_decoder.template getCustomPrimitiveTag<hkInt16>(primitiveIndex, 0));
					}
					else
					{
						convexRadius = m_targetShape->m_convexRadius;
					}

					const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);

					const CustomPrimitiveType customType = CustomPrimitiveType(m_decoder.getCustomPrimitiveType(primitiveIndex));
					switch (customType)
					{
					case CUSTOM_PRIMITIVE_SPHERE:
						{
							hkVector4f sphere = vertices[0]; sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
							hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
							if (!hitResult.isHit())
							{
								return 1;
							}
						}
						break;
					case CUSTOM_PRIMITIVE_CAPSULE:
						{
							hkcdRayCastCapsuleHitType hitType;
							const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(convexRadius);
							hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], radius, &fraction, &normal, &hitType, m_queryFlags);
							if (!hitResult.isHit())
							{
								return 1;
							}
						}
						break;
					case CUSTOM_PRIMITIVE_CONVEX:
						{
							for (int j = 0; j < numVertices; ++j)
							{
								vertices[j].setInt24W(j);
							}
							for (int j = numVertices; j & 3; ++j)
							{
								vertices[j] = vertices[j - 1];
							}

							hkcdGsk::RayCastInput input(convexRadius);
							input.m_from = m_query->m_ray.m_origin;
							input.m_direction.setMul(m_query->m_ray.getDirection(), fraction);
							hkcdGsk::RayCastOutput output;
							output.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
							const bool isHit = hkcdGsk::rayCast(vertices, numVertices, input, output);
							if (isHit)
							{
								hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
								normal = output.m_normalOut;
								fraction.mul(output.m_fractionInOut);
							}
							else
							{
								return 1;
							}
						}
						break;
					default:
						return 1;
					}
				}

				if (fraction.isLessEqual(getFraction()))
				{
					normal.normalize<3, HK_ACC_MID, HK_SQRT_IGNORE>();
					hkVector4f position; position.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.getDirection(), fraction);

					hknpCollisionResult result;
					result.m_queryType = hknpCollisionQueryType::RAY_CAST;
					result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
					result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
					result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
					result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
					result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
					result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
					result.m_hitBodyInfo.m_shapeKey = shapeKey;
					result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
					result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
					result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
					result.m_hitResult = hitResult.m_value;
					fraction.store<1>(&result.m_fraction.ref());
					m_collector->addHit(result);
				}
			}
			// Mode 1 only asks whether anything is hit: it stops the walk at the first hit.
			if (MODE == 1)
			{
				return m_collector->getNumHits() == 0;
			}
			return 1;
		}

		// Q14: forced inline; without it 15 bytes differ (the function is 15 bytes)
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
		{
			return processLeaf(leaf->getData(), leaf.m_aabb, ray);
		}
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
	// src: PDB 1.10.155 (struct and member)
	template <int SIZE, typename SLOT>
	struct Dynamic
	{
		hkLocalArray<SLOT> m_stack;
	};
}

// src: PDB 1.10.155 (struct)
template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	// src: PDB 1.10.155 (struct and member)
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		// Q14: forced inline; without it 11 bytes differ (the function is 11 bytes)
		template <typename CONTEXT>
		__forceinline void processLeaf(const CONTEXT& leaf) const
		{
			this->m_query.processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};

	// src: PDB 1.10.155 (struct)
	template <typename QUERIES, int UNARY_FLAGS>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_TYPE, typename QUERY>
		static void processLeaf(const TREE& tree, STACK_TYPE&, QUERY& query, const typename TREE::NodeContext& context)
		{
			tree.processLeaf(query, context);
		}
	};
};

// src: PC_PDB_2019 0x1415af350
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > >(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>&,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> >& query,
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
}   // namespace f4m_1415af350

// @f4 0x1415b18b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynami   hkcdtreequeriesinternals.inl:319
namespace f4m_1415b18c0 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

static __forceinline hkQuadFloat32 broadcastX(const hkQuadFloat32& v)
{
	return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0));
}

static __forceinline const hkSimdFloat32 axialDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(a.m_quad, b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(broadcastX(_mm_load_ps(p.m128_f32)), _mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

// Aligned lane masks shared between the regular and initial vertex decoders.
extern __declspec(align(16)) const hkUint32 DAT_142dbe680[4]; // Shared X
extern __declspec(align(16)) const hkUint32 DAT_142dbe690[4]; // Shared Y
extern __declspec(align(16)) const hkUint32 DAT_142dbe6a0[4]; // Shared Z
extern __declspec(align(16)) const hkUint32 DAT_142dbe6b0[4]; // Packed X
extern __declspec(align(16)) const hkUint32 DAT_142dbe6c0[4]; // Packed Y
extern __declspec(align(16)) const hkUint32 DAT_142dbe6d0[4]; // Packed Z

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6d0);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6c0);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6b0);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6a0);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe690);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe680);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}

		// The first shared vertex loads the X mask before the packed value.
		// Keep the operand order local to this path. Other vertices load the value first.
		static __forceinline void decodeInitial(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6d0);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6c0);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6b0);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe680);
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe6a0);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(DAT_142dbe690);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			if (q.isActive())
			{
				q.processLeaf(leaf);
			}
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

// src: PC_PDB_2019 hknpClosestHitCollector and hknpAllHitsCollector virtual methods
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

// Project the displacement from the first vertex onto the triangle normal.
// Commuting the Y product retains the broadcast order with one packed multiply.
static __forceinline const hkSimdFloat32 projectOrigin(hkVector4fParameter offset, hkVector4fParameter normal)
{
	const hkQuadFloat32 p = _mm_mul_ps(offset.m_quad, normal.m_quad);
	const hkQuadFloat32 yProduct = _mm_mul_ps(normal.m_quad, offset.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)),
		_mm_shuffle_ps(yProduct, yProduct, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = projectOrigin(fromA, normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = _mm_load_ps(rayIn.m_origin.m_quad.m128_f32);
	ray.m_direction.m_quad = _mm_load_ps(directionIn.m_quad.m128_f32);
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.m_quad = _mm_mul_ps(_mm_load_ps(directionIn.m_quad.m128_f32), tailFraction.m_real);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = axialDot(perpendicular, perpendicular);
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(v0, axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(v0.m_quad, isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodeFirstVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decodeInitial(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeFirstVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ed1f0, 0x1415eac50
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename SLOT>
	struct Dynamic {};
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	template<class TRAVERSAL, int MODE>
    struct UnaryTrampoline {
        template <class SECTION, class STACK_TYPE, class QUERY>
        static void processLeaf(const SECTION& section, STACK_TYPE&, QUERY& query, const typename SECTION::NodeContext& leaf)
        {
            if (query.isActive())
                query.processLeaf(leaf);
        }
    };

    template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct VisibilityWrapper : public BaseWrapper<QUERY>
	{
		__forceinline bool isActive() const { return m_visible; }

		template <typename NODE>
		__forceinline void processLeaf(const NODE& leaf)
		{
			// Once a leaf blocks the ray, the query stays occluded.
			m_visible = m_visible && (this->m_query->processLeaf(leaf, m_ray) != 0);
		}

		hkcdRay m_ray;
		bool m_visible;
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdTree4;
typedef hkcdTreeQueriesDynamic64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > MeshVisibility;
static_assert(sizeof(hkcdTree4) == 48, "Tree storage and domain");
static_assert(sizeof(hkcdTree4::NodeContext) == 64, "Bounds and leaf node");
static_assert(sizeof(MeshVisibility) == 80, "Query, ray and visibility");

// src: PC_PDB_2019 0x1415b18c0
typedef hkcdTreeQueriesDynamic64::UnaryTrampoline<hkcdTreeQueriesDynamic64, 0> MeshLeafTrampoline;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdTree4::Slot> MeshStack;
template void MeshLeafTrampoline::processLeaf<hkcdStaticMeshTreeBase::Section, MeshStack, MeshVisibility>(
    const hkcdStaticMeshTreeBase::Section&, MeshStack&, MeshVisibility&, const hkcdTree4::NodeContext&);
}   // namespace f4m_1415b18c0

// @f4 0x1415bfd90
// hkcdSimdTree::rayCast<hknpCompressedMeshShapeInternals::RayCastQuery<0> >   hkcdsimdtree.inl:1072
namespace f4m_1415bfda0 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool /*useCache*/ = true) const { return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
inline int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(getIndex(0), getIndex(1), getIndex(2), getIndex(3)); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <int N>
	static __forceinline int fetchIndex(int i)
	{
		return (i & ~(N - 1)) - (i & (N - 1)) + (N - 1);
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
			config.m_origin = aabb.m_min;
		}

		static __forceinline void decode(const CodecParameters& decoder, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4f v;
			if (sizeof(T) == 2)
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			else if (sizeof(T) == 4)
			{
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			output.setAddMul(decoder.m_origin, v, decoder.m_scale);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};
		struct Primitives
		{
			hkUint32 m_data;
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIndex, bool force)
		{
			if (sectionIndex != m_sectionIndex || (force && m_nodeSectionIndex != sectionIndex))
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + (int(m_section->m_page) << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + (m_section->m_sharedVertices.m_data >> 8);
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + (m_section->m_dataRuns.m_data >> 8);
				m_firstSharedIndex = m_section->m_sharedVertices.m_data & 0xff;
				m_primitives = m_mesh->m_primitives.begin() + (m_section->m_primitives.m_data >> 8);
				m_packedParms.load(m_section->m_codecParms);
				const int sharedBase = static_cast<hkUint8>(m_section->m_sharedVertices.m_data);
				m_sharedVerticesIndex = m_sharedVerticesIndex - sharedBase;
			}
		}

		__forceinline const Primitive* getPrimitive(int primitiveIndex) const { return &m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex)->getType(); }

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedParms, m_sharedVertices[m_sharedVerticesIndex[index]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedParms, m_packedVertices[index], vertexOut);
			}
		}

		__forceinline int decodePrimitive(int primitiveIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = *getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
			return p.getIndex(2) != p.getIndex(3) ? 2 : 1;
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveNumVertices(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] >> 8;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename CODEC, typename STORAGE>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int count, const STORAGE* data, hkVector4f* __restrict verticesOut) const
		{
			enum { SWAP_N = sizeof(hkUint64) / sizeof(STORAGE) };
			int i = 0;
			for (; i < count - 1; i += 2)
			{
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], verticesOut[i]);
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < count; ++i)
			{
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], verticesOut[i]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(primitiveIndex), maxVertices);
			const hkUint16 dataOffset = getCustomPrimitive(primitiveIndex)[1];
			switch (getCustomPrimitiveCompressionMode(primitiveIndex))
			{
			case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, data, verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, data32, verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, data16, verticesOut);
				}
				break;

			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline const DataRunType* findPrimitiveDataRun(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const DataRunType* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int primitiveIndex) const
		{
			return findPrimitiveDataRun(primitiveIndex)->getValue();
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRunType, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCompositeShape;

struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

	__forceinline hknpShapeKey getKey() const { return m_key; }
	__forceinline int getSize() const { return m_size; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }
		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual hkBool32 hasHit() const;
		virtual void addHit(const hknpCollisionResult& hit) = 0;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			m_data.set(radiusAB, tol * tol, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput() : m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>()) {}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}
	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}
	__forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline hkcdVertex* accessVertices() { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}
};

template <typename ArrayType>
class hkBitFieldStorage
{
public:
	ArrayType m_words;
	int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
public:
	__forceinline int getSize() const { return m_storage.m_numBits; }
	__forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hknpCompositeShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x38];
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	const void* m_data;
	hkBitField m_quadIsFlat;
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern "C" const hkInt8 hkcdRayCastTriangle_flagsToRayResultTable[];

namespace hkcdRayCastTriangle
{
	template <bool SAFE, bool HANDLE_FLAGS, bool DYNAMIC_TOLERANCE>
	static __forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths;
		hkVector4f tolerances;
		if (DYNAMIC_TOLERANCE)
		{
			lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
			hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
			tolerance.add(tolerance);
			tolerances.setMul(lengths.getW(), lengths);
			tolerances.mul(tolerance);
		}

		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		if (!DYNAMIC_TOLERANCE)
		{
			const int index = ((flags.get() & 3) << 4) + volumes.lessZero().getMask();
			return hkcdRayCastResult(hkcdRayCastTriangle_flagsToRayResultTable[index]);
		}

		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);
		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	const hkSimdFloat32 projection = dir.dot<3>(rayToSphere);
	hkSimdFloat32 offset = -projection;

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f cr; cr.setAddMul(rayToSphere, dir, projFrac);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0; t0.setAdd(-dsqrt, offset);
	hkSimdFloat32 t1; t1.setAdd(dsqrt, offset);

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalizeWithLength<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction; fraction.setDiv(delta.dot<3>(origin), delta.lengthSquared<3>());
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	const hkSimdFloat32 distanceSquared = projection.lengthSquared<3>();
	if (projectionOut)
	{
		hkVector4f closest; closest.setAdd(point, projection);
		projectionOut->setXYZ_W(closest, fraction);
	}
	return distanceSquared;
}

static __forceinline hkUint32 hkcdClosestPointLineLine(const hkVector4f& A, const hkVector4f& dA, const hkVector4f& B, const hkVector4f& dB, hkSimdFloat32& tOut, hkSimdFloat32& uOut)
{
	hkVector4f d12; d12.setSub(B, A);
	const hkSimdFloat32 R = dA.dot<3>(dB);
	const hkSimdFloat32 S1 = dA.dot<3>(d12);
	const hkSimdFloat32 S2 = dB.dot<3>(d12);
	const hkSimdFloat32 D1 = dA.lengthSquared<3>();
	const hkSimdFloat32 D2 = dB.lengthSquared<3>();
	const hkSimdFloat32 numerator = S1 * D2 - S2 * R;
	const hkSimdFloat32 denom = D1 * D2 - R * R;
	const hkSimdFloat32 epsilon = (D1 * D2 + R * R) * (hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>());
	hkVector4fComparison mask = denom.greater(epsilon);
	tOut.setDiv(numerator, denom);
	tOut.setSelect(mask, tOut, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	uOut.setDiv(tOut * R - S2, D2);
	return mask.getMask();
}

static __forceinline void hkcdClosestPointsLineLine(const hkVector4f& A, const hkVector4f& dA, const hkVector4f& B, const hkVector4f& dB,
	hkSimdFloat32& distanceSquaredOut, hkSimdFloat32& tOut, hkSimdFloat32& uOut)
{
	hkcdClosestPointLineLine(A, dA, B, dB, tOut, uOut);
	hkVector4f p; p.setAddMul(A, dA, tOut);
	hkVector4f q; q.setAddMul(B, dB, uOut);
	hkVector4f between; between.setSub(p, q);
	distanceSquaredOut = between.lengthSquared<3>();
}

static __forceinline void hkcdSafeNormalizeWithLength(hkVector4f& v, hkSimdFloat32& lengthOut)
{
	const hkVector4fComparison hasLength = v.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	lengthOut = v.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	lengthOut.zeroIfFalse(hasLength);
	v.zeroIfFalse(hasLength);
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	const hkSimdFloat32 startDistance = hkcdPointSegmentDistanceSquared(ray.m_origin, v0, v1, 0);
	if (startDistance.less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 rayFraction = *fractionInOut;
		hkVector4f end; end.setAddMul(ray.m_origin, dA, rayFraction);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1, 0);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		const hkSimdFloat32 rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, rayFraction * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, rayIn.m_direction);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 distanceSquared, rayParam, axisParam;
	hkcdClosestPointsLineLine(ray.m_origin, dA, v0, axis, distanceSquared, rayParam, axisParam);
	if (distanceSquared > (radius * radius))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	hkSimdFloat32 axisLength;
	hkcdSafeNormalizeWithLength(axisDir, axisLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	hkSimdFloat32 halfChord = (radius * radius - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	const hkSimdFloat32 hitProjection = axisDir.dot<3>(hitPoint);
	hkSimdFloat32 height; height.setSub(hitProjection, v0Projection);
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f sphere; sphere.setSelect(isFirst, v0, v1);
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

// Q14: numbering and padding the vertices is a helper of its own; its name is not known from the game
static __forceinline void setVertexIndices(hkcdVertex* vertices, int numVertices)
{
	for (int j = 0; j < numVertices; ++j)
	{
		vertices[j].setInt24W(j);
	}
	for (int j = numVertices; j & 3; ++j)
	{
		vertices[j] = vertices[j - 1];
	}
}

namespace hknpCompressedMeshShapeInternals
{
struct KeyMask;

struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	int m_bitsShift;
	const KeyMask* m_mask;

	__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hknpShapeKey primitiveKey) const
	{
		return !mask || mask->isShapeKeyEnabled(primitiveKey << m_bitsShift);
	}

	__forceinline int prepareSimdTreeLeaf(unsigned int key, hkAabb* aabbOut)
	{
		const int sectionIndex = key >> 8;
		const int primitiveIndex = (key >> 1) & 0x7f;
		m_decoder.setSection(sectionIndex, true);
		if (aabbOut)
		{
			if (m_decoder.getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_decoder.getPrimitiveAabb(primitiveIndex, *aabbOut);
			}
			else
			{
				aabbOut->setEmpty();
			}
		}
		return primitiveIndex;
	}
};

struct RayCastQueryBase : public BaseUnaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpRayCastQuery* m_query;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeTagCodec* m_shapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hknpCollisionQueryCollector* m_collector;
	hkcdRayQueryFlagsStorage m_queryFlags;

	__forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
};

template <int MODE>
struct RayCastQuery : public RayCastQueryBase
{
	__forceinline hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay& ray);
	__forceinline hkUint32 processSimdTreeLeaf(unsigned int key, const hkcdRay& ray);
};
} // namespace hknpCompressedMeshShapeInternals

template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
{
	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		hkSimdFloat32 fraction = getFraction();
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask.val(), key))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->m_bitsPerKey);
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex);
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf&>(m_decoder.getCustomPrimitive(primitiveIndex)[2]).getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					setVertexIndices(vertices, numVertices);
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(getFraction()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay.m_direction, fraction);
			position.add(queryRay.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return !m_collector->hasHit();
	}
	return 1;
}

template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processSimdTreeLeaf(unsigned int key, const hkcdRay& ray)
{
	hkAabb leafAabb;
	const int primitiveIndex = prepareSimdTreeLeaf(key, &leafAabb);
	return processLeaf(primitiveIndex, leafAabb, ray);
}

extern "C" {
	extern const char DAT_142dbe540[];
	extern const hkInt8 hkcdSimdTreeUtils_Tables_g_orderingTable[64][4];
}

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : public hkBaseObject
{
	struct Node : public hkcdFourAabb
	{
		// Q14: the child data is returned by reference
		__forceinline const hkUint32& getData(int i) const { return m_data[i]; }

		hkUint32 m_data[4];
	};

	hkArray<Node> m_nodes;

	struct RaySlabs
	{
		hkVector4f ox, oy, oz;
		hkVector4f ix, iy, iz;

		__forceinline RaySlabs(hkVector4fParameter orig, hkVector4fParameter invDir)
		{
			ox.setBroadcast<0>(orig);
			oy.setBroadcast<1>(orig);
			oz.setBroadcast<2>(orig);
			ix.setBroadcast<0>(invDir);
			iy.setBroadcast<1>(invDir);
			iz.setBroadcast<2>(invDir);
		}

		__forceinline hkVector4fComparison intersect(const Node& node, hkVector4fParameter maxFraction, hkVector4f& entryOut) const
		{
			hkVector4f lx, hx, ly, hy, lz, hz;
			lx.setSub(node.m_lx, ox); lx.mul(ix);
			hx.setSub(node.m_hx, ox); hx.mul(ix);
			ly.setSub(node.m_ly, oy); ly.mul(iy);
			hy.setSub(node.m_hy, oy); hy.mul(iy);
			lz.setSub(node.m_lz, oz); lz.mul(iz);
			hz.setSub(node.m_hz, oz); hz.mul(iz);
			hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
			minX.setMin(lx, hx); maxX.setMax(lx, hx);
			minY.setMin(ly, hy); maxY.setMax(ly, hy);
			minZ.setMin(lz, hz); maxZ.setMax(lz, hz);
			hkVector4f nearT; nearT.setMax(minX, minY); nearT.setMax(nearT, minZ); nearT.setMax(nearT, hkVector4f::getZero());
			hkVector4f farT;  farT.setMin(maxX, maxY);  farT.setMin(farT, maxZ);   farT.setMin(farT, maxFraction);
			entryOut = nearT;
			hkVector4fComparison hit = nearT.lessEqual(farT);
			hit.setAnd(hit, node.m_lx.lessEqual(node.m_hx));
			return hit;
		}
	};

	// Q14: the comparison with a permuted copy is a helper of its own; its name is not known from the game
	template <hkVectorPermutation::Permutation P, hkVector4ComparisonMask::Mask M>
	static __forceinline int getLessMask(hkVector4fParameter d)
	{
		hkVector4f permuted; permuted.setPermutation<P>(d);
		return d.less(permuted).getMask<M>();
	}

	static __forceinline int getDistanceOrder(hkVector4fParameter d)
	{
		const int m2 = getLessMask<hkVectorPermutation::WXYZ, hkVector4ComparisonMask::MASK_X>(d);
		const int m1 = getLessMask<hkVectorPermutation::ZWXY, hkVector4ComparisonMask::MASK_XY>(d);
		const int m0 = getLessMask<hkVectorPermutation::YZWX, hkVector4ComparisonMask::MASK_XYZ>(d);
		return (((m2 << 2) | m1) << 3) | m0;
	}

	template <int A, int B>
	static __forceinline hkUint32 sortPushTwo(const hkVector4f& values, hkUint32*& stack, const Node& node)
	{
		if (values(A) < values(B))
		{
			*stack++ = node.getData(B);
			return node.getData(A);
		}
		*stack++ = node.getData(A);
		return node.getData(B);
	}

	template <int MASK>
	static __forceinline hkUint32 sortPushT(const hkVector4f& values, hkUint32*& stack, const Node& node)
	{
		switch (MASK)
		{
		case 1: return node.getData(0);
		case 2: return node.getData(1);
		case 4: return node.getData(2);
		case 8: return node.getData(3);
		case 3: return sortPushTwo<0, 1>(values, stack, node);
		case 5: return sortPushTwo<0, 2>(values, stack, node);
		case 9: return sortPushTwo<0, 3>(values, stack, node);
		case 6: return sortPushTwo<1, 2>(values, stack, node);
		case 10: return sortPushTwo<1, 3>(values, stack, node);
		case 12: return sortPushTwo<2, 3>(values, stack, node);
		default:
		{
			const hkInt8* o = hkcdSimdTreeUtils_Tables_g_orderingTable[getDistanceOrder(values)];
			const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
			if (count > 3) *stack++ = node.getData(o[3]);
			if (count > 2) *stack++ = node.getData(o[2]);
			if (count > 1) *stack++ = node.getData(o[1]);
			return node.getData(o[0]);
		}
		}
	}

	static __forceinline hkUint32 sortPush(const hkVector4f& values, int mask, hkUint32*& stack, const Node& node)
	{
		switch (mask)
		{
		case 1: return sortPushT<1>(values, stack, node);
		case 2: return sortPushT<2>(values, stack, node);
		case 3: return sortPushT<3>(values, stack, node);
		case 4: return sortPushT<4>(values, stack, node);
		case 5: return sortPushT<5>(values, stack, node);
		case 6: return sortPushT<6>(values, stack, node);
		case 7: return sortPushT<7>(values, stack, node);
		case 8: return sortPushT<8>(values, stack, node);
		case 9: return sortPushT<9>(values, stack, node);
		case 10: return sortPushT<10>(values, stack, node);
		case 11: return sortPushT<11>(values, stack, node);
		case 12: return sortPushT<12>(values, stack, node);
		case 13: return sortPushT<13>(values, stack, node);
		case 14: return sortPushT<14>(values, stack, node);
		default: return sortPushT<15>(values, stack, node);
		}
	}

	template <typename QUERY>
	void rayCast(const hkcdRay& ray, QUERY& query, bool stopAtFirstHit, hkUint32 root) const
	{
		hkUint32 buffer[256];
		const hkUint32 stackGuard = 0xcf213844u;
		hkUint32* top = buffer;
		const hkVector4f orig = ray.m_origin;
		const hkVector4f invDir = ray.m_invDirection;
		*top++ = root << 1;
		buffer[255] = stackGuard;
		const RaySlabs slabs(orig, invDir);
		hkVector4f maxFraction; maxFraction.setAll(query.getFraction());
		const hkVector4f maxFloat = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		hkVector4f hitFractions;

		do
		{
			hkUint32 child = *--top;
			hkUint32 isLeaf = child & 1;
			while (!hkUint8(isLeaf))
			{
				hkVector4f entry;
				const Node& node = m_nodes[child >> 1];
				const hkVector4fComparison hit = slabs.intersect(node, maxFraction, entry);
				const int mask = hit.getMask();
				if (mask == 0)
				{
					goto nextNode;
				}
				hitFractions.setSelect(hit, entry, maxFloat);
				child = sortPush(hitFractions, mask, top, node);
				isLeaf = child & 1;
			}

			if (hkUint8(isLeaf))
			{
				query.processSimdTreeLeaf(child >> 1, ray);
				{
					hkVector4f fraction; fraction.setAll(query.getFraction());
					if (stopAtFirstHit && fraction.less(maxFraction).anyIsSet())
					{
						return;
					}
					maxFraction = fraction;
				}
			}
		nextNode:;
		} while (top != buffer);

		if (buffer[255] != stackGuard)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Stack overflow";
			if (hkError::messageError(static_cast<int>(0xca3f6c0fu), assertBuf, DAT_142dbe540, 1113))
			{
				__debugbreak();
			}
		}
	}
};

// src: PC_PDB_2019 0x1415bfda0
template void hkcdSimdTree::rayCast<hknpCompressedMeshShapeInternals::RayCastQuery<0> >(const hkcdRay&, hknpCompressedMeshShapeInternals::RayCastQuery<0>&, bool, hkUint32) const;
}   // namespace f4m_1415bfda0

// @f4 0x1415c9910
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticMeshTreeBase::Section,hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,hkcdTreeQueri   hkcdtreequeries.inl:14
namespace f4m_1415c9920 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const hkIntVector DAT_142dbe680;
extern const hkIntVector DAT_142dbe690;
extern const hkIntVector DAT_142dbe6a0;
extern const hkIntVector DAT_142dbe6b0;
extern const hkIntVector DAT_142dbe6c0;
extern const hkIntVector DAT_142dbe6d0;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector bits0, bits1;
		bits0.load<1>(reinterpret_cast<const hkUint32*>(&childA));
		bits0.setSplit8To32(bits0);
		bits1.load<1>(reinterpret_cast<const hkUint32*>(&childB));
		bits1.setSplit8To32(bits1);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits0);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits1);
		hkIntVector imaxA; imaxA.setAnd(bits0, hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits1, hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool useCache = true) const { (void)useCache; return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
		(void)useCache;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
enum { BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y, MASK_X = (1 << BITS_X) - 1, MASK_Y = (1 << BITS_Y) - 1, MASK_Z = (1 << BITS_Z) - 1 };
static __forceinline void decode(const T& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
{
static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
hkVector4f v;
hkIntVector value, x, y, z, xyz;
if (sizeof(T) == 8)
{
value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
hkIntVector zs; zs.setShiftRight32<10>(value); z.setBroadcast<1>(zs); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
hkIntVector ys; ys.setShiftRight128<2>(value); y.setShiftRight32<5>(ys); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
hkIntVector xz; xz.setOr(z, x); xyz.setOr(xz, y);
}
else if (sizeof(T) == 4)
{
value.load<1>(reinterpret_cast<const hkUint32*>(&packed));
hkIntVector zs; zs.setShiftRight32<22>(value); z.setBroadcast<0>(zs); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
hkIntVector ys; ys.setShiftRight32<11>(value); y.setBroadcast<0>(ys); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
hkIntVector xz; xz.setOr(z, x); xyz.setOr(xz, y);
}
else if (sizeof(T) == 2)
{
const hkUint32 word = hkUint32(packed);
const int ix = int(word & MASK_X);
const int iy = int((word >> 5) & MASK_Y);
const int iz = int(T(packed >> 10));
xyz.set(ix, iy, iz, 0);
}
else
{
// Q14: this branch is never taken for the vertex types used here and leaves no instructions.
// It was chosen for the bytes; the message text, id, file path and line number are inferred.
char assertBuf[512];
hkErrStream ostr(assertBuf, sizeof(assertBuf));
ostr << "Unsupported vertex format";
if (hkError::messageError(0x902f09ec, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 120))
{
__debugbreak();
}
}
xyz.convertS32ToF32(v);
v.mul(scale); v.add(offset); output = v;
}
		static __forceinline void setupParameters(const hkAabb& aabb, hkcdStaticMeshTreeBase::VertexDecoder& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = { 1.0f / hkFloat32(MASK_X), 1.0f / hkFloat32(MASK_Y), 1.0f / hkFloat32(MASK_Z), 1.0f };
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_offset = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const T& vertex, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_offset, decoder.m_scale, output);
		}
	};
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
public:
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

	__forceinline hknpShapeKey getKey() const { return m_key; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void init();
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
public:
	__forceinline hknpBodyId getId() const { return m_id; }
	hkUint8 m_reserved00[0x60];
	hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			m_data.set(radiusAB, tol * tol, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput() : m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>()) {}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
	:	hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}

	__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
	:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = getVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setPlaneConstant(a);
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}
};

class hkBitFieldStandIn
{
public:
	__forceinline int getSize() const { return m_numBits; }
	__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

	hkArray<hkUint32> m_words;
	int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x40];
	hkBitFieldStandIn m_quadIsFlat;
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(const hkVector4f& rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkVector4f dNear; dNear.setMul(aabb.m_min, rayInvDirection);
	hkVector4f dFar; dFar.setMul(aabb.m_max, rayInvDirection);
	hkVector4f tNearV; tNearV.setMin(dNear, dFar);
	hkVector4f tFarV; tFarV.setMax(dNear, dFar);
	hkSimdFloat32 maxFrac = *fractionInOut;
	hkSimdFloat32 nearVal = tNearV.horizontalMax<3>();
	hkSimdFloat32 farVal = tFarV.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	*fractionInOut = nearVal;
	farVal.setMin(farVal, maxFrac);
	return nearVal.isLessEqual(farVal);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkAabb shifted;
	shifted.m_min.setSub(aabb.m_min, ray.m_origin);
	shifted.m_max.setSub(aabb.m_max, ray.m_origin);
	return hkcdRayDirectionAabbIntersect(ray.m_invDirection, shifted, fractionInOut);
}

namespace hkcdRayCastTriangle
{
static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
	hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
{
	hkVector4f edgeAB; edgeAB.setSub(vB, vA);
	hkVector4f edgeCA; edgeCA.setSub(vA, vC);
	hkVector4f normal; normal.setCross(edgeAB, edgeCA);
	hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
	hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
	const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
	const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
	if ((distOrigin * distEnd).isGreaterEqualZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, distOrigin - distEnd);
	normalOut.setFlipSign(normal, distOrigin);
	hkVector4f edgeBC; edgeBC.setSub(vC, vB);
	hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
	hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
	hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
	const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
	fractionInOut = fractionInOut * fraction;
	hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
	hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
	hkVector4f sumAB; sumAB.setAdd(vB, vA);
	hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
	hkVector4f sumBC; sumBC.setAdd(vC, vB);
	hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
	hkVector4f sumCA; sumCA.setAdd(vC, vA);
	hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
	hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
	hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
	tolerance.add(tolerance);
	hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
	tolerances.mul(tolerance);
	hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
	hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

	int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
	hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
	hit = hit & (flags.get() ^ 3) & side;

	if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
	{
		return hit;
	}
	{
		const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
		const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
		if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
		{
			return hit;
		}
		{
			hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
			invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
			hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
			hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
			hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
			hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
			hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
			hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
			hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
			hkVector4f originA; originA.setSub(ray.m_origin, vA);
			hkVector4f originB; originB.setSub(ray.m_origin, vB);
			hkVector4f originC; originC.setSub(ray.m_origin, vC);
			hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
			hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
			hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
			hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
			distances.setFlipSign(distances, distOrigin);
			if (distances.greater(planeTolerances).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
			{
				return hkcdRayCastResult::NO_HIT;
			}
		}
	}
	return hit;
}
} // namespace hkcdRayCastTriangle

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2 = r * r;

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f cr; cr.setAddMul(rayToSphere, dir, projFrac);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInsideHit; isInsideHit.setAnd(t0.lessZero(), insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHit.getMask() & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setMul(delta, fraction);
	projection.setSub(origin, projection);
	// Q14: these three values are never read and leave no instructions. They were chosen for the bytes;
	// the bytes do not show which values the original computed here.
	const hkVector4fComparison isStart = fraction.lessEqualZero();
	const hkVector4fComparison isInside = fraction.greaterZero();
	hkVector4f normal; normal.setNeg<4>(projection);
	return projection.lengthSquared<3>();
}

static __forceinline hkBool32 hkcdClosestPointLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f d12; d12.setSub(B, A);
	hkSimdFloat32 R = dA.dot<3>(dB);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = dB.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = dB.dot<3>(dB);

	hkSimdFloat32 numer = (S1 * D2 - S2 * R);
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

	hkVector4fComparison mask = denom.greater(epsilon);
	t.setDiv(numer, denom);
	t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	u = (t * R - S2) / D2;
	return mask.anyIsSet();
}

static __forceinline hkBool32 hkcdClosestPointsLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u, hkVector4f& onA, hkVector4f& onB)
{
	const hkBool32 result = hkcdClosestPointLineLine(A, dA, B, dB, t, u);
	onA.setAddMul(A, dA, t);
	onB.setAddMul(B, dB, u);
	return result;
}

static __forceinline hkSimdFloat32 hkcdLineLineDistanceSquared(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f onA, onB;
	hkcdClosestPointsLineLine(A, dA, B, dB, t, u, onA, onB);
	hkVector4f between; between.setSub(onA, onB);
	return between.lengthSquared<3>();
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; insideHits.set(hkVector4ComparisonMask::Mask(((0 - flags.anyIsSet(hkcdRayQueryFlags::ENABLE_INSIDE_HITS)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;
	const hkVector4f& origin = ray.m_origin;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared; radiusSquared.setMul(radius, radius);
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 rayFraction = *fractionInOut;
		hkVector4f end; end.setAddMul(ray.m_origin, dA, rayFraction);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		const hkSimdFloat32 rayLength = ray.m_direction.length<3>();
		hkSimdFloat32 radius4; radius4.setMul(radius, hkSimdFloat32::getConstant<HK_QUADREAL_4>());
		hkSimdFloat32 capsuleLength; capsuleLength.setAdd(axis.length<3>(), radius4);
		const hkSimdFloat32 castLength = rayFraction * rayLength;
		hkSimdFloat32 tail; tail.setMin(capsuleLength, castLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, rayIn.m_direction);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 rayParam, axisParam;
	const hkSimdFloat32 distanceSquared = hkcdLineLineDistanceSquared(ray.m_origin, dA, v0, axis, rayParam, axisParam);
	if (distanceSquared > (radius * radius))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir; axisDir = axis;
	hkSimdFloat32 axisLength;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = axisDir.dot<3>(dA);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	hkSimdFloat32 halfChord = (radius * radius - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; const hkSimdFloat32 axisFraction = height / axisLength; axisPoint.setInterpolate(v0, v1, axisFraction);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		hkSimdFloat32 flipped; flipped.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction); flipped.mul(tailFraction);
		fractionInOut->setSelect(isFlipped, flipped, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		const hkSimdFloat32 originProjection = ray.m_origin.dot<3>(axisDir);
		hkSimdFloat32 originHeight; originHeight.setSub(originProjection, v0Projection);
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, originHeight / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		hkSimdFloat32 maxDistanceSquared; maxDistanceSquared.setMul(radius, radius);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(maxDistanceSquared))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f sphere; sphere.setSelect(isFirst, v0, v1);
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		hkSimdFloat32 flipped; flipped.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fractionMax); flipped.mul(tailFraction);
		fractionInOut->setSelect(isFlipped, flipped, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;
	typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	__forceinline void getVertex(int index, hkVector4f& vertexOut) const
	{
		if (index >= m_firstSharedIndex)
		{
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
		}
		else
		{
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
		}
	}

	__forceinline void getQuadVertices(int primitiveIndex, hkVector4f* verts) const
	{
		const Primitive& primitive = m_primitives[primitiveIndex];
		getVertex(primitive.m_indices[0], verts[0]);
		getVertex(primitive.m_indices[1], verts[1]);
		getVertex(primitive.m_indices[2], verts[2]);
		getVertex(primitive.m_indices[3], verts[3]);
	}

	__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return m_primitives[primitiveIndex].getType(); }

	__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
	{
		return m_sharedVerticesIndex + m_primitives[primitiveIndex].getIndex(0);
	}

	template <int N>
	static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

	typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Codec16;

	__forceinline int decodeCustomPrimitiveVertices(int primitiveIndex, const hkUint16* header, hkUint16 info, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
	{
		const int count = hkMath::min2(int(info >> 8), maxVertices);
		const hkUint16 dataOffset = header[1];
		switch ((info >> 4) & 3)
		{
			case 0:
			{
				const hkUint64* data = &m_sharedVertices[dataOffset];
				int i = 0;
				for (; i < count - 1; i += 2)
				{
					hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
				}
				for (; i < count; ++i)
				{
					hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
				}
			}
			break;

			case 1:
			{
				hkcdStaticMeshTreeBase::VertexDecoder decoder;
				hkcdPackedVertexCodec::setupParameters(aabb, decoder);
				const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
				int i = 0;
				for (; i < count - 1; i += 2)
				{
					hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
					hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i + 1)], decoder.m_offset, decoder.m_scale, verticesOut[i + 1]);
				}
				for (; i < count; ++i)
				{
					hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
				}
			}
			break;

			case 2:
			{
				hkcdStaticMeshTreeBase::VertexDecoder decoder;
				hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, decoder);
				const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
				int i = 0;
				for (; i < count - 1; i += 2)
				{
					Codec16::decode(data16[getSwappedIndex<4>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
					Codec16::decode(data16[getSwappedIndex<4>(i + 1)], decoder.m_offset, decoder.m_scale, verticesOut[i + 1]);
				}
				for (; i < count; ++i)
				{
					Codec16::decode(data16[getSwappedIndex<4>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
				}
			}
			break;

			default:
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Compression method #" << ((getCustomPrimitive(primitiveIndex)[0] >> 4) & 3) << " not implemented";
				if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
				{
					__debugbreak();
				}
			}
			break;
		}
		return count;
	}

	__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
	{
		const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
		const hknpCompressedMeshShapeTreeDataRun* found = 0;
		int lo = 0;
		int hi = m_section->getNumDataRuns() - 1;
		int n = hi - lo + 1;
		while (n > 4)
		{
			const int mid = (lo + hi) >> 1;
			const int offset = primitiveIndex - runs[mid].m_index;
			if (offset >= 0)
			{
				if (offset < runs[mid].m_count)
				{
					return &runs[mid];
				}
				lo = mid + 1;
			}
			else
			{
				hi = mid;
			}
			n = hi - lo + 1;
		}
		const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
		for (int i = 0; i < n; ++i, ++run)
		{
			const int offset = primitiveIndex - run->m_index;
			if (offset >= 0 && offset < run->m_count)
			{
				found = run;
				break;
			}
		}
		return found;
	}

	hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
	hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
	const hknpCompressedMeshShapeTree* m_mesh;
	const hkcdStaticMeshTreeBase::Section* m_section;
	const Primitive* m_primitives;
	const hkUint32* m_packedVertices;
	const hkUint64* m_sharedVertices;
	const hkUint16* m_sharedVerticesIndex;
	const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
	int m_firstSharedIndex;
	int m_sectionIndex;
	int m_nodeSectionIndex;
	hkUint32 m_reserved84[3];
	int m_bitsShift;
	const void* m_mask;
};

struct RayCastQueryBase : public BaseUnaryQuery
{
	__forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

	hknpCollisionQueryContext* m_queryContext;
	const hknpRayCastQuery* m_query;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeTagCodec* m_shapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hknpCollisionQueryCollector* m_collector;
	hkcdRayQueryFlagsStorage m_queryFlags;
};

template <int VISIBILITY>
struct RayCastQuery : public RayCastQueryBase
{
	__forceinline hkUint32 processLeaf(const NodeContext& leaf, const hkcdRay& ray)
	{
		(void)ray;
		const int primitiveIndex = leaf.m_node->getData();

		const Primitive::Type type = getPrimitiveType(primitiveIndex);
		if (type == Primitive::INVALID)
		{
			return 1;
		}
		hkVector4f quadVertices[4];
		hkVector4f normal; normal.setZero();
		int numTriangles = 1;
		for (int i = 0; i < numTriangles; i++)
		{
			const hknpShape* shape = 0;
			hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
			hkSimdFloat32 fraction = getFraction();
			if (type != Primitive::CUSTOM)
			{
				if (i == 0)
				{
					numTriangles = type;
					getQuadVertices(primitiveIndex, quadVertices);
				}
				hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
				if (!hitResult.isHit())
				{
					continue;
				}
				shape = m_queryContext->m_targetTriangle;
			}

			const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
			const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
			if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
			{
				continue;
			}

			const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->getBitsPerKey());
			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			if (m_queryContext->m_shapeTagCodec)
			{
				const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
				if (type != Primitive::CUSTOM)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
					triangle->m_convexRadius = m_targetShape->m_convexRadius;
				}
				m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = m_query->m_filterData;
					shapeFilterInputA.m_body = 0;
					shapeFilterInputA.m_rootShape = 0;
					shapeFilterInputA.m_parentShape = 0;
					shapeFilterInputA.m_shapeKey = 0xffffffff;
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = shapeKey;
					shapeFilterInputB.m_shape = shape;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (type == Primitive::CUSTOM)
			{
				hkcdVertex vertices[112];
				hkReal convexRadius;
				const hkUint16* header = getCustomPrimitive(primitiveIndex);
				const hkUint16 info = header[0];
				if (hkUint16(info & 0xc0) > 0)
				{
					convexRadius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
				}
				else
				{
					convexRadius = m_targetShape->m_convexRadius;
				}

				const int numVertices = decodeCustomPrimitiveVertices(primitiveIndex, header, info, leaf.m_aabb, 112, vertices);
				switch (getCustomPrimitive(primitiveIndex)[0] & 0xf)
				{
					case CUSTOM_SPHERE:
					{
						hkVector4f sphere = vertices[0]; sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
						hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
						if (!hitResult.isHit()) { return 1; }
					}
					break;

					case CUSTOM_CAPSULE:
					{
						hkcdRayCastCapsuleHitType hitType;
						hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], hkSimdFloat32::fromFloat(convexRadius), &fraction, &normal, &hitType, m_queryFlags);
						if (!hitResult.isHit()) { return 1; }
					}
					break;

					case CUSTOM_CONVEX:
					{
						for (int j = 0; j < numVertices; ++j)
						{
							vertices[j].setInt24W(j);
						}
						for (int j = numVertices; j & 3; ++j)
						{
							vertices[j] = vertices[j - 1];
						}
						hkcdGsk::RayCastInput input(convexRadius);
						input.m_from = m_query->m_ray.m_origin;
						input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
						hkcdGsk::RayCastOutput output;
						if (hkcdGsk::rayCast(vertices, numVertices, input, output))
						{
							normal = output.m_normalOut;
							fraction.mul(output.m_fractionInOut);
							hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
						}
						else
						{
							return 1;
						}
					}
					break;
					default: return 1;
				}
			}

			if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
			{
				normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
				const hknpRayCastQuery& query = *m_query;
				hkVector4f position; position.setMul(query.m_ray.m_direction, fraction); position.add(query.m_ray.m_origin);

				hknpCollisionResult result;
				result.m_queryType = hknpCollisionQueryType::RAY_CAST;
				result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
				result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
				result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
				result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
				result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
				result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
				result.m_hitBodyInfo.m_shapeKey = shapeKey;
				result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
				result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
				result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
				result.m_hitResult = hitResult.m_value;
				fraction.store<1>(&result.m_fraction.ref());
				m_collector->addHit(result);
			}
		}
		return VISIBILITY ? (m_collector->getNumHits() == 0) : 1;
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
template <int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }
	__forceinline ElementType& push() { return m_stack.expandOne(); }
	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

template <template <int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template <typename QueryType>
	struct BaseWrapper
	{
		QueryType& m_query;
		__forceinline BaseWrapper(QueryType& q) : m_query(q) {}
		template <typename NodeContextType>
		__forceinline bool filterNode(const NodeContextType&) const { return true; }
	};

	template <typename QueryType>
	struct VisibilityWrapper : BaseWrapper<QueryType>
	{
		hkcdRay m_ray;
		bool m_visible;

		template <typename NodeContextType>
		__forceinline hkBool32 processNode(const NodeContextType& context) const
		{
			if (m_visible)
			{
				hkSimdFloat32 frac = this->m_query.getFraction();
				return hkcdIntersectRayAabb(m_ray, context.m_aabb, &frac);
			}
			return 0;
		}

		template <typename NodeContextType>
		__forceinline int processChildren(const NodeContextType* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}

		__forceinline int select() const { return 0; }

		template <typename NodeContextType>
		__forceinline void processLeaf(const NodeContextType& context)
		{
			if (m_visible)
			{
				m_visible = this->m_query.processLeaf(context, m_ray) && this->filterNode(context);
			}
		}
	};

	template <typename TreeType, typename StackType, typename QueryType>
	static void unary(const TreeType& tree, StackType& stackInstance, QueryType& query);
};

// Q14: in the inlined helpers above, accessor spellings, temporaries and statement order were chosen
// for the bytes; other equivalent spellings also match.
// src: PC_PDB_2019 0x1415c9920
template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> >
>(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> >& query)
{
	typedef hkcdStaticMeshTreeBase::Section TreeType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, TreeType::Slot> LocalStackType;

	if (!tree.isEmpty())
	{
		LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
		const int stackBase = stack.getSize();
		TreeType::NodeContext context;

		for (int frontIndex = 0; frontIndex < 1; ++frontIndex)
		{
			tree.initializeRootContext(context, true);
			if (query.processNode(context))
			{
				for (;;)
				{
					if (tree.isInternal(context))
					{
						TreeType::NodeContext children[2];
						tree.fetchChildren(context, children, true);
						switch (query.processChildren(children))
						{
						case 0:
							goto pop_node;
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stack.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
					else
					{
						tree.processLeaf(context, query);
					}

				pop_node:
					if (stack.getSize() > stackBase)
					{
						tree.setContextFromSlot(stack.pop(), context, true);
					}
					else
					{
						break;
					}
				}
			}
		}
	}
}
}   // namespace f4m_1415c9920

// @f4 0x1415e0be0
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::convertToGeometry   hkcdstaticmeshtree.inl:1273
namespace f4m_1415e0bf0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
        void set(int a, int b, int c, int material) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    void clear();
};
class hkGeometryUtils {
  public:
    static void weldVertices(hkGeometry &meshGeometry, float threshold);
};
extern const char DAT_142dbe0b0[], DAT_142dbe5c0[];
extern const __m128i DAT_142dbe6d0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe680;

extern const hkVector4f DAT_14382ab70;
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void setDomain(const hkAabb &domain) {
            scale.setSub(domain.m_max, domain.m_min);
            offset.load<4, HK_IO_SIMD_ALIGNED>(&domain.m_min(0));
            scale.mul(DAT_14382ab70);
        }
        void load(const float *p) {
            offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
            scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            scale.zeroComponent<3>();
        }
    };
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        unsigned char m_indices[4];
        Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
                return INVALID;
            return QUAD;
        }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
    unsigned m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;
};

template <class Packed, class Shared, int PackedBits, int SharedBits> struct hkcdStaticMeshTreeCommonConfig {
};
struct hknpCompressedMeshShapeTreeDataRunData {
    hkUint16 m_data;
};
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;

    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DataRun *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

        __forceinline void initialize(const hkcdStaticMeshTree *mesh) {
            m_sharedParms.offset.setZero();
            m_sharedParms.scale.setZero();
            m_packedParms.offset.setZero();
            m_packedParms.scale.setZero();
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = m_nodeSectionIndex = -1;
            m_sharedParms.setDomain(m_mesh->m_domain);
        }
        __forceinline void setSection(int index) {
            if (index == m_sectionIndex && index == m_nodeSectionIndex)
                return;
            m_section = &m_mesh->m_sections[index];
            m_nodeSectionIndex = index;
            m_sectionIndex = index;
            m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
            m_sharedVerticesIndex =
                m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
            m_primitiveDataRuns =
                m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
            m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
            m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
            m_packedParms.load(m_section->m_codecParms);
            m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255);
        }
        unsigned getPrimitiveKey(int primitive, int triangle) const {
            return (unsigned(m_sectionIndex) << 8) | (primitive << 1) | triangle;
        }
        __forceinline void decodeVertex(int index, hkVector4f &out) const {
            if (index >= m_firstSharedIndex) {
                const __m128i bits = _mm_castpd_si128(_mm_load_sd(
                    reinterpret_cast<const double *>(m_sharedVertices + m_sharedVerticesIndex[index])));
                __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 10), 0x55), DAT_142dbe6a0);
                __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(bits, 2), 5), DAT_142dbe690);
                __m128i x = _mm_and_si128(bits, DAT_142dbe680);
                out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                                   m_sharedParms.scale.m_quad),
                                        m_sharedParms.offset.m_quad);
            } else {
                const __m128i bits =
                    _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
                __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), DAT_142dbe6d0);
                __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), DAT_142dbe6c0);
                __m128i x = _mm_and_si128(bits, DAT_142dbe6b0);
                out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                                   m_packedParms.scale.m_quad),
                                        m_packedParms.offset.m_quad);
            }
        }
        __forceinline int decodePrimitive(int index, hkVector4f *vertices) const {
            const Primitive &primitive = m_primitives[index];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            return 1 + (primitive.m_indices[2] != primitive.m_indices[3]);
        }
    };
    struct CustomGeometryConverter {
        virtual ~CustomGeometryConverter();
        virtual bool isPrimitiveEnabled(unsigned key) const;
        virtual void appendCustomPrimitiveToGeometry(const Decoder &decoder, int primitiveIndex,
                                                     hkGeometry &geometry) const;
    };
    enum TriangleMaterial { PRIMITIVE_DATA, PRIMITIVE_KEY };
    void convertToGeometry(int sectionIndex, hkGeometry &geometry, const CustomGeometryConverter &gc,
                           bool append, bool weld, TriangleMaterial tm) const;
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

static __forceinline const hknpCompressedMeshShapeTreeDataRun *
getPrimitiveData(const MeshTree::Decoder &decoder, int primitiveIndex) {
    const hknpCompressedMeshShapeTreeDataRun *runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun *run = 0;
    int first = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun *current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

// src: PC_PDB_2019 0x1415e0bf0
template <> void MeshTree::convertToGeometry(int sectionIndex, hkGeometry &geometry,
                                             const CustomGeometryConverter &gc, bool append, bool weld,
                                             TriangleMaterial tm) const {
    if (!append)
        geometry.clear();

    Decoder decoder;
    decoder.initialize(this);
    decoder.setSection(sectionIndex);
    const int numPrimitives = decoder.m_section->m_primitives.m_data & 255;
    for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex) {
        const Primitive::Type type = decoder.m_primitives[primitiveIndex].getType();
        if (type == Primitive::CUSTOM) {
            if (gc.isPrimitiveEnabled((unsigned(decoder.m_sectionIndex) << 8) | (primitiveIndex << 1)))
                gc.appendCustomPrimitiveToGeometry(decoder, primitiveIndex, geometry);
        } else if (type != Primitive::INVALID) {
            hkVector4f vertices[4];
            const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
            const int numTriangles = decoder.decodePrimitive(primitiveIndex, vertices);
            const int baseIndex = geometry.m_vertices.getSize();
            bool addVertices = false;
            for (int i = 0; i < numTriangles; ++i) {
                const unsigned key = decoder.getPrimitiveKey(primitiveIndex, i);
                if (gc.isPrimitiveEnabled(key)) {
                    int materialValue = 0;
                    switch (tm) {
                    case PRIMITIVE_DATA:
                        materialValue = material;
                        break;
                    case PRIMITIVE_KEY:
                        materialValue = key;
                        break;
                    default: {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << DAT_142dbe5c0;
                        if (hkError::messageError(0xde9101f6, assertBuf, DAT_142dbe0b0, 1303))
                            __debugbreak();
                        break;
                    }
                    }
                    geometry.m_triangles.expandOne().set(baseIndex, baseIndex + 1 + i, baseIndex + 2 + i,
                                                         materialValue);
                    addVertices = true;
                }
            }
            if (addVertices)
                geometry.m_vertices.append(vertices, numTriangles + 2);
        }
    }
    if (weld)
        hkGeometryUtils::weldVertices(geometry, 0.0f);
}
}   // namespace f4m_1415e0bf0

// @f4 0x1415eac40
// hknpCompressedMeshShapeInternals::RayCastQuery<1>::processLeaf   hknpcompressedmeshshapeinternals.h:390
namespace f4m_1415eac50 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{

			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			hkVector4f scale; scale.m_quad = _mm_load_ps(invBitScalesBuffer);
			config.m_scale.mul(scale);
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY> __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const { q.processLeaf(leaf); }
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

// Q14: The endpoint projection uses an aligned X broadcast followed by Y and Z.
static __forceinline hkQuadFloat32 broadcastX(const hkQuadFloat32& v)
{
	return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0));
}

static __forceinline const hkSimdFloat32 projectDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(a.m_quad, b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(broadcastX(_mm_load_ps(p.m128_f32)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkSimdFloat32 endPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = projectDot(delta, delta);
	hkSimdFloat32 fraction = projectDot(delta, origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = rayIn.m_origin.m_quad;
	ray.m_direction.m_quad = directionIn.m_quad;
	ray.m_invDirection.m_quad = _mm_load_ps(rayIn.m_invDirection.m_quad.m128_f32);
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 rayFraction = fractionMax;
		hkVector4f end; end.setAddMul(origin, dA, rayFraction);
		const hkSimdFloat32 endDistance = endPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, rayFraction * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, directionIn);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	hkSimdFloat32 R; R = dA.dot<3>(axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	const hkSimdFloat32& denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(rayParam.m_real, R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f sphere; sphere.setSelect(isFirst, v0, v1);
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415eac50
template <int MODE>
hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius; simdRadius.setFromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					const hkcdRay& capsuleRay = m_query->m_ray;
					hitResult = hkcdRayCastCapsule(capsuleRay, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<1>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
}   // namespace f4m_1415eac50

// @f4 0x1415ed1e0
// hknpCompressedMeshShapeInternals::RayCastQuery<1>::processLeaf   hknpcompressedmeshshapeinternalsqueries.inl:271
namespace f4m_1415ed1f0 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(this) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	// src: PC_PDB_2019 hkcdStaticMeshTreeBase::CompressionMode
	enum CompressionMode
	{
		CM_GLOBAL,
		CM_LOCAL_4,
		CM_LOCAL_2,
		CM_AUTO
	};

	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			hkVector4f invBitScales;
			memcpy(&invBitScales.m_quad, invBitScalesBuffer, sizeof(invBitScalesBuffer));
			hkVector4f& extent = config.m_scale;
			const hkVector4f& lower = aabb.m_min;
			const hkVector4f& upper = aabb.m_max;
			extent.setSub(upper, lower);
			config.m_origin = lower;
			hkVector4f scale = config.m_scale;
			scale.mul(invBitScales);
			config.m_scale = scale;
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* shape, hknpQueryFilterData* data) const;
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;

		enum Type : int;
		hkEnum<Type, hkUint8> m_type;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

// src: PC_PDB_2019 hknpBody and the handle discriminants
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpCollisionFlags : public hkFlags<void, int>
{
};

struct hknpMotionId : public hkHandle<hkUint32,2147483647,hknpMotionIdBaseDiscriminant>
{
};

struct hknpBodyQualityId : public hkHandle<hkUint8,255,hknpBodyQualityIdBaseDiscriminant>
{
};

class hknpBody
{
public:
	hknpBodyId getId() const { return m_id; }
	enum SpuFlagsEnum : int;
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<SpuFlagsEnum,hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	hkUint64 m_userData;
};

// src: PC_PDB_2019 hknpCollisionQueryCollector
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

// src: PC_PDB_2019 (hknpShape, hknpConvexShape and hknpConvexPolytopeShape)
class hkRefCountedProperties;
struct hknpCollisionDispatchType
{
	enum Enum : int;
};

class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum : int;

		virtual hknpShapeType::Enum getType() const;

		__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkRelArray<hkVector4f>& accessPlanes() { return m_planes; }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// src: PC_PDB_2019 0x1414f9010 hknpTriangleShape::_setVertices
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* __restrict vertices = accessVertices().begin();
			hkVector4f* planes = accessPlanes().begin();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0].getQuad() = a.getQuad();
			vertices[1].getQuad() = b.getQuad();
			vertices[2].getQuad() = c.getQuad();
			vertices[3].getQuad() = a.getQuad();
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		// src: PC_PDB_2019 0x14151e720 hknpTriangleShape::setVertices
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			_setVertices(a, b, c);
		}
};

// src: PC_PDB_2019 hknpCompressedMeshShape and its embedded storage
template <typename T>
struct hknpSparseCompactMap
{
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16> m_primaryKeyToIndex;
	hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
	public:
		hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
		hkUint32 m_shapeTagCodecInfo;
};

template <typename Words>
struct hkBitFieldStorage
{
	Words m_words;
	int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
	public:
		Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
	public:
		hknpCompressedMeshShapeData* m_data;
		hkBitField m_quadIsFlat;
		hkBitField m_triangleIsInterior;
		int m_numTriangles;
		int m_numConvexShapes;
};

static_assert(sizeof(hknpCompressedMeshShape) == 0xa0, "compressed mesh");
static_assert(sizeof(hknpConvexPolytopeShape) == 0x50, "convex polytope");
static_assert(sizeof(hknpBody) == 0x90, "rigid body");
static_assert(offsetof(hknpBody, m_id) == 0x60, "body identifier");
static_assert(offsetof(hknpShape, m_convexRadius) == 0x14, "convex radius");
static_assert(offsetof(hknpConvexShape, m_vertices) == 0x30, "vertices");

// src: PC_PDB_2019 hkcdRayQueryFlags
// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.h
struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.inl:48-54
	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.h
struct hkcdRayCastResult
{
	enum Enum
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(Enum value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

// src: Havok 2014.1 Geometry/Internal/Algorithms/RayCast/hkcdRayCastCapsule.h
enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h:87-92
	// src: PC_PDB_2019 0x141583190
	template <bool ENABLE_DYNAMIC_TOLERANCE, bool SORT_EDGES, bool ENABLE_BEVEL_PLANE_CHECK>
	__forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut);

	template <>
	__forceinline hkcdRayCastResult _rayTriangleImpl<true, true, true>(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/RayCast/hkcdRayCastSphere.inl:57
// src: PC_PDB_2019 0x1415e8300
// @f4-second-body 0x1415e8300
static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointLineLine.inl:9-41
// @f4-second-body 0x1415e7700
static __forceinline hkBool32 hkcdClosestPointLineLine(
	hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB,
	hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f d12; d12.setSub(B, A);
	hkSimdFloat32 R = dA.dot<3>(dB);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = dB.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = dB.dot<3>(dB);

	hkSimdFloat32 numer = (S1 * D2 - S2 * R);
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

	hkVector4fComparison mask = denom.greater(epsilon);
	t.setDiv(numer, denom);
	t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	u = (t * R - S2) / D2;
	return mask.anyIsSet();
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/RayCast/hkcdRayCastCapsule.inl (hkcdRayCastCapsule; HK_ACC_RAYCAST = HK_ACC_MID)
// src: PC_PDB_2019 0x1415e7870 (out-of-line copy of the same inline)
// @f4-second-body 0x1415e7870
static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn,
	hkVector4fParameter vertex0,
	hkVector4fParameter vertex1,
	hkSimdFloat32Parameter radius,
	hkSimdFloat32* __restrict fractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut,
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;

	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f dB;
	dB.m_quad = _mm_sub_ps(vertex1.m_quad, vertex0.m_quad);
	hkSimdFloat32 radiusSq = radius * radius;
	hkSimdFloat32 fraction = *fractionInOut;
	hkVector4fComparison isInverseRay; isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult success = hkcdRayCastResult::FRONT_FACE_HIT;
	{
		// src: Havok 2014.1 Geometry/Internal/Algorithms/Distance/hkcdDistancePointLine.inl:36-57
		hkSimdFloat32 sToCylDistSq;
		{
			hkVector4f delta; delta.setSub(vertex0, vertex1);
			hkVector4f origin; origin.setSub(vertex0, ray.m_origin);
			hkSimdFloat32 segmentFraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
			segmentFraction.setClampedZeroOne(segmentFraction);
			origin.subMul(delta, segmentFraction);
			sToCylDistSq = origin.lengthSquared<3>();
		}

		if (sToCylDistSq.less(radiusSq).allAreSet())
		{
			success = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
			if (!insideHits.allAreSet())
			{
				return hkcdRayCastResult::NO_HIT;
			}
			else
			{
				hkVector4f endPoint; endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
				// src: Havok 2014.1 Geometry/Internal/Algorithms/Distance/hkcdDistancePointLine.inl:36-57 (distance only)
				hkSimdFloat32 sToCylDistSq2;
				{
					hkVector4f delta; delta.setSub(vertex0, vertex1);
					hkVector4f origin; origin.setSub(vertex0, endPoint);
					hkSimdFloat32 denominator;
					denominator = delta.lengthSquared<3>();
					hkSimdFloat32 segmentFraction = delta.dot<3>(origin) / denominator;
					// src: Havok 2014.1 Common/Base/Math/Vector/Sse/hkSseSimdReal.inl:331 (setClampedZeroOne)
					const __m128 one = g_vectorfConstants[HK_QUADREAL_1];
					__m128& ratio = segmentFraction.m_real;
					const __m128 select = _mm_cmpgt_ps(one, ratio);
					ratio = _mm_max_ps(_mm_setzero_ps(),
						_mm_or_ps(_mm_and_ps(select, ratio), _mm_andnot_ps(select, one)));
					hkVector4f projection; projection.setSubMul(origin, delta, segmentFraction);
					sToCylDistSq2 = projection.lengthSquared<3>();
				}
				isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
				const hkSimdFloat32 rayLengthSq = ray.m_direction.lengthSquared<3>();
				hkSimdFloat32 inRaySize = rayLengthSq.sqrt();
				hkSimdFloat32 invRayMaxSize = dB.length<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
				hkSimdFloat32 invRaySize;
				invRaySize.setMul(inRaySize, *fractionInOut);
				invRaySize.setMin(invRayMaxSize, invRaySize);
				invScale.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(invRaySize, inRaySize);
				ray.m_direction.setMul(rayIn.m_direction, invScale);
				ray.m_direction.setNeg<3>(ray.m_direction);
				ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
				fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
				if (sToCylDistSq2 < radiusSq)
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
	}

	hkSimdFloat32 infInfDistSquared;
	hkSimdFloat32 t, u;
	{
		hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);
		hkVector4f p, q;
		p.setAddMul(ray.m_origin, dA, t);
		q.setAddMul(vertex0, dB, u);
		hkVector4f diff; diff.setSub(p, q);
		infInfDistSquared = diff.lengthSquared<3>();
		if (infInfDistSquared > (radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 axisLength;
	hkVector4f axis;
	hkSimdFloat32 ipT;
	{
		axis = dB;
		{
			hkSimdFloat32 axisLengthSqrd = axis.lengthSquared<3>();
			hkVector4fComparison mask = axisLengthSqrd.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
			axisLength = axis.normalizeWithLength<3, HK_ACC_MID, HK_SQRT_IGNORE>();
			axisLength.zeroIfFalse(mask);
			axis.zeroIfFalse(mask);
		}
		hkSimdFloat32 component = dA.dot<3>(axis);
		hkVector4f flatDir; flatDir.setAddMul(dA, axis, -component);
		hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();
		hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
		hkSimdFloat32 d = (radius * radius - infInfDistSquared) / flatDirLengthSquared3;
		ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), t - d.sqrt());
	}

	if (ipT >= fraction)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 ptHeight;
	hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);
	hkVector4f intersectPt; intersectPt.setAddMul(ray.m_origin, ray.m_direction, ipT);
	hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
	ptHeight = ptProj - pointAProj;
	if (ipT.isGreaterEqualZero())
	{
		if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength))
		{
			hkVector4f projPtOnAxis;
			projPtOnAxis.setInterpolate(vertex0, vertex1, ptHeight / axisLength);
			hkVector4f normal; normal.setSub(intersectPt, projPtOnAxis);
			normal.normalize<3>();
			*normalOut = normal;
			hkSimdFloat32 invIpT; invIpT.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ipT);
			invIpT.setMul(invIpT, invScale);
			fractionInOut->setSelect(isInverseRay, invIpT, ipT);
			*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
			return success;
		}
	}

	{
		hkSimdFloat32 fromLocalProj = ray.m_origin.dot<3>(axis);
		hkSimdFloat32 projParam = fromLocalProj - pointAProj;
		hkVector4f fromPtProjAxis;
		fromPtProjAxis.setInterpolate(vertex0, vertex1, projParam / axisLength);
		hkVector4f axisToRayStart;
		axisToRayStart.setSub(ray.m_origin, fromPtProjAxis);
		if (ipT.isLessZero() && axisToRayStart.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f capEnd;
		hkVector4fComparison mask = ptHeight.lessEqualZero();
		capEnd.setSelect(mask, vertex0, vertex1);
		capEnd.setW(radius);
		if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
		{
			hkSimdFloat32 invFraction; invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
			invFraction.setMul(invFraction, invScale);
			fractionInOut->setSelect(isInverseRay, invFraction, fraction);
			*hitTypeOut = mask.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
			return success;
		}
		return hkcdRayCastResult::NO_HIT;
	}
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		// src: PC_PDB_2019 0x1415e2140 (returns the triangle count)
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = *getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
			return p.m_indices[2] != p.m_indices[3] ? 2 : 1;
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3); }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			hkVector4f out;
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], out);
				verticesOut[i] = out;
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], out);
				verticesOut[i + 1] = out;
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], out);
				verticesOut[j] = out;
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case CM_GLOBAL:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case CM_LOCAL_4:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				case CM_LOCAL_2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (offset >= 0 && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ed1f0
template <int MODE>
hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
{
	const Primitive::Type type = m_decoder.getPrimitive(primitiveIndex)->getType();
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->m_bitsPerKey);
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					const hkVector4f endpoint0 = vertices[0];
					const hkVector4f endpoint1 = vertices[1];
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, endpoint0, endpoint1, simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			const hkSimdFloat32 normalLengthSqrd = normal.lengthSquared<3>();
			normal.mul(normalLengthSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
			const hkcdRay& queryRay = m_query->m_ray;
			hkVector4f position;
			position.setAddMul(queryRay.m_origin, queryRay.m_direction, fraction);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return !m_collector->getNumHits();
	}
	return 1;
}

template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<1>::processLeaf(int, const hkAabb&, const hkcdRay&);
}   // namespace f4m_1415ed1f0

// @f4 0x1415ef760
// hknpCompressedMeshShapeInternals::RayCastQuery<0>::processLeaf   hknpcompressedmeshshapeinternals.h:390
namespace f4m_1415ef770 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};
// Index real vertices first. The decoder writes only the vector base of each vertex.
static_assert(__is_standard_layout(hkcdVertex), "vertex base layout");
static_assert(sizeof(hkcdVertex) == sizeof(hkVector4f), "vertex stride");
static_assert(__alignof(hkcdVertex) == __alignof(hkVector4f), "vertex alignment");

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{

			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			hkVector4f scale; scale.m_quad = _mm_load_ps(invBitScalesBuffer);
			config.m_scale.mul(scale);
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(const hkcdVertex& a, const hkcdVertex& b, const hkcdVertex& c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;
			vertices[3] = a;
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

// Q14: The endpoint projection uses an aligned X broadcast followed by Y and Z.
static __forceinline hkQuadFloat32 broadcastX(const hkQuadFloat32& v)
{
	return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0));
}

static __forceinline const hkSimdFloat32 projectDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(a.m_quad, b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(broadcastX(_mm_load_ps(p.m128_f32)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkSimdFloat32 endPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = projectDot(delta, delta);
	hkSimdFloat32 fraction = projectDot(delta, origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = rayIn.m_origin.m_quad;
	ray.m_direction.m_quad = directionIn.m_quad;
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = endPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.m_quad = _mm_mul_ps(_mm_load_ps(directionIn.m_quad.m128_f32), tailFraction.m_real);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(v0, axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(_mm_load_ps(v0.m_quad.m128_f32), isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkcdVertex* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], reinterpret_cast<hkVector4f&>(verticesOut[0]));
			decodeVertex(p.m_indices[1], reinterpret_cast<hkVector4f&>(verticesOut[1]));
			decodeVertex(p.m_indices[2], reinterpret_cast<hkVector4f&>(verticesOut[2]));
			decodeVertex(p.m_indices[3], reinterpret_cast<hkVector4f&>(verticesOut[3]));
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkcdVertex* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], reinterpret_cast<hkVector4f&>(verticesOut[i]));
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], reinterpret_cast<hkVector4f&>(verticesOut[i + 1]));
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], reinterpret_cast<hkVector4f&>(verticesOut[j]));
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkcdVertex* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ef770
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkcdVertex quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius; simdRadius.setFromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					const hkcdRay& capsuleRay = m_query->m_ray;
					hitResult = hkcdRayCastCapsule(capsuleRay, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<0>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
}   // namespace f4m_1415ef770

// @f4 0x1415f1ce0
// hknpCompressedMeshShapeInternals::RayCastQuery<0>::processLeaf   hknpcompressedmeshshapeinternalsqueries.inl:271
namespace f4m_1415f1cf0 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(this) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	// src: PC_PDB_2019 hkcdStaticMeshTreeBase::CompressionMode
	enum CompressionMode
	{
		CM_GLOBAL,
		CM_LOCAL_4,
		CM_LOCAL_2,
		CM_AUTO
	};

	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			hkVector4f invBitScales;
			memcpy(&invBitScales.m_quad, invBitScalesBuffer, sizeof(invBitScalesBuffer));
			hkVector4f& extent = config.m_scale;
			const hkVector4f& lower = aabb.m_min;
			const hkVector4f& upper = aabb.m_max;
			extent.setSub(upper, lower);
			config.m_origin = lower;
			hkVector4f scale = config.m_scale;
			scale.mul(invBitScales);
			config.m_scale = scale;
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* shape, hknpQueryFilterData* data) const;
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;

		enum Type : int;
		hkEnum<Type, hkUint8> m_type;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

// src: PC_PDB_2019 hknpBody and the handle discriminants
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpCollisionFlags : public hkFlags<void, int>
{
};

struct hknpMotionId : public hkHandle<hkUint32,2147483647,hknpMotionIdBaseDiscriminant>
{
};

struct hknpBodyQualityId : public hkHandle<hkUint8,255,hknpBodyQualityIdBaseDiscriminant>
{
};

class hknpBody
{
public:
	hknpBodyId getId() const { return m_id; }
	enum SpuFlagsEnum : int;
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<SpuFlagsEnum,hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	hkUint64 m_userData;
};

// src: PC_PDB_2019 hknpCollisionQueryCollector
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

// src: PC_PDB_2019 (hknpShape, hknpConvexShape and hknpConvexPolytopeShape)
class hkRefCountedProperties;
struct hknpCollisionDispatchType
{
	enum Enum : int;
};

class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum : int;

		virtual hknpShapeType::Enum getType() const;

		__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkRelArray<hkVector4f>& accessPlanes() { return m_planes; }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// src: PC_PDB_2019 0x1414f9010 hknpTriangleShape::_setVertices
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* __restrict vertices = accessVertices().begin();
			hkVector4f* planes = accessPlanes().begin();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0].getQuad() = a.getQuad();
			vertices[1].getQuad() = b.getQuad();
			vertices[2].getQuad() = c.getQuad();
			vertices[3].getQuad() = a.getQuad();
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		// src: PC_PDB_2019 0x14151e720 hknpTriangleShape::setVertices
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			_setVertices(a, b, c);
		}
};

// src: PC_PDB_2019 hknpCompressedMeshShape and its embedded storage
template <typename T>
struct hknpSparseCompactMap
{
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16> m_primaryKeyToIndex;
	hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
	public:
		hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
		hkUint32 m_shapeTagCodecInfo;
};

template <typename Words>
struct hkBitFieldStorage
{
	Words m_words;
	int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
	public:
		Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

class hknpCompressedMeshShapeData;
class hknpCompressedMeshShape : public hknpCompositeShape
{
	public:
		hknpCompressedMeshShapeData* m_data;
		hkBitField m_quadIsFlat;
		hkBitField m_triangleIsInterior;
		int m_numTriangles;
		int m_numConvexShapes;
};

static_assert(sizeof(hknpCompressedMeshShape) == 0xa0, "compressed mesh");
static_assert(sizeof(hknpConvexPolytopeShape) == 0x50, "convex polytope");
static_assert(sizeof(hknpBody) == 0x90, "rigid body");
static_assert(offsetof(hknpBody, m_id) == 0x60, "body identifier");
static_assert(offsetof(hknpShape, m_convexRadius) == 0x14, "convex radius");
static_assert(offsetof(hknpConvexShape, m_vertices) == 0x30, "vertices");

// src: PC_PDB_2019 hkcdRayQueryFlags
// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.h
struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.inl:48-54
	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.h
struct hkcdRayCastResult
{
	enum Enum
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(Enum value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

// src: Havok 2014.1 Geometry/Internal/Algorithms/RayCast/hkcdRayCastCapsule.h
enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h:87-92
	// src: PC_PDB_2019 0x141583190
	template <bool ENABLE_DYNAMIC_TOLERANCE, bool SORT_EDGES, bool ENABLE_BEVEL_PLANE_CHECK>
	__forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut);

	template <>
	__forceinline hkcdRayCastResult _rayTriangleImpl<true, true, true>(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut = fractionInOut * fraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/RayCast/hkcdRayCastSphere.inl:57
// src: PC_PDB_2019 0x1415e8300
// @f4-second-body 0x1415e8300
static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointLineLine.inl:9-41
// @f4-second-body 0x1415e7700
static __forceinline hkBool32 hkcdClosestPointLineLine(
	hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB,
	hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f d12; d12.setSub(B, A);
	hkSimdFloat32 R = dA.dot<3>(dB);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = dB.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = dB.dot<3>(dB);

	hkSimdFloat32 numer = (S1 * D2 - S2 * R);
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

	hkVector4fComparison mask = denom.greater(epsilon);
	t.setDiv(numer, denom);
	t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	u = (t * R - S2) / D2;
	return mask.anyIsSet();
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/RayCast/hkcdRayCastCapsule.inl (hkcdRayCastCapsule; HK_ACC_RAYCAST = HK_ACC_MID)
// src: PC_PDB_2019 0x1415e7870 (out-of-line copy of the same inline)
// @f4-second-body 0x1415e7870
static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn,
	hkVector4fParameter vertex0,
	hkVector4fParameter vertex1,
	hkSimdFloat32Parameter radius,
	hkSimdFloat32* __restrict fractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut,
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;

	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f dB;
	dB.m_quad = _mm_sub_ps(vertex1.m_quad, vertex0.m_quad);
	hkSimdFloat32 radiusSq = radius * radius;
	hkSimdFloat32 fraction = *fractionInOut;
	hkVector4fComparison isInverseRay; isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult success = hkcdRayCastResult::FRONT_FACE_HIT;
	{
		// src: Havok 2014.1 Geometry/Internal/Algorithms/Distance/hkcdDistancePointLine.inl:36-57
		hkSimdFloat32 sToCylDistSq;
		{
			hkVector4f delta; delta.setSub(vertex0, vertex1);
			hkVector4f origin; origin.setSub(vertex0, ray.m_origin);
			hkSimdFloat32 segmentFraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
			segmentFraction.setClampedZeroOne(segmentFraction);
			origin.subMul(delta, segmentFraction);
			sToCylDistSq = origin.lengthSquared<3>();
		}

		if (sToCylDistSq.less(radiusSq).allAreSet())
		{
			success = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
			if (!insideHits.allAreSet())
			{
				return hkcdRayCastResult::NO_HIT;
			}
			else
			{
				hkVector4f endPoint; endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
				// src: Havok 2014.1 Geometry/Internal/Algorithms/Distance/hkcdDistancePointLine.inl:36-57 (distance only)
				hkSimdFloat32 sToCylDistSq2;
				{
					hkVector4f delta; delta.setSub(vertex0, vertex1);
					hkVector4f origin; origin.setSub(vertex0, endPoint);
					hkSimdFloat32 denominator;
					denominator = delta.lengthSquared<3>();
					hkSimdFloat32 segmentFraction = delta.dot<3>(origin) / denominator;
					// src: Havok 2014.1 Common/Base/Math/Vector/Sse/hkSseSimdReal.inl:331 (setClampedZeroOne)
					const __m128 one = g_vectorfConstants[HK_QUADREAL_1];
					__m128& ratio = segmentFraction.m_real;
					const __m128 select = _mm_cmpgt_ps(one, ratio);
					ratio = _mm_max_ps(_mm_setzero_ps(),
						_mm_or_ps(_mm_and_ps(select, ratio), _mm_andnot_ps(select, one)));
					hkVector4f projection; projection.setSubMul(origin, delta, segmentFraction);
					sToCylDistSq2 = projection.lengthSquared<3>();
				}
				isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
				const hkSimdFloat32 rayLengthSq = ray.m_direction.lengthSquared<3>();
				hkSimdFloat32 inRaySize = rayLengthSq.sqrt();
				hkSimdFloat32 invRayMaxSize = dB.length<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
				hkSimdFloat32 invRaySize;
				invRaySize.setMul(inRaySize, *fractionInOut);
				invRaySize.setMin(invRayMaxSize, invRaySize);
				invScale.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(invRaySize, inRaySize);
				ray.m_direction.setMul(rayIn.m_direction, invScale);
				ray.m_direction.setNeg<3>(ray.m_direction);
				ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
				fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
				if (sToCylDistSq2 < radiusSq)
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
	}

	hkSimdFloat32 infInfDistSquared;
	hkSimdFloat32 t, u;
	{
		hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);
		hkVector4f p, q;
		p.setAddMul(ray.m_origin, dA, t);
		q.setAddMul(vertex0, dB, u);
		hkVector4f diff; diff.setSub(p, q);
		infInfDistSquared = diff.lengthSquared<3>();
		if (infInfDistSquared > (radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 axisLength;
	hkVector4f axis;
	hkSimdFloat32 ipT;
	{
		axis = dB;
		{
			hkSimdFloat32 axisLengthSqrd = axis.lengthSquared<3>();
			hkVector4fComparison mask = axisLengthSqrd.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
			axisLength = axis.normalizeWithLength<3, HK_ACC_MID, HK_SQRT_IGNORE>();
			axisLength.zeroIfFalse(mask);
			axis.zeroIfFalse(mask);
		}
		hkSimdFloat32 component = dA.dot<3>(axis);
		hkVector4f flatDir; flatDir.setAddMul(dA, axis, -component);
		hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();
		hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
		hkSimdFloat32 d = (radius * radius - infInfDistSquared) / flatDirLengthSquared3;
		ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), t - d.sqrt());
	}

	if (ipT >= fraction)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 ptHeight;
	hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);
	hkVector4f intersectPt; intersectPt.setAddMul(ray.m_origin, ray.m_direction, ipT);
	hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
	ptHeight = ptProj - pointAProj;
	if (ipT.isGreaterEqualZero())
	{
		if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength))
		{
			hkVector4f projPtOnAxis;
			projPtOnAxis.setInterpolate(vertex0, vertex1, ptHeight / axisLength);
			hkVector4f normal; normal.setSub(intersectPt, projPtOnAxis);
			normal.normalize<3>();
			*normalOut = normal;
			hkSimdFloat32 invIpT; invIpT.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ipT);
			invIpT.setMul(invIpT, invScale);
			fractionInOut->setSelect(isInverseRay, invIpT, ipT);
			*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
			return success;
		}
	}

	{
		hkSimdFloat32 fromLocalProj = ray.m_origin.dot<3>(axis);
		hkSimdFloat32 projParam = fromLocalProj - pointAProj;
		hkVector4f fromPtProjAxis;
		fromPtProjAxis.setInterpolate(vertex0, vertex1, projParam / axisLength);
		hkVector4f axisToRayStart;
		axisToRayStart.setSub(ray.m_origin, fromPtProjAxis);
		if (ipT.isLessZero() && axisToRayStart.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f capEnd;
		hkVector4fComparison mask = ptHeight.lessEqualZero();
		capEnd.setSelect(mask, vertex0, vertex1);
		capEnd.setW(radius);
		if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
		{
			hkSimdFloat32 invFraction; invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
			invFraction.setMul(invFraction, invScale);
			fractionInOut->setSelect(isInverseRay, invFraction, fraction);
			*hitTypeOut = mask.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
			return success;
		}
		return hkcdRayCastResult::NO_HIT;
	}
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		// src: PC_PDB_2019 0x1415e2140 (returns the triangle count)
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = *getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
			return p.m_indices[2] != p.m_indices[3] ? 2 : 1;
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3); }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			hkVector4f out;
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], out);
				verticesOut[i] = out;
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], out);
				verticesOut[i + 1] = out;
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], out);
				verticesOut[j] = out;
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case CM_GLOBAL:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case CM_LOCAL_4:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				case CM_LOCAL_2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (offset >= 0 && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415f1cf0
template <int MODE>
hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
{
	const Primitive::Type type = m_decoder.getPrimitive(primitiveIndex)->getType();
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->m_bitsPerKey);
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					const hkVector4f endpoint0 = vertices[0];
					const hkVector4f endpoint1 = vertices[1];
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, endpoint0, endpoint1, simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			const hkSimdFloat32 normalLengthSqrd = normal.lengthSquared<3>();
			normal.mul(normalLengthSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
			const hkcdRay& queryRay = m_query->m_ray;
			hkVector4f position;
			position.setAddMul(queryRay.m_origin, queryRay.m_direction, fraction);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return !m_collector->getNumHits();
	}
	return 1;
}

template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<0>::processLeaf(int, const hkAabb&, const hkcdRay&);
}   // namespace f4m_1415f1cf0

// @f4 0x1415f6380
// hknpCompressedMeshShapeInternals::ShapeCastQueryBase::processLeaf   hknpcompressedmeshshapeinternals.h:431
namespace f4m_1415f6390 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector DAT_142dbe680;
extern const hkIntVector DAT_142dbe690;
extern const hkIntVector DAT_142dbe6a0;
extern const hkIntVector DAT_142dbe6b0;
extern const hkIntVector DAT_142dbe6c0;
extern const hkIntVector DAT_142dbe6d0;
extern const hkVector4f DAT_14382ab80;
extern const hkVector4f DAT_14382ab90;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, DAT_142dbe6d0);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, DAT_142dbe6c0);
		hkIntVector x; x.setAnd(DAT_142dbe6b0, value);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, DAT_142dbe6a0);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, DAT_142dbe690);
		hkIntVector x; x.setAnd(value, DAT_142dbe680);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitFieldStandIn
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitFieldStandIn m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void getVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder.m_offset, m_sharedDecoder.m_scale, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int decodeCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(DAT_14382ab80);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(DAT_14382ab90);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[getSwappedIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[getSwappedIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[getSwappedIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitive(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* buildCustomShape(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitive(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitive(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			decodeCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				shapeVertices[i].mul(scale);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				getVertex(primitive.m_indices[0], vertices[0]);
				getVertex(primitive.m_indices[1], vertices[1]);
				getVertex(primitive.m_indices[2], vertices[2]);
				getVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = buildCustomShape(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		void processLeaf(const NodeContext& leaf);

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}

// src: PC_PDB_2019 0x1415f6390
void hknpCompressedMeshShapeInternals::ShapeCastQueryBase::processLeaf(const NodeContext& leaf)
{
	processLeaf(leaf.m_node->getData());
}
}   // namespace f4m_1415f6390

// @f4 0x1415fa6d0
// hknpCompressedMeshShapeInternals::RayCastQuery<1>::processSimdTreeLeaf   hknpcompressedmeshshapeinternals.h:397
namespace f4m_1415fa6e0 {
// Q14: original assertion source text bound by its pack data address.
extern "C" const char DAT_142dbe0b0[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

class hkcdVertex : public hkVector4f
{
};
// Index real vertices first. The decoder writes only the vector base of each vertex.
static_assert(__is_standard_layout(hkcdVertex), "vertex base layout");
static_assert(sizeof(hkcdVertex) == sizeof(hkVector4f), "vertex stride");
static_assert(__alignof(hkcdVertex) == __alignof(hkVector4f), "vertex alignment");

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const unsigned int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{

			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			hkVector4f scale; scale.m_quad = _mm_load_ps(invBitScalesBuffer);
			config.m_scale.mul(scale);
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		// Q14: a node is a leaf when the low bit is clear. Return immediately when its payload matches.
        __forceinline int findLeafByValue(int value) const
        {
            const int size = this->m_nodes.getSize();
            for (int index = 0; index < size; ++index)
            {
                const hkUint8 data = this->m_nodes[index].m_data;
                if (!(data & 1) && value == (data >> 1))
                    return index;
            }
            return -1;
        }
        void getNodeAabb(int nodeIndex, hkAabb& bounds) const;
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	int m_numVertices;
	hkArray<hkcdStaticMeshTreeBase::Section> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }

		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		__forceinline const hkSimdFloat32 getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			hkVector4f product; product.m_quad = _mm_mul_ps(plane.m_quad, a.m_quad);
			const hkSimdFloat32 distance = product.horizontalAdd<3>();
			plane.setXYZ_W(plane, -distance);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	inline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.m_quad = _mm_add_ps(fromA.m_quad, _mm_mul_ps(_mm_load_ps(fractionInOut.m_real.m128_f32), ray.m_direction.m_quad));
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		fractionInOut.m_real = _mm_mul_ps(fractionInOut.m_real, fraction.m_real);
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f midAB; midAB.m_quad = _mm_sub_ps(twoOrigin.m_quad, _mm_add_ps(_mm_load_ps(vB.m_quad.m128_f32), _mm_load_ps(vA.m_quad.m128_f32)));
		hkVector4f midBC; midBC.m_quad = _mm_sub_ps(twoOrigin.m_quad, _mm_add_ps(_mm_load_ps(vC.m_quad.m128_f32), _mm_load_ps(vB.m_quad.m128_f32)));
		hkVector4f midCA; midCA.m_quad = _mm_sub_ps(twoOrigin.m_quad, _mm_add_ps(_mm_load_ps(vC.m_quad.m128_f32), _mm_load_ps(vA.m_quad.m128_f32)));
		hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
		hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
		tolerance.add(tolerance);
		hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
		tolerances.mul(tolerance);
		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	_mm_store_ps(hitFractionInOut->m_real.m128_f32, t.m_real);
	hkVector4f hitPoint; hitPoint.m_quad = _mm_add_ps(ray.m_origin.m_quad, _mm_mul_ps(ray.m_direction.m_quad, t.m_real));
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline void clampProjection(hkSimdFloat32& out, hkSimdFloat32Parameter v)
{
	const hkQuadFloat32& one = g_vectorfConstants[HK_QUADREAL_1];
	const hkQuadFloat32 below = _mm_cmplt_ps(v.m_real, one);
	const hkQuadFloat32 clamped = _mm_or_ps(_mm_and_ps(below, v.m_real), _mm_andnot_ps(below, _mm_load_ps(one.m128_f32)));
	out.m_real = _mm_max_ps(_mm_setzero_ps(), clamped);
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
	clampProjection(fraction, fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.lengthSquared<3>();
}

static __forceinline hkSimdFloat32 endPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction; fraction.setDiv(delta.dot<3>(origin), delta.lengthSquared<3>());
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.lengthSquared<3>();
}

// Project the ray origin onto the capsule axis. Commute Y to preserve the lane order.
static __forceinline const hkSimdFloat32 projectOrigin(hkVector4fParameter offset, hkVector4fParameter normal)
{
	const hkQuadFloat32 p = _mm_mul_ps(offset.m_quad, normal.m_quad);
	const hkQuadFloat32 yProduct = _mm_mul_ps(normal.m_quad, offset.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)),
		_mm_shuffle_ps(yProduct, yProduct, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(ray.m_origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		hkVector4f end; end.setAddMul(ray.m_origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = endPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		const hkSimdFloat32 rayLength = ray.m_direction.length<3>();
		hkSimdFloat32 capsuleLength; capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, rayIn.m_direction);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4f rayOrigin = ray.m_origin;
	hkVector4f d12; d12.m_quad = _mm_sub_ps(v0.m_quad, rayOrigin.m_quad);
	hkSimdFloat32 R = dA.dot<3>(axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(rayParam.m_real, R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(rayOrigin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 zero; zero.m_real = _mm_setzero_ps();
	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, zero - component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = zero.equal(perpendicularSquared);
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(rayOrigin, ray.m_direction, fraction);
	hkSimdFloat32 height;
	height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, (projectOrigin(rayOrigin, axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(rayOrigin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f sphere; sphere.m_quad = _mm_or_ps(_mm_and_ps(_mm_load_ps(isFirst.m_mask.m128_f32), v0.m_quad), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];


		__forceinline void setSection(int section)
		{
			if (section == m_sectionIndex)
			    if (m_nodeSectionIndex == section)
			        return;
			m_section = &m_mesh->m_sections[section];
			m_nodeSectionIndex = section;
			m_sectionIndex = section;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = &m_mesh->m_sharedVertices[m_section->m_page << 16];
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + (m_section->m_sharedVertices >> 8);
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + (m_section->m_dataRuns >> 8);
			m_firstSharedIndex = static_cast<hkUint8>(m_section->m_sharedVertices);
			m_primitives = m_mesh->m_primitives.begin() + (m_section->m_primitives >> 8);
			const hkFloat32* codec = m_section->m_codecParms;
			m_packedCodec.m_origin.load<4, HK_IO_NATIVE_ALIGNED>(codec);
			m_packedCodec.m_scale.load<3, HK_IO_NATIVE_ALIGNED>(codec + 3);
			m_packedCodec.m_scale.zeroComponent<3>();
			const int sharedBase = static_cast<hkUint8>(m_section->m_sharedVertices);
			m_sharedVerticesIndex = m_sharedVerticesIndex - sharedBase;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& bounds) const
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			if (primitive.getType() == Primitive::CUSTOM)
			{
				const int leafNode = m_primitives[primitiveIndex].m_indices[1];
				m_section->getNodeAabb(leafNode, bounds);
				return;
			}
			const int nodeIndex = m_section->findLeafByValue(primitiveIndex);
            m_section->getNodeAabb(nodeIndex, bounds);
		}

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkcdVertex* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkcdVertex* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkcdVertex* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay& ray);
		hkUint32 processSimdTreeLeaf(unsigned int key, const hkcdRay& ray);
	};
}

template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
{

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkcdVertex quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					const hkcdRay& capsuleRay = m_query->m_ray;
					hitResult = hkcdRayCastCapsule(capsuleRay, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.m_quad = _mm_mul_ps(fraction.m_real, m_query->m_ray.m_direction.m_quad);
					hkcdGsk::RayCastOutput output;
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}


// src: PC_PDB_2019 0x1415fa6e0
template <int MODE>
hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processSimdTreeLeaf(unsigned int key, const hkcdRay& ray)
{
	const int primitiveIndex = (key & 0xff) >> 1;
	m_decoder.setSection(key >> 8);
	hkAabb leafAabb;
	const Primitive& p = m_decoder.m_primitives[primitiveIndex];
	if (p.getType() == Primitive::CUSTOM)
	{
		m_decoder.getPrimitiveAabb(primitiveIndex, leafAabb);
	}
	else
	{
		leafAabb.setEmpty();
	}
	processLeaf(primitiveIndex, leafAabb, ray);
	return m_collector->hasHit() ? 1u : 0u;
}

template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<1>::processSimdTreeLeaf(unsigned int, const hkcdRay&);
}   // namespace f4m_1415fa6e0

// @f4 0x1415fce00
// hknpCompressedMeshShapeInternals::RayCastQuery<0>::processSimdTreeLeaf   hknpcompressedmeshshapeinternals.h:397
namespace f4m_1415fce10 {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

class hkcdVertex : public hkVector4f
{
public:
	__forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
	__forceinline hkcdVertex& operator=(const hkVector4f& v) { assign(v); return *this; }
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool /*useCache*/ = true) const { return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool /*useCache*/ = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
inline int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(getIndex(0), getIndex(1), getIndex(2), getIndex(3)); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	// Q14: the named locals of this function are our choice; they are not known from the game
	template <int N>
	static __forceinline int fetchIndex(int i)
	{
		const int offset = i & (N - 1);
		return (i & ~(N - 1)) - offset + (N - 1);
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const CodecParameters& decoder, const T& vertex, hkVector4f& output)
		{
			static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4f v;
			if (sizeof(T) == 2)
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			else if (sizeof(T) == 4)
			{
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
				xyz.convertS32ToF32(v);
			}
			else
			{
				hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector shifted; shifted.setShiftRight128<2>(value);
				hkIntVector y; y.setShiftRight32<5>(shifted); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(decoder.m_origin, v, decoder.m_scale);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};
		struct Primitives
		{
			hkUint32 m_data;
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIndex, bool force)
		{
			if (sectionIndex != m_sectionIndex || (force && m_nodeSectionIndex != sectionIndex))
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + (int(m_section->m_page) << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + (m_section->m_sharedVertices.m_data >> 8);
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + (m_section->m_dataRuns.m_data >> 8);
				m_firstSharedIndex = m_section->m_sharedVertices.m_data & 0xff;
				m_primitives = m_mesh->m_primitives.begin() + (m_section->m_primitives.m_data >> 8);
				m_packedParms.load(m_section->m_codecParms);
				const int sharedBase = static_cast<hkUint8>(m_section->m_sharedVertices.m_data);
				m_sharedVerticesIndex = m_sharedVerticesIndex - sharedBase;
			}
		}

		__forceinline const Primitive* getPrimitive(int primitiveIndex) const { return &m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex)->getType(); }

		// Q14: the named locals of this function are our choice; they are not known from the game
		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				const int sharedIndex = m_sharedVerticesIndex[index];
				SharedCodec::decode(m_sharedParms, m_sharedVertices[sharedIndex], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedParms, m_packedVertices[index], vertexOut);
			}
		}

		__forceinline int decodePrimitive(int primitiveIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = *getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
			return p.getIndex(2) != p.getIndex(3) ? 2 : 1;
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline hkUint16 getCustomPrimitiveHeader(int primitiveIndex) const
		{
			return m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline const hkUint16& getCustomPrimitiveTag(int primitiveIndex, int tagIndex) const
		{
			return m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0) + 2 + tagIndex];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitiveHeader(primitiveIndex) >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitiveHeader(primitiveIndex) >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveNumVertices(int primitiveIndex) const
		{
			return getCustomPrimitiveHeader(primitiveIndex) >> 8;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitiveHeader(primitiveIndex) & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename CODEC, typename STORAGE>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int count, const STORAGE* data, hkVector4f* __restrict verticesOut) const
		{
			enum { SWAP_N = sizeof(hkUint64) / sizeof(STORAGE) };
			int i = 0;
			for (; i < count - 1; i += 2)
			{
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], verticesOut[i]);
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < count; ++i)
			{
				CODEC::decode(parms, data[hkcdStaticMeshTreeBase::fetchIndex<SWAP_N>(i)], verticesOut[i]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(primitiveIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0) + 1];
			switch (getCustomPrimitiveCompressionMode(primitiveIndex))
			{
			case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, data, verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, data32, verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, data16, verticesOut);
				}
				break;

			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline const DataRunType* findPrimitiveDataRun(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->m_dataRuns.getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const DataRunType* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int primitiveIndex) const
		{
			return findPrimitiveDataRun(primitiveIndex)->getValue();
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRunType, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCompositeShape;

struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

	__forceinline hknpShapeKey getKey() const { return m_key; }
	__forceinline int getSize() const { return m_size; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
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
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_hitResult = 0;
	}


	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
	public:

		__forceinline hknpBodyId getId() const { return m_id; }
		hkUint8 m_reserved00[0x60];
		hknpBodyId m_id;
};

class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual hkBool32 hasHit() const;
		virtual void addHit(const hknpCollisionResult& hit) = 0;

		__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			m_data.set(radiusAB, tol * tol, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}
	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const void* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}
	__forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline hkcdVertex* accessVertices() { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = accessVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkVector4Util::setNormalOfTriangle(plane, a, b, c);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setXYZ_W(plane, -plane.dot<3>(a));
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}
};

template <typename ArrayType>
class hkBitFieldStorage
{
public:
	ArrayType m_words;
	int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
public:
	__forceinline int getSize() const { return m_storage.m_numBits; }
	__forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hknpCompositeShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x38];
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	const void* m_data;
	hkBitField m_quadIsFlat;

	__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1);
	}
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

extern "C" const hkInt8 hkcdRayCastTriangle_flagsToRayResultTable[];

namespace hkcdRayCastTriangle
{
	// Q14: the named locals of this function are our choice; they are not known from the game
	template <bool SAFE, bool HANDLE_FLAGS, bool DYNAMIC_TOLERANCE>
	static __forceinline hkcdRayCastResult _rayTriangleImpl(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		hkSimdFloat32 product; product.setMul(distOrigin, distEnd);
		if (product.isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
		normalOut.setFlipSign(normal, distOrigin);
		hkVector4f edgeBC; edgeBC.setSub(vC, vB);
		hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
		hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
		hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
		const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
		hkSimdFloat32 hitFraction; hitFraction.setMul(fractionInOut, fraction);
		fractionInOut = hitFraction;
		hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
		hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f sumAB; sumAB.setAdd(vB, vA);
		hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
		hkVector4f sumBC; sumBC.setAdd(vC, vB);
		hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
		hkVector4f sumCA; sumCA.setAdd(vC, vA);
		hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
		hkVector4f lengths;
		hkVector4f tolerances;
		if (DYNAMIC_TOLERANCE)
		{
			lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
			hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
			tolerance.add(tolerance);
			tolerances.setMul(lengths.getW(), lengths);
			tolerances.mul(tolerance);
		}

		hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
		if (!DYNAMIC_TOLERANCE)
		{
			const int index = ((flags.get() & 3) << 4) + volumes.lessZero().getMask();
			return hkcdRayCastResult(hkcdRayCastTriangle_flagsToRayResultTable[index]);
		}

		hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);
		int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hit = hit & (flags.get() ^ 3) & side;

		if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
		{
			return hit;
		}
		{
			const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
			const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
			{
				return hit;
			}
			{
				hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
				invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
				hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
				hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
				hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
				hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
				hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
				hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
				hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
				hkVector4f originA; originA.setSub(ray.m_origin, vA);
				hkVector4f originB; originB.setSub(ray.m_origin, vB);
				hkVector4f originC; originC.setSub(ray.m_origin, vC);
				hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
				hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
				hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
				hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
				distances.setFlipSign(distances, distOrigin);
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

// Q14: the named locals of this function are our choice; they are not known from the game
static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r; r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0; t0.setAdd(-dsqrt, offset);
	hkSimdFloat32 t1; t1.setAdd(dsqrt, offset);

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalizeWithLength<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction; fraction.setDiv(delta.dot<3>(origin), delta.lengthSquared<3>());
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	const hkSimdFloat32 distanceSquared = projection.lengthSquared<3>();
	if (projectionOut)
	{
		hkVector4f closest; closest.setAdd(point, projection);
		projectionOut->setXYZ_W(closest, fraction);
	}
	return distanceSquared;
}

static __forceinline hkUint32 hkcdClosestPointLineLine(const hkVector4f& A, const hkVector4f& dA, const hkVector4f& B, const hkVector4f& dB, hkSimdFloat32& tOut, hkSimdFloat32& uOut)
{
	hkVector4f d12; d12.setSub(B, A);
	const hkSimdFloat32 R = dA.dot<3>(dB);
	const hkSimdFloat32 S1 = dA.dot<3>(d12);
	const hkSimdFloat32 S2 = dB.dot<3>(d12);
	const hkSimdFloat32 D1 = dA.lengthSquared<3>();
	const hkSimdFloat32 D2 = dB.lengthSquared<3>();
	hkSimdFloat32 numerator; numerator.setSub(S1 * D2, S2 * R);
	const hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsilon; epsilon.setMul(D1 * D2 + R * R, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>());
	hkVector4fComparison mask = denom.greater(epsilon);
	tOut.setDiv(numerator, denom);
	tOut.setSelect(mask, tOut, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	uOut.setDiv(tOut * R - S2, D2);
	return mask.getMask();
}

static __forceinline void hkcdClosestPointsLineLine(const hkVector4f& A, const hkVector4f& dA, const hkVector4f& B, const hkVector4f& dB,
	hkSimdFloat32& distanceSquaredOut, hkSimdFloat32& tOut, hkSimdFloat32& uOut)
{
	hkcdClosestPointLineLine(A, dA, B, dB, tOut, uOut);
	hkVector4f p; p.setAddMul(A, dA, tOut);
	hkVector4f q; q.setAddMul(B, dB, uOut);
	hkVector4f between; between.setSub(p, q);
	distanceSquaredOut = between.lengthSquared<3>();
}

static __forceinline void hkcdSafeNormalizeWithLength(hkVector4f& v, hkSimdFloat32& lengthOut)
{
	const hkVector4fComparison hasLength = v.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	lengthOut = v.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	lengthOut.zeroIfFalse(hasLength);
	v.zeroIfFalse(hasLength);
}

// src: PC_PDB_2019 0x1415e7870
// Q14: the named locals of this function are our choice; they are not known from the game
static __forceinline hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkSimdFloat32 radiusSquared; radiusSquared.setMul(radius, radius);
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	const hkSimdFloat32 startDistance = hkcdPointSegmentDistanceSquared(ray.m_origin, v0, v1, 0);
	if (startDistance.less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 rayFraction = *fractionInOut;
		hkVector4f end; end.setAddMul(ray.m_origin, dA, rayFraction);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1, 0);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		const hkSimdFloat32 rayLength = ray.m_direction.length<3>();
		hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 segmentLength; segmentLength.setMul(rayFraction, rayLength);
		hkSimdFloat32 tail; tail.setMin(capsuleLength, segmentLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, rayIn.m_direction);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance.isLess(radiusSquared))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 distanceSquared, rayParam, axisParam;
	hkcdClosestPointsLineLine(ray.m_origin, dA, v0, axis, distanceSquared, rayParam, axisParam);
	if (distanceSquared.isGreater(radius * radius))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	hkSimdFloat32 axisLength;
	hkcdSafeNormalizeWithLength(axisDir, axisLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	hkSimdFloat32 halfChordSquared; halfChordSquared.setDiv(radiusSquared - distanceSquared, perpendicularSquared);
	hkSimdFloat32 nearest; nearest.setSub(rayParam, halfChordSquared.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction.isGreaterEqual(fractionMax))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	const hkSimdFloat32 hitProjection = axisDir.dot<3>(hitPoint);
	hkSimdFloat32 height; height.setSub(hitProjection, v0Projection);
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		const hkSimdFloat32 axisFraction = height / axisLength;
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, axisFraction);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkSimdFloat32 originHeight; originHeight.setSub(ray.m_origin.dot<3>(axisDir), v0Projection);
		const hkSimdFloat32 axisFraction = originHeight / axisLength;
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, axisFraction);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f center; center.setSelect(isFirst, v0, v1);
	hkVector4f sphere; sphere.setXYZ_W(center, radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

namespace hknpCompressedMeshShapeInternals
{
struct KeyMask;

struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	int m_bitsShift;
	const KeyMask* m_mask;

	__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hknpShapeKey primitiveKey) const
	{
		return !mask || mask->isShapeKeyEnabled(primitiveKey << m_bitsShift);
	}

	__forceinline int prepareSimdTreeLeaf(unsigned int key, hkAabb* aabbOut)
	{
		const int sectionIndex = key >> 8;
		const int primitiveIndex = (key >> 1) & 0x7f;
		m_decoder.setSection(sectionIndex, true);
		if (aabbOut)
		{
			if (m_decoder.getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_decoder.getPrimitiveAabb(primitiveIndex, *aabbOut);
			}
			else
			{
				aabbOut->setEmpty();
			}
		}
		return primitiveIndex;
	}
};

struct RayCastQueryBase : public BaseUnaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpRayCastQuery* m_query;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeTagCodec* m_shapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hknpCollisionQueryCollector* m_collector;
	hkcdRayQueryFlagsStorage m_queryFlags;

	__forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
};

template <int MODE>
struct RayCastQuery : public RayCastQueryBase
{
	__forceinline hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay& ray);
	hkUint32 processSimdTreeLeaf(unsigned int key, const hkcdRay& ray);
};
} // namespace hknpCompressedMeshShapeInternals

template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
{
	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
	if (type == Primitive::INVALID)
	{
		return 1;
	}

	hkVector4f quadVertices[4];
	hkVector4f normal; normal.setZero();
	int numTriangles = 1;
	for (int i = 0; i < numTriangles; i++)
	{
		const hknpShape* shape = 0;
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		hkSimdFloat32 fraction = getFraction();
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask.val(), key))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->m_bitsPerKey);
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex);
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
				triangle->m_convexRadius = m_targetShape->m_convexRadius;
			}
			m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

			if (m_query->m_filter)
			{
				hknpCollisionFilter::FilterInput shapeFilterInputA;
				shapeFilterInputA.m_filterData = m_query->m_filterData;
				shapeFilterInputA.m_body = 0;
				shapeFilterInputA.m_rootShape = 0;
				shapeFilterInputA.m_parentShape = 0;
				shapeFilterInputA.m_shapeKey = 0xffffffff;
				shapeFilterInputA.m_shape = 0;

				hknpCollisionFilter::FilterInput shapeFilterInputB;
				shapeFilterInputB.m_filterData = targetChildShapeFilterData;
				shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
				shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
				shapeFilterInputB.m_parentShape = m_targetShape;
				shapeFilterInputB.m_shapeKey = shapeKey;
				shapeFilterInputB.m_shape = shape;

				if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
				{
					continue;
				}
			}
		}

		if (type == Primitive::CUSTOM)
		{
			hkcdVertex vertices[112];
			hkReal convexRadius;
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf&>(m_decoder.getCustomPrimitiveTag(primitiveIndex, 0)).getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CONVEX:
				{
					for (int j = 0; j < numVertices; ++j)
					{
						vertices[j].setInt24W(j);
					}
					for (int j = numVertices; j & 3; ++j)
					{
						vertices[j] = vertices[j - 1];
					}
					hkcdGsk::RayCastInput input(convexRadius);
					input.m_from = m_query->m_ray.m_origin;
					input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
					hkcdGsk::RayCastOutput output;
					output.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
					if (hkcdGsk::rayCast(vertices, numVertices, input, output))
					{
						normal = output.m_normalOut;
						fraction.mul(output.m_fractionInOut);
						hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
					}
					else
					{
						return 1;
					}
				}
				break;

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(getFraction()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f offset; offset.setMul(queryRay2.m_direction, fraction);
			hkVector4f position; position.setAdd(offset, queryRay2.m_origin);

			hknpCollisionResult result;
			result.m_queryType = hknpCollisionQueryType::RAY_CAST;
			result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
			result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
			result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
			result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
			result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
			result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
			result.m_hitBodyInfo.m_shapeKey = shapeKey;
			result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
			result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
			result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
			result.m_hitResult = hitResult.m_value;
			fraction.store<1>(&result.m_fraction.ref());
			m_collector->addHit(result);
		}
	}

	if (MODE)
	{
		return !m_collector->hasHit();
	}
	return 1;
}

// src: PC_PDB_2019 0x1415fce10
template <int MODE>
hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processSimdTreeLeaf(unsigned int key, const hkcdRay& ray)
{
	hkAabb leafAabb;
	const int primitiveIndex = prepareSimdTreeLeaf(key, &leafAabb);
	processLeaf(primitiveIndex, leafAabb, ray);
	return 0;
}

template hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<0>::processSimdTreeLeaf(unsigned int, const hkcdRay&);
}   // namespace f4m_1415fce10
