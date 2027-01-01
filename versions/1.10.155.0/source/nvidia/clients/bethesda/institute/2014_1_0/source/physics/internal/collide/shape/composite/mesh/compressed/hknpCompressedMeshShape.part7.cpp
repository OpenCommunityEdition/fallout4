#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkcdRay.h"
#include "havok_base.h"
#include "hkPlanarPrelude.h"

// @f4 0x14157cfd0
// hknpCompressedMeshShape::castShapeImpl   hknpcompressedmeshshape.cpp:730
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157cfe0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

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
struct hknpShapeCastQuery {
  char m_collisionQuery[32];
  hkPadSpu<const hknpShape *> m_shape;
  hkcdRay m_ray;
  hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
};
struct hknpShapeQueryInfo {
  const void *m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void setTransformWithScale(const hkTransformf &source, hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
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
class hknpCollisionQueryCollector {
public:
  void *m_virtualTable;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

class hkcdSimdTree : public hkBaseObject {
public:
  struct Node {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
    hkUint32 m_data[4];
  };
  hkArray<Node> m_nodes;
  template <class Query>
  void aabbCast(const hkcdRay &, const hkVector4f &, Query &, bool, unsigned) const;
};

struct hknpCompressedMeshShapeTree {
  typedef hkcdStaticTree::DynamicStorage5 Storage;
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  char m_sectionData[0xa0 - 0x3c];
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
  hkcdSimdTree m_simdTree;

  __forceinline bool hasSimdTree() const {
    const hkcdSimdTree::Node &root = m_simdTree.m_nodes[1];
    return root.m_lx.lessEqual(root.m_hx).anyIsSet() != 0;
  }
};
class hknpCompositeShape : public hknpShape {
  char m_compositeData[0x60 - sizeof(hknpShape)];
};
class hknpCompressedMeshShape : public hknpCompositeShape {
  hknpCompressedMeshShapeData *m_data;
public:
  static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
                            const hknpShapeQueryInfo &, const hknpShape *,
                            const hknpQueryFilterData &, const hknpShapeQueryInfo &, bool,
                            hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

extern const __m128 DAT_14382ab70;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], DAT_14382ab70);
  }
};

class hknpCompressedMeshShapeInternals {
public:
  struct BaseUnaryQuery {
    MeshDecoder m_decoder;
    int m_bitsShift;
    const hknpShapeKeyMask *m_mask;
  };
  struct ShapeCastQueryBase : BaseUnaryQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext *m_queryContext;
    const hknpShapeCastQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpQueryFilterData *m_targetShapeFilterData;
    const hknpShapeTagCodec *m_targetShapeTagCodec;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpCompositeShape *m_targetShape;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector *m_collector, *m_startCollector;
  };
  struct ShapeCastQueryUnscaled : ShapeCastQueryBase {};
  struct ShapeCastQueryScaled : ShapeCastQueryBase {
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    hkTransformf m_targetToWorldWithScale;
    int m_selectResult;
  };
};
template <template <int, class> class Stack, int Capacity, int Options> struct hkcdTreeQueries {
  template <class Tree, class Query>
  static void aabbCastExternal(const Tree &, const hkcdRay &, const hkVector4f &, Query &);
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Query>
  static __forceinline void unary(const Tree &tree, Query &query) {
    Stack<Capacity, typename hkcdStaticTree::Tree<typename Tree::Storage>::Slot> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
static __forceinline void setOriginDirection(hkcdRay &ray, const hkVector4f &origin,
                                     const hkVector4f &direction) {
  hkVector4f dir;
  dir.setXYZ_W(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  hkVector4f inverse;
  inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inverse.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_origin = origin;
  ray.m_invDirection = inverse;
}

// src: PC_PDB_2019 0x14157cfe0
void hknpCompressedMeshShape::castShapeImpl(
    hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
    hknpCollisionQueryCollector *startCollector) {
  const hknpCompressedMeshShape *mesh = static_cast<const hknpCompressedMeshShape *>(targetShape);
  hkTransformf queryToTarget;
  queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
  hkSimdFloat32 aabbExpansion;
  aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                       hkSimdFloat32::fromFloat(query.m_startTolerance));
  const hknpCompressedMeshShapeTree &meshTree = mesh->m_data->m_meshTree;
  if (!targetShapeInfo.m_shapeIsScaled) {
    hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled cmsQuery;
    cmsQuery.m_decoder.initialize(mesh->m_data->m_meshTree);
    cmsQuery.m_bitsShift = 32 - meshTree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShape = mesh;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_startCollector = startCollector;
    cmsQuery.m_queryToMesh = queryToTarget;

    hkVector4f localQueryAabbHalfExtents;
    hkTransformf queryToTargetWithScale;
    queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
    hkcdRay cmsInternalRay;
    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
    localQueryAabb.expandBy(aabbExpansion);
    localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);
    hkVector4f rayStart;
    localQueryAabb.getCenter(rayStart);
    setOriginDirection(cmsInternalRay, rayStart, query.m_ray.m_direction);
    if (mesh->m_data->hasSimdTree()) {
      if (collector->m_hints & 1)
        mesh->m_data->m_simdTree.aabbCast(cmsInternalRay, localQueryAabbHalfExtents, cmsQuery, true, 1);
      else
        mesh->m_data->m_simdTree.aabbCast(cmsInternalRay, localQueryAabbHalfExtents, cmsQuery, false, 1);
    } else {
      MeshQueries::aabbCastExternal(meshTree, cmsInternalRay, localQueryAabbHalfExtents, cmsQuery);
    }
  } else {
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled cmsQuery;
    cmsQuery.m_decoder.initialize(mesh->m_data->m_meshTree);
    cmsQuery.m_bitsShift = 32 - meshTree.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShape = mesh;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_startCollector = startCollector;
    cmsQuery.m_queryToMesh = queryToTarget;

    hkTransformf queryToWorldWithScale, targetToWorldWithScale;
    queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
    hkAabb queryAabbWs;
    query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
    queryAabbWs.expandBy(aabbExpansion);
    hkVector4f rayStartWs, rayDirectionWs;
    queryAabbWs.getHalfExtents(cmsQuery.m_halfExtent);
    targetShapeInfo.setTransformWithScale(*targetShapeInfo.m_shapeToWorld, targetToWorldWithScale);
    queryAabbWs.getCenter(rayStartWs);
    rayDirectionWs._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    setOriginDirection(cmsQuery.m_ray, rayStartWs, rayDirectionWs);
    cmsQuery.m_targetToWorldWithScale = targetToWorldWithScale;
    MeshQueries::unary(meshTree, cmsQuery);
  }
}
}   // namespace f4m_14157cfe0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14157d780
// hknpCompressedMeshShape::buildInternalData   hknpcompressedmeshshape.cpp:54
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157d790 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern float DAT_142cbf224;

class hknpShape : public hkReferencedObject
{
public:
    __declspec(align(16)) hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties* m_properties;
};

template <class T>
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
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int UnknownVirtual01() const = 0;
    virtual void UnknownVirtual02() const = 0;
    virtual void getVertex(int index, hkVector4f& vertex) const = 0;
    virtual void getIndices(int index, int* indices) const = 0;
    virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    virtual int getNumConvexShapes() const = 0;

    float m_convexRadius;
    hkBool m_mergeCoplanarTriangles;
    float m_mergeCoplanarTrianglesTolerance;
    hkBool m_flagInteriorTriangles;
    float m_triangleDegeneracyTolerance;
    float m_maxConvexShapeError;
    hkBool m_preserveVertexOrder;
    hkBool m_optimizeForSpeed;
    hkArray<unsigned int, hkContainerHeapAllocator>* m_triangleIndexToShapeKeyMap;
    hkArray<unsigned char, hkContainerHeapAllocator>* m_triangleIndexToVertexOrderMap;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        struct PrimitiveCache
        {
            hkAabb uiUnknown00; // meaning unknown
            hkArray<hkVector4> uiUnknown20; // meaning unknown

            __forceinline void operator delete(void* p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache));
            }
        };

        // @f4-second-body 0x1415d6290
        inline GeometryProvider(const hknpCompressedMeshShapeCinfo& cInfo)
            : uiUnknown00(&cInfo)
        {
            uiUnknown08.setSize(uiUnknown00->getNumConvexShapes(), 0);
        }

        __forceinline ~GeometryProvider()
        {
            for (int i = 0; i < uiUnknown08.getSize(); ++i)
            {
                delete uiUnknown08[i];
            }
        }

        const hknpCompressedMeshShapeCinfo* uiUnknown00; // meaning unknown
        hkArray<PrimitiveCache*> uiUnknown08; // meaning unknown
    };
}

namespace hkcdStaticTree
{
    struct Codec3Axis5;
}

struct hkcdStaticMeshTreeBase
{
    struct Section;
    struct Primitive;

    struct BuildConfig
    {
        __forceinline BuildConfig()
            : uiUnknown00(false)
            , uiUnknown01(true)
            , uiUnknown02(false)
            , uiUnknown03(false)
            , uiUnknown04(false)
            , uiUnknown08(0)
            , uiUnknown0C(0)
            , uiUnknown10(1)
            , uiUnknown14(0)
            , uiUnknown18(true)
            , uiUnknown1C(0.0f)
            , uiUnknown20(0.0f)
            , uiUnknown24(0.0f)
            , uiUnknown28(DAT_142cbf224)
        {
        }

        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkBool uiUnknown02; // meaning unknown
        hkBool uiUnknown03; // meaning unknown
        hkBool uiUnknown04; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
        hkUint32 uiUnknown0C; // meaning unknown
        hkUint32 uiUnknown10; // meaning unknown
        hkUint32 uiUnknown14; // meaning unknown
        hkBool uiUnknown18; // meaning unknown
        hkReal uiUnknown1C; // meaning unknown
        hkReal uiUnknown20; // meaning unknown
        hkReal uiUnknown24; // meaning unknown
        hkReal uiUnknown28; // meaning unknown
    };

    struct BuildMapping
    {
        hkArray<hkUint32> uiUnknown00; // meaning unknown
        hkArray<hkUint32> uiUnknown10; // meaning unknown
        hkArray<hkUint8> uiUnknown20; // meaning unknown
    };

    hkArray<hkcdStaticTree::Codec3Axis5> uiUnknown00; // meaning unknown
    hkAabb m_domain;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename KEY, typename RUN_KEY, int A, int B>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    template <typename GEOMETRY>
    bool build(const BuildConfig& config, const GEOMETRY& geometry, BuildMapping& mapping);

    hkArray<hkUint32> uiUnknown70; // meaning unknown
    hkArray<hkUint64> uiUnknown80; // meaning unknown
    hkArray<DATA_RUN> uiUnknown90; // meaning unknown
};

struct hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                                hknpCompressedMeshShapeTreeDataRun>
{
};

struct hkcdSimdTree
{
    struct Node;

    virtual ~hkcdSimdTree();

    hkArray<Node> uiUnknown08; // meaning unknown
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeData();

    __forceinline hknpCompressedMeshShapeTree& getMesh() { return uiUnknown10; }

    hknpCompressedMeshShapeTree uiUnknown10; // meaning unknown
    hkcdSimdTree uiUnknownB0; // meaning unknown
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
protected:
    void buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo);

public:
    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157d790
void hknpCompressedMeshShape::buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo)
{
    m_data = new hknpCompressedMeshShapeData();

    hkcdStaticMeshTreeBase::BuildMapping mapping;
    {
        hknpCompressedMeshShapeInternals::GeometryProvider geometryProvider(cInfo);

        hkcdStaticMeshTreeBase::BuildConfig config;
        config.uiUnknown20 = m_convexRadius;
        config.uiUnknown24 = cInfo.m_triangleDegeneracyTolerance;
        config.uiUnknown03 = cInfo.m_preserveVertexOrder;
        m_data->getMesh().build(config, geometryProvider, mapping);

        m_numShapeKeyBits = static_cast<hkUint8>(m_data->getMesh().m_bitsPerKey);
    }

    hkArray<hkUint32>* map = cInfo.m_triangleIndexToShapeKeyMap;
    if (map)
    {
        map->setSize(mapping.uiUnknown00.getSize());
        for (int i = 0; i < mapping.uiUnknown00.getSize(); i++)
        {
            (*map)[i] = (mapping.uiUnknown00[i] << (sizeof(hkUint32) * 8 - m_numShapeKeyBits))
                | (0xffffffff >> m_numShapeKeyBits);
        }
    }

    if (cInfo.m_triangleIndexToVertexOrderMap)
    {
        const int numTriangles = mapping.uiUnknown20.getSize();
        cInfo.m_triangleIndexToVertexOrderMap->clear();
        cInfo.m_triangleIndexToVertexOrderMap->setSize(numTriangles, 0);
        for (int i = 0; i < numTriangles; ++i)
        {
            (*cInfo.m_triangleIndexToVertexOrderMap)[i] = mapping.uiUnknown20[i];
        }
    }
}
}   // namespace f4m_14157d790
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141580160
// hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh   hknpcompressedmeshshape.cpp:833
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141580170 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f DAT_14382ab70;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  struct CodecParameters {
    hkVector4f offset, scale;
    CodecParameters() { offset.setZero(); scale.setZero(); }
  };
  CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;

  void initialize(const hknpCompressedMeshShapeTree &tree) {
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
    m_sharedParms.scale.setSub(m_mesh->m_domain.m_max, m_mesh->m_domain.m_min);
    m_sharedParms.offset = m_mesh->m_domain.m_min;
    m_sharedParms.scale.mul(DAT_14382ab70);
  }
};
struct MeshPairDecoders {
  Decoder m_decoders[2];
  int m_bitsShift[2];
};
struct MeshPairQuery : MeshPairDecoders {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpCompressedMeshShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpShapeTagCodec *m_queryShapeTagCodec;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToMeshQueryUnscaled : MeshPairQuery {};
struct GetClosestPointsToMeshQueryScaled : MeshPairQuery {};
}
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
  struct NodeContext;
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
  template<class TreeA, class TreeB> struct SlotPair {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot m_slots[2];
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> MeshQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, MeshQueries::SlotPair<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeTree> > MeshPairStack;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
using namespace hknpCompressedMeshShapeInternals;
extern void hkcdTreeQueries_binary(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryUnscaled &, const MeshNodeContext *, const MeshNodeContext *);
extern void hkcdTreeQueries_binary_2(bool, const hknpCompressedMeshShapeTree &, const hknpCompressedMeshShapeTree &, MeshPairStack &, GetClosestPointsToMeshQueryScaled &, const MeshNodeContext *, const MeshNodeContext *);
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToCompressedMesh(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
void hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpCompressedMeshShape *queryShape = static_cast<const hknpCompressedMeshShape *>(query.m_shape);
  const hknpCompressedMeshShapeTree &treeA = queryShape->m_data->m_meshTree;
  const hknpCompressedMeshShapeTree &treeB = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!queryShapeInfo.m_shapeIsScaled && !targetShapeInfo.m_shapeIsScaled) {
    GetClosestPointsToMeshQueryUnscaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(treeA);
    cmsQuery.m_decoders[1].initialize(treeB);
    cmsQuery.m_bitsShift[0] = 32 - treeA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - treeB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = queryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_targetToQuery = targetToQuery;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    hkcdTreeQueries_binary(false, treeA, treeB, MeshPairStack(), cmsQuery, 0, 0);
  } else {
    GetClosestPointsToMeshQueryScaled cmsQuery;
    cmsQuery.m_decoders[0].initialize(treeA);
    cmsQuery.m_decoders[1].initialize(treeB);
    cmsQuery.m_bitsShift[0] = 32 - treeA.m_bitsPerKey;
    cmsQuery.m_bitsShift[1] = 32 - treeB.m_bitsPerKey;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = queryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_queryShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    targetShapeInfo.getScaledTransform(targetToQuery, cmsQuery.m_targetToQuery);
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    hkcdTreeQueries_binary_2(false, treeA, treeB, MeshPairStack(), cmsQuery, 0, 0);
  }
}
}   // namespace f4m_141580170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141580c90
// hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield   hknpcompressedmeshshape.cpp:994
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141580ca0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
struct hknpCollisionQueryContext {
  void *m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
};
class hknpHeightFieldShape : public hknpShape {};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  void *m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
  const hknpShape *m_shape;
  float m_maxDistance;
  const void *m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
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
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector;
extern const hkVector4f DAT_14382ab70;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_primitives = 0;
    m_packedVertices = 0;
    m_section = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_mesh = &tree;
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
struct GetClosestPointsToHeightFieldQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpHeightFieldShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpQueryFilterData *m_targetShapeFilterData;
  const hknpShapeTagCodec *m_targetShapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  hknpCollisionQueryCollector *m_collector;
  hknpClosestPointsQuery m_flippedQuery;
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  int m_selectResult;
};
struct GetClosestPointsToHeightFieldQueryUnscaled
    : GetClosestPointsToHeightFieldQueryBase {};
struct GetClosestPointsToHeightFieldQueryScaled0
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield;
};
struct GetClosestPointsToHeightFieldQueryScaled1
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_targetToQueryWithScale;
};
struct GetClosestPointsToHeightFieldQueryScaled2
    : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield,
      m_targetToWorldWithScale;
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
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
template <class Query>
static __forceinline void traverse(const hknpCompressedMeshShapeTree &smt,
                                   Query &cmsQuery) {
  hkcdTreeQueriesStacks::Dynamic<
      64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
      stack;
  MeshQueries::unary(smt, stack, cmsQuery);
}

class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToHeightfield(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x141580ca0
void hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpHeightFieldShape *heightfieldQueryShape =
      query.m_shape->m_flags & 8
          ? static_cast<const hknpHeightFieldShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &smt = targetShape->m_data->m_meshTree;
  hkTransformf targetToQuery;
  targetToQuery._setInverse(queryToTarget);
  if (!targetShapeInfo.m_shapeIsScaled) {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryUnscaled cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled0 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      traverse(smt, cmsQuery);
    }
  } else {
    if (!queryShapeInfo.m_shapeIsScaled) {
      GetClosestPointsToHeightFieldQueryScaled1 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      targetShapeInfo.getScaledTransform(targetToQuery,
                                         cmsQuery.m_targetToQueryWithScale);
      traverse(smt, cmsQuery);
    } else {
      GetClosestPointsToHeightFieldQueryScaled2 cmsQuery;
      cmsQuery.m_decoder.initialize(smt);
      cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
      cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
      cmsQuery.m_queryContext = queryContext;
      cmsQuery.m_query = &query;
      cmsQuery.m_queryShape = heightfieldQueryShape;
      cmsQuery.m_queryShapeInfo = &queryShapeInfo;
      cmsQuery.m_targetShape = targetShape;
      cmsQuery.m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
      cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
      cmsQuery.m_targetShapeInfo = &targetShapeInfo;
      cmsQuery.m_queryToTarget = queryToTarget;
      cmsQuery.m_targetToQuery = targetToQuery;
      cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
      cmsQuery.m_collector = collector;
      hkTransformf heightfieldToWorld;
      queryShapeInfo.getScaledTransform(*queryShapeInfo.m_shapeToWorld,
                                        heightfieldToWorld);
      cmsQuery.m_heightfieldToWorld = heightfieldToWorld;
      cmsQuery.m_worldToHeightfield._setInverse(heightfieldToWorld);
      targetShapeInfo.getScaledTransform(*targetShapeInfo.m_shapeToWorld,
                                         cmsQuery.m_targetToWorldWithScale);
      traverse(smt, cmsQuery);
    }
  }
}
}   // namespace f4m_141580ca0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14158b7a0
// hkcdStaticMeshTreeBase::Connectivity::build<hknpCompressedMeshShapeTree>   hkcdstaticmeshtreebuilder.inl:1318
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14158b7b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Q14: private stand-ins for the static mesh tree types the shared headers lack (layouts from the debug-info sizes).
namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_x;
		hkUint8 m_y;
		hkUint8 m_z;
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		hkUint8 m_data;
	};

	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	template <typename CodecType>
	class DynamicStorage
	{
	public:
		hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
	};

	template <typename StorageType>
	class Tree : public StorageType
	{
	public:
		hkAabb m_domain;
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree< hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> >
{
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

		// Q14: stand-in body of the library's primitive type query.
		Type getType() const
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
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	struct ExpandedPrimitiveKey
	{
		// Q14: stand-in body of the library's key decoder.
		ExpandedPrimitiveKey(hkUint32 primitiveKey)
		{
			m_section = primitiveKey >> 8;
			m_primitive = (primitiveKey >> 1) & 0x7f;
			m_triangle = primitiveKey & 1;
		}

		int m_section;
		int m_primitive;
		int m_triangle;
	};

	struct Section : public hkcdStaticTree::Tree< hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> >
	{
		struct SharedVertices
		{
			hkUint32 m_data;
		};

		struct Primitives
		{
			// Q14: stand-in accessors of the packed primitive range (count in the low byte, first index above it).
			int getCount() const { return m_data & 0xff; }
			hkUint64 getFirst() const { return static_cast<hkUint64>(m_data) >> 8; }
			const Primitive* begin(const Primitive* base) const { return base + getFirst(); }
			hkUint32 m_data;
		};

		struct DataRuns
		{
			hkUint32 m_data;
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

	struct Links
	{
		// Q14: stand-in for the link validity test (both top bits set marks an open edge).
		static bool isValid(hkUint32 link) { return (link & 0xc0000000) != 0xc0000000; }

		hkUint32 m_links[3];
	};

	struct Connectivity
	{
		struct SectionHeader
		{
			hkUint32 m_baseLocal;
			int m_baseGlobal;
		};

		void reset();

		template <typename MESH>
		void build(const MESH& mesh);

		hkArray<SectionHeader, hkContainerHeapAllocator> m_headers;
		hkArray<hkUint8, hkContainerHeapAllocator> m_localLinks;
		hkArray<hkUint32, hkContainerHeapAllocator> m_globalLinks;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkUint32 m_keyRangePadding;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <typename KeyType, typename PackedType, int NumBitsX, int NumBitsY>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// Q14: stand-in body of the tree's primitive type lookup.
	Primitive::Type getPrimitiveType(hkUint32 primitiveKey) const
	{
		const ExpandedPrimitiveKey expKey(primitiveKey);
		const Primitive* primitives = 0;
		if (expKey.m_section != -1)
		{
			primitives = m_sections[expKey.m_section].m_primitives.begin(m_primitives.begin());
		}
		return primitives[expKey.m_primitive].getType();
	}

	void computeConnectivity(hkArray<Links, hkContainerHeapAllocator>& links) const;

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRunType, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PC_PDB_2019 0x14158b7b0
template <>
void hkcdStaticMeshTreeBase::Connectivity::build<hknpCompressedMeshShapeTree>(const hknpCompressedMeshShapeTree& mesh)
{
	hkArray<Links, hkContainerHeapAllocator> links;
	mesh.computeConnectivity(links);

	reset();

	m_headers.setSize(mesh.m_sections.getSize());
	for (hkUint32 sectionIndex = 0; sectionIndex < (hkUint32)mesh.m_sections.getSize(); ++sectionIndex)
	{
		const hkUint32 numPrimitives = mesh.m_sections[sectionIndex].m_primitives.getCount();
		SectionHeader& sectionHeader = m_headers[sectionIndex];
		sectionHeader.m_baseLocal = m_localLinks.getSize();
		sectionHeader.m_baseGlobal = m_globalLinks.getSize();

		hkUint8* lnks = m_localLinks.expandBy(numPrimitives * 5);

		for (hkUint32 primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
		{
			const hkUint32 pKey = ((sectionIndex << 7) | primitiveIndex) << 1;
			hkUint8* edge = lnks + primitiveIndex * 5;
			// Q14: the neighbour edge byte is named once and used for its reset and for each update.
			hkUint8& edgeBits = edge[4];
			edge[0] = edge[1] = edge[2] = edge[3] = 0xff;
			edgeBits = 0;

			Primitive::Type type0;
			{
				const ExpandedPrimitiveKey expKeyA(pKey);
				const Primitive* primitivesA = 0;
				if (expKeyA.m_section != -1)
				{
					const Section* __restrict sectionA = &mesh.m_sections[expKeyA.m_section];
					primitivesA = mesh.m_primitives.begin() + sectionA->m_primitives.getFirst();
				}
				type0 = primitivesA[expKeyA.m_primitive].getType();
			}
			switch (type0)
			{
			case Primitive::TRIANGLE:
			case Primitive::QUAD:
				{
				const int lut[2][8] = { { 0, 0, 0, 1, 0, 2, -1, -1 }, { 0, 0, 0, 1, 1, 1, 1, 2 } };
				int type;
				{
					const ExpandedPrimitiveKey expKeyB(pKey);
					const Primitive* primitivesB = 0;
					if (expKeyB.m_section != -1)
					{
						const Section* __restrict sectionB = &mesh.m_sections[expKeyB.m_section];
						primitivesB = mesh.m_primitives.begin() + sectionB->m_primitives.getFirst();
					}
					type = primitivesB[expKeyB.m_primitive].getType() == Primitive::QUAD ? 1 : 0;
				}
				const Links* lnkPtrs[2] = { &links[pKey], type ? &links[pKey | 1] : 0 };

				for (int j = 0; j < 4; ++j)
				{
					if (lut[type][j * 2] == -1)
					{
						break;
					}

					// Q14: the link is read through a reference so the validity tests read it again after the byte stores.
					const hkUint32& link = lnkPtrs[lut[type][j * 2]]->m_links[lut[type][j * 2 + 1]];
					const hkUint32 nKey = link;
					const hkUint32 globalKey = nKey & 0x3fffffff;
					const hkUint32 edgeIndex = nKey >> 30;
					const ExpandedPrimitiveKey edgeExpKey(globalKey);

					if (edgeIndex != 3)
					{
						hkUint8 bits;
						Primitive::Type type3;
						{
							const ExpandedPrimitiveKey expKeyC(nKey & 0x3fffffff);
							const Primitive* primitivesC = 0;
							if (expKeyC.m_section != -1)
							{
								const Section* __restrict sectionC = &mesh.m_sections[expKeyC.m_section];
								primitivesC = mesh.m_primitives.begin() + sectionC->m_primitives.getFirst();
							}
							type3 = primitivesC[expKeyC.m_primitive].getType();
						}
						if (type3 == Primitive::TRIANGLE)
						{
							bits = hkUint8(edgeIndex & 3);
						}
						else
						{
							// Q14: the quad half is built in place in the result byte.
							bits = hkUint8((nKey & 1) << 1);
							if (bits)
							{
								bits |= hkUint8((edgeIndex - 1) & 1);
							}
							else
							{
								bits = hkUint8(edgeIndex & 1);
							}
						}
						edgeBits |= bits << (j * 2);
					}

					if (edgeExpKey.m_section == (int)sectionIndex && Links::isValid(link))
					{
						edge[j] = hkUint8(edgeExpKey.m_primitive);
					}
					else
					{
						const hkUint32 globalIndex = Links::isValid(link) ? (link & 0x3fffffff) : 0xffffffff;
						int index = -1;
						for (int k = sectionHeader.m_baseGlobal; k < m_globalLinks.getSize(); ++k)
						{
							if (m_globalLinks[k] == globalIndex)
							{
								index = k;
								break;
							}
						}
						if (index == -1)
						{
							index = m_globalLinks.getSize();
							m_globalLinks.pushBack(globalIndex);
						}
						edge[j] = hkUint8(index - sectionHeader.m_baseGlobal) | 0x80;
					}
				}
				}
				break;
			default:
				break;
			}
		}

		if (m_globalLinks.getSize() - sectionHeader.m_baseGlobal > 127)
		{
			m_globalLinks.setSize(sectionHeader.m_baseGlobal);
			sectionHeader.m_baseGlobal = (sectionHeader.m_baseGlobal << 1) | 1;
			for (hkUint32 primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				const hkUint32 pKey = ((sectionIndex << 7) | primitiveIndex) << 1;
				hkUint32* globals = m_globalLinks.expandBy(4);
				hkUint8* edge = lnks + primitiveIndex * 5;
				edge[0] = edge[1] = edge[2] = edge[3] = 0;
				edge[4] = 0;
				globals[0] = globals[1] = globals[2] = globals[3] = 0xffffffff;

				const ExpandedPrimitiveKey expKey4(pKey);
				const Primitive* primitives4 = 0;
				if (expKey4.m_section != -1)
				{
					const Section* __restrict section4 = &mesh.m_sections[expKey4.m_section];
					primitives4 = mesh.m_primitives.begin() + section4->m_primitives.getFirst();
				}
				switch (primitives4[expKey4.m_primitive].getType())
				{
				case Primitive::TRIANGLE:
					{
						edge[3] = 0xff;
						hkUint32 nKey = links[pKey].m_links[0];
						if (Links::isValid(nKey)) globals[0] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[1];
						if (Links::isValid(nKey)) globals[1] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[2];
						if (Links::isValid(nKey)) globals[2] = (nKey << 2) | (nKey >> 30);
					}
					break;
				case Primitive::QUAD:
					{
						// Q14: the second triangle's key is named before the first loads.
						const hkUint32 pKey1 = pKey | 1;
						hkUint32 nKey = links[pKey].m_links[0];
						if (Links::isValid(nKey)) globals[0] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey].m_links[1];
						if (Links::isValid(nKey)) globals[1] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey1].m_links[1];
						if (Links::isValid(nKey)) globals[2] = (nKey << 2) | (nKey >> 30);
						nKey = links[pKey1].m_links[2];
						if (Links::isValid(nKey)) globals[3] = (nKey << 2) | (nKey >> 30);
					}
					break;
				default:
					break;
				}
			}
		}
		else
		{
			sectionHeader.m_baseGlobal <<= 1;
		}
	}

	m_headers.optimizeCapacity(0, true);
	m_localLinks.optimizeCapacity(0, true);
	m_globalLinks.optimizeCapacity(0, true);
}
}   // namespace f4m_14158b7b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dcd60
// `anonymous namespace'::CustomGeometryConverter::appendCustomPrimitiveToGeometry   hknpcompressedmeshshape.cpp:1137
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415dcd70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : public hkReferencedObject {
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    virtual ~hkGeometry();
    hkResult appendGeometry(const hkGeometry&, const hkMatrix4f*);
};
class hknpShape {
public:
    enum ConvexRadiusDisplayMode { NONE, PLANAR, ROUNDED };
};
class hknpShapeUtil {
public:
    static hkResult createConvexHullGeometry(const hkVector4f*, int, float,
                                             hknpShape::ConvexRadiusDisplayMode, hkGeometry*, int);
};
class hkGeometryUtils {
public:
    static void createCapsuleGeometry(const hkVector4f&, const hkVector4f&, float, int, int,
                                      const hkTransformf&, hkGeometry&);
    static void createSphere(const hkVector4f&, float, int, hkGeometry*, int);
};

namespace hkcdStaticTree {
struct Codec3Axis4 { hkUint8 m_xyz[3], m_data; };
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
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
};

template<class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRunData { hkUint16 m_data; };
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};
template<class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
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
    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

extern const hkQuadReal DAT_14382ab80;
extern const hkQuadReal DAT_14382ab90;
extern const __m128i DAT_142dbe680;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6d0;
extern const char DAT_142dbe0b0[], DAT_142dbe138[], DAT_142dbe150[];

// Packed vertices are stored in 64-bit words. Narrower vertices run in reverse order within each word.
static __forceinline int swap16(int i) { return (i & 0xfffffffc) - (i & 3) + 3; }
static __forceinline int swap32(int i) { return (i & 0xfffffffe) - (i & 1) + 1; }

static __forceinline int findLeaf(const MeshTree::Section* tree, int data)
{
    for (int i = 0; i < tree->m_nodes.getSize(); ++i) {
        const hkcdStaticTree::Codec3Axis4& node = tree->m_nodes[i];
        if (!(node.m_data & 1) && data == (node.m_data >> 1)) {
            return i;
        }
    }
    return -1;
}

static __forceinline void decode16(hkUint16 packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i xyz = _mm_setr_epi32(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode32(const hkUint32* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float*>(packed)));
    const __m128i maskZ = DAT_142dbe6d0, maskY = DAT_142dbe6c0, maskX = DAT_142dbe6b0;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 22), 0), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 11), 0), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode64(const hkUint64* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(packed)));
    const __m128i maskZ = DAT_142dbe6a0, maskY = DAT_142dbe690, maskX = DAT_142dbe680;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 10), 0x55), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(v, 2), 5), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(const MeshTree::Decoder& decoder, int primitiveIndex)
{
    const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun* run = 0;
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
        const hknpCompressedMeshShapeTreeDataRun* current = runs + first;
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

namespace {
class CustomGeometryConverter {
    hknpShape::ConvexRadiusDisplayMode m_radiusMode;
    float m_convexRadius;
public:
    virtual void appendCustomPrimitiveToGeometry(const MeshTree::Decoder&, int, hkGeometry&) const;
};

// src: PC_PDB_2019 0x1415dcd70
void CustomGeometryConverter::appendCustomPrimitiveToGeometry(const MeshTree::Decoder& decoder,
                                                              int primitiveIndex, hkGeometry& geometry) const
{
    const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
    hkVector4f origin, maximum;
    {
        hkAabb aabb;
        const MeshTree::Primitive& primitive = decoder.m_primitives[primitiveIndex];
        if (primitive.getType() == MeshTree::Primitive::CUSTOM)
            decoder.m_section->getNodeAabb(decoder.m_primitives[primitiveIndex].m_indices[1], aabb);
        else
            decoder.m_section->getNodeAabb(findLeaf(decoder.m_section, primitiveIndex), aabb);

        origin = aabb.m_min;
        maximum = aabb.m_max;
    }

    // The first word holds the vertex count, radius flags, compression method and shape type.
    const hkUint16* header = decoder.m_sharedVerticesIndex + decoder.m_primitives[primitiveIndex].m_indices[0];
    const hkUint16 info = header[0];
    float convexRadius = m_convexRadius;
    if (info & 0xc0)
        convexRadius = reinterpret_cast<const hkHalf*>(header + 2)->getFloat32();
    const int numVertices = hkMath::min2(int(info >> 8), 112);
    const hkUint16 firstPackedVertex = header[1];
    hkVector4f vertices[112];
    switch ((info >> 4) & 3) {
    case 0: {
        const hkUint64* packed = decoder.m_sharedVertices + firstPackedVertex;
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[0]);
            decode64(&packed[i + 1], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, vertices[i]);
        }
    } break;
    case 1: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, DAT_14382ab80);
        const hkUint32* packed =
            reinterpret_cast<const hkUint32*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode32(&packed[swap32(i)], origin, scale, out[0]);
            decode32(&packed[swap32(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode32(&packed[swap32(i)], origin, scale, vertices[i]);
        }
    } break;
    case 2: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, DAT_14382ab90);
        const hkUint16* packed =
            reinterpret_cast<const hkUint16*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode16(packed[swap16(i)], origin, scale, out[0]);
            decode16(packed[swap16(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode16(packed[swap16(i)], origin, scale, vertices[i]);
        }
    } break;
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142dbe138
             << ((decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3)
             << DAT_142dbe150;
        if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499)) {
            __debugbreak();
        }
    } break;
    }

    const int type = decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] & 15;
    switch (type) {
    case 0:
        hkGeometryUtils::createSphere(vertices[0], convexRadius, 12, &geometry, material);
        break;
    case 1: {
        hkGeometry geometryTmp;
        hkGeometryUtils::createCapsuleGeometry(vertices[0], vertices[1], convexRadius, 1, 8,
                                               hkTransformf::getIdentity(), geometryTmp);
        geometry.appendGeometry(geometryTmp, 0);
        break;
    }
    case 2: {
        hkResult result = hknpShapeUtil::createConvexHullGeometry(vertices, numVertices, convexRadius,
                                                                  m_radiusMode, &geometry, material);
        (void)result;
        break;
    }
    }
}
}
}   // namespace f4m_1415dcd70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
