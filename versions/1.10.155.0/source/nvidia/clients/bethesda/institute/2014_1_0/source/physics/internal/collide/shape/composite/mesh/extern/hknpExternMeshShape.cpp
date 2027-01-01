#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <cstdint>
#include <new>

// @f4 0x14165d180
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_14165d190 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_14165d190

// @f4 0x14165d1a0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_14165d1b0 {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_14165d1b0

// @f4 0x14165d1d0
// hkMath::quadFabs   hkssemathfuncs.inl:691
namespace f4m_14165d1e0 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14165d1e0
hkQuad hkMath::quadFabs(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_14165d1e0

// @f4 0x14165d1f0
// hkMath::max2<int,int>   hkssemathfuncs.inl:823
namespace f4m_14165d200 {
int hkMath_max2(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14165d200

// @f4 0x14165d200
// hkVector4UtilInternal::surfaceArea   hkvector4utilinternal.inl:11
namespace f4m_14165d210 {
__m128* hkVector4UtilInternal_surfaceArea(__m128* out, const __m128* points)
{
    __m128 diff = _mm_sub_ps(points[1], points[0]);
    __m128 squared = _mm_mul_ps(_mm_shuffle_ps(diff, diff, 0xc9), diff);

    __m128 y = _mm_shuffle_ps(squared, squared, 0x55);
    __m128 x = _mm_shuffle_ps(squared, squared, 0);
    __m128 z = _mm_shuffle_ps(squared, squared, 0xaa);

    __m128 sum = _mm_add_ps(y, x);
    sum = _mm_add_ps(sum, z);

    *out = sum;
    return out;
}
}   // namespace f4m_14165d210

// @f4 0x14165dd60
// hknpExternMeshShape::swapRebuildBuffers   hknpexternmeshshape.cpp:166
namespace f4m_14165dd70 {
struct Manager_14165dd70
{
    uint8_t unk00[0x68];
    void* child;
};

struct Child_14165dd70
{
    uint8_t unk00[0x58];
    void* state;
};

extern "C" void hkArray_swap(void* first, void* second);
void hkSignal1_fire(void* state, uint8_t mode);

void hknpExternMeshShape_swapRebuildBuffers(Manager_14165dd70* manager)
{
    Child_14165dd70* child = (Child_14165dd70*)manager->child;
    hkArray_swap((uint8_t*)child + 0x48, (uint8_t*)child->state + 0x38);
    Child_14165dd70* again = (Child_14165dd70*)manager->child;
    return hkSignal1_fire((uint8_t*)again->state + 0x48, 3);
}
}   // namespace f4m_14165dd70

// @f4 0x14165dda0
// hknpExternMeshShape::getMutationSignals   hknpexternmeshshape.cpp:174
namespace f4m_14165ddb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpShapeSignals
{
    uint8_t unknown000[0x48];
};

struct hknpShapeSignalsHolder
{
    uint8_t unknown000[0x48];
    hknpShapeSignals unknown048;
};

struct hknpExternMeshShapeData
{
    uint8_t unknown000[0x58];
    hknpShapeSignalsHolder* unknown058;
};

struct hknpExternMeshShape
{
    uint8_t unknown000[0x68];
    hknpExternMeshShapeData* unknown068;
};

hknpShapeSignals* hknpExternMeshShape_getMutationSignals(hknpExternMeshShape* object)
{
    hknpExternMeshShapeData* data = object->unknown068;
    hknpShapeSignalsHolder* holder = data->unknown058;
    if (holder != NULL)
        return &holder->unknown048;
    return NULL;
}
}   // namespace f4m_14165ddb0

// @f4 0x14165ddc0
// hknpExternMeshShape::getShapeKeys   hknpexternmeshshape.cpp:282
namespace f4m_14165ddd0 {
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned, bool);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned) const;
};
struct hknpShapeKeyPath {
  unsigned m_key;
  int m_size;
  unsigned appended(unsigned key, unsigned char bits) const {
    return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) |
           (((key + 1) << (hkUlong(32) - (m_size + bits))) - 1);
  }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  struct GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
  };
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
  virtual int getNumTriangles() const = 0;
};
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3];
  hkUint8 m_hiData;
  hkUint16 m_loData;
  bool isInternal() const { return (m_hiData & 0x80) != 0; }
  unsigned getData() const { return (m_hiData << 16) | m_loData; }
};
struct DefaultTreeStorage6 {
  hkArray<Codec3Axis6> m_nodes;
  hkAabb m_domain;
  int getNextLeafIndex(int node) const {
    for (int i = node + 1; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal())
        return i;
    return -1;
  }
  int findLeaf(unsigned key) const {
    int i = 0;
    for (; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal() && m_nodes[i].getData() == key)
        break;
    return i;
  }
};
} // namespace hkcdStaticTree
struct hkcdSimdTree : hkBaseObject {
  struct Node;
  hkArray<Node> m_nodes;
};
struct hknpExternMeshShapeData : hkReferencedObject {
  hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
  hkcdSimdTree m_simdTree;
  struct hknpExternMeshShapeBuildContext *m_buildContext;
};
class hknpExternMeshShape : public hknpCompositeShape {
  const hknpExternMeshShapeGeometry *m_geometry;
  const hknpExternMeshShapeData *m_boundingVolumeData;

public:
  virtual int getShapeKeys(unsigned *, int, unsigned,
                           const GetShapeKeysConfig &) const;
};

// src: PC_PDB_2019 0x14165ddd0
int hknpExternMeshShape::getShapeKeys(unsigned *shapeKeysOut, int capacity,
                                      unsigned previousKey,
                                      const GetShapeKeysConfig &config) const {
  const hknpExternMeshShapeData *data = m_boundingVolumeData;
  if (data->m_buildContext) {
    const int numTriangles = m_geometry->getNumTriangles();
    if (!numTriangles)
      return 0;
    int numKeys = 0;
    int currentTriangle;
    if (previousKey != ~0u)
      currentTriangle = (previousKey >> (hkUlong(32) - m_numShapeKeyBits)) + 1;
    else
      currentTriangle = 0;
    for (; currentTriangle < numTriangles && numKeys < capacity;
         ++currentTriangle) {
      if (!config.m_mask || config.m_mask->isShapeKeyEnabled(
                                ((unsigned(currentTriangle) + 1)
                                 << (hkUlong(32) - m_numShapeKeyBits)) -
                                1))
        shapeKeysOut[numKeys++] = config.m_parentShapeKeyPath.appended(
            currentTriangle, m_numShapeKeyBits);
    }
    return numKeys;
  }
  int numKeysInBuffer = 0;
  const hkcdStaticTree::DefaultTreeStorage6 &tree = data->m_aabbTree;
  int leafNodeIndex;
  if (previousKey == ~0u)
    leafNodeIndex = tree.getNextLeafIndex(-1);
  else {
    const unsigned previousLeafNodeKey =
        previousKey >> (hkUlong(32) - m_numShapeKeyBits);
    leafNodeIndex = tree.getNextLeafIndex(tree.findLeaf(previousLeafNodeKey));
  }
  while (leafNodeIndex >= 0) {
    const unsigned leafNodeKey = tree.m_nodes[leafNodeIndex].getData();
    if (!config.m_mask ||
        config.m_mask->isShapeKeyEnabled(
            ((leafNodeKey + 1) << (hkUlong(32) - m_numShapeKeyBits)) - 1)) {
      *shapeKeysOut =
          config.m_parentShapeKeyPath.appended(leafNodeKey, m_numShapeKeyBits);
      if (++numKeysInBuffer == capacity)
        return capacity;
      ++shapeKeysOut;
    }
    leafNodeIndex = tree.getNextLeafIndex(leafNodeIndex);
  }
  return numKeysInBuffer;
}
}   // namespace f4m_14165ddd0

// @f4 0x14165e4d0
// hknpExternMeshShape::castRayImpl   hknpexternmeshshape.cpp:397
namespace f4m_14165e4e0 {
struct hknpExternMeshShape;
struct hknpCollisionQueryContext;
struct Object3;
struct Object4;
struct Object5;
struct hknpCollisionQueryCollector;

struct hknpExternMeshShape
{
    uint8_t pad0[0x68];
    Object3* m_boundingVolumeData; // +0x68
};

struct hknpCollisionQueryContext
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    Object5* m48; // +0x48
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x70];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
};

struct hknpCollisionQueryCollector
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};


void hkcdSimdTree_rayCast(void*, void*, void*, uint8_t, int);
void hkcdTreeQueries_rayCastExternal(void*, void*, void*, void*);

void hknpExternMeshShape_castRayImpl(hknpExternMeshShape* apThis, hknpCollisionQueryContext* queryContext, Object4* query, void* targetShapeFilterData, void* targetShapeInfo, hknpCollisionQueryCollector* collector)
{
    StackObj30 tmp;
    tmp.m0 = apThis;
    Object3* value = apThis->m_boundingVolumeData;
    tmp.m20 = targetShapeInfo;
    void* value2 = queryContext->m8;
    tmp.m28 = targetShapeFilterData;
    tmp.m10 = query;
    tmp.m8 = queryContext;
    tmp.m18 = value2;
    tmp.m30 = collector;
    __m128 value3 = _mm_cmple_ps(value->m48->m70, value->m48->m80);
    if (_mm_movemask_ps(value3) != 0)
    {
        hkcdSimdTree_rayCast(&value->m40, &query->m20, &tmp, collector->m8 & 1, 1);
        return;
    }
    hkcdTreeQueries_rayCastExternal(&value->m10, &query->m20, &tmp, collector);
}
}   // namespace f4m_14165e4e0

// @f4 0x14165ec00
// hknpExternMeshShape::getAabb   hknpexternmeshshape.cpp:381
#pragma push_macro("g_vectorfConstants")
namespace f4m_14165ec10 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    // Shape state following the key width.
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape {
    // Composite shape state preceding the geometry reference.
    hkUint8 m_compositeShapeState[0x30];
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];

        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                           hkSimdFloat32::getConstant<HK_QUADREAL_0>());
            aabb.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                           hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        }
    };

    hkArray<Node> m_nodes;
};

namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}

struct hknpExternMeshShapeData : hkReferencedObject {
    hkArray<hkUint32> m_shapeTags;
    hkAabb m_aabb;
    hkcdSimdTree m_simdTree;
    hkcdStaticTree::DefaultTreeStorage6* m_tree;
};

class hknpExternMeshShapeGeometry;
class hknpExternMeshShape : public hknpCompositeShape {
protected:
    void getAabb(hkAabb* __restrict aabb) const;

private:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14165ec10
void hknpExternMeshShape::getAabb(hkAabb* __restrict aabb) const
{
    if (m_data->m_tree)
        m_data->m_simdTree.m_nodes[1].getAabb(*aabb);
    else
        *aabb = m_data->m_aabb;
}
}   // namespace f4m_14165ec10
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ed10
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_14165ed20 {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void notImplementedClosestPoints_f(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace f4m_14165ed20

// @f4 0x14165ed20
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_14165ed30 {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopClosestPoints_f(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
}
}   // namespace f4m_14165ed30

// @f4 0x14165ed30
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_14165ed40 {
// A shape cast that does nothing.
// src: PC_PDB_2019 0x14165ed40
extern "C" void notImplementedShapeCast_f()
{
}
}   // namespace f4m_14165ed40

// @f4 0x14165ed40
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_14165ed50 {
// A shape cast that does nothing.
// src: PC_PDB_2019 0x14165ed50
extern "C" void nopShapeCast_f()
{
}
}   // namespace f4m_14165ed50

// @f4 0x14165ed50
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_14165ed60 {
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

namespace anon_14165ed60 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x14165ed60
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
} // namespace anon_14165ed60
}   // namespace f4m_14165ed60

// @f4 0x14165f7b0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_14165f7c0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_14165f7c0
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
struct ChildCollection_14165f7c0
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
struct Shape_14165f7c0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_14165f7c0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_14165f7c0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_14165f7c0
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
struct Context_14165f7c0
{
    Context_14165f7c0(const Context_14165f7c0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_14165f7c0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_14165f7c0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_14165f7c0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_14165f7c0* shape,
                         unsigned int key, ChildShape_14165f7c0* child, void** queryData);
};

struct Walker_14165f7c0
{
    void* dispatcher;                       // 0x00
    ChildListener_14165f7c0* listener;      // 0x08
    ChildShape_14165f7c0* childShape;       // 0x10
};

struct ChildData_14165f7c0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_14165f7c0
{
    ChildData_14165f7c0 lower;
    ChildData_14165f7c0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_14165f7c0* child, ChildData_14165f7c0* data, ChildData_14165f7c0* out0,
                   ChildData_14165f7c0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_14165f7c0* walker, Query_14165f7c0* query, Context_14165f7c0* context,
                   const Filter_14165f7c0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_14165f7c0* walker, const Query_14165f7c0* query, const Context_14165f7c0* context,
                   const Filter_14165f7c0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_14165f7c0* shape = (Shape_14165f7c0*)query->shape;
    ChildCollection_14165f7c0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_14165f7c0 data;
        children->GetChild(i, &data);
        ChildShape_14165f7c0* child = walker->childShape;
        ChildBounds_14165f7c0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_14165f7c0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_14165f7c0 childQuery = *query;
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
}   // namespace f4m_14165f7c0

// @f4 0x14165f9f0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_14165fa00 {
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
}   // namespace f4m_14165fa00

// @f4 0x14165fd30
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_14165fd40 {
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
}   // namespace f4m_14165fd40

// @f4 0x141661640
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbCastExternal<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>   hkcdtreequeries.inl:409
namespace f4m_141661650 {
struct hkMemoryAllocator_141661650 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary(const void* tree, void* stack, void* wrapper);
}

struct Elem_141661650 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141661650 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141661650 {
    Elem_141661650* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141661650* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141661650(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141661650* lifo = static_cast<hkLifoAllocator_141661650*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141661650))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141661650* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141661650*>(cur);
        } else {
            mem = static_cast<Elem_141661650*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141661650() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141661650* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141661650))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141661650* lifo = static_cast<hkLifoAllocator_141661650*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141661650*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141661650)));
        }
    }
};

struct Ray_141661650 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141661650 {
    void* collector;
    uint64_t pad08;
    Ray_141661650 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141661650
void hkcdTreeQueries_aabbCast_141661650(const void* tree, const Ray_141661650& ray, const __m128& halfExtents, void* collector) {
    Wrapper_141661650 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_141661650 stack(0x40);
    hkcdTreeQueries_unary(tree, &stack, &w);
}
}   // namespace f4m_141661650

// @f4 0x1416617a0
// hkcdSimdTree::aabbOverlaps<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkcdsimdtree.inl:1185
namespace f4m_1416617b0 {
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline();

void hkcdSimdTree_aabbOverlaps(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline();
    return;
}
}   // namespace f4m_1416617b0

// @f4 0x1416617b0
// hkcdSimdTree::aabbOverlaps<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkcdsimdtree.inl:1177
namespace f4m_1416617c0 {
struct VectorPair_1416617c0
{
    __m128 first;                 
    __m128 second;                
};

struct BroadcastAxes_1416617c0
{
    __m128 x0;                    
    __m128 x1;                    
    __m128 y0;                    
    __m128 y1;                    
    __m128 z0;                    
    __m128 z1;                    
};

void hkcdSimdTree_aabbOverlaps(void* arg1, BroadcastAxes_1416617c0* axes, void* arg3, void* arg4);

void hkcdSimdTree_aabbOverlaps_2(void* arg1, VectorPair_1416617c0* vectors, void* arg3, void* arg4)
{
    BroadcastAxes_1416617c0 axes;
    __m128 first = vectors->first;
    __m128 second = vectors->second;

    axes.x0 = _mm_shuffle_ps(first, first, 0);
    axes.y0 = _mm_shuffle_ps(first, first, 0x55);
    axes.z0 = _mm_shuffle_ps(first, first, 0xaa);

    axes.x1 = _mm_shuffle_ps(second, second, 0);
    axes.y1 = _mm_shuffle_ps(second, second, 0x55);
    axes.z1 = _mm_shuffle_ps(second, second, 0xaa);

    hkcdSimdTree_aabbOverlaps(arg1, &axes, arg3, arg4);
}
}   // namespace f4m_1416617c0

// @f4 0x141661810
// hkcdSimdTree::aabbOverlaps<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >   hkcdsimdtree.inl:1185
namespace f4m_141661820 {
void hkcdSimdTreeUtils_aabbOverlaps_Trampoline_2();

void hkcdSimdTree_aabbOverlaps_3(void)
{
    hkcdSimdTreeUtils_aabbOverlaps_Trampoline_2();
    return;
}
}   // namespace f4m_141661820

// @f4 0x141661820
// hkcdSimdTree::aabbOverlaps<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >   hkcdsimdtree.inl:1177
namespace f4m_141661830 {
struct VectorPair_141661830
{
    __m128 first;                 
    __m128 second;                
};

struct BroadcastAxes_141661830
{
    __m128 x0;                    
    __m128 x1;                    
    __m128 y0;                    
    __m128 y1;                    
    __m128 z0;                    
    __m128 z1;                    
};

void hkcdSimdTree_aabbOverlaps_3(void* arg1, BroadcastAxes_141661830* axes, void* arg3, void* arg4);

void hkcdSimdTree_aabbOverlaps_4(void* arg1, VectorPair_141661830* vectors, void* arg3, void* arg4)
{
    BroadcastAxes_141661830 axes;
    __m128 first = vectors->first;
    __m128 second = vectors->second;

    axes.x0 = _mm_shuffle_ps(first, first, 0);
    axes.y0 = _mm_shuffle_ps(first, first, 0x55);
    axes.z0 = _mm_shuffle_ps(first, first, 0xaa);

    axes.x1 = _mm_shuffle_ps(second, second, 0);
    axes.y1 = _mm_shuffle_ps(second, second, 0x55);
    axes.z1 = _mm_shuffle_ps(second, second, 0xaa);

    hkcdSimdTree_aabbOverlaps_3(arg1, &axes, arg3, arg4);
}
}   // namespace f4m_141661830

// @f4 0x1416665b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNearMiss<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator>   hkcdtreequeries.inl:250
namespace f4m_1416665c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1416665c0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1416665c0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1416665c0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1416665c0 { uint8_t data[48]; };

struct DynamicStack_1416665c0 {
    Slot_1416665c0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1416665c0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1416665c0(int32_t cap);
    __forceinline ~DynamicStack_1416665c0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1416665c0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1416665c0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1416665c0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1416665c0(hkLifoAllocator_1416665c0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1416665c0(hkLifoAllocator_1416665c0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1416665c0::DynamicStack_1416665c0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1416665c0* alloc = (hkLifoAllocator_1416665c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1416665c0) + 0x7f) & ~0x7f;
    Slot_1416665c0* p = (Slot_1416665c0*)FastBlockAlloc_1416665c0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1416665c0::~DynamicStack_1416665c0() {
    Slot_1416665c0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1416665c0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1416665c0* alloc = (hkLifoAllocator_1416665c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1416665c0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1416665c0));
    }
}

struct hkAabb_1416665c0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1416665c0 {
    void* query;
    uint64_t unk08;
    hkAabb_1416665c0 aabb;
    hkAabb_1416665c0 nearMiss;
};

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_1416665c0& stack, AabbNearMissWrap_1416665c0& wrap);

// src: PC_PDB_2019 0x1416665c0
void aabbOverlapsNearMiss_1416665c0(const void* tree, const hkAabb_1416665c0& aabb, void* query, hkAabb_1416665c0& nearMissOut) {
    AabbNearMissWrap_1416665c0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1416665c0 stack(64);
        hkcdTreeQueries_unary_2(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1416665c0

// @f4 0x141666730
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNearMiss<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >   hkcdtreequeries.inl:250
namespace f4m_141666740 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141666740 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141666740 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141666740*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141666740 { uint8_t data[48]; };

struct DynamicStack_141666740 {
    Slot_141666740* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141666740* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141666740(int32_t cap);
    __forceinline ~DynamicStack_141666740();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141666740 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141666740* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141666740* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141666740(hkLifoAllocator_141666740* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141666740(hkLifoAllocator_141666740* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141666740::DynamicStack_141666740(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141666740* alloc = (hkLifoAllocator_141666740*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141666740) + 0x7f) & ~0x7f;
    Slot_141666740* p = (Slot_141666740*)FastBlockAlloc_141666740(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141666740::~DynamicStack_141666740() {
    Slot_141666740* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141666740) + 0x7f) & ~0x7f;
    hkLifoAllocator_141666740* alloc = (hkLifoAllocator_141666740*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141666740(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141666740));
    }
}

struct hkAabb_141666740 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_141666740 {
    void* query;
    uint64_t unk08;
    hkAabb_141666740 aabb;
    hkAabb_141666740 nearMiss;
};

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_141666740& stack, AabbNearMissWrap_141666740& wrap);

// src: PC_PDB_2019 0x141666740
void aabbOverlapsNearMiss_141666740(const void* tree, const hkAabb_141666740& aabb, void* query, hkAabb_141666740& nearMissOut) {
    AabbNearMissWrap_141666740 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_141666740 stack(64);
        hkcdTreeQueries_unary_3(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_141666740

// @f4 0x1416668b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocat   hkcdtreequeries.inl:240
namespace f4m_1416668c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1416668c0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1416668c0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1416668c0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1416668c0 { uint8_t data[48]; };

struct DynamicStack_1416668c0 {
    Slot_1416668c0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1416668c0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1416668c0(int32_t cap);
    __forceinline ~DynamicStack_1416668c0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1416668c0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1416668c0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1416668c0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1416668c0(hkLifoAllocator_1416668c0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1416668c0(hkLifoAllocator_1416668c0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1416668c0::DynamicStack_1416668c0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1416668c0* alloc = (hkLifoAllocator_1416668c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1416668c0) + 0x7f) & ~0x7f;
    Slot_1416668c0* p = (Slot_1416668c0*)FastBlockAlloc_1416668c0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1416668c0::~DynamicStack_1416668c0() {
    Slot_1416668c0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1416668c0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1416668c0* alloc = (hkLifoAllocator_1416668c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1416668c0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1416668c0));
    }
}

struct hkAabb_1416668c0 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_1416668c0 {
    void* query;
    uint64_t unk08;
    hkAabb_1416668c0 aabb;
};

extern "C" void hkcdTreeQueries_unary_4(const void* tree, DynamicStack_1416668c0& stack, AabbWrap_1416668c0& wrap);

// src: PC_PDB_2019 0x1416668c0
void aabbOverlaps_1416668c0(const void* tree, const hkAabb_1416668c0& aabb, void* query) {
    AabbWrap_1416668c0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_1416668c0 stack(64);
    hkcdTreeQueries_unary_4(tree, stack, wrap);
}
}   // namespace f4m_1416668c0

// @f4 0x1416669f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >   hkcdtreequeries.inl:240
namespace f4m_141666a00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141666a00 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141666a00 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141666a00*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141666a00 { uint8_t data[48]; };

struct DynamicStack_141666a00 {
    Slot_141666a00* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141666a00* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141666a00(int32_t cap);
    __forceinline ~DynamicStack_141666a00();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141666a00 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141666a00* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141666a00* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141666a00(hkLifoAllocator_141666a00* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141666a00(hkLifoAllocator_141666a00* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141666a00::DynamicStack_141666a00(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141666a00* alloc = (hkLifoAllocator_141666a00*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141666a00) + 0x7f) & ~0x7f;
    Slot_141666a00* p = (Slot_141666a00*)FastBlockAlloc_141666a00(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141666a00::~DynamicStack_141666a00() {
    Slot_141666a00* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141666a00) + 0x7f) & ~0x7f;
    hkLifoAllocator_141666a00* alloc = (hkLifoAllocator_141666a00*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141666a00(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141666a00));
    }
}

struct hkAabb_141666a00 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141666a00 {
    void* query;
    uint64_t unk08;
    hkAabb_141666a00 aabb;
};

extern "C" void hkcdTreeQueries_unary_5(const void* tree, DynamicStack_141666a00& stack, AabbWrap_141666a00& wrap);

// src: PC_PDB_2019 0x141666a00
void aabbOverlaps_141666a00(const void* tree, const hkAabb_141666a00& aabb, void* query) {
    AabbWrap_141666a00 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141666a00 stack(64);
    hkcdTreeQueries_unary_5(tree, stack, wrap);
}
}   // namespace f4m_141666a00

// @f4 0x14166cfd0
// hkcdSimdTreeUtils::aabbOverlaps_Internal<hkcdSimdTreeUtils::CompactAndCount_SSE42,1,0,0,hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >   hkcdsimdtree.inl:718
namespace f4m_14166cfe0 {
extern "C" {
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[32];
}







static __forceinline void decodeNodeData(const hkUint32* data, const hkIntVector& zero, hkIntVector& sh, hkVector4fComparison& isInt) {
    hkIntVector raw;
    raw.load<4>(data);
    sh.setShiftRight32<1>(raw);
    hkIntVector flag;
    flag.setShiftLeft32<31>(raw);
    isInt = flag.compareEqualS32(zero);
}
static __forceinline void splitOverlap(hkVector4fComparison ov, const hkVector4fComparison& isInt, hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf) {
    ovInt.setAnd(ov, isInt);
    ovLeaf.setAndNot(ov, isInt);
}
static __forceinline void storeIntVec(unsigned int* dst, hkIntVector v) {
    v.storeNotAligned<4>(dst);
}

struct hkcdSimdTree {
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };
    struct TransposedAabb {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;

        __forceinline hkVector4fComparison overlaps(const hkcdSimdTree::Node& n) const {
            hkVector4fComparison oy, ox, oz;
            oy.setAnd(m_ly.lessEqual(n.m_hy), m_hy.greaterEqual(n.m_ly));
            ox.setAnd(m_lx.lessEqual(n.m_hx), n.m_lx.lessEqual(m_hx));
            oz.setAnd(m_lz.lessEqual(n.m_hz), n.m_lz.lessEqual(m_hz));
            oy.setAnd(oy, ox);
            oy.setAnd(oy, oz);
            return oy;
        }
    };
    void* m_alloc;
    const Node* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpBody {
    unsigned char m_fields[0x60];
    hknpBodyId m_id;
};

struct hknpMaterialGeom {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual unsigned short getMaterialId(unsigned int leafIdx);
};

struct hknpExternMeshShape {
    unsigned char m_header[0x12];
    unsigned char m_numShapeKeyBits;
    unsigned char m_fields[0x4d];
    hknpMaterialGeom* m_geometry;
};

struct hknpFilterInfo {
    void* m_unused;
    void* m_filter;
};

struct hknpCollisionFilterData {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpMaterialFilter {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void filter(unsigned short matId, int queryType, const hknpBody* body, const void* rootShape, const void* leafShape, unsigned int shapeKey, void* unused, hknpCollisionFilterData* outData);
};

struct hknpFilterInput {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_shapeKey;
    unsigned int m_pad1;
    void* m_extra;
    __forceinline hknpFilterInput() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionFilterObj {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual bool isCollisionEnabled(int queryType, bool flag, const hknpFilterInput* a, const hknpFilterInput* b);
};

struct hknpCollisionFilterContext {
    hknpCollisionFilterObj* m_filter;
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpQueryTarget {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_key;
    int m_usedBits;
};

struct hknpCollisionResult {
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_pad0;
    hknpBodyId m_queryBodyId;
    unsigned short m_queryMatId;
    unsigned short m_pad1;
    unsigned int m_queryShapeKey;
    unsigned int m_queryFilterInfo;
    unsigned long long m_queryUserData;
    hknpBodyId m_hitBodyId;
    unsigned short m_hitMatId;
    unsigned short m_pad2;
    unsigned int m_hitShapeKey;
    unsigned int m_hitFilterInfo;
    unsigned long long m_hitUserData;
    unsigned long long m_queryType;

    __forceinline hknpCollisionResult() {
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
    }
};

class hknpCollisionQueryCollector {
public:
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void addHit(const hknpCollisionResult& result);
};

namespace hknpExternMeshShapeInternals {
    template <typename COLLECTOR>
    struct AabbOverlaps {
        const hknpExternMeshShape* m_shape;
        const hknpFilterInfo* m_filterInfo;
        const hknpCollisionFilterContext* m_collisionFilter;
        const hknpQueryTarget* m_queryTarget;
        const hknpQueryTarget* m_hitTarget;
        hknpMaterialFilter* m_materialFilter;
        const hknpCollisionFilterData* m_defaultFilterData;
        COLLECTOR* m_collector;

        static __forceinline hknpBodyId getBodyId(const hknpBody* body) {
            return body ? body->m_id : hknpBodyId(0x7fffffffu);
        }

        static __forceinline unsigned int composeShapeKeySizeof(unsigned int baseKey, int usedBits, unsigned int leafIdx, unsigned char numBits) {
            unsigned int totalBits = (unsigned int)numBits + (unsigned int)usedBits;
            return (((leafIdx + 1u) << ((sizeof(unsigned int) * 8) - (totalBits & 0xffu))) - 1u) | (baseKey & hknpShapeKeyPath_usedBitsMaskTable[usedBits]);
        }

        __forceinline void emitFilteredHit(
            const hknpQueryTarget* hitTgt,
            const hknpCollisionFilterContext* cf2,
            COLLECTOR* col,
            const hknpCollisionFilterData& fdata,
            unsigned int shapeKey)
        {
            hknpCollisionResult res;
            const hknpBody* hitBody = hitTgt->m_body;
            res.m_fraction = 3.40282e38f;
            const hknpBody* queryBody = m_queryTarget->m_body;
            res.m_queryShapeKey = 0xffffffffu;
            res.m_queryType = 5;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_queryMatId = cf2->m_materialId;
            res.m_queryFilterInfo = cf2->m_collisionFilterInfo;
            res.m_queryUserData = cf2->m_userData;
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitMatId = fdata.m_materialId;
            res.m_hitFilterInfo = fdata.m_collisionFilterInfo;
            res.m_hitUserData = fdata.m_userData;
            res.m_hitShapeKey = shapeKey;
            col->addHit(res);
        }

        static __forceinline void emitUnfilteredBody(
            COLLECTOR* col,
            const hknpBody* hitBody,
            const hknpQueryTarget* qTgt,
            unsigned int shapeKey)
        {
            hknpCollisionResult res;
            const hknpBody* queryBody = qTgt->m_body;
            res.m_fraction = 3.40282e38f;
            res.m_queryShapeKey = 0xffffffffu;
            res.m_queryMatId = 0xffff;
            res.m_queryFilterInfo = 0;
            res.m_queryUserData = 0;
            res.m_hitMatId = 0xffff;
            res.m_hitFilterInfo = 0;
            res.m_hitUserData = 0;
            res.m_queryType = 5;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitShapeKey = shapeKey;
            col->addHit(res);
        }

        __forceinline void processLeaf(unsigned int leafIdx) {            unsigned int shapeKey = composeShapeKeySizeof(m_hitTarget->m_key, m_hitTarget->m_usedBits, leafIdx, m_shape->m_numShapeKeyBits);

            if (m_filterInfo->m_filter != 0) {
                hknpCollisionFilterData fdata = *m_defaultFilterData;
                unsigned short matId = m_shape->m_geometry->getMaterialId(leafIdx);
                m_materialFilter->filter(matId, 5, m_hitTarget->m_body, m_hitTarget->m_rootShape, m_shape, shapeKey, 0, &fdata);

                if (m_collisionFilter->m_filter != 0) {
                    hknpFilterInput inA;
                    const hknpCollisionFilterContext* cf = m_collisionFilter;
                    inA.m_materialId = cf->m_materialId;
                    inA.m_collisionFilterInfo = cf->m_collisionFilterInfo;
                    inA.m_userData = cf->m_userData;
                    inA.m_body = m_queryTarget->m_body;
                    inA.m_rootShape = m_queryTarget->m_rootShape;
                    inA.m_leafShape = m_queryTarget->m_leafShape;
                    inA.m_shapeKey = m_queryTarget->m_key;
                    inA.m_extra = 0;

                    hknpFilterInput inB;
                    inB.m_materialId = fdata.m_materialId;
                    inB.m_collisionFilterInfo = fdata.m_collisionFilterInfo;
                    inB.m_userData = fdata.m_userData;
                    inB.m_body = m_hitTarget->m_body;
                    inB.m_rootShape = m_hitTarget->m_rootShape;
                    inB.m_leafShape = m_shape;
                    inB.m_shapeKey = shapeKey;
                    inB.m_extra = 0;

                    if (!m_collisionFilter->m_filter->isCollisionEnabled(5, true, &inA, &inB)) {
                        return;
                    }
                }

                emitFilteredHit(m_hitTarget, m_collisionFilter, m_collector, fdata, shapeKey);
            } else {
                emitUnfilteredBody(m_collector, m_hitTarget->m_body, m_queryTarget, shapeKey);
            }
        }
    };
}

namespace hkcdSimdTreeUtils {
    struct CompactAndCount_SSE42 {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            int m = mask.getMask();
            int cnt = (int)_mm_popcnt_u32((unsigned int)m);
            valsOut.m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
            return cnt;
        }
    };

    template <typename QUERY>
    static __forceinline void emitLeaves(QUERY& query, const hkIntVector& leafIds, int nLeaf) {
        switch (nLeaf) {
            case 4: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xff)));
            case 3: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xaa)));
            case 2: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0x55)));
            case 1: query.processLeaf((unsigned int)_mm_cvtsi128_si32(leafIds.m_quad));
            default: break;
        }
    }

    template <typename COMPACT, int UNROLL2, int B1, int B2, typename QUERY>
    void aabbOverlaps_Internal(
        const hkcdSimdTree::TransposedAabb& aabb,
        const hkcdSimdTree::Node* nodes,
        QUERY& query,
        const unsigned int* stack,
        unsigned int* __restrict top);

    // src: PC_PDB_2019 0x14166cfe0
    template <>
    void aabbOverlaps_Internal<CompactAndCount_SSE42, 1, 0, 0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
        const hkcdSimdTree::TransposedAabb& aabb,
        const hkcdSimdTree::Node* nodes,
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
        const unsigned int* stack,
        unsigned int* __restrict top)
    {
        long long count = top - stack;
        if (count != 0) {
            do {
                hkIntVector zero;
                zero.setZero();
                if ((unsigned long long)count >= 2) {
                    const hkcdSimdTree::Node& n0 = nodes[top[-2]];
                    const hkcdSimdTree::Node& n1 = nodes[top[-1]];

                    hkIntVector sh0;
                    hkVector4fComparison isInt0;
                    decodeNodeData(n0.m_data, zero, sh0, isInt0);
                    hkVector4fComparison ov0 = aabb.overlaps(n0);
                    hkVector4fComparison ovInt0, ovLeaf0;
                    splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                    hkIntVector intIds0;
                    int nInt0 = CompactAndCount_SSE42::compact(ovInt0, sh0, intIds0);
                    storeIntVec(top - 2, intIds0);
                    top = (top + nInt0) - 2;
                    hkIntVector leafIds0;
                    int nLeaf0 = CompactAndCount_SSE42::compact(ovLeaf0, sh0, leafIds0);
                    emitLeaves(query, leafIds0, nLeaf0);

                    hkIntVector sh1;
                    hkVector4fComparison isInt1;
                    decodeNodeData(n1.m_data, zero, sh1, isInt1);
                    hkVector4fComparison ov1 = aabb.overlaps(n1);
                    hkVector4fComparison ovInt1, ovLeaf1;
                    splitOverlap(ov1, isInt1, ovInt1, ovLeaf1);
                    hkIntVector intIds1;
                    int nInt1 = CompactAndCount_SSE42::compact(ovInt1, sh1, intIds1);
                    storeIntVec(top, intIds1);
                    top += nInt1;
                    hkIntVector leafIds1;
                    int nLeaf1 = CompactAndCount_SSE42::compact(ovLeaf1, sh1, leafIds1);
                    emitLeaves(query, leafIds1, nLeaf1);
                } else {
                    const hkcdSimdTree::Node& n0 = nodes[*--top];
                    hkIntVector sh0;
                    hkVector4fComparison isInt0;
                    decodeNodeData(n0.m_data, zero, sh0, isInt0);
                    hkVector4fComparison ov0 = aabb.overlaps(n0);
                    hkVector4fComparison ovInt0, ovLeaf0;
                    splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                    hkIntVector intIds0;
                    int nInt0 = CompactAndCount_SSE42::compact(ovInt0, sh0, intIds0);
                    storeIntVec(top, intIds0);
                    top += nInt0;
                    hkIntVector leafIds0;
                    int nLeaf0 = CompactAndCount_SSE42::compact(ovLeaf0, sh0, leafIds0);
                    emitLeaves(query, leafIds0, nLeaf0);
                }
                count = top - stack;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_14166cfe0

// @f4 0x14167a680
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscal   hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167a690 {
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_IfProcessChildren_call(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_14167a690
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167a7d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps   hkcdtreequeriesinternals.inl:123
namespace f4m_14167a7e0 {
struct NodeCtx_14167a7e0 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167a7e0 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_14167a7e0& ctx);
};

// src: PC_PDB_2019 0x14167a7e0
int Query_14167a7e0::Call(const NodeCtx_14167a7e0& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167a7e0

// @f4 0x14167a8c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps   hkcdtreequeriesinternals.inl:123
namespace f4m_14167a8d0 {
struct NodeCtx_14167a8d0 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167a8d0 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_14167a8d0& ctx);
};

// src: PC_PDB_2019 0x14167a8d0
int Query_14167a8d0::Call(const NodeCtx_14167a8d0& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167a8d0

// @f4 0x14167aa70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>,hkcdSta   hkcdtreequeriesinternals.inl:123
namespace f4m_14167aa80 {
// src: PC_PDB_2019 0x14167aa80
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal ex[2];
    ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
    ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(ex[0]);
    const bool hit1 = entry1.isLessEqual(ex[1]);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hkcdStaticTree::DefaultTreeStorage6>::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_14167aa80

// @f4 0x14167ab80
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hknpExternMeshShapeInternals::ShapeCastQueryScaled,hkcdStaticTree::DefaultTreeStorage6>::call<hkcdStaticTree::Tree<hkcdStaticTre   hkcdtreequeriesinternals.inl:123
namespace f4m_14167ab90 {
// Port of the matched Compressed-mesh sibling 0x1415957b0 (itself built on an earlier contributor draft and a prior
// breakthrough: one exit fraction variable reused for both children, second early-out read into a local). Extern mesh
// query layout: collector at +0x88, ray at +0xa0.
// src: PC_PDB_2019 0x14167ab90
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<hknpExternMeshShapeInternals::ShapeCastQueryScaled, DefaultTreeStorage6>::call:
// Member::call and processChildren forced inline.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    class DefaultTreeStorage6 : public DynamicStorage6
    {
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x88) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x88];
        hknpCollisionQueryCollector* m_collector;
        hkUint8 m_pad90[0x10];
    };

    // Private stand-in: the scaled shape cast query (not full size); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb local[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, local[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, local[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(local[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(local[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(local[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(local[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int mask = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            mask |= (int)hit0;
            if (mask == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return mask;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult hkcdDynamicQueries64::IfProcessChildren<hknpExternMeshShapeInternals::ShapeCastQueryScaled, hkcdStaticTree::DefaultTreeStorage6>::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_14167ab90

// @f4 0x14167aea0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps   hkcdtreequeriesinternals.inl:132
namespace f4m_14167aeb0 {
struct NodeCtx_14167aeb0 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167aeb0 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_14167aeb0& ctx);
};

// src: PC_PDB_2019 0x14167aeb0
int Query_14167aeb0::Call(NodeCtx_14167aeb0& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167aeb0

// @f4 0x14167af80
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps   hkcdtreequeriesinternals.inl:132
namespace f4m_14167af90 {
struct NodeCtx_14167af90 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167af90 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_14167af90& ctx);
};

// src: PC_PDB_2019 0x14167af90
int Query_14167af90::Call(NodeCtx_14167af90& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167af90

// @f4 0x14167b1d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscal   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167b1e0 {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int IfProcessChildren_Member_call(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_14167b1e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167b320
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>,hkcdSta   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167b330 {
// src: PC_PDB_2019 0x14167b330
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hkcdStaticTree::DefaultTreeStorage6>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace f4m_14167b330
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167c170
// hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>   hkarrayutil.inl:66
namespace f4m_14167c180 {
class Allocator_14167c180b_14167c180 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Inner_14167c180b_14167c180 {
    uint32_t* data;    
    uint32_t size;     
    uint32_t capacity;  
};

struct Item_14167c180b_14167c180 {
    Inner_14167c180b_14167c180 inner;  
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_destruct(Item_14167c180b_14167c180* items, uint32_t count)
{
    Allocator_14167c180b_14167c180* allocator = reinterpret_cast<Allocator_14167c180b_14167c180*>(hkContainerHeapAllocator_s_alloc);
    int index = (int)count - 1;
    while (index >= 0) {
        Inner_14167c180b_14167c180& item = items[index].inner;
        uint32_t capacity = item.capacity;
        item.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(item.data, (capacity & 0x3fffffff) * 4);
        item.data = 0;
        item.capacity = 0x80000000;
        --index;
    }
}
}   // namespace f4m_14167c180

// @f4 0x14167c1f0
// hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>   hkarrayutil.inl:66
namespace f4m_14167c200 {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator_14005d530 {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator_14005d530 {
    struct Allocator : public hkMemoryAllocator_14005d530 {
    };
    static hkMemoryAllocator_14005d530& getAllocator_14005d530();
};

extern hkContainerHeapAllocator_14005d530::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator_14005d530& hkContainerHeapAllocator_14005d530::getAllocator_14005d530()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkArrayUint32_14005d530 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32_14005d530()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_14005d530::getAllocator_14005d530().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel_14005d530 {
    hkArrayUint32_14005d530 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void hkArrayUtil_destruct_2(MinMaxLevel_14005d530* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel_14005d530();
}
}   // namespace f4m_14167c200

// @f4 0x14167c5b0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_14167c5c0 {
// src: PC_PDB_2019 0x14167c5c0

class hkVector4f_14167c5c0 {
public:
    __m128 m_quad;
    hkVector4f_14167c5c0() {}
    hkVector4f_14167c5c0(const hkVector4f_14167c5c0& o) : m_quad(o.m_quad) {}
    hkVector4f_14167c5c0& operator=(const hkVector4f_14167c5c0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_14167c5c0 {
public:
    __m128 m_real;
    hkSimdFloat32_14167c5c0() {}
    hkSimdFloat32_14167c5c0(const hkSimdFloat32_14167c5c0& o) : m_real(o.m_real) {}
    hkSimdFloat32_14167c5c0& operator=(const hkSimdFloat32_14167c5c0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_14167c5c0 {
public:
    hkVector4f_14167c5c0 m_col0;
    hkVector4f_14167c5c0 m_col1;
    hkVector4f_14167c5c0 m_col2;
};

class hkTransformf_14167c5c0 {
public:
    hkMatrix3f_14167c5c0 m_rotation;
    hkVector4f_14167c5c0 m_translation;

    void setInverse(const hkTransformf_14167c5c0& t) {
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

struct hknpQueryFilterData_14167c5c0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_14167c5c0 {
    void* m_filter;
    hknpQueryFilterData_14167c5c0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_14167c5c0;
class hknpBody_14167c5c0;
class hknpTriangleShape_14167c5c0;

struct hknpClosestPointsQuery_14167c5c0 : public hknpCollisionQuery_14167c5c0 {
    const hknpShape_14167c5c0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_14167c5c0* m_body;
};

struct hknpShapeQueryInfo_14167c5c0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_14167c5c0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_14167c5c0* m_queryTriangle;
    hknpTriangleShape_14167c5c0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_14167c5c0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_14167c5c0 m_earlyOutThreshold;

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
    hknpCollisionQueryContext_14167c5c0* queryContext,
    const hknpClosestPointsQuery_14167c5c0& query,
    const hknpShapeQueryInfo_14167c5c0& queryShapeInfo,
    const hknpShape_14167c5c0* targetShape,
    const hknpQueryFilterData_14167c5c0& targetShapeFilterData,
    const hknpShapeQueryInfo_14167c5c0& targetShapeInfo,
    const hkTransformf_14167c5c0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_14167c5c0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped(
    hknpCollisionQueryContext_14167c5c0* queryContext,
    const hknpClosestPointsQuery_14167c5c0& query,
    const hknpShapeQueryInfo_14167c5c0& queryShapeInfo,
    const hknpShape_14167c5c0* targetShape,
    const hknpQueryFilterData_14167c5c0& targetShapeFilterData,
    const hknpShapeQueryInfo_14167c5c0& targetShapeInfo,
    const hkTransformf_14167c5c0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_14167c5c0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_14167c5c0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_14167c5c0* tmp = queryContext->m_queryTriangle;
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

    hkSwap_14167c5c0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_14167c5c0

// @f4 0x14167c7a0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::insert<int>   hkcddynamictree.inl:19
namespace f4m_14167c7b0 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  protected:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14167c7b0
unsigned Tree<DynamicStorage32>::insert<int>(const hkAabb &aabb, int data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14167c7b0

// @f4 0x14167cac0
// hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUint>   hkcddynamictreemetrics.h:107
namespace f4m_14167cad0 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdReal, SSE)
class hkSimdReal
{
public:
    __forceinline hkSimdReal operator*(const hkSimdReal& r) const { hkSimdReal s; s.m_real = _mm_mul_ps(m_real, r.m_real); return s; }
    __forceinline hkBool32 operator>(const hkSimdReal& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f, SSE)
class hkVector4
{
public:
    __forceinline void setAdd(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void sub(const hkVector4& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }

    __forceinline hkSimdReal horizontalAdd3() const
    {
        const __m128 x = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        hkSimdReal s;
        s.m_real = _mm_add_ps(_mm_add_ps(x, y), z);
        return s;
    }

    __forceinline hkSimdReal lengthSquared3() const
    {
        hkVector4 sq;
        sq.m_quad = _mm_mul_ps(m_quad, m_quad);
        return sq.horizontalAdd3();
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
struct Aabb14167cad0
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRaw<T>: a plain box plus parent and children links)
    template <class T>
    struct CodecRaw
    {
        __forceinline void getAabb(Aabb14167cad0& aabb) const { aabb = m_aabb; }

        Aabb14167cad0 m_aabb;    // 00
        T m_parent;              // 20
        T m_children[2];         // 28
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint)
    struct CodecRawUint : CodecRaw<unsigned int>
    {
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::AnisotropicMetric)
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4 m_center;    // 00
            hkVector4 m_extent;    // 10
        };

        template <class CODEC>
        int metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const;
    };
};

// src: PC_PDB_2019 0x14167cad0
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    Aabb14167cad0 xAabb; x->getAabb(xAabb);
    Aabb14167cad0 yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd3()) > (cy.lengthSquared3() * ey.horizontalAdd3()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUint>(const MetricData& metricData, const hkcdDynamicTree::CodecRawUint* __restrict x, const hkcdDynamicTree::CodecRawUint* __restrict y) const;
}   // namespace f4m_14167cad0

// @f4 0x14167cb80
// hkcdSimdTreeUtils::processA_leaves<hkcdSimdTreeUtils::CompactAndCount_GenericSimd>::process<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkcdsimdtree.inl:646
namespace f4m_14167cb90 {
// src: PC_PDB_2019 0x14167cb90
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" {
	extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
	extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
}

struct hkVectorSort
{
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b)
	{
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}

	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut)
	{
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);
		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);
		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);
		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);
		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);
		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);
		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);
		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);
		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);
		*keysOut = k3;
		*valuesOut = v3;
	}
};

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		AABB_QUERY = 5
	};
};

struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
	__forceinline hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
};

class hknpBody
{
public:
	unsigned char _pad0[0x60];
	hknpBodyId m_id;
	__forceinline hknpBodyId getId() const { return m_id; }
};

class hknpShape;

struct hknpQueryFilterData
{
	hkUint16 m_materialId;
	hkUint32 m_collisionFilterInfo;
	hkUint64 m_userData;

	__forceinline hknpQueryFilterData()
		: m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0)
	{}

	__forceinline hknpQueryFilterData& operator=(const hknpQueryFilterData& other)
	{
		m_materialId = other.m_materialId;
		m_collisionFilterInfo = other.m_collisionFilterInfo;
		m_userData = other.m_userData;
		return *this;
	}
};

struct hknpShapeKeyPath
{
	hkUint32 m_key;
	int m_size;

	__forceinline hkUint32 append(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
};

struct hknpShapeQueryInfo
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
};

class hknpShapeTagCodec
{
public:
	virtual ~hknpShapeTagCodec();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void decode(
		hkUint16 shapeTag,
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		const hknpShape* parentShape,
		hkUint32 shapeKey,
		const hknpShape* childShape,
		hknpQueryFilterData* filterDataOut) const;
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
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual ~hknpCollisionFilter();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual bool isCollisionEnabled(
		hknpCollisionQueryType::Enum queryType,
		bool isNew,
		const FilterInput& inputA,
		const FilterInput& inputB) const;
};

struct hknpCollisionQueryContext
{
	void* m_pad0;
	const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery
{
	const hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
};

class hknpExternMeshShapeGeometry
{
public:
	virtual ~hknpExternMeshShapeGeometry();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void pad5();
	virtual hkUint16 getShapeTag(hkUint32 leafKey) const;
};

class hknpExternMeshShape
{
public:
	unsigned char _pad0[0x12];
	hkUint8 m_numShapeKeyBits;
	unsigned char _pad1[0x60 - 0x13];
	const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hkUint16 m_shapeMaterialId;
		hkUint32 m_shapeKey;
		hkUint32 m_shapeCollisionFilterInfo;
		hkUint64 m_shapeUserData;

		__forceinline BodyInfo()
			: m_shapeMaterialId(0xffff)
			, m_shapeKey(0xffffffffu)
			, m_shapeCollisionFilterInfo(0)
			, m_shapeUserData(0)
		{}
	};

	hkVector4f m_position;
	hkVector4f m_normal;
	hkReal m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hkUint64 m_queryType;

	__forceinline hknpCollisionResult()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e38f;
		m_queryType = hknpCollisionQueryType::AABB_QUERY;
	}
};

class hknpCollisionQueryCollector
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void pad1();
	virtual void pad2();
	virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpAabbQueryUtil
{
	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		collector->pushBack(shapeKey);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		const hknpQueryFilterData& targetFilterData,
		hkArray<unsigned int, hkContainerHeapAllocator>* collector)
	{
		collector->pushBack(shapeKey);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		collector->addHit(hit);
	}

	static __forceinline void addHit(
		const hknpBody* __restrict queryBody,
		const hknpQueryFilterData& queryFilterData,
		const hknpBody* __restrict targetBody,
		hkUint32 shapeKey,
		const hknpQueryFilterData& targetFilterData,
		hknpCollisionQueryCollector* collector)
	{
		hknpCollisionResult hit;
		hit.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->getId() : hknpBodyId();
		hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
		hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
		hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
		hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->getId() : hknpBodyId();
		hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
		hit.m_hitBodyInfo.m_shapeKey = shapeKey;
		hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
		hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
		collector->addHit(hit);
	}
};

namespace hknpExternMeshShapeInternals
{
	template <typename COLLECTOR>
	struct AabbOverlaps
	{
		const hknpExternMeshShape* m_shape;
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processSimdTreeLeaf(hkUint32 leafKey)
		{
			hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.append(leafKey, m_shape->m_numShapeKeyBits);
			if (m_queryContext->m_shapeTagCodec != 0)
			{
				hknpQueryFilterData filterData = *m_targetShapeFilterData;
				hkUint16 shapeTag = m_shape->m_geometry->getShapeTag(leafKey);
				m_shapeTagCodec->decode(
					shapeTag,
					hknpCollisionQueryType::AABB_QUERY,
					m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape,
					reinterpret_cast<const hknpShape*>(m_shape),
					shapeKey,
					0,
					&filterData);
				if (m_query->m_filter != 0)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = 0;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = filterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = reinterpret_cast<const hknpShape*>(m_shape);
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true, inputA, inputB))
					{
						return;
					}
				}
				hknpAabbQueryUtil::addHit(
					m_queryShapeInfo->m_body,
					m_query->m_filterData,
					m_targetShapeInfo->m_body,
					shapeKey,
					filterData,
					m_collector);
			}
			else
			{
				hknpAabbQueryUtil::addHit(
					m_queryShapeInfo->m_body,
					m_targetShapeInfo->m_body,
					shapeKey,
					m_collector);
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			switch (count)
			{
			case 4:
				processSimdTreeLeaf(leaves.getU32<3>());
			case 3:
				processSimdTreeLeaf(leaves.getU32<2>());
			case 2:
				processSimdTreeLeaf(leaves.getU32<1>());
			case 1:
				processSimdTreeLeaf(leaves.getU32<0>());
			default:
				break;
			}
		}
	};
}

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison x, y, z, xy, xyz;
		x.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		y.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		z.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		xy.setAnd(x, y);
		xyz.setAnd(xy, z);
		return xyz;
	}

	struct CompactAndCount_GenericSimd
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return hkcdSimdTreeUtils_Tables_g_maskToBitCount[mask.getMask()];
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack);
	};

	template <>
	template <>
	void processA_leaves<CompactAndCount_GenericSimd>::process<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >>(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		const hkcdSimdTree::Node* node,
		hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >& query,
		unsigned int* __restrict& stack)
	{
		hkIntVector data; data.load<4>(node->m_data);
		hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
		hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
		hkVector4fComparison internals = dataMasked.equalZeroS32();
		hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
		hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
		hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
		hkIntVector internalData; int numInternals = CompactAndCount_GenericSimd::compactAndCount(validInternals, dataValues, &internalData);
		internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack); stack += numInternals;
		hkIntVector leavesData; int numLeaves = CompactAndCount_GenericSimd::compactAndCount(validLeaves, dataValues, &leavesData);
		query.processSimdTreeLeaves(leavesData, numLeaves);
	}
}
}   // namespace f4m_14167cb90

// @f4 0x14167d450
// hkcdSimdTreeUtils::processA_leaves<hkcdSimdTreeUtils::CompactAndCount_SSE42>::process<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >   hkcdsimdtree.inl:646
namespace f4m_14167d460 {
// src: PC_PDB_2019 0x14167d460
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

extern "C" {
	extern __declspec(align(16)) const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
	extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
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

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		AABB_QUERY = 5
	};
};

class hknpBody;
class hknpShape;

struct hknpQueryFilterData
{
	hkUint16 m_materialId;
	hkUint32 m_collisionFilterInfo;
	hkUint64 m_userData;

	__forceinline hknpQueryFilterData()
		: m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0)
	{}

	__forceinline hknpQueryFilterData& operator=(const hknpQueryFilterData& other)
	{
		m_materialId = other.m_materialId;
		m_collisionFilterInfo = other.m_collisionFilterInfo;
		m_userData = other.m_userData;
		return *this;
	}
};

struct hknpShapeKeyPath
{
	hkUint32 m_key;
	int m_size;

	__forceinline hkUint32 append(hkUint32 subKey, int numBits) const
	{
		int newSize = numBits + m_size;
		hkUint32 parent = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shifted = ((subKey + 1) << (sizeof(hkUint32) * 8 - newSize)) - 1;
		return parent | shifted;
	}
};

struct hknpShapeQueryInfo
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
};

class hknpShapeTagCodec
{
public:
	virtual ~hknpShapeTagCodec();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void decode(
		hkUint16 shapeTag,
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		const hknpShape* parentShape,
		hkUint32 shapeKey,
		const hknpShape* childShape,
		hknpQueryFilterData* filterDataOut) const;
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
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual ~hknpCollisionFilter();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual bool isCollisionEnabled(
		hknpCollisionQueryType::Enum queryType,
		bool isNew,
		const FilterInput& inputA,
		const FilterInput& inputB) const;
};

struct hknpCollisionQueryContext
{
	void* m_pad0;
	const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery
{
	const hknpCollisionFilter* m_filter;
	hknpQueryFilterData m_filterData;
};

class hknpExternMeshShapeGeometry
{
public:
	virtual ~hknpExternMeshShapeGeometry();
	virtual void pad1();
	virtual void pad2();
	virtual void pad3();
	virtual void pad4();
	virtual void pad5();
	virtual hkUint16 getShapeTag(hkUint32 leafKey) const;
};

class hknpExternMeshShape
{
public:
	unsigned char _pad0[0x12];
	hkUint8 m_numShapeKeyBits;
	unsigned char _pad1[0x60 - 0x13];
	const hknpExternMeshShapeGeometry* m_geometry;
};

namespace hknpExternMeshShapeInternals
{
	template <typename COLLECTOR>
	struct AabbOverlaps
	{
		const hknpExternMeshShape* m_shape;
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		COLLECTOR* m_collector;

		__forceinline void processSimdTreeLeaf(hkUint32 leafKey)
		{
			hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.append(leafKey, m_shape->m_numShapeKeyBits);
			if (m_queryContext->m_shapeTagCodec != 0)
			{
				hknpQueryFilterData filterData = *m_targetShapeFilterData;
				hkUint16 shapeTag = m_shape->m_geometry->getShapeTag(leafKey);
				m_shapeTagCodec->decode(
					shapeTag,
					hknpCollisionQueryType::AABB_QUERY,
					m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape,
					reinterpret_cast<const hknpShape*>(m_shape),
					shapeKey,
					0,
					&filterData);
				if (m_query->m_filter != 0)
				{
					hknpCollisionFilter::FilterInput inputA;
					inputA.m_filterData = m_query->m_filterData;
					inputA.m_body = m_queryShapeInfo->m_body;
					inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
					inputA.m_shape = 0;

					hknpCollisionFilter::FilterInput inputB;
					inputB.m_filterData = filterData;
					inputB.m_body = m_targetShapeInfo->m_body;
					inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					inputB.m_parentShape = reinterpret_cast<const hknpShape*>(m_shape);
					inputB.m_shapeKey = shapeKey;
					inputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true, inputA, inputB))
					{
						return;
					}
				}
				m_collector->pushBack(shapeKey);
			}
			else
			{
				m_collector->pushBack(shapeKey);
			}
		}

		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count)
		{
			switch (count)
			{
			case 4:
				processSimdTreeLeaf(leaves.getU32<3>());
			case 3:
				processSimdTreeLeaf(leaves.getU32<2>());
			case 2:
				processSimdTreeLeaf(leaves.getU32<1>());
			case 1:
				processSimdTreeLeaf(leaves.getU32<0>());
			default:
				break;
			}
		}
	};
}

namespace hkcdSimdTreeUtils
{
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b)
	{
		hkVector4fComparison x, y, z, xy, xyz;
		x.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		y.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		z.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		xy.setAnd(x, y);
		xyz.setAnd(xy, z);
		return xyz;
	}

	struct CompactAndCount_SSE42
	{
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut)
		{
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}
	};

	template <typename COMPACT>
	struct processA_leaves
	{
		template <typename QUERY>
		static void process(
			const hkcdSimdTree::TransposedAabb& aabbT,
			const hkcdSimdTree::Node* nodes,
			const hkcdSimdTree::Node* node,
			QUERY& query,
			unsigned int* __restrict& stack);
	};

	template <>
	template <>
	void processA_leaves<CompactAndCount_SSE42>::process<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >(
		const hkcdSimdTree::TransposedAabb& aabbT,
		const hkcdSimdTree::Node* nodes,
		const hkcdSimdTree::Node* node,
		hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >& query,
		unsigned int* __restrict& stack)
	{
		hkIntVector data; data.load<4>(node->m_data);
		hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
		hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
		hkVector4fComparison internals = dataMasked.equalZeroS32();
		hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
		hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
		hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
		hkIntVector internalData; int numInternals = CompactAndCount_SSE42::compactAndCount(validInternals, dataValues, &internalData);
		internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack); stack += numInternals;
		hkIntVector leavesData; int numLeaves = CompactAndCount_SSE42::compactAndCount(validLeaves, dataValues, &leavesData);
		query.processSimdTreeLeaves(leavesData, numLeaves);
	}
}
}   // namespace f4m_14167d460

// @f4 0x14167f500
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>::processChildren<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree:   hkcdtreequeriesinternals.inl:1133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167f510 {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int hkcdTreeQueries_AabbCastWrapperExternal_processChildren(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_14167f510
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f650
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>::processChildren<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::Tree<hkcdS   hkcdtreequeriesinternals.inl:854
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167f660 {
// src: PC_PDB_2019 0x14167f660
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal ex[2];
    ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
    ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(ex[0]);
    const bool hit1 = entry1.isLessEqual(ex[1]);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
}
    return result;
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hkcdStaticTree::DefaultTreeStorage6, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_14167f660
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167f8f0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >   hkcdstatictree.inl:300
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14167f900 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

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
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14167f900
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >
void hkcdStaticTree_Tree_processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace f4m_14167f900
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14167fd10
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkAr   hkcdstatictree.inl:300
namespace f4m_14167fd20 {
// src: PC_PDB_2019 0x14167fd20

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];
class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <typename T, typename Allocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void push_back(const T& val) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        m_data[m_size++] = val;
    }
};

struct hkContainerHeapAllocator {};

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree;

    template <>
    class Tree<DynamicStorage6> {
    public:
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, void* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
};

class hknpShape {
public:
    char pad[0x12];
    uint8_t m_numShapeKeyBits;
    char pad2[0x60 - 0x13];
    const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpBody;

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    char pad[0x18 - 0x10];
    uint32_t m_parentShapeKey;
    int32_t m_parentShapeKeyNumBits;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

class hknpShapeTagCodec {
public:
    virtual ~hknpShapeTagCodec();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void overrideInitialFilterData();
    virtual void decode(
        unsigned short shapeTag,
        int queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* shape,
        unsigned int shapeKey,
        const hknpShape* parentShape,
        hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_shape;
        unsigned int m_shapeKey;
        int pad;
        const hknpShape* m_parentShape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void unk2();
    virtual bool isCollisionEnabled(
        int queryType,
        bool isQuery,
        const FilterInput& queryInput,
        const FilterInput& targetInput) const;
};

struct FilterHolder {
    const hknpCollisionFilter* m_collisionFilter;
    hknpQueryFilterData m_filterData;
};

struct QueryInputHolder {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_shape;
    unsigned int m_shapeKey;
};

struct ExternMeshShapeData {
    char pad[8];
    const void* m_shapeTagCodecInfo;
};

namespace hknpExternMeshShapeInternals {
    template <typename OutputArray>
    struct AabbOverlaps {
        const hknpShape* m_shape;
        const ExternMeshShapeData* m_shapeData;
        const FilterHolder* m_filterHolder;
        const QueryInputHolder* m_queryInput;
        const hknpShapeQueryInfo* m_queryInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_filterData;
        OutputArray* m_hits;
    };
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <typename Stack, int A, int B>
struct hkcdTreeQueries {
    template <typename Child>
    struct AabbOverlapsNearMissAabbWrapper {
        Child* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<
    hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >
> QueryType;

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<QueryType>(
    QueryType& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf) const
{
    auto query = q.m_query;
    unsigned int primitiveKey = ((unsigned int)leaf.m_node->m_keyHi << 16) | leaf.m_node->m_keyLo;
    int parentBits = query->m_queryInfo->m_parentShapeKeyNumBits;
    int rawSum = query->m_shape->m_numShapeKeyBits + parentBits;
    struct Bits { unsigned int lo : 8; }; Bits b; b.lo = rawSum;
    unsigned short shift = 32 - b.lo;
    unsigned int shapeKey = (((primitiveKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & (query->m_queryInfo->m_parentShapeKey | (rawSum & 0)));

    if (query->m_shapeData->m_shapeTagCodecInfo != 0) {
        hknpQueryFilterData filterData = *query->m_filterData;
        unsigned short shapeTag = query->m_shape->m_geometry->getTriangleShapeTag(primitiveKey);
        query->m_shapeTagCodec->decode(shapeTag, 5, query->m_queryInfo->m_body, query->m_queryInfo->m_rootShape, query->m_shape, shapeKey, nullptr, &filterData);

        if (query->m_filterHolder->m_collisionFilter != 0) {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData.m_materialId = query->m_filterHolder->m_filterData.m_materialId;
            queryInput.m_filterData.m_collisionFilterInfo = query->m_filterHolder->m_filterData.m_collisionFilterInfo;
            queryInput.m_filterData.m_userData = query->m_filterHolder->m_filterData.m_userData;
            queryInput.m_body = query->m_queryInput->m_body;
            queryInput.m_rootShape = query->m_queryInput->m_rootShape;
            queryInput.m_shape = query->m_queryInput->m_shape;
            queryInput.m_shapeKey = query->m_queryInput->m_shapeKey;
            queryInput.m_parentShape = nullptr;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData.m_materialId = filterData.m_materialId;
            targetInput.m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            targetInput.m_filterData.m_userData = filterData.m_userData;
            targetInput.m_body = query->m_queryInfo->m_body;
            targetInput.m_rootShape = query->m_queryInfo->m_rootShape;
            targetInput.m_shape = query->m_shape;
            targetInput.m_shapeKey = shapeKey;
            targetInput.m_parentShape = nullptr;

            if (!query->m_filterHolder->m_collisionFilter->isCollisionEnabled(5, true, queryInput, targetInput)) {
                return;
            }
        }
        query->m_hits->push_back(shapeKey);
    } else {
        query->m_hits->push_back(shapeKey);
    }
}
}   // namespace f4m_14167fd20

// @f4 0x14167ff20
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknp   hkcdstatictree.inl:300
namespace f4m_14167ff30 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14167ff30
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_2(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace f4m_14167ff30

// @f4 0x141680250
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArr   hkcdstatictree.inl:300
namespace f4m_141680260 {
// src: PC_PDB_2019 0x141680260

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree;

    template <>
    class Tree<DynamicStorage6> {
    public:
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, void* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
};

class hknpShape {
public:
    char pad[0x12];
    uint8_t m_numShapeKeyBits;
    char pad2[0x60 - 0x13];
    const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpBody;

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    char pad[0x18 - 0x10];
    uint32_t m_parentShapeKey;
    int32_t m_parentShapeKeyNumBits;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

class hknpShapeTagCodec {
public:
    virtual ~hknpShapeTagCodec();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void overrideInitialFilterData();
    virtual void decode(
        unsigned short shapeTag,
        int queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* shape,
        unsigned int shapeKey,
        const hknpShape* parentShape,
        hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_shape;
        unsigned int m_shapeKey;
        int pad;
        const hknpShape* m_parentShape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void unk2();
    virtual bool isCollisionEnabled(
        int queryType,
        bool isQuery,
        const FilterInput& queryInput,
        const FilterInput& targetInput) const;
};

struct FilterHolder {
    const hknpCollisionFilter* m_collisionFilter;
    hknpQueryFilterData m_filterData;
};

struct QueryInputHolder {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_shape;
    unsigned int m_shapeKey;
};

struct ExternMeshShapeData {
    char pad[8];
    const void* m_shapeTagCodecInfo;
};

namespace hknpExternMeshShapeInternals {
    template <typename OutputArray>
    struct AabbOverlaps {
        const hknpShape* m_shape;
        const ExternMeshShapeData* m_shapeData;
        const FilterHolder* m_filterHolder;
        const QueryInputHolder* m_queryInput;
        const hknpShapeQueryInfo* m_queryInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_filterData;
        OutputArray* m_hits;
    };
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <typename Stack, int A, int B>
struct hkcdTreeQueries {
    template <typename Child>
    struct AabbOverlapsNoEarlyExitWrapper {
        Child* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
    hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >
> QueryType;

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<QueryType>(
    QueryType& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf) const
{
    auto query = q.m_query;
    unsigned int primitiveKey = ((unsigned int)leaf.m_node->m_keyHi << 16) | leaf.m_node->m_keyLo;
    int parentBits = query->m_queryInfo->m_parentShapeKeyNumBits;
    int rawSum = query->m_shape->m_numShapeKeyBits + parentBits;
    struct Bits { unsigned int lo : 8; }; Bits b; b.lo = rawSum;
    unsigned short shift = 32 - b.lo;
    unsigned int shapeKey = (((primitiveKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & (query->m_queryInfo->m_parentShapeKey | (rawSum & 0)));

    if (query->m_shapeData->m_shapeTagCodecInfo != 0) {
        hknpQueryFilterData filterData = *query->m_filterData;
        unsigned short shapeTag = query->m_shape->m_geometry->getTriangleShapeTag(primitiveKey);
        query->m_shapeTagCodec->decode(shapeTag, 5, query->m_queryInfo->m_body, query->m_queryInfo->m_rootShape, query->m_shape, shapeKey, nullptr, &filterData);

        if (query->m_filterHolder->m_collisionFilter != 0) {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData.m_materialId = query->m_filterHolder->m_filterData.m_materialId;
            queryInput.m_filterData.m_collisionFilterInfo = query->m_filterHolder->m_filterData.m_collisionFilterInfo;
            queryInput.m_filterData.m_userData = query->m_filterHolder->m_filterData.m_userData;
            queryInput.m_body = query->m_queryInput->m_body;
            queryInput.m_rootShape = query->m_queryInput->m_rootShape;
            queryInput.m_shape = query->m_queryInput->m_shape;
            queryInput.m_shapeKey = query->m_queryInput->m_shapeKey;
            queryInput.m_parentShape = nullptr;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData.m_materialId = filterData.m_materialId;
            targetInput.m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            targetInput.m_filterData.m_userData = filterData.m_userData;
            targetInput.m_body = query->m_queryInfo->m_body;
            targetInput.m_rootShape = query->m_queryInfo->m_rootShape;
            targetInput.m_shape = query->m_shape;
            targetInput.m_shapeKey = shapeKey;
            targetInput.m_parentShape = nullptr;

            if (!query->m_filterHolder->m_collisionFilter->isCollisionEnabled(5, true, queryInput, targetInput)) {
                return;
            }
        }
        query->m_hits->pushBack(shapeKey);
    } else {
        query->m_hits->pushBack(shapeKey);
    }
}
}   // namespace f4m_141680260

// @f4 0x141680460
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpC   hkcdstatictree.inl:300
namespace f4m_141680470 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141680470
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_3(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace f4m_141680470

// @f4 0x141680790
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> >   hkcdstatictree.inl:300
namespace f4m_1416807a0 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void
hknpExternMeshShapeInternals::RayCastQuery::processLeaf(const LeafContext &leaf,
                                                        const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = DAT_142cbf224;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Query> struct RayCastWrapperExternal {
    Query *m_query;
    hkcdRay m_ray;
    template <class Context>
    __forceinline void processLeaf(const Context &leaf) const {
      m_query->processLeaf(leaf, m_ray);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>
        RayWrapper;

template <class Storage>
template <class Query>
void hkcdStaticTree::Tree<Storage>::processLeaf(Query &query,
                                                const NodeContext &leaf) const {
  query.processLeaf(leaf);
}
// src: SYMBOL 0x1416807a0
template void
hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<RayWrapper>(
    RayWrapper &, const LeafContext &) const;
}   // namespace f4m_1416807a0

// @f4 0x141680c50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::   hkcdtreequeriesinternals.inl:1129
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141680c60 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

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
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141680c60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>
//     ::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbCastWrapperExternal_processLeaf(const hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>* self, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    self->processLeaf(leaf);
}
}   // namespace f4m_141680c60
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141681070
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >::processLeaf<hkcdSta   hkcdtreequeriesinternals.inl:576
namespace f4m_141681080 {
// Stand-ins for the Havok tree/query types; fields sit at the original offsets.

struct Codec3Axis6
{
    unsigned char reserved[3];   // 0x00
    unsigned char keyHigh;       // 0x03
    unsigned short keyLow;       // 0x04
};

struct NodeSlot
{
    unsigned char reserved[0x30];
};

struct NodeContext
{
    NodeSlot slot;               // 0x00
    const Codec3Axis6* node;     // 0x30
};

extern "C" const int hknpShapeKeyPath_usedBitsMaskTable[];

extern void hkArrayUtil_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ResultArray
{
    unsigned int* data;          // 0x00
    int size;                    // 0x08
    int capacityAndFlags;        // 0x0c
};

// Object at query+0x20.
struct MeshData
{
    void* first;                 // 0x00
    void* second;                // 0x08
    unsigned char reserved[0x18 - 0x10];
    unsigned int mask;           // 0x18
    int shiftBase;               // 0x1c
};

// Object reached through query+0x00; virtual slot 6 decodes a triangle.
struct MeshAccessor
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual unsigned int v06(unsigned int key);
};

// Object at query+0x00.
struct QueryState
{
    void* vtable;                // 0x00
    unsigned char reserved0[0x12 - 0x08];
    unsigned char depth;         // 0x12
    unsigned char reserved1[0x60 - 0x13];
    MeshAccessor* accessor;      // 0x60
};

// 16-byte compressed AABB read from query+0x30.
struct CompressedAabb
{
    unsigned short minLow;       // 0x00
    unsigned int minHigh;        // 0x04
    unsigned long long extent;   // 0x08
};

struct QueryHolder
{
    unsigned long long reserved; // 0x00
    unsigned long long present;  // 0x08
};

// Virtual slot 5 of the object at query+0x28.
struct BroadphaseCalls
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(unsigned short triangle, int count, void* first, void* second,
                     QueryState* state, int key, void* unused, const CompressedAabb* aabb);
};

// Virtual slot 5 of the callback held by the object at query+0x10.
struct LeafInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30

};

struct AabbInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30
};

struct CombinedInfo
{
    LeafInfo info;               // 0x00
    AabbInfo aabbInfo;           // 0x38
};

struct LeafCallback
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool v05(int count, bool earlyOut, const LeafInfo& info, const AabbInfo& aabbInfo);
};

struct CallbackHolder
{
    LeafCallback* callback;      // 0x00
    unsigned short short8;       // 0x08
    unsigned int intC;           // 0x0c
    void* ptr10;                 // 0x10
};

struct SourceData
{
    unsigned long long qword0;   // 0x00
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned int int18;          // 0x18
};

struct QueryObject
{
    QueryState* state;           // 0x00
    QueryHolder* holder;         // 0x08
    CallbackHolder* callbacks;   // 0x10
    SourceData* source;          // 0x18
    MeshData* mesh;              // 0x20
    BroadphaseCalls* calls;      // 0x28
    CompressedAabb* aabb;        // 0x30
    ResultArray* results;        // 0x38
};

struct Wrapper
{
    QueryObject* object;         // 0x00
    void hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf(NodeContext const& leaf);
};

// src: PC_PDB_2019 0x141681080
void Wrapper::hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf(NodeContext const& leaf)
{
    QueryObject* s = object;
    const Codec3Axis6* node = leaf.node;
    unsigned int key = ((unsigned int)node->keyHigh << 16) | (unsigned int)node->keyLow;
    int base = s->mesh->shiftBase;
unsigned int sum = (unsigned int)s->state->depth + (unsigned int)base;
    unsigned __int64 shift = 0x20ull - sum;
    unsigned int leafKey = ((key + 1) << shift) - 1;
    leafKey |= (unsigned int)hknpShapeKeyPath_usedBitsMaskTable[base] & s->mesh->mask;

    if (s->holder->present != 0)
    {
        void* zero = nullptr;
        CompressedAabb aabb = *s->aabb;
        unsigned int triangle = s->state->accessor->v06(key);
        s->calls->v05((unsigned short)triangle, 5, s->mesh->first,
                             s->mesh->second, s->state, (int)leafKey, zero, &aabb);

        CallbackHolder* holder = s->callbacks;
        LeafCallback* cb = holder->callback;
        if (cb == nullptr) goto mainAppend;
        CombinedInfo combined;
        LeafInfo& info = combined.info;
        AabbInfo& aabbInfo = combined.aabbInfo;
        info.int4 = 0;
        info.qword8 = 0;
        info.short0 = 0xffff;
        info.short0 = holder->short8;
        info.int4 = holder->intC;
        info.qword8 = (unsigned long long)holder->ptr10;
        info.qword10 = s->source->qword0;
        info.qword18 = s->source->qword8;
        info.qword20 = s->source->qword10;
        info.int28 = s->source->int18;
        info.ptr30 = zero;

        aabbInfo.short0 = aabb.minLow;
        aabbInfo.int4 = aabb.minHigh;
        aabbInfo.qword8 = aabb.extent;
        aabbInfo.qword10 = (unsigned long long)s->mesh->first;
        aabbInfo.qword18 = (unsigned long long)s->mesh->second;
        aabbInfo.qword20 = (unsigned long long)s->state;
        aabbInfo.int28 = (unsigned int)leafKey;
        aabbInfo.ptr30 = zero;

        if (cb->v05((int)(unsigned long long)zero + 5, true, info, aabbInfo))
        {
        mainAppend:
            ResultArray* results = s->results;
            if (results->size == (results->capacityAndFlags & 0x3fffffff))
                hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
            results->data[results->size] = leafKey;
            ++results->size;
        }
        return;
    }

    ResultArray* results = s->results;
    if (results->size == (results->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
    results->data[results->size] = leafKey;
    ++results->size;
}
}   // namespace f4m_141681080

// @f4 0x141681280
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<hkcdStaticTree::Tree<hkcdSt   hkcdtreequeriesinternals.inl:576
namespace f4m_141681290 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141681290
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<
//     hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<
//     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processLeaf_2(
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace f4m_141681290

// @f4 0x1416815b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >::processLeaf<hkcdStat   hkcdtreequeriesinternals.inl:555
namespace f4m_1416815c0 {
// src: PC_PDB_2019 0x1416815c0
// Stand-ins for the Havok tree/query types; fields sit at the original offsets.

struct Codec3Axis6
{
    unsigned char reserved[3];   // 0x00
    unsigned char keyHigh;       // 0x03
    unsigned short keyLow;       // 0x04
};

struct NodeSlot
{
    unsigned char reserved[0x30];
};

struct NodeContext
{
    NodeSlot slot;               // 0x00
    const Codec3Axis6* node;     // 0x30
};

extern "C" const int hknpShapeKeyPath_usedBitsMaskTable[];

class hkMemoryAllocator
{
};
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct ResultArray
{
    unsigned int* data;          // 0x00
    int size;                    // 0x08
    int capacityAndFlags;        // 0x0c
};

// Object at query+0x20.
struct MeshData
{
    void* first;                 // 0x00
    void* second;                // 0x08
    unsigned char reserved[0x18 - 0x10];
    unsigned int mask;           // 0x18
    int shiftBase;               // 0x1c
};

// Object reached through query+0x00; virtual slot 6 decodes a triangle.
struct MeshAccessor
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual unsigned int v06(unsigned int key);
};

// Object at query+0x00.
struct QueryState
{
    void* vtable;                // 0x00
    unsigned char reserved0[0x12 - 0x08];
    unsigned char depth;         // 0x12
    unsigned char reserved1[0x60 - 0x13];
    MeshAccessor* accessor;      // 0x60
};

// 16-byte compressed AABB read from query+0x30.
struct CompressedAabb
{
    unsigned short minLow;       // 0x00
    unsigned int minHigh;        // 0x04
    unsigned long long extent;   // 0x08
};

struct QueryHolder
{
    unsigned long long reserved; // 0x00
    unsigned long long present;  // 0x08
};

// Virtual slot 5 of the object at query+0x28.
struct BroadphaseCalls
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(unsigned short triangle, int count, void* first, void* second,
                     QueryState* state, int key, void* unused, const CompressedAabb* aabb);
};

// Virtual slot 5 of the callback held by the object at query+0x10.
struct LeafInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30

};

struct AabbInfo
{
    unsigned short short0;       // 0x00
    unsigned int int4;           // 0x04
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned long long qword18;  // 0x18
    unsigned long long qword20;  // 0x20
    unsigned int int28;          // 0x28
    void* ptr30;                 // 0x30
};

struct CombinedInfo
{
    LeafInfo info;               // 0x00
    AabbInfo aabbInfo;           // 0x38
};

struct LeafCallback
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool v05(int count, bool earlyOut, const LeafInfo& info, const AabbInfo& aabbInfo);
};

struct CallbackHolder
{
    LeafCallback* callback;      // 0x00
    unsigned short short8;       // 0x08
    unsigned int intC;           // 0x0c
    void* ptr10;                 // 0x10
};

struct SourceData
{
    unsigned long long qword0;   // 0x00
    unsigned long long qword8;   // 0x08
    unsigned long long qword10;  // 0x10
    unsigned int int18;          // 0x18
};

struct QueryObject
{
    QueryState* state;           // 0x00
    QueryHolder* holder;         // 0x08
    CallbackHolder* callbacks;   // 0x10
    SourceData* source;          // 0x18
    MeshData* mesh;              // 0x20
    BroadphaseCalls* calls;      // 0x28
    CompressedAabb* aabb;        // 0x30
    ResultArray* results;        // 0x38
};

struct Wrapper
{
    QueryObject* object;         // 0x00
    void hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf(NodeContext const& leaf);
};

void Wrapper::hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf(NodeContext const& leaf)
{
    QueryObject* s = object;
    const Codec3Axis6* node = leaf.node;
    unsigned int key = ((unsigned int)node->keyHigh << 16) | (unsigned int)node->keyLow;
    int base = s->mesh->shiftBase;
unsigned int sum = (unsigned int)s->state->depth + (unsigned int)base;
    unsigned __int64 shift = 0x20ull - sum;
    unsigned int leafKey = ((key + 1) << shift) - 1;
    leafKey |= (unsigned int)hknpShapeKeyPath_usedBitsMaskTable[base] & s->mesh->mask;

    if (s->holder->present != 0)
    {
        void* zero = nullptr;
        CompressedAabb aabb = *s->aabb;
        unsigned int triangle = s->state->accessor->v06(key);
        s->calls->v05((unsigned short)triangle, 5, s->mesh->first,
                             s->mesh->second, s->state, (int)leafKey, zero, &aabb);

        CallbackHolder* holder = s->callbacks;
        LeafCallback* cb = holder->callback;
        if (cb == nullptr) goto mainAppend;
        CombinedInfo combined;
        LeafInfo& info = combined.info;
        AabbInfo& aabbInfo = combined.aabbInfo;
        info.int4 = 0;
        info.qword8 = 0;
        info.short0 = 0xffff;
        info.short0 = holder->short8;
        info.int4 = holder->intC;
        info.qword8 = (unsigned long long)holder->ptr10;
        info.qword10 = s->source->qword0;
        info.qword18 = s->source->qword8;
        info.qword20 = s->source->qword10;
        info.int28 = s->source->int18;
        info.ptr30 = zero;

        aabbInfo.short0 = aabb.minLow;
        aabbInfo.int4 = aabb.minHigh;
        aabbInfo.qword8 = aabb.extent;
        aabbInfo.qword10 = (unsigned long long)s->mesh->first;
        aabbInfo.qword18 = (unsigned long long)s->mesh->second;
        aabbInfo.qword20 = (unsigned long long)s->state;
        aabbInfo.int28 = (unsigned int)leafKey;
        aabbInfo.ptr30 = zero;

        if (cb->v05((int)(unsigned long long)zero + 5, true, info, aabbInfo))
        {
        mainAppend:
            ResultArray* results = s->results;
            if (results->size == (results->capacityAndFlags & 0x3fffffff))
                hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
            results->data[results->size] = leafKey;
            ++results->size;
        }
        return;
    }

    ResultArray* results = s->results;
    if (results->size == (results->capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, results, 4);
    results->data[results->size] = leafKey;
    ++results->size;
}
}   // namespace f4m_1416815c0

// @f4 0x1416817c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<hkcdStaticTree::Tree<hkcdSta   hkcdtreequeriesinternals.inl:555
namespace f4m_1416817d0 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x1416817d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<
//     hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processLeaf<
//     hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>
void hkcdTreeQueries_AabbOverlapsNoEarlyExitWrapper_processLeaf_2(
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    q.processLeaf(leaf);
}
}   // namespace f4m_1416817d0

// @f4 0x141681af0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext   hkcdtreequeriesinternals.inl:883
namespace f4m_141681b00 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void
hknpExternMeshShapeInternals::RayCastQuery::processLeaf(const LeafContext &leaf,
                                                        const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = DAT_142cbf224;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Query> struct RayCastWrapperExternal {
    Query *m_query;
    hkcdRay m_ray;
    template <class Context> void processLeaf(const Context &leaf) const {
      m_query->processLeaf(leaf, m_ray);
    }
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::
    RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery>
        RayWrapper;

// src: SYMBOL 0x141681b00
template void RayWrapper::processLeaf<LeafContext>(const LeafContext &) const;
}   // namespace f4m_141681b00

// @f4 0x141681fb0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hknpExternMeshShapeInternals::ShapeCastQueryScaled>   hkcdstatictree.inl:300
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141681fc0 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryScaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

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
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x141681fc0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hknpExternMeshShapeInternals::ShapeCastQueryScaled>
void hkcdStaticTree_Tree_processLeaf_4(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>* tree,
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace f4m_141681fc0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416823d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416823e0 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryUnscaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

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
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x1416823e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>
//     ::processLeaf<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,Tree<DynamicStorage6>::Slot>,
//     AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled> >
void hkcdTreeQueries_UnaryTrampoline_processLeaf(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbCastWrapperExternal<hknpExternMeshShapeInternals::ShapeCastQueryUnscaled>& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    query.processLeaf(leaf);
}
}   // namespace f4m_1416823e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416827f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141682800 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682800
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_2(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_141682800

// @f4 0x141682a00
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141682a10 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682a10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_3(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_141682a10

// @f4 0x141682d30
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141682d40 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682d40
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_4(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_141682d40

// @f4 0x141682f40
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141682f50 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141682f50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdTreeQueries_UnaryTrampoline_processLeaf_5(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_141682f50

// @f4 0x141683270
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
namespace f4m_141683280 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hknpTriangleShape : public hknpShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    const hkVector4f origin = a;
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, origin, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -origin.dot<3>(normal));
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

  char m_convexData[8];
  hkRelArray<hkVector4f> m_vertices;
  char m_polytopeData[0xc];
  hkRelArray<hkVector4f> m_planes;
};

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
    hkUint8 m_xyz[3], m_hiData;
    hkUint16 m_loData;
    unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DefaultTreeStorage6;
class DynamicStorage6;
template<class Storage> struct Tree {
    struct Slot;
    struct NodeContext {
        hkAabb m_bounds;
        hkVector4f m_extent;
        const Codec3Axis6* m_node;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(const LeafContext& leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(
    const LeafContext& leaf, const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  {
    const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
    const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
    const unsigned targetShapeKey =
        (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
        (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
    struct TriangleVertices { hkVector4f points[3]; };
    TriangleVertices triangle;
    m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
      hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
      targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1], triangle.points[2]);
      const hknpExternMeshShape& meshShape = *m_targetShape;
      const float& radius = meshShape.m_convexRadius;
      targetTriangleShape->m_convexRadius = radius;
      const hknpExternMeshShapeGeometry* mesh = meshShape.m_geometry;
      unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
      m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                              m_targetShapeInfo->m_body,
                              m_targetShapeInfo->m_rootShape, m_targetShape,
                              targetShapeKey, targetTriangleShape,
                              &targetChildShapeFilterData);
      if (m_query->m_filter) {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData = m_query->m_filterData;
        shapeFilterInputA.m_body = 0;
        shapeFilterInputA.m_rootShape = 0;
        shapeFilterInputA.m_parentShape = 0;
        shapeFilterInputA.m_shapeKey = ~0u;
        shapeFilterInputA.m_shape = 0;
        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
        shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
        shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
        shapeFilterInputB.m_parentShape = m_targetShape;
        shapeFilterInputB.m_shapeKey = targetShapeKey;
        shapeFilterInputB.m_shape = targetTriangleShape;
        if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
                shapeFilterInputB))
          return;
      }
    }
    hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
    hkVector4f normal;
    hkcdRayCastResult hitResult =
        hkcdRayCastTriangle::safeUsingDynamicTolerance(
            ray, triangle.points[0], triangle.points[1], triangle.points[2], m_query->m_flags,
            fraction, normal);
    if (hitResult.m_value) {
      normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
      hknpCollisionResult result;
      result.m_position.setZero();
      result.m_normal.setZero();
      result.m_fraction = DAT_142cbf224;
      result.m_queryType = hknpCollisionQueryType::RAY_CAST;
      result.m_hitResult = 0;
      result.m_queryBodyInfo.m_shapeMaterialId =
          m_query->m_filterData.m_materialId;
      result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
          m_query->m_filterData.m_collisionFilterInfo;
      result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
      result.m_hitBodyInfo.m_shapeMaterialId =
          targetChildShapeFilterData.m_materialId;
      result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
          targetChildShapeFilterData.m_collisionFilterInfo;
      result.m_hitBodyInfo.m_shapeUserData =
          targetChildShapeFilterData.m_userData;
      result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                          ? m_targetShapeInfo->m_body->m_id
                                          : hknpBodyId();
      hkVector4f rayEnd;
      rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                       fraction);
      hkVector4f_setRotatedDir(&result.m_normal,
                    m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
      hkVector4f_setTransformedPos(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                    rayEnd);
      result.m_fraction = fraction.getReal();
      result.m_hitResult = hitResult.m_value;
      result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
      m_collector->addHit(result);
    }
  }

}

namespace hkcdTreeQueriesStacks {
template<int Capacity, class Slot> struct Dynamic;
}

template<template<int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
    template<class Query> struct RayCastWrapperExternal {
        Query* m_query;
        hkcdRay m_ray;
        __forceinline void processLeaf(const LeafContext& leaf) {
            m_query->processLeaf(leaf, m_ray);
        }
    };
    template<class Traversal, int Mode> struct UnaryTrampoline {
        template<class Tree, class SlotStack, class Query>
        static void processLeaf(const Tree&, SlotStack&, Query& query, const LeafContext& context) {
            query.processLeaf(context);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> SlotStack;
typedef Queries::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayWrapper;

// src: PC_PDB_2019 0x141683280
template void Queries::UnaryTrampoline<Queries, 0>::processLeaf(
    const hkcdStaticTree::DefaultTreeStorage6&, SlotStack&, RayWrapper&, const LeafContext&);
}   // namespace f4m_141683280

// @f4 0x141683730
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueriesStacks::Dy   hkcdtreequeriesinternals.inl:319
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141683740 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct ShapeCastQueryScaled
{
    __forceinline void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        const hkUint32 triangleIndex = leaf.m_node->getData();
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);

        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
        targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

        hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
        targetChildShapeInfo.m_parentShape = m_shape;
        targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
                &targetChildShapeFilterData);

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
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = targetTriangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return;
                }
            }
        }

        m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
            targetChildShapeFilterData, targetChildShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector,
            m_startCollector);
    }

    const hknpExternMeshShape* m_shape;
    void* m_pad08;
    hkTransformf m_queryToTarget;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

namespace hkcdStaticTree
{
class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

// src: PC_PDB_2019 0x141683740
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>
//     ::processLeaf<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64,Tree<DynamicStorage6>::Slot>,
//     hknpExternMeshShapeInternals::ShapeCastQueryScaled>
void hkcdTreeQueries_UnaryTrampoline_processLeaf_6(const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stack,
    hknpExternMeshShapeInternals::ShapeCastQueryScaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    query.processLeaf(leaf);
}
}   // namespace f4m_141683740
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141683be0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > >::processNode<hkcdSta   hkcdtreequeriesinternals.inl:567
namespace f4m_141683bf0 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_141683bf0

// @f4 0x141683c50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >::processNode<hkcdStaticTree::DefaultTree   hkcdtreequeriesinternals.inl:567
namespace f4m_141683c60 {
// src: PC_PDB_2019 0x141683c60
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<...>>
//     ::processNode<DefaultTreeStorage6, Tree<DynamicStorage6>::NodeContext>(const NodeContext& node)
// (Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Extern/hknpExternMeshShape.cpp): tests the node box against
// the query box and, on the axes where it misses, pulls the near-miss box in to the node.

// src: Havok (hkVector4fComparison)
class hkVector4fComparison
{
public:
    void setAnd(const hkVector4fComparison& a, const hkVector4fComparison& b) { m_mask = _mm_and_ps(a.m_mask, b.m_mask); }
    bool allAreSetXYZ() const { return (_mm_movemask_ps(m_mask) & 7) == 7; }

    __m128 m_mask;
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }

    void setSelect(const hkVector4fComparison& comp, const hkVector4f& trueValue, const hkVector4f& falseValue)
    {
        m_quad = _mm_or_ps(_mm_and_ps(comp.m_mask, trueValue.m_quad), _mm_andnot_ps(comp.m_mask, falseValue.m_quad));
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    class DynamicStorage6;
    class DefaultTreeStorage6;

    // src: PC_PDB_2019 (hkcdStaticTree::Tree<STORAGE>)
    template <class STORAGE>
    class Tree
    {
    public:
        // src: PC_PDB_2019 (Tree::NodeContext, the decoded node box of its Slot base)
        struct NodeContext
        {
            hkAabb m_aabb;   // 00
        };
    };
}

class hknpCollisionQueryCollector;

namespace hknpExternMeshShapeInternals
{
    // src: PC_PDB_2019 (hknpExternMeshShapeInternals::AabbOverlaps<COLLECTOR>)
    template <class COLLECTOR>
    struct AabbOverlaps;
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

// src: PC_PDB_2019 (hkcdTreeQueries<STACK, STACK_SIZE, FLAGS>)
template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    // src: PC_PDB_2019 (hkcdTreeQueries::BaseWrapper<QUERY>)
    template <class QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;   // 00
    };

    // src: PC_PDB_2019 (hkcdTreeQueries::AabbOverlapsNearMissAabbWrapper<QUERY>)
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <class TREE, class NODE>
        unsigned int processNode(const NODE& node)
        {
            hkVector4fComparison minCmp = m_aabb.m_min.lessEqual(node.m_aabb.m_max);
            hkVector4fComparison maxCmp = node.m_aabb.m_min.lessEqual(m_aabb.m_max);

            hkVector4f nearMin; nearMin.setMax(m_nearMissAabb.m_min, node.m_aabb.m_max);
            hkVector4f nearMax; nearMax.setMin(m_nearMissAabb.m_max, node.m_aabb.m_min);
            m_nearMissAabb.m_min.setSelect(minCmp, m_nearMissAabb.m_min, nearMin);
            m_nearMissAabb.m_max.setSelect(maxCmp, m_nearMissAabb.m_max, nearMax);

            hkVector4fComparison both;
            both.setAnd(maxCmp, minCmp);
            return both.allAreSetXYZ();
        }

        hkAabb m_aabb;            // 10
        hkAabb m_nearMissAabb;    // 30
    };
};

template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>
    ::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >
    ::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node);
}   // namespace f4m_141683c60

// @f4 0x141684840
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCastExternal<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::RayCastQuery>   hkcdtreequeries.inl:342
namespace f4m_141684850 {
struct hkMemoryAllocator_141684850 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_6(const void* tree, void* stack, void* wrapper);
}

struct Elem_141684850 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141684850 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141684850 {
    Elem_141684850* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141684850* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141684850(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141684850* lifo = static_cast<hkLifoAllocator_141684850*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141684850))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141684850* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141684850*>(cur);
        } else {
            mem = static_cast<Elem_141684850*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141684850() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141684850* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141684850))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141684850* lifo = static_cast<hkLifoAllocator_141684850*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141684850*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141684850)));
        }
    }
};

struct Ray_141684850 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141684850 {
    void* collector;
    uint64_t pad08;
    Ray_141684850 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141684850
void hkcdTreeQueries_rayCast_141684850(const void* tree, const Ray_141684850& ray, void* collector) {
    Wrapper_141684850 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_141684850 stack(0x40);
    hkcdTreeQueries_unary_6(tree, &stack, &w);
}
}   // namespace f4m_141684850

// @f4 0x141684c50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpExternMeshShapeInterna   hkcdtreequeries.inl:84
namespace f4m_141684c60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141684c60 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141684c60 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141684c60*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141684c60 { uint8_t data[48]; };

struct DynamicStack_141684c60 {
    Slot_141684c60* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141684c60* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141684c60(int32_t cap);
    __forceinline ~DynamicStack_141684c60();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141684c60 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141684c60* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141684c60* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141684c60(hkLifoAllocator_141684c60* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141684c60(hkLifoAllocator_141684c60* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141684c60::DynamicStack_141684c60(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141684c60* alloc = (hkLifoAllocator_141684c60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141684c60) + 0x7f) & ~0x7f;
    Slot_141684c60* p = (Slot_141684c60*)FastBlockAlloc_141684c60(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141684c60::~DynamicStack_141684c60() {
    Slot_141684c60* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141684c60) + 0x7f) & ~0x7f;
    hkLifoAllocator_141684c60* alloc = (hkLifoAllocator_141684c60*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141684c60(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141684c60));
    }
}

extern "C" void hkcdTreeQueries_unary(const void* tree, DynamicStack_141684c60& stack, void* query);

// src: PC_PDB_2019 0x141684c60
void unary_141684c60(const void* tree, void* query) {
    DynamicStack_141684c60 stack(64);
    hkcdTreeQueries_unary(tree, stack, query);
}
}   // namespace f4m_141684c60

// @f4 0x141684d80
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShap   hkcdtreequeries.inl:84
namespace f4m_141684d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141684d90 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141684d90 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141684d90*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141684d90 { uint8_t data[48]; };

struct DynamicStack_141684d90 {
    Slot_141684d90* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141684d90* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141684d90(int32_t cap);
    __forceinline ~DynamicStack_141684d90();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141684d90 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141684d90* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141684d90* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141684d90(hkLifoAllocator_141684d90* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141684d90(hkLifoAllocator_141684d90* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141684d90::DynamicStack_141684d90(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141684d90* alloc = (hkLifoAllocator_141684d90*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141684d90) + 0x7f) & ~0x7f;
    Slot_141684d90* p = (Slot_141684d90*)FastBlockAlloc_141684d90(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141684d90::~DynamicStack_141684d90() {
    Slot_141684d90* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141684d90) + 0x7f) & ~0x7f;
    hkLifoAllocator_141684d90* alloc = (hkLifoAllocator_141684d90*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141684d90(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141684d90));
    }
}

extern "C" void hkcdTreeQueries_unary_2(const void* tree, DynamicStack_141684d90& stack, void* query);

// src: PC_PDB_2019 0x141684d90
void unary_141684d90(const void* tree, void* query) {
    DynamicStack_141684d90 stack(64);
    hkcdTreeQueries_unary_2(tree, stack, query);
}
}   // namespace f4m_141684d90

// @f4 0x141684eb0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpExternMeshShap   hkcdtreequeries.inl:84
namespace f4m_141684ec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141684ec0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141684ec0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141684ec0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141684ec0 { uint8_t data[48]; };

struct DynamicStack_141684ec0 {
    Slot_141684ec0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141684ec0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141684ec0(int32_t cap);
    __forceinline ~DynamicStack_141684ec0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141684ec0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141684ec0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141684ec0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141684ec0(hkLifoAllocator_141684ec0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141684ec0(hkLifoAllocator_141684ec0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141684ec0::DynamicStack_141684ec0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141684ec0* alloc = (hkLifoAllocator_141684ec0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141684ec0) + 0x7f) & ~0x7f;
    Slot_141684ec0* p = (Slot_141684ec0*)FastBlockAlloc_141684ec0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141684ec0::~DynamicStack_141684ec0() {
    Slot_141684ec0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141684ec0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141684ec0* alloc = (hkLifoAllocator_141684ec0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141684ec0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141684ec0));
    }
}

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_141684ec0& stack, void* query);

// src: PC_PDB_2019 0x141684ec0
void unary_141684ec0(const void* tree, void* query) {
    DynamicStack_141684ec0 stack(64);
    hkcdTreeQueries_unary_3(tree, stack, query);
}
}   // namespace f4m_141684ec0

// @f4 0x141685110
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpExternMeshShape   hkcdtreequeries.inl:84
namespace f4m_141685120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141685120 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141685120 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141685120*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141685120 { uint8_t data[48]; };

struct DynamicStack_141685120 {
    Slot_141685120* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141685120* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141685120(int32_t cap);
    __forceinline ~DynamicStack_141685120();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141685120 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141685120* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141685120* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141685120(hkLifoAllocator_141685120* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141685120(hkLifoAllocator_141685120* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141685120::DynamicStack_141685120(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141685120* alloc = (hkLifoAllocator_141685120*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141685120) + 0x7f) & ~0x7f;
    Slot_141685120* p = (Slot_141685120*)FastBlockAlloc_141685120(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141685120::~DynamicStack_141685120() {
    Slot_141685120* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141685120) + 0x7f) & ~0x7f;
    hkLifoAllocator_141685120* alloc = (hkLifoAllocator_141685120*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141685120(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141685120));
    }
}

extern "C" void hkcdTreeQueries_unary_5(const void* tree, DynamicStack_141685120& stack, void* query);

// src: PC_PDB_2019 0x141685120
void unary_141685120(const void* tree, void* query) {
    DynamicStack_141685120 stack(64);
    hkcdTreeQueries_unary_5(tree, stack, query);
}
}   // namespace f4m_141685120

// @f4 0x141688260
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpExternMeshShapeInternal   hkcdtreequeries.inl:84
namespace f4m_141688270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141688270 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141688270 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141688270*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141688270 { uint8_t data[48]; };

struct DynamicStack_141688270 {
    Slot_141688270* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141688270* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141688270(int32_t cap);
    __forceinline ~DynamicStack_141688270();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141688270 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141688270* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141688270* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141688270(hkLifoAllocator_141688270* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141688270(hkLifoAllocator_141688270* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141688270::DynamicStack_141688270(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141688270* alloc = (hkLifoAllocator_141688270*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141688270) + 0x7f) & ~0x7f;
    Slot_141688270* p = (Slot_141688270*)FastBlockAlloc_141688270(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141688270::~DynamicStack_141688270() {
    Slot_141688270* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141688270) + 0x7f) & ~0x7f;
    hkLifoAllocator_141688270* alloc = (hkLifoAllocator_141688270*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141688270(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141688270));
    }
}

extern "C" void hkcdTreeQueries_unary_6(const void* tree, DynamicStack_141688270& stack, void* query);

// src: PC_PDB_2019 0x141688270
void unary_141688270(const void* tree, void* query) {
    DynamicStack_141688270 stack(64);
    hkcdTreeQueries_unary_6(tree, stack, query);
}
}   // namespace f4m_141688270

// @f4 0x141688390
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdStaticTree::DefaultTreeStorage6,hknpExternMeshShapeInternals::ShapeCastQueryScaled>   hkcdtreequeries.inl:84
namespace f4m_1416883a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1416883a0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1416883a0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1416883a0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1416883a0 { uint8_t data[48]; };

struct DynamicStack_1416883a0 {
    Slot_1416883a0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1416883a0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1416883a0(int32_t cap);
    __forceinline ~DynamicStack_1416883a0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1416883a0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1416883a0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1416883a0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1416883a0(hkLifoAllocator_1416883a0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1416883a0(hkLifoAllocator_1416883a0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1416883a0::DynamicStack_1416883a0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1416883a0* alloc = (hkLifoAllocator_1416883a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1416883a0) + 0x7f) & ~0x7f;
    Slot_1416883a0* p = (Slot_1416883a0*)FastBlockAlloc_1416883a0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1416883a0::~DynamicStack_1416883a0() {
    Slot_1416883a0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1416883a0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1416883a0* alloc = (hkLifoAllocator_1416883a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1416883a0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1416883a0));
    }
}

extern "C" void hkcdTreeQueries_unary_7(const void* tree, DynamicStack_1416883a0& stack, void* query);

// src: PC_PDB_2019 0x1416883a0
void unary_1416883a0(const void* tree, void* query) {
    DynamicStack_1416883a0 stack(64);
    hkcdTreeQueries_unary_7(tree, stack, query);
}
}   // namespace f4m_1416883a0

// @f4 0x1416884c0
// hkcdSimdTreeUtils::updateNmp<1>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416884d0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfda0;

// src: PC_PDB_2019 0x1416884d0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416884d0
template <>
void hkcdSimdTreeUtils::updateNmp<1>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfda0);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace f4m_1416884d0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688750
// hkcdSimdTreeUtils::updateNmp<2>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_141688760 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd90;

// src: PC_PDB_2019 0x141688760
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688760
template <>
void hkcdSimdTreeUtils::updateNmp<2>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd90);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141688760
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416889e0
// hkcdSimdTreeUtils::updateNmp<3>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416889f0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd80;

// src: PC_PDB_2019 0x1416889f0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416889f0
template <>
void hkcdSimdTreeUtils::updateNmp<3>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd80);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_1416889f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688c70
// hkcdSimdTreeUtils::updateNmp<4>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_141688c80 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd70;

// src: PC_PDB_2019 0x141688c80
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688c80
template <>
void hkcdSimdTreeUtils::updateNmp<4>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd70);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141688c80
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688f00
// hkcdSimdTreeUtils::updateNmp<5>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_141688f10 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd60;

// src: PC_PDB_2019 0x141688f10
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688f10
template <>
void hkcdSimdTreeUtils::updateNmp<5>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd60);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141688f10
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689190
// hkcdSimdTreeUtils::updateNmp<6>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416891a0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd50;

// src: PC_PDB_2019 0x1416891a0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416891a0
template <>
void hkcdSimdTreeUtils::updateNmp<6>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd50);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_1416891a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689420
// hkcdSimdTreeUtils::updateNmp<7>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_141689430 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd40;

// src: PC_PDB_2019 0x141689430
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689430
template <>
void hkcdSimdTreeUtils::updateNmp<7>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd40);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141689430
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416896b0
// hkcdSimdTreeUtils::updateNmp<8>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416896c0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd30;

// src: PC_PDB_2019 0x1416896c0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416896c0
template <>
void hkcdSimdTreeUtils::updateNmp<8>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd30);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_1416896c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689940
// hkcdSimdTreeUtils::updateNmp<9>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_141689950 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd20;

// src: PC_PDB_2019 0x141689950
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689950
template <>
void hkcdSimdTreeUtils::updateNmp<9>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd20);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141689950
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689bd0
// hkcdSimdTreeUtils::updateNmp<10>   hkcdsimdtree.inl:180
#pragma push_macro("g_vectorfConstants")
namespace f4m_141689be0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd10;

// src: PC_PDB_2019 0x141689be0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689be0
template <>
void hkcdSimdTreeUtils::updateNmp<10>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd10);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141689be0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141689e70
// hkcdSimdTreeUtils::updateNmp<11>   hkcdsimdtree.inl:180
namespace f4m_141689e80 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd00;

// src: PC_PDB_2019 0x141689e80
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141689e80
template <>
void hkcdSimdTreeUtils::updateNmp<11>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd00);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace f4m_141689e80

// @f4 0x14168a100
// hkcdSimdTreeUtils::updateNmp<12>   hkcdsimdtree.inl:180
namespace f4m_14168a110 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfcf0;

// src: PC_PDB_2019 0x14168a110
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp_14168a110(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x14168a110
template <>
void hkcdSimdTreeUtils::updateNmp_14168a110<13>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfcf0);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace f4m_14168a110

// @f4 0x14168a390
// hkcdSimdTreeUtils::updateNmp<13>   hkcdsimdtree.inl:180
namespace f4m_14168a3a0 {
#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfce0;

// src: PC_PDB_2019 0x14168a3a0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x14168a3a0
template <>
void hkcdSimdTreeUtils::updateNmp<13>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfce0);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace f4m_14168a3a0

// @f4 0x14168a620
// hkcdSimdTreeUtils::updateNmp<14>   hkcdsimdtree.inl:180
namespace f4m_14168a630 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

#define g_vectorfConstants g_vectorfConstants_f
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfcd0;

// src: PC_PDB_2019 0x14168a630
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp_14168a630(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x14168a630
template <>
void hkcdSimdTreeUtils::updateNmp_14168a630<13>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfcd0);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace f4m_14168a630

// @f4 0x14168a8b0
// hkcdSimdTreeUtils::updateNmp<15>   hkcdsimdtree.inl:180
namespace f4m_14168a8c0 {
// src: PC_PDB_2019 0x14168a8c0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_4[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmpImpl(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	void updateNmp(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp);

	template <>
	void updateNmp<15>(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmpImpl<15>(node, query, nmp);
	}
}
}   // namespace f4m_14168a8c0

// @f4 0x14168c690
// hkcdSimdTreeUtils::updateNmpAndPush<11>   hkcdsimdtree.inl:357
namespace f4m_14168c6a0 {
// src: PC_PDB_2019 0x14168c6a0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_4[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmpImpl(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	unsigned int updateNmpAndPush(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp);

	template <>
	unsigned int updateNmpAndPush<11>(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmpImpl<15 ^ 11>(node, query, nmp);
		if (11 & 1) { *stack++ = node->getChildData<0>(); }
		if (11 & 2) { *stack++ = node->getChildData<1>(); }
		if (11 & 4) { *stack++ = node->getChildData<2>(); }
		if (11 & 8) { *stack++ = node->getChildData<3>(); }
		return *--stack;
	}
}
}   // namespace f4m_14168c6a0

// @f4 0x14168c960
// hkcdSimdTreeUtils::updateNmpAndPush<12>   hkcdsimdtree.inl:357
namespace f4m_14168c970 {
// src: PC_PDB_2019 0x14168c970
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_4[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmpImpl(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	unsigned int updateNmpAndPush(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp);

	template <>
	unsigned int updateNmpAndPush<12>(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmpImpl<15 ^ 12>(node, query, nmp);
		if (12 & 1) { *stack++ = node->getChildData<0>(); }
		if (12 & 2) { *stack++ = node->getChildData<1>(); }
		if (12 & 4) { *stack++ = node->getChildData<2>(); }
		if (12 & 8) { *stack++ = node->getChildData<3>(); }
		return *--stack;
	}
}
}   // namespace f4m_14168c970

// @f4 0x14168cc20
// hkcdSimdTreeUtils::updateNmpAndPush<13>   hkcdsimdtree.inl:357
namespace f4m_14168cc30 {
// src: PC_PDB_2019 0x14168cc30
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_4[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmpImpl(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	unsigned int updateNmpAndPush(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp);

	template <>
	unsigned int updateNmpAndPush<13>(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmpImpl<15 ^ 13>(node, query, nmp);
		if (13 & 1) { *stack++ = node->getChildData<0>(); }
		if (13 & 2) { *stack++ = node->getChildData<1>(); }
		if (13 & 4) { *stack++ = node->getChildData<2>(); }
		if (13 & 8) { *stack++ = node->getChildData<3>(); }
		return *--stack;
	}
}
}   // namespace f4m_14168cc30

// @f4 0x14168cef0
// hkcdSimdTreeUtils::updateNmpAndPush<14>   hkcdsimdtree.inl:357
namespace f4m_14168cf00 {
// src: PC_PDB_2019 0x14168cf00
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_4[64]; }
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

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
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }
	};
	struct TransposedAabb : hkcdFourAabb {};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	template <int MASK>
	__forceinline void updateNmpImpl(
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		if (MASK != 0)
		{
			hkVector4f dxMin; dxMin.setSub(node->m_lx, query->m_hx);
			hkVector4f dxMax; dxMax.setSub(node->m_hx, query->m_lx);
			hkVector4f dyMin; dyMin.setSub(node->m_ly, query->m_hy);
			hkVector4f dyMax; dyMax.setSub(node->m_hy, query->m_ly);
			hkVector4f dzMin; dzMin.setSub(node->m_lz, query->m_hz);
			hkVector4f dzMax; dzMax.setSub(node->m_hz, query->m_lz);

			const hkVector4f zero = hkVector4f::getZero();
			hkVector4f dx; dx.setMin(zero, dxMax); dx.setMax(dx, dxMin);
			hkVector4f dy; dy.setMin(zero, dyMax); dy.setMax(dy, dyMin);
			hkVector4f dz; dz.setMin(zero, dzMax); dz.setMax(dz, dzMin);

			hkVector4fComparison sx = dx.lessZero();
			hkVector4fComparison sy = dy.lessZero();
			hkVector4fComparison sz = dz.lessZero();

			hkVector4f dx2; dx2.setMul(dx, dx);
			hkVector4f dy2; dy2.setMul(dy, dy);
			hkVector4f dz2; dz2.setMul(dz, dz);

			hkVector4f posMax; posMax.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
			hkVector4f negMax; negMax.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

			hkVector4f infX; infX.setSelect(sx, negMax, posMax);
			hkVector4f infY; infY.setSelect(sy, negMax, posMax);
			hkVector4f infZ; infZ.setSelect(sz, negMax, posMax);

			hkVector4f planeX; planeX.setSelect(sx, query->m_lx, query->m_hx); planeX.add(dx);
			hkVector4f planeY; planeY.setSelect(sy, query->m_ly, query->m_hy); planeY.add(dy);
			hkVector4f planeZ; planeZ.setSelect(sz, query->m_lz, query->m_hz); planeZ.add(dz);

			hkVector4fComparison ignore; ignore.set<(hkVector4ComparisonMask::Mask)(~MASK & 15)>();

			hkVector4fComparison notMaxX;
			notMaxX.setOr(dx2.less(dy2), dx2.less(dz2));
			notMaxX.setOr(notMaxX, ignore);

			hkVector4fComparison notMaxY;
			notMaxY.setOr(dy2.less(dx2), dy2.less(dz2));
			notMaxY.setOr(notMaxY, ignore);

			hkVector4fComparison notMaxZ;
			notMaxZ.setOr(dz2.less(dx2), dz2.less(dy2));
			notMaxZ.setOr(notMaxZ, ignore);

			planeX.setSelect(notMaxX, infX, planeX);
			planeY.setSelect(notMaxY, infY, planeY);
			planeZ.setSelect(notMaxZ, infZ, planeZ);

			hkVector4f p1X; p1X.setSelect(sx, posMax, negMax);
			hkVector4f p1Y; p1Y.setSelect(sy, posMax, negMax);
			hkVector4f p1Z; p1Z.setSelect(sz, posMax, negMax);

			hkVector4f loX; loX.setMin(planeX, p1X);
			hkVector4f loY; loY.setMin(planeY, p1Y);
			hkVector4f loZ; loZ.setMin(planeZ, p1Z);

			hkVector4f hiX; hiX.setMax(planeX, p1X);
			hkVector4f hiY; hiY.setMax(planeY, p1Y);
			hkVector4f hiZ; hiZ.setMax(planeZ, p1Z);

			nmp->m_lx.setMax(loX, nmp->m_lx);
			nmp->m_ly.setMax(loY, nmp->m_ly);
			nmp->m_lz.setMax(loZ, nmp->m_lz);

			nmp->m_hx.setMin(hiX, nmp->m_hx);
			nmp->m_hy.setMin(hiY, nmp->m_hy);
			nmp->m_hz.setMin(hiZ, nmp->m_hz);
		}
	}

	template <int MASK>
	unsigned int updateNmpAndPush(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp);

	template <>
	unsigned int updateNmpAndPush<14>(
		unsigned int*& stack,
		const hkcdSimdTree::Node* node,
		const hkcdSimdTree::TransposedAabb* __restrict query,
		hkcdSimdTree::TransposedAabb* __restrict nmp)
	{
		updateNmpImpl<15 ^ 14>(node, query, nmp);
		if (14 & 1) { *stack++ = node->getChildData<0>(); }
		if (14 & 2) { *stack++ = node->getChildData<1>(); }
		if (14 & 4) { *stack++ = node->getChildData<2>(); }
		if (14 & 8) { *stack++ = node->getChildData<3>(); }
		return *--stack;
	}
}
}   // namespace f4m_14168cf00

// @f4 0x14168d300
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::Tree<hkcdDynamicTree::DynamicStorage32>   hkcddynamictree.h:109
namespace f4m_14168d310 {
// src: PC_PDB_2019 0x14168d310

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static inline hkMemoryAllocator& get() {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    inline void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdDynamicTree {

    struct Codec32 {
        char pad[48];
    };

    struct DynamicStorage32 {
        hkArray<Codec32> m_nodes;
        unsigned int m_firstFree;

        inline DynamicStorage32() : m_firstFree(0) {}

        inline void clear() {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
    };

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_root;
        unsigned int m_path;
        unsigned int m_pad;

        Tree();
        inline void clear() {
            Storage::clear();
            m_path = 0;
            m_root = 0;
            m_numLeaves = 0;
        }
    };

    template <>
    Tree<DynamicStorage32>::Tree() {
        clear();
    }
}
}   // namespace f4m_14168d310

// @f4 0x14168d3f0
// hkArray<hkAabb,hkContainerTempAllocator>::hkArray<hkAabb,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_14168d400 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_14168d400()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element_14168d400 {
    char bytes[0x20];
};

struct Array_14168d400 {
    Element_14168d400* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14168d400 (hkArray<hkAabb,hkContainerTempAllocator>::hkArray<hkAabb,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_14168d400* hkArray_ctor(Array_14168d400* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_14168d400* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_14168d400);
        data = (Element_14168d400*)getAllocator_14168d400().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_14168d400);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_14168d400

// @f4 0x14168d5d0
// hknpExternMeshShapeBuildContext::hknpExternMeshShapeBuildContext
namespace f4m_14168d5e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

extern unsigned char DAT_142dbdf48[];
extern unsigned char DAT_142dbfde0[];
void hkcdSimdTree_clear(Object2*);

Object* hknpExternMeshShapeBuildContext_ctor(Object* apArg1)
{
    apArg1->m10 = 1;
    (&apArg1->m18)[0] = 0x20;
    apArg1->m8 = 0;
    apArg1->m1c = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m0 = DAT_142dbfde0;
    Object2* sub = (Object2*)&apArg1->m30;
    sub->m0 = DAT_142dbdf48;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m14 = 0x80000000;
    hkcdSimdTree_clear(sub);
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_14168d5e0

// @f4 0x14168d6e0
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>::~DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
namespace f4m_14168d6f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d6f0)

struct hkMemoryAllocator_14168d6f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168d6f0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d6f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d6f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d6f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d6f0<Elem_14168d6f0>;
}   // namespace f4m_14168d6f0

// @f4 0x14168d740
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::~DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
namespace f4m_14168d750 {
class hkContainerHeapAllocator
{
public:
    struct Allocator
    {
        virtual ~Allocator() {}
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkcdDynamicTree
{
struct AnisotropicMetric
{
};

struct CodecRawUint
{
    unsigned int bits[12];
};

template <int N, typename Metric, typename Codec>
struct DynamicStorage;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : public AnisotropicMetric
{
    ~DynamicStorage();

    hkArray<CodecRawUint, hkContainerHeapAllocator> m_nodes;
    unsigned int m_firstFree;
};
}

// src: PC_PDB_2019 0x14168d750
hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::~DynamicStorage()
{
    m_nodes.m_size = 0;
    if (m_nodes.m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_nodes.m_data, (m_nodes.m_capacityAndFlags & 0x3fffffff) * 48);
    }
    m_nodes.m_data = nullptr;
    m_nodes.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14168d750

// @f4 0x14168d7a0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::~Tree<hkcdDynamicTree::DynamicStorage32>
namespace f4m_14168d7b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d7b0)

struct hkMemoryAllocator_14168d7b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168d7b0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d7b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d7b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d7b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d7b0<Elem_14168d7b0>;
}   // namespace f4m_14168d7b0

// @f4 0x14168d800
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14168d810 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d810)

struct hkMemoryAllocator_14168d810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168d810 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d810() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d810*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d810<Elem_14168d810>;
}   // namespace f4m_14168d810

// @f4 0x14168d860
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14168d870 {
// src: PC_PDB_2019 0x141572400 (twin 0x14168d870)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14168d870 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14168d870 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

    ~InnerArr_14168d870() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d870*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14168d870 {
    InnerArr_14168d870* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d870();
};

hkArray_14168d870::~hkArray_14168d870() {
    InnerArr_14168d870* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14168d870();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14168d870*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14168d870)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14168d870

// @f4 0x14168d920
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask,hkContainerHeapAllocator   hkarray.inl:533
namespace f4m_14168d930 {
// src: PC_PDB_2019 0x14168d930
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14168d930
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArrOut<Elem_14168d930, hkContainerHeapAllocator>::~hkArrOut();
}   // namespace f4m_14168d930

// @f4 0x14168d9e0
// hkArray<hkAabb,hkContainerTempAllocator>::~hkArray<hkAabb,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_14168d9f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168d9f0)

struct hkMemoryAllocator_14168d9f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14168d9f0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14168d9f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d9f0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d9f0<Elem_14168d9f0>;
}   // namespace f4m_14168d9f0

// @f4 0x14168da70
// hkInplaceArray<unsigned int,64,hkContainerHeapAllocator>::~hkInplaceArray<unsigned int,64,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_14168da80 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14168da80

// @f4 0x14168dad0
// hkcdSimdTree::BuildContext::~BuildContext   hkcdsimdtree.h:183
namespace f4m_14168dae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142dbfdc8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkcdSimdTree_BuildContext_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dbfdc8;
    int value = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace f4m_14168dae0

// @f4 0x14168db40
// hkcdDynamicTree::DynamicStorage32::~DynamicStorage32
namespace f4m_14168db50 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168db50)

struct hkMemoryAllocator_14168db50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168db50 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168db50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168db50() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168db50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168db50<Elem_14168db50>;
}   // namespace f4m_14168db50

// @f4 0x14168dba0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::~SAHBin
namespace f4m_14168dbb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dbb0)

struct hkMemoryAllocator_14168dbb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168dbb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_14168dbb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168dbb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168dbb0<Elem_14168dbb0>;
}   // namespace f4m_14168dbb0

// @f4 0x14168dc00
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::~SAHTask
namespace f4m_14168dc10 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dc10)

struct hkMemoryAllocator_14168dc10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168dc10 {
    uint32_t f;
};

template <typename T>
struct hkArray_14168dc10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168dc10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168dc10<Elem_14168dc10>;
}   // namespace f4m_14168dc10

// @f4 0x14168dce0
// hknpExternMeshShapeData::~hknpExternMeshShapeData   hknpexternmeshshapeinternals.h:50
namespace f4m_14168dcf0 {
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dbdf48[];
extern unsigned char DAT_142dbfdf8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct Object2
{
    virtual void vf0(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct hkBaseObject
{
    void* vftable;

    void destroyBase()
    {
        ((void**)this)[0] = DAT_142c4a7c0;
    }
};

template<int Stride>
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void destroy()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(m_data, (m_capacityAndFlags & 0x3fffffff) * Stride);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkcdSimdTree : hkBaseObject
{
    hkArray<0x70> m_nodes;

    void destroy()
    {
        ((void**)this)[0] = DAT_142dbdf48;
        m_nodes.destroy();
        destroyBase();
    }
};

struct hknpExternMeshShapeData : hkBaseObject
{
    uint8_t pad08[0x8];
    hkArray<6> m_triangles;
    uint8_t pad20[0x20];
    hkcdSimdTree m_tree;
    Object2* m_mesh;

    void hknpExternMeshShapeData_dtor();
};

void hknpExternMeshShapeData::hknpExternMeshShapeData_dtor()
{
    ((void**)this)[0] = DAT_142dbfdf8;
    if (m_mesh != 0)
    {
        m_mesh->vf0(1);
    }
    m_tree.destroy();
    m_triangles.destroy();
    destroyBase();
}
}   // namespace f4m_14168dcf0

// @f4 0x14168ddb0
// hknpExternMeshShapeBuildContext::operator new   hknpexternmeshshapeinternals.h:29
namespace f4m_14168ddc0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpExternMeshShapeBuildContext_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace f4m_14168ddc0

// @f4 0x14168dde0
// hknpExternMeshShapeData::operator new   hknpexternmeshshapeinternals.h:45
namespace f4m_14168ddf0 {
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

void hknpExternMeshShapeData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14168ddf0

// @f4 0x14168de10
// hkcdSimdTree::BuildContext::operator delete   hkcdsimdtree.h:177
namespace f4m_14168de20 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdSimdTree_BuildContext_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_14168de20

// @f4 0x14168de50
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::operator delete   hkcddynamictree.h:425
namespace f4m_14168de60 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void Tree_SAHBin_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_14168de60

// @f4 0x14168de90
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::operator delete   hkcddynamictree.h:405
namespace f4m_14168dea0 {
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

void Tree_SAHTask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_14168dea0

// @f4 0x14168ded0
// hknpExternMeshShapeBuildContext::operator delete   hknpexternmeshshapeinternals.h:29
namespace f4m_14168dee0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask_14168dee0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_14168dee0
{
    uint8_t unk00[0x58];
    DeferredTask_14168dee0* unk58;
};

void hknpExternMeshShapeBuildContext_op_delete(DeferredTask_14168dee0* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext_14168dee0* context = (ThreadContext_14168dee0*)tls;
    DeferredTask_14168dee0* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_14168dee0*, DeferredTask_14168dee0*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_14168dee0

// @f4 0x14168df10
// hknpExternMeshShapeData::operator delete   hknpexternmeshshapeinternals.h:45
namespace f4m_14168df20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpExternMeshShapeData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14168df20

// @f4 0x14168df60
// hkArray<unsigned int,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_14168df70 {
// Havok container allocator: a hkMemoryAllocator with buffer helpers.
struct hkContainerHeapAllocatorAllocator {
    virtual ~hkContainerHeapAllocatorAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkContainerHeapAllocatorAllocator hkContainerHeapAllocator_s_alloc;

inline hkContainerHeapAllocatorAllocator& ContainerHeapAllocator() { return hkContainerHeapAllocator_s_alloc; }

template <typename T>
inline void hkArrayUtilCopy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

struct hkArrayUint {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    unsigned int* m_data;       // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkArrayUint& hkArray_op_assign(const hkArrayUint& a);
};

// src: PC_PDB_2019 0x14168df70
// hkArray<unsigned int, hkContainerHeapAllocator>::operator=
hkArrayUint& hkArrayUint::hkArray_op_assign(const hkArrayUint& a)
{
    const int capacity = getCapacity();
    if (capacity < a.m_size) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            ContainerHeapAllocator().bufFree(m_data, capacity * sizeof(unsigned int));
        }
        int n = a.m_size * sizeof(unsigned int);
        m_data = static_cast<unsigned int*>(ContainerHeapAllocator().bufAlloc(n));
        m_capacityAndFlags = n / (int)sizeof(unsigned int);
    }
    m_size = a.m_size;
    hkArrayUtilCopy(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_14168df70

// @f4 0x14168e010
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::operator=
namespace f4m_14168e020 {
class Object_14168eb90;

extern Object_14168eb90 hkContainerHeapAllocator_s_alloc;

class Allocator_14168e020 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* byteSize);
    virtual void unk20(void* block, int32_t byteSize);
};

static inline Allocator_14168e020* GlobalAllocator_14168e020()
{
    return reinterpret_cast<Allocator_14168e020*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

struct Object_14168e020 {
    uint32_t* data;          
    int32_t count;           
    int32_t capacity;        
    int32_t unk10;           
    int32_t unk14;           
};

Object_14168e020* Tree_SAHTask_op_assign(Object_14168e020* destination, const Object_14168e020* source)
{
    int32_t available = destination->capacity & 0x3fffffff;
    if (available < source->count) {
        if (destination->capacity >= 0)
            GlobalAllocator_14168e020()->unk20(destination->data, available * 4);

        int32_t byteSize = source->count * 4;
        destination->data = static_cast<uint32_t*>(GlobalAllocator_14168e020()->unk18(&byteSize));
        destination->capacity = byteSize / 4;
    }

    int32_t count = source->count;
    uint32_t* destinationData = destination->data;
    destination->count = count;
    uint32_t* sourceData = source->data;
    for (int32_t i = 0; i < count; ++i)
        destinationData[i] = sourceData[i];
    destination->unk10 = source->unk10;
    destination->unk14 = source->unk14;
    return destination;
}
}   // namespace f4m_14168e020

// @f4 0x14168e190
// hkcdSimdTree::BuildContext::`scalar deleting destructor'
namespace f4m_14168e1a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdSimdTree_BuildContext_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14168e1a0(void* self, uint32_t flags) {
    hkcdSimdTree_BuildContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_14168e1a0

// @f4 0x14168e1e0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin::`scalar deleting destructor'
namespace f4m_14168e1f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_14168e1f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace f4m_14168e1f0

// @f4 0x14168e260
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask::`scalar deleting destructor'
namespace f4m_14168e270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_14168e270(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_14168e270

// @f4 0x14168e2e0
// hknpExternMeshShapeBuildContext::`scalar deleting destructor'
namespace f4m_14168e2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpExternMeshShapeBuildContext_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14168e2f0(void* self, uint32_t flags) {
    hknpExternMeshShapeBuildContext_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace f4m_14168e2f0

// @f4 0x14168e330
// hknpExternMeshShapeData::`scalar deleting destructor'
namespace f4m_14168e340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpExternMeshShapeData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14168e340(hkObj* self, uint32_t flags) {
    hknpExternMeshShapeData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14168e340

// @f4 0x14168e390
// hkArrayBase<unsigned int>::_append   hkarray.inl:406
namespace f4m_14168e3a0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x14168e3a0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned int>::_append(hkMemoryAllocator& alloc, const unsigned int* a, int numtoinsert);
}   // namespace f4m_14168e3a0

// @f4 0x14168e430
// hkArrayBase<hkcdSimdTree::Node>::_append   hkarray.inl:406
namespace f4m_14168e440 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkcdSimdTree { struct __declspec(align(16)) Node { float m[28]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_14168e440(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkcdSimdTree::Node>::_append_14168e440(hkMemoryAllocator& alloc, const hkcdSimdTree::Node* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkcdSimdTree::Node* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkcdSimdTree::Node(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_14168e440

// @f4 0x14168e510
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14168e520 {
// src: PC_PDB_2019 0x14168e520

struct hkMemoryAllocator_14168e520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14168e520 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14168e520(hkArrayBase_14168e520* self, hkMemoryAllocator_14168e520* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14168e520

// @f4 0x14168e560
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14168e570 {
// src: PC_PDB_2019 0x141571400 (twin 0x14168e570)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14168e570 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14168e570 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t f[6];

    ~Elem_14168e570() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168e570*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_14168e570 {
    Elem_14168e570* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(hkMemoryAllocator_14168e570& alloc) {
        Elem_14168e570* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_14168e570();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_14168e570)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_14168e570(hkArrayBase_14168e570* a, hkMemoryAllocator_14168e570& alloc) {
    a->hkArrayBase_clearAndDeallocate(alloc);
}
}   // namespace f4m_14168e570

// @f4 0x14168e630
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14168e640 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14168e640
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            unsigned int                             unk10;
            unsigned int                             unk14;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_14168e640

// @f4 0x14168e700
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy   hkarray.inl:351
namespace f4m_14168e710 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14168e710
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree { 
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

template hkcdDynamicTree::CodecRawUint* hkArrayBase<hkcdDynamicTree::CodecRawUint>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14168e710

// @f4 0x14168e770
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_pushBack   hkarray.inl:274
namespace f4m_14168e780 {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdStaticTree
{
    struct DynamicStorage6;
    struct Codec3Axis6;

    template <class Storage>
    struct Tree
    {
        typedef __m128 Vec16;

        __declspec(align(16)) struct NodeContext
        {
            Vec16 m_part0;
            Vec16 m_part1;
            unsigned int m_e;
            __declspec(align(16)) const Codec3Axis6* m_node;
        };
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x14168e780
template <>
void hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_pushBack(hkMemoryAllocator& alloc, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& t)
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeContext));
    }
    NodeContext* dest = m_data + m_size;
    dest->m_part0 = t.m_part0;
    dest->m_part1 = t.m_part1;
    dest->m_e = t.m_e;
    dest->m_node = t.m_node;
    ++m_size;
}
}   // namespace f4m_14168e780

// @f4 0x14168e7e0
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_reserve   hkarray.inl:76
namespace f4m_14168e7f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};

void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void* hkArrayBase_reserve(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg4)
    {
        hkArrayUtil_reserve(apArg2, apArg3, apArg1, (apArg4 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg4), 0x30);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_14168e7f0

// @f4 0x14168e830
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::_reserve   hkarray.inl:76
namespace f4m_14168e840 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14168e840 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e840
template <>
hkResult hkArrayBase<Elem_14168e840>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14168e840)));
    }
    return hkResult(0);
}
}   // namespace f4m_14168e840

// @f4 0x14168e880
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::_reserve   hkarray.inl:76
namespace f4m_14168e890 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14168e890 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14168e890
template <>
hkResult hkArrayBase<Elem_14168e890>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14168e890)));
    }
    return hkResult(0);
}
}   // namespace f4m_14168e890

// @f4 0x14168e8d0
// hkArrayBase<hkcdDynamicTree::CodecRawUint>::_reserveExactly   hkarray.inl:65
namespace f4m_14168e8e0 {
struct HashSlot_14168e8e0
{
    uint32_t value;
};

struct HashTable_14168e8e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14168e8e0* slot, void* key, HashTable_14168e8e0* table, int capacity, int mode);

HashSlot_14168e8e0* hkArrayBase_reserveExactly(HashTable_14168e8e0* table, HashSlot_14168e8e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14168e8e0

// @f4 0x14168ea60
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::allocateNode   hkcddynamictreestorages.h:190
namespace f4m_14168ea70 {
namespace hkcdDynamicTree {

struct AnisotropicMetric {};

struct CodecRawUint {
    uint32_t m_next;
    uint32_t m_pad[11];
};

template <class T, class Allocator>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacity;
};

template <int N, class Metric, class Codec>
struct DynamicStorage;

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : AnisotropicMetric {
    hkArray<CodecRawUint, int> m_nodes;
    uint32_t m_firstFree;

    uint32_t allocateNode();
};

}

struct hkResult {
    int m_value;
};

extern "C" hkResult hkcdDynamicTree_DynamicStorage_reserveNodes(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>* storage, hkResult* result, int count);

// src: PC_PDB_2019 0x14168ea70
uint32_t hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::allocateNode()
{
    hkResult reserveResult;
    if (m_firstFree == 0)
        hkcdDynamicTree_DynamicStorage_reserveNodes(this, &reserveResult, 1);

    int newNode = static_cast<int>(m_firstFree);
    m_firstFree = m_nodes.m_data[newNode].m_next;
    return static_cast<uint32_t>(newNode);
}
}   // namespace f4m_14168ea70

// @f4 0x14168eb80
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::clear   hkcddynamictree.h:126
namespace f4m_14168eb90 {
class Object_14168eb90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_14168eb90 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer_14168eb90 {
    void* data;
    uint32_t field08;
    int32_t count;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t unk1c;
    uint32_t field20;
};

void hkcdDynamicTree_Tree_clear(RecordBuffer_14168eb90* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        Object_14168eb90* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->field10 = 0;
    *(uint64_t*)&buffer->unk1c = 0;
    buffer->field18 = 0;
}
}   // namespace f4m_14168eb90

// @f4 0x14168ebf0
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::clear   hkarray.inl:90
namespace f4m_14168ec00 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x14168ec00
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStorage32AGE>
    struct Tree : public DynamicStorage32AGE
    {
        typedef typename DynamicStorage32AGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>::clear();
}   // namespace f4m_14168ec00

// @f4 0x14168ec90
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::clear   hkarray.inl:90
namespace f4m_14168eca0 {
// src: PC_PDB_2019 0x14168eca0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct MinMaxLevel_14168eca0
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14168eca0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel_14168eca0>;
}   // namespace f4m_14168eca0

// @f4 0x14168ed20
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14168ed30 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168ed30)

struct hkMemoryAllocator_14168ed30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14168ed30 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168ed30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168ed30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ed30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168ed30<Elem_14168ed30>;
}   // namespace f4m_14168ed30

// @f4 0x14168ed80
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14168ed90 {
// src: PC_PDB_2019 0x141572400 (twin 0x14168ed90)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_14168ed90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14168ed90 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

    ~InnerArr_14168ed90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ed90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14168ed90 {
    InnerArr_14168ed90* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168ed90();
};

hkArray_14168ed90::~hkArray_14168ed90() {
    InnerArr_14168ed90* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14168ed90();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14168ed90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14168ed90)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14168ed90

// @f4 0x14168ee40
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14168ee50 {
// src: PC_PDB_2019 0x14168ee50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14168ee50
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x14168ee50
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrOut<Elem_14168ee50, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14168ee50

// @f4 0x14168ef00
// hkArray<hkAabb,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14168ef10 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168ef10)

struct hkMemoryAllocator_14168ef10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14168ef10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14168ef10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168ef10*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168ef10<Elem_14168ef10>;
}   // namespace f4m_14168ef10

// @f4 0x14168ef60
// hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount   hkcdsimdtree.inl:495
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14168ef70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Number of bits set in a 4-bit comparison mask.
extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];

namespace hkcdSimdTreeUtils
{
	// Sorts the keys in decreasing order and applies the same permutation to the values.
	__forceinline void sort(hkVector4f& keys, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
	{
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XXZZ>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::YYWW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::YXWZ>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::YXWZ>(vIn);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, vIn);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYXY>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::ZWZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::ZWXY>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::ZWXY>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
		{
			hkVector4f a; a.setPermutation<hkVectorPermutation::XYYW>(keys);
			hkVector4f b; b.setPermutation<hkVectorPermutation::XZZW>(keys);
			const hkVector4fComparison swap = a.less(b);
			hkVector4f sk; sk.setPermutation<hkVectorPermutation::XZYW>(keys);
			hkIntVector sv; sv.setPermutation<hkVectorPermutation::XZYW>(*vOut);
			keys.setSelect(swap, sk, keys);
			vOut->setSelect(swap, sv, *vOut);
		}
	}

	struct CompactAndCount_GenericSimd
	{
		static int compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut);
	};
}

// Moves the selected lanes of vIn to the front of vOut, keeping their order, and returns how many there are.
// src: PC_PDB_2019 0x14168ef70
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(hkVector4fComparisonParameter comp, hkIntVectorParameter vIn, hkIntVector* __restrict vOut)
{
	hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
	keys.zeroIfFalse(comp);
	sort(keys, vIn, vOut);
	return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
}
}   // namespace f4m_14168ef70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14168f080
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::compactIndices   hkcddynamictree.inl:820
namespace f4m_14168f090 {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14168f090 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkcdDynamicTree_Tree_copyTo(uint8_t*, uint8_t*);
void hkArray_swap_2(uint8_t*, uint8_t*);

void hkcdDynamicTree_Tree_compactIndices(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    uint32_t t1;
    if ((*(uint32_t*)(self + 0x20) != 0)) {
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint64_t*)((uint8_t*)l38) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
        *(uint64_t*)((uint8_t*)l38 + 0x1c) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x18) = 0;
        *(uint32_t*)((uint8_t*)l38 + 0xc) = 0x80000000u;
        hkcdDynamicTree_Tree_copyTo(self, ((uint8_t*)l38));
        hkArray_swap_2(((uint8_t*)l38), self);
        t0 = *(uint32_t*)((uint8_t*)l38 + 0x10);
        *(uint32_t*)((uint8_t*)l38 + 0x10) = ((uint32_t*)(self + 0x10))[0];
        t1 = *(uint32_t*)((uint8_t*)l38 + 0xc);
        *(uint32_t*)(self + 0x10) = t0;
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint32_t*)(self + 0x20) = 1;
        if (((int32_t)t1 >= 0)) {
            ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)hkContainerHeapAllocator_s_alloc + 0x20))(hkContainerHeapAllocator_s_alloc, *(uint64_t*)((uint8_t*)l38), (((t1 & 0x3fffffff) + ((t1 & 0x3fffffff) * 2)) * 16));
        }
    }
}
}   // namespace f4m_14168f090

// @f4 0x14168f150
// hkArrayBase<unsigned int>::copyFromArray   hkarray.inl:119
namespace f4m_14168f160 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x14168f160
template <>
hkArrayBase<unsigned int>& hkArrayBase<unsigned int>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned int>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned int>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned int>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_14168f160

// @f4 0x14168f2a0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::exchange   hkcddynamictreestorages.h:146
namespace f4m_14168f2b0 {
extern void hkArray_swap_2(void);

void hkcdDynamicTree_DynamicStorage_exchange(int64_t argument1,int64_t argument2)
{
  uint32_t value1;

  hkArray_swap_2();
  value1 = *(uint32_t *)(argument1 + 0x10);
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument2 + 0x10) = value1;
  return;
}
}   // namespace f4m_14168f2b0

// @f4 0x14168f2d0
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_14168f2e0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree { 
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14168f2e0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdDynamicTree::CodecRawUint* hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_14168f2e0

// @f4 0x14168f990
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::internalInsert   hkcddynamictree.inl:1067
namespace f4m_14168f9a0 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
        explicit MetricData(const hkAabb &box) {
            m_center.setAdd(box.m_min, box.m_max);
            m_extent.setSub(box.m_max, box.m_min);
        }
    };
    template <class Codec>
    int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                     const Codec *__restrict b) const {
        hkVector4f cx, cy, ex, ey;
        const hkAabb ax = a->m_aabb, ay = b->m_aabb;
        ax.getCenter2(cx);
        ax.getExtents(ex);
        ay.getCenter2(cy);
        ay.getExtents(ey);
        cx.sub(leaf.m_center);
        ex.add(leaf.m_extent);
        cy.sub(leaf.m_center);
        ey.add(leaf.m_extent);
        return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()) >
               (cy.lengthSquared<3>() * ey.horizontalAdd<3>());
    }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    NodeId m_firstFree;
    hkResult reserveNodes(int count);
    NodeId allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        NodeId result = m_firstFree;
        m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
        return result;
    }
    Codec &node(NodeId id) { return m_nodes.begin()[id]; }
    NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    NodeId m_root;

  protected:
    void internalInsert(NodeId, NodeId);
};
// src: PC_PDB_2019 0x14168f9a0
template <> void Tree<DynamicStorage32>::internalInsert(NodeId leafIndex, NodeId insertionPoint) {
    hkAabb bounds;
    bounds.m_min = node(leafIndex).m_aabb.m_min;
    bounds.m_max = node(leafIndex).m_aabb.m_max;
    NodeId root = insertionPoint;
    if (root) {
        NodeId branch = allocateNode();
        Node *sibling = &node(root);
        Node *parent = &node(branch);
        NodeId left;
        while ((left = sibling->m_children[0]) != 0) {
            Node *children[2] = {&node(left), &node(sibling->m_children[1])};
            sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
            AnisotropicMetric::MetricData metric(bounds);
            sibling = children[metricSelect(metric, children[0], children[1]) != 0];
        }
        NodeId parentId = id(parent);
        if (sibling->m_parent) {
            NodeId old = sibling->m_parent;
            node(old).m_children[node(old).m_children[1] == id(sibling)] = parentId;
        } else {
            m_root = parentId;
        }
        parent->m_parent = sibling->m_parent;
        parent->m_children[0] = id(sibling);
        parent->m_children[1] = leafIndex;
        sibling->m_parent = parentId;
        node(leafIndex).m_parent = parentId;
        const hkAabb siblingBounds = sibling->m_aabb;
        parent->m_aabb.setUnion(siblingBounds, bounds);
    } else {
        m_root = leafIndex;
        node(leafIndex).m_parent = 0;
    }
}
}
}   // namespace f4m_14168f9a0

// @f4 0x14168fc40
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::internalInsert   hkcddynamictree.inl:1075
namespace f4m_14168fc50 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }
		__forceinline hkBool32 isInternal() const { return m_children[0]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<unsigned int>
	{
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.dot<3>(cx) * ex.horizontalAdd<3>()).isGreater(cy.dot<3>(cy) * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(unsigned int i) { return m_nodes.begin()[i]; }
		__forceinline unsigned int getIndex(const Node* n) const { return (unsigned int)(n - m_nodes.begin()); }
		__forceinline unsigned int allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const unsigned int newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const unsigned int*>(&m_nodes[newNode]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		unsigned int m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		__forceinline void replaceChild(unsigned int parent, unsigned int child, unsigned int newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).m_children[1] == child, newChild);
		}
	protected:
		void internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb);

	public:
		unsigned int m_numLeaves;
		unsigned int m_path;
		unsigned int m_root;
	};

	// src: PC_PDB_2019 0x14168fc50
	template <>
	void Tree<DynamicStorage32>::internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &getNode(allocateNode());
			Node* sibling = &getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					sibling = children[metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const unsigned int newParentIndex = getIndex(newParent);
			if (sibling->m_parent)
			{
				replaceChild(sibling->m_parent, getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->m_parent);
			newParent->setChild(0, getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace f4m_14168fc50

// @f4 0x141690010
// hkcdSimdTree::BuildContext::onBuildHierarchy   hkcdsimdtree.h:187
namespace f4m_141690020 {
// src: PC_PDB_2019 (hkcdSimdTree), 48-byte build context
class hkcdSimdTree {
public:
    class BuildContext {
    public:
        virtual void onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes);
    };
};

// src: PC_PDB_2019 0x141690020
void hkcdSimdTree::BuildContext::onBuildHierarchy(bool multithreaded, int numBranches, int reservedNodes)
{
}
}   // namespace f4m_141690020

// @f4 0x141690020
// hkcdSimdTreeUtils::overlaps_aabb_1v4   hkcdsimdtree.inl:479
namespace f4m_141690030 {
// src: reasoned
struct Boxes4 {
    __m128 minX, maxX, minY, maxY, minZ, maxZ;  // src: reasoned
};

// src: reasoned
struct Mask4 {
    __m128 mask;  // src: reasoned
};

// src: reasoned
Mask4 hkcdSimdTreeUtils_overlaps_aabb_1v4(const Boxes4& a, const Boxes4& b) {
    __m128 x = _mm_and_ps(_mm_cmple_ps(a.minX,b.maxX), _mm_cmple_ps(b.minX,a.maxX));
    __m128 y = _mm_and_ps(_mm_cmple_ps(a.minY,b.maxY), _mm_cmpge_ps(a.maxY,b.minY));
    __m128 z = _mm_and_ps(_mm_cmple_ps(a.minZ,b.maxZ), _mm_cmpge_ps(a.maxZ,b.minZ));
    Mask4 r;
    r.mask = _mm_and_ps(_mm_and_ps(x, y), z);
    return r;
}
}   // namespace f4m_141690030

// @f4 0x141690070
// hkArrayBase<unsigned int>::popBack   hkarray.inl:266
namespace f4m_141690080 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
void hkArrayBase_popBack(UnknownRecord* record, int value)
{
    record->unk08 -= value;
}
}   // namespace f4m_141690080

// @f4 0x141690080
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::popBack   hkarray.inl:266
namespace f4m_141690090 {
class hkMemoryAllocator
{
public:
    virtual void allocatorFn0();
    virtual void allocatorFn1();
    virtual void allocatorFn2();
    virtual void allocatorFn3();
    virtual void deallocate(void* ptr, int numBytes);
};

extern char hkContainerHeapAllocator_s_alloc[8];

template <class Element, class Allocator>
class hkArray
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            ((hkMemoryAllocator*)(void*)hkContainerHeapAllocator_s_alloc)->deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(Element));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkcdDynamicTree
{
    struct DynamicStorage32
    {
    };

    template <class Storage>
    class Tree
    {
    public:
        struct SAHTask
        {
            hkArray<int, DynamicStorage32> m_children;
            char m_padding[8];
        };
    };
}

namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141690090
template <>
void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>::popBack(int numToRemove)
{
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask SAHTask;
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove);
    m_size -= numToRemove;
}
}   // namespace f4m_141690090

// @f4 0x141690130
// hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> >::processLeaf   hknpexternmeshshapeinternals.h:157
namespace f4m_141690140 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141690140
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> >::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    return processLeaf(leaf.m_node->getData());
}
}   // namespace f4m_141690140

// @f4 0x141690350
// hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> >::processLeaf   hknpexternmeshshapeinternals.h:102
namespace f4m_141690360 {
// Leaf pass of the AABB overlap query over an extern mesh shape: it turns the leaf shape key of the
// dynamic tree into a full shape key and records that key when the collision filter lets the pair through.

// src: reasoned use as a prefix mask table indexed by the prefix length.
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;
class hknpWorld;
struct hknpBodyIdPair;
class hknpShape;
class hknpExternMeshShapeGeometry;
class hknpShapeTagCodec;
class hknpCollisionFilter;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;

namespace hknpCollisionQueryType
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
}

// src: reasoned layout and names. The invalid material index is 0xFFFF.
struct hknpMaterialId
{
    unsigned short m_value;
};

// Material, collision filter and user data of a query.  // src: reasoned layout and names
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

// The shape keys a shape sits at.  // src: reasoned layout and names
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    static __forceinline unsigned int makeKey(int keyInPath, int numKeyBits)
    {
        const size_t shift = sizeof(unsigned int) * CHAR_BIT - numKeyBits;
        return ((static_cast<unsigned int>(keyInPath) + 1) << shift) - 1;
    }
};

// Where a query's shape sits in the shape hierarchy.  // src: reasoned layout and names
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};

// What a query runs with: the dispatcher and the codec that decodes mesh shape tags.  // src: reasoned layout and names
struct hknpCollisionQueryContext
{
    const void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

// A collision query: its filter and the filter data of the querying shape.  // src: reasoned layout and names
struct hknpCollisionQuery
{
    hkRefPtr<hknpCollisionFilter> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

// The mesh geometry of an extern mesh shape.  // src: reasoned layout and names
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
    virtual bool isMutable() const;
};

// Turns a mesh shape tag into the filter data of the child shape it names.  // src: reasoned layout and names
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                                           const hknpShape* shape, hknpQueryFilterData* filterData);
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                        const hknpShape* rootShape, const hknpShape* shape, unsigned int shapeKey,
                        const hknpShape* contextShape, hknpQueryFilterData* filterData) const;
};

// A shape of the collide mesh: only the width of its shape keys is read here.  // src: reasoned layout and names
class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    const hkReferencedObject* m_properties;

    __forceinline unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

// src: reasoned names for the composite and mesh storage.
class hknpCompositeShape : public hknpShape
{
public:
    unsigned int m_shapeTagCodecInfo;
    hkArray<unsigned int> m_edgeWeldingMap;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hkAabb m_aabb;
    const hknpExternMeshShapeGeometry* m_geometry;
};

// Decides whether two shapes may collide.  // src: reasoned layout and names
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;

        __forceinline FilterInput() {}

        // Q14: The constructor assigns the input members in source order.
        __forceinline FilterInput(const hknpQueryFilterData& filterData,
                                  const hknpShapeQueryInfo& shapeInfo,
                                  unsigned int shapeKey, const hknpShape* parentShape)
        {
            m_filterData.m_materialId = filterData.m_materialId;
            m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            m_filterData.m_userData = filterData.m_userData;
            m_body = shapeInfo.m_body;
            m_rootShape = shapeInfo.m_rootShape;
            m_shapeKey = shapeKey;
            m_shape = nullptr;
            m_parentShape = parentShape;
        }
    };

    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* bodyPairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool isSupportShape,
                                    const FilterInput& shapeA, const FilterInput& shapeB) const;
};

// src: PC_PDB_2019 0x141690360
struct hknpExternMeshShapeInternals
{
    struct BaseQuery
    {
        const hknpExternMeshShape* m_targetShape;
    };

    template <typename Collector>
    struct AabbOverlaps : public BaseQuery
    {
        unsigned int processLeaf(int leafShapeKey);

        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        Collector* m_collector;
    };
};

// src: PC_PDB_2019 0x141690360
template<>
unsigned int hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >::processLeaf(int leafShapeKey)
{
    // Q14: Keep the target shape and its query info in separate locals.
    const hknpShapeQueryInfo* targetShapeInfo = this->m_targetShapeInfo;
    const hknpExternMeshShape* targetShape = this->m_targetShape;
    const int numUsedKeyBits = targetShapeInfo->m_shapeKeyPath.m_size + targetShape->getNumShapeKeyBits();
    const unsigned int targetShapeKey =
        (targetShapeInfo->m_shapeKeyPath.m_key & hknpShapeKeyPath_usedBitsMaskTable[targetShapeInfo->m_shapeKeyPath.m_size])
        | hknpShapeKeyPath::makeKey(leafShapeKey, numUsedKeyBits);

    if (this->m_queryContext->m_shapeTagCodec != nullptr)
    {
        // The codec fills in the filter data of the child shape the mesh tag names.
        hknpQueryFilterData targetChildShapeFilterData = *this->m_targetShapeFilterData;

        unsigned short targetShapeTag = this->m_targetShape->m_geometry->getTriangleShapeTag(leafShapeKey);

        this->m_shapeTagCodec->decode(targetShapeTag,
                                      hknpCollisionQueryType::QUERY_AABB,
                                      this->m_targetShapeInfo->m_body,
                                      this->m_targetShapeInfo->m_rootShape,
                                      this->m_targetShape,
                                      targetShapeKey,
                                      nullptr,
                                      &targetChildShapeFilterData);

        if (this->m_query->m_filter != nullptr)
        {
            // Q14: Initialize the query filter data before copying its fields.
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData.m_collisionFilterInfo = 0;
            shapeFilterInputA.m_filterData.m_userData = 0;
            shapeFilterInputA.m_filterData.m_materialId.m_value = 0xFFFF;
            shapeFilterInputA.m_filterData.m_materialId = this->m_query->m_filterData.m_materialId;
            shapeFilterInputA.m_filterData.m_collisionFilterInfo = this->m_query->m_filterData.m_collisionFilterInfo;
            unsigned __int64 queryUserData = this->m_query->m_filterData.m_userData;
            shapeFilterInputA.m_filterData.m_userData = queryUserData;
            shapeFilterInputA.m_body = this->m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = this->m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = this->m_queryShapeInfo->m_parentShape;
            unsigned int queryShapeKey = this->m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape = nullptr;
            shapeFilterInputA.m_shapeKey = queryShapeKey;

            const hknpCollisionFilter::FilterInput shapeFilterInputB(
                targetChildShapeFilterData, *this->m_targetShapeInfo, targetShapeKey, this->m_targetShape);

            if (!this->m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                                                            shapeFilterInputA, shapeFilterInputB))
            {
                return 1;
            }
        }
    }

    this->m_collector->pushBack(targetShapeKey);

    return 1;
}
}   // namespace f4m_141690360

// @f4 0x141690510
// hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf   hknpexternmeshshapeinternals.h:157
namespace f4m_141690520 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141690520
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    return processLeaf(leaf.m_node->getData());
}
}   // namespace f4m_141690520

// @f4 0x141690850
// hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf   hknpexternmeshshapeinternals.h:102
namespace f4m_141690860 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeaf(int triangleIndex);

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141690860
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(int triangleIndex)
{
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    if (m_queryContext->m_shapeTagCodec)
    {
        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
        const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
            m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData = m_query->m_filterData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            shapeFilterInputA.m_shape = 0;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData = targetShapeFilterData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = 0;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return 1;
            }
        }

        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
            targetShapeFilterData, m_collector);
    }
    else
    {
        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
    }
    return 1;
}
}   // namespace f4m_141690860

// @f4 0x141690b30
// hknpExternMeshShapeInternals::RayCastQuery::processLeaf   hknpexternmeshshapeinternals.h:318
namespace f4m_141690b40 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  void processLeaf(const LeafContext &leaf, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
// src: PC_PDB_2019 0x141690b40
void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(
    const LeafContext &leaf, const hkcdRay &ray) {
  const unsigned leafData = leaf.m_node->getData();
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = DAT_142cbf224;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}
}   // namespace f4m_141690b40

// @f4 0x141690fe0
// hknpExternMeshShapeInternals::RayCastQuery::processLeaf   hknpexternmeshshapeinternals.h:236
namespace f4m_141690ff0 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    // The triangle normal, as hkVector4Util::setNormalOfTriangle computes it; the game's cross product multiplies
    // the shuffled second edge by the first (the shared header has the operands the other way round).
    hkVector4f ba; ba.setSub(b, a);
    hkVector4f ca; ca.setSub(c, a);
    {
      const hkQuadFloat32 cross0 = _mm_mul_ps(_mm_shuffle_ps(ca.m_quad, ca.m_quad, 0xc9), ba.m_quad);
      const hkQuadFloat32 cross1 = _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(ba.m_quad, ba.m_quad, 0xc9));
      const hkQuadFloat32 diff = _mm_sub_ps(cross0, cross1);
      normal.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  void processLeaf(int leafShapeKey, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
// src: PC_PDB_2019 0x141690ff0
void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(int leafShapeKey,
                                                             const hkcdRay &ray) {
  const unsigned leafData = leafShapeKey;
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = DAT_142cbf224;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}
}   // namespace f4m_141690ff0

// @f4 0x141691480
// hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf   hknpexternmeshshapeinternals.h:524
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141691490 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
    void* m_pad08;
};

struct ShapeCastQueryBase : public BaseQuery
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};
}

// src: PC_PDB_2019 0x141691490
void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
{
    const hkUint32 triangleIndex = leaf.m_node->getData();
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hkVector4f vertices[3];
    m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);

    hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
    targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

    hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = m_shape;
    targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

    if (m_queryContext->m_shapeTagCodec)
    {
        const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
            &targetChildShapeFilterData);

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
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = targetTriangleShape;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return;
            }
        }
    }

    m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
        targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector,
        m_startCollector);
}
}   // namespace f4m_141691490
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416918a0
// hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf   hknpexternmeshshapeinternals.h:465
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416918b0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416918b0
class hknpBody;
class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionDispatchType { enum Enum { CONVEX = 0 }; };
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

template<class T> class hkRelArray {
public:
    unsigned short m_size;
    unsigned short m_offset;
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum { IS_CONVEX = 1 };
    hkFlags<FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};
class hknpConvexShape : public hknpShape {
public: __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face;
    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:

};
template<class T> class hknpSparseCompactMap {
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual bool isMutable() const;
    virtual void getTriangleVertices(int key,hkVector4f* vertices) const = 0;
    virtual unsigned short getTriangleShapeTag(int key) const = 0;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};
struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(0xffffffff),m_size(0) {}
    unsigned int makeKey(unsigned int key,int bits) const {
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | (((key+1) << (sizeof(unsigned int)*8-(m_size+bits)))-1);
    }
    void appendSubKey(unsigned int key,int bits) {
        m_key = makeKey(key,bits);
        m_size += bits;
    }
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
    void operator=(const hknpShapeQueryInfo& other) {
        m_body=other.m_body; m_rootShape=other.m_rootShape; m_parentShape=other.m_parentShape;
        m_shapeKeyPath=other.m_shapeKeyPath; m_shapeToWorld=other.m_shapeToWorld;
        m_shapeKeyMask=0; m_shapeIsScaled=other.m_shapeIsScaled; m_shapeScaleMode=other.m_shapeScaleMode;
        m_shapeScale=other.m_shapeScale; m_shapeScaleOffset=other.m_shapeScaleOffset;
        m_shapeConvexRadius=other.m_shapeConvexRadius;
    }
};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() : hkHandle(65535) {} };
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
    void operator=(const hknpQueryFilterData& x) {
        m_materialId=x.m_materialId; m_collisionFilterInfo=x.m_collisionFilterInfo; m_userData=x.m_userData;
    }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const class hknpWorld&,struct hknpBodyIdPair*,int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const = 0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
    virtual void decode(unsigned short,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,const hknpShape*,unsigned int,const hknpShape*,hknpQueryFilterData*) const = 0;
};
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase {
public:
    void castShape(hknpCollisionQueryContext*,const hknpShapeCastQuery&,const hknpShapeQueryInfo&,const hknpShape*,const hknpQueryFilterData&,const hknpShapeQueryInfo&,const hkTransformf&,bool,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
    void processLeaf(int leafShapeKey);
};
}
void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(int leafShapeKey) {
    unsigned int targetShapeKey=m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hkVector4f vertices[3];
    m_targetShape->getGeometry()->getTriangleVertices(leafShapeKey,vertices);
    vertices[0].setInt24W(0); vertices[1].setInt24W(1); vertices[2].setInt24W(2);
    hknpTriangleShape* targetTriangleShape=m_queryContext->m_targetTriangle;
    {
        hkcdVertex* storedVertices = targetTriangleShape->m_vertices.begin();
        hkVector4f* planes = targetTriangleShape->m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1],vertices[0]);
        ac.setSub(vertices[2],vertices[0]);
        plane.setCross(ab,ac);
        hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(inverseLength);
        static_cast<hkVector4f&>(storedVertices[0]) = vertices[0];
        static_cast<hkVector4f&>(storedVertices[1]) = vertices[1];
        static_cast<hkVector4f&>(storedVertices[2]) = vertices[2];
        static_cast<hkVector4f&>(storedVertices[3]) = vertices[0];
        storedVertices[0].setInt24W(0);
        storedVertices[1].setInt24W(1);
        storedVertices[2].setInt24W(2);
        storedVertices[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
    targetTriangleShape->m_convexRadius=m_targetShape->m_convexRadius;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo=*m_targetShapeInfo;
    targetShapeInfo.m_parentShape=m_targetShape;
    targetShapeInfo.m_shapeKeyPath.appendSubKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hknpQueryFilterData targetChildShapeFilterData=*m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
        unsigned short targetShapeTag=m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);
        m_targetShapeTagCodec->decode(targetShapeTag,hknpCollisionQueryType::SHAPE_CAST,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,m_targetShape,targetShapeKey,targetTriangleShape,&targetChildShapeFilterData);
        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData=m_query->m_filterData;
            shapeFilterInputA.m_body=m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape=m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape=m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape=m_query->m_shape;
            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData=targetChildShapeFilterData;
            shapeFilterInputB.m_body=m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape=m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape=m_targetShape;
            shapeFilterInputB.m_shapeKey=targetShapeKey;
            shapeFilterInputB.m_shape=targetTriangleShape;
            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,!m_queryAndTargetSwapped,shapeFilterInputA,shapeFilterInputB)) return;
        }
    }
    m_queryContext->m_dispatcher->castShape(m_queryContext,*m_query,*m_queryShapeInfo,targetTriangleShape,targetChildShapeFilterData,targetShapeInfo,m_queryToMesh,m_queryAndTargetSwapped,m_collector,m_startCollector);
}

static_assert(sizeof(hknpShape)==48,"Shape size");
static_assert(sizeof(hknpConvexShape)==64,"Convex shape size");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"Polytope shape size");
static_assert(sizeof(hknpTriangleShape)==80,"Triangle shape size");
static_assert(offsetof(hknpConvexShape,m_vertices)==48,"Vertices offset");
static_assert(offsetof(hknpConvexPolytopeShape,m_planes)==64,"Planes offset");
static_assert(sizeof(hknpCompositeShape)==96,"Composite shape size");
static_assert(sizeof(hknpExternMeshShape)==112,"Mesh shape size");
static_assert(offsetof(hknpExternMeshShape,m_geometry)==96,"Geometry offset");
static_assert(sizeof(hknpShapeKeyPath)==8,"Key path size");
static_assert(sizeof(hknpShapeQueryInfo)==96,"Shape query info size");
static_assert(sizeof(hknpQueryFilterData)==16,"Query filter data size");
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56,"Filter input size");
static_assert(sizeof(hknpCollisionQueryContext)==40,"Query context size");
static_assert(offsetof(hknpShapeCastQuery,m_shape)==32,"Query shape offset");
static_assert(sizeof(hknpExternMeshShapeInternals::ShapeCastQueryBase)==160,"Leaf query size");
}   // namespace f4m_1416918b0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141691cb0
// hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processLeaf   hknpexternmeshshapeinternals.h:545
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141691cc0 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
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
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST
    };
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
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
    void* m_pad08;
};

struct ShapeCastQueryBase : public BaseQuery
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf);

    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
};

struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
{
    void processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray);
};
}

// src: PC_PDB_2019 0x141691cc0
void hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processLeaf(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, const hkcdRay& ray)
{
    const hkUint32 triangleIndex = leaf.m_node->getData();
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hkVector4f vertices[3];
    m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);

    hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
    targetTriangleShape->m_convexRadius = m_shape->m_convexRadius;

    hknpShapeQueryInfo targetChildShapeInfo(*m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = m_shape;
    targetChildShapeInfo.m_shapeKeyPath.appendSubKey(triangleIndex, m_shape->m_numShapeKeyBits);

    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

    if (m_queryContext->m_shapeTagCodec)
    {
        const hkUint16 targetShapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
        m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_shape, shapeKey, targetTriangleShape,
            &targetChildShapeFilterData);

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
            shapeFilterInputB.m_parentShape = m_shape;
            shapeFilterInputB.m_shapeKey = shapeKey;
            shapeFilterInputB.m_shape = targetTriangleShape;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped,
                    shapeFilterInputA, shapeFilterInputB))
            {
                return;
            }
        }
    }

    m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetTriangleShape,
        targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector,
        m_startCollector);
}
}   // namespace f4m_141691cc0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416920d0
// hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> >::processLeafNmp   hknpexternmeshshapeinternals.h:152
namespace f4m_1416920e0 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb);

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            m_collector->pushBack(shapeKey);
        }
        else
        {
            m_collector->pushBack(shapeKey);
        }
        return 1;
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x1416920e0
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> >::processLeafNmp(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb)
{
    return processLeaf(leaf);
}
}   // namespace f4m_1416920e0

// @f4 0x1416922f0
// hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeafNmp   hknpexternmeshshapeinternals.h:152
namespace f4m_141692300 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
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
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    // The game keeps both filter inputs on 16-byte slots (HK_ALIGN16).
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    const Mesh* m_mesh;
};

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
public:
    Codec3Axis6* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hknpExternMeshShapeInternals
{
template <typename COLLECTOR>
struct AabbOverlaps
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb);

    __forceinline hkUint32 processLeaf(int triangleIndex)
    {
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_targetShapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, 0, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    return 1;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
                targetShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
        }
        return 1;
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    const hknpExternMeshShape* m_shape;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141692300
template <>
hkUint32 hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeafNmp(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf, hkAabb* nmpAabb)
{
    return processLeaf(leaf);
}
}   // namespace f4m_141692300

// @f4 0x141692830
// hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processSimdTreeLeaf   hknpexternmeshshapeinternals.h:164
namespace f4m_141692840 {
// Mask of the shape-key bits a key path of the given length has already used.
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;
class hknpShapeKeyMask;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
};

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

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
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyId;

// The body members this query reads; the rest of the layout is not needed here.
// src: PDB 1.10.155
class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

// src: PDB 1.10.155
class hknpCollisionFilter : public hkReferencedObject
{
public:
    // Both filter inputs sit on 16-byte stack slots.
    struct __declspec(align(16)) FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

// src: PDB 1.10.155
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo,
        hknpMaterialId* materialId, hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

// src: PDB 1.10.155
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155
struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

// src: PDB 1.10.155
struct hknpCollisionResult
{
    // src: PDB 1.10.155
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult* hit) = 0;
    virtual bool hasHit() = 0;
    virtual int getNumHits() = 0;
    virtual const hknpCollisionResult* getHits() = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155
template <typename TYPE>
struct hknpSparseCompactMap;

// src: PDB 1.10.155
template <>
struct hknpSparseCompactMap<hkUint16>
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<hkUint16, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
    virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    virtual bool isMutable() const = 0;
};

// src: PDB 1.10.155
class hknpExternMeshShape : public hknpCompositeShape
{
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const void* m_boundingVolumeData;
};

namespace hknpExternMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseQuery
{
    const hknpExternMeshShape* m_targetShape;
};

// src: PDB 1.10.155
template <typename COLLECTOR>
struct AabbOverlaps : BaseQuery
{
    void processSimdTreeLeaf(hkUint32 leafData);

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(&hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(&hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    COLLECTOR* m_collector;
};
}

// src: PC_PDB_2019 0x141692840
template <>
void hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processSimdTreeLeaf(hkUint32 leafData)
{
    const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(leafData, m_targetShape->m_numShapeKeyBits);

    if (m_queryContext->m_shapeTagCodec)
    {
        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
        const hkUint16 shapeTag = m_targetShape->m_geometry->getTriangleShapeTag(leafData);
        m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
            m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, 0, &targetShapeFilterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryFilterInput;
            queryFilterInput.m_filterData = m_query->m_filterData;
            queryFilterInput.m_body = m_queryShapeInfo->m_body;
            queryFilterInput.m_rootShape = m_queryShapeInfo->m_rootShape;
            queryFilterInput.m_parentShape = m_queryShapeInfo->m_parentShape;
            queryFilterInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryFilterInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetFilterInput;
            targetFilterInput.m_filterData = targetShapeFilterData;
            targetFilterInput.m_body = m_targetShapeInfo->m_body;
            targetFilterInput.m_rootShape = m_targetShapeInfo->m_rootShape;
            targetFilterInput.m_parentShape = m_targetShape;
            targetFilterInput.m_shapeKey = shapeKey;
            targetFilterInput.m_shape = 0;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                    queryFilterInput, targetFilterInput))
            {
                return;
            }
        }

        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_query->m_filterData,
            targetShapeFilterData, m_collector);
    }
    else
    {
        addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, shapeKey, m_collector);
    }
}
}   // namespace f4m_141692840

// @f4 0x141692b00
// hknpExternMeshShapeInternals::RayCastQuery::processSimdTreeLeaf   hknpexternmeshshapeinternals.h:324
namespace f4m_141692b10 {
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id;
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { RAY_CAST = 1 };
}
struct hknpShapeKeyPath {

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const class hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  class hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUlong m_userData;
  class hkRefCountedProperties *m_properties;
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
protected:
  __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
protected:
  hkRelArray<hkVector4f> m_planes;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    // The triangle normal, as hkVector4Util::setNormalOfTriangle computes it; the game's cross product multiplies
    // the shuffled second edge by the first (the shared header has the operands the other way round).
    hkVector4f ba; ba.setSub(b, a);
    hkVector4f ca; ca.setSub(c, a);
    {
      const hkQuadFloat32 cross0 = _mm_mul_ps(_mm_shuffle_ps(ca.m_quad, ca.m_quad, 0xc9), ba.m_quad);
      const hkQuadFloat32 cross1 = _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(ba.m_quad, ba.m_quad, 0xc9));
      const hkQuadFloat32 diff = _mm_sub_ps(cross0, cross1);
      normal.m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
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

struct hknpExternMeshShapeGeometry : hkReferencedObject {
  virtual int getNumTriangles() const;
  virtual void getTriangleVertices(int index, hkVector4f *vertices) const;
  virtual unsigned short getTriangleShapeTag(int index) const;
};
class hknpExternMeshShape : public hknpShape {
public:
  char m_compositeData[0x38];
  const hknpExternMeshShapeGeometry *m_geometry;
};
namespace hkcdRayQueryFlags {
enum Enum { DEFAULT = 0 };
}
struct hkcdRayCastResult {
  unsigned m_value;
  hkcdRayCastResult(unsigned value) : m_value(value) {}
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  hkFlags<hkcdRayQueryFlags::Enum, unsigned> m_flags;
};
namespace hkcdRayCastTriangle {
hkcdRayCastResult safeUsingDynamicTolerance(
    const hkcdRay &, const hkVector4f &, const hkVector4f &, const hkVector4f &,
    hkFlags<hkcdRayQueryFlags::Enum, unsigned>, hkSimdFloat32 &, hkVector4f &);
}
// The rotation call passes the destination vector as its first argument.
extern void hkVector4f_setRotatedDir(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
// The position transform passes the destination vector as its first argument.
extern void hkVector4f_setTransformedPos(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern const float DAT_142cbf224;
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3], m_hiData;
  hkUint16 m_loData;
  unsigned getData() const { return (unsigned(m_hiData) << 16) | m_loData; }
};
class DynamicStorage6;
template <class Storage> struct Tree {
  struct NodeContext {
    hkAabb m_bounds;
    hkVector4f m_extent;
    const Codec3Axis6 *m_node;
  };
  template <class Query>
  void processLeaf(Query &query, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext
    LeafContext;

namespace hknpExternMeshShapeInternals {
struct BaseQuery {
  const hknpExternMeshShape *m_targetShape;
};
struct RayCastQuery : BaseQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpRayCastQuery *m_query;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hknpCollisionQueryCollector *m_collector;
  __forceinline void processLeaf(int leafShapeKey, const hkcdRay &ray);
  bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay &ray);
};
} // namespace hknpExternMeshShapeInternals
__forceinline void hknpExternMeshShapeInternals::RayCastQuery::processLeaf(int leafShapeKey,
                                                             const hkcdRay &ray) {
  const unsigned leafData = leafShapeKey;
  const hknpShapeKeyPath &path = m_targetShapeInfo->m_shapeKeyPath;
  const int bits = path.m_size + m_targetShape->m_numShapeKeyBits;
  const unsigned targetShapeKey =
      (((unsigned(leafData) + 1) << (sizeof(path.m_key) * 8 - bits)) - 1) |
      (hknpShapeKeyPath_usedBitsMaskTable[path.m_size] & path.m_key);
  struct TriangleVertices {
    hkVector4f points[3];
  };
  TriangleVertices triangle;
  m_targetShape->m_geometry->getTriangleVertices(leafData, triangle.points);
  hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
  if (m_queryContext->m_shapeTagCodec) {
    hknpTriangleShape *targetTriangleShape = m_queryContext->m_targetTriangle;
    targetTriangleShape->_setVertices(triangle.points[0], triangle.points[1],
                                      triangle.points[2]);
    const hknpExternMeshShape &meshShape = *m_targetShape;
    const float &radius = meshShape.m_convexRadius;
    targetTriangleShape->m_convexRadius = radius;
    const hknpExternMeshShapeGeometry *mesh = meshShape.m_geometry;
    unsigned short targetShapeTag = mesh->getTriangleShapeTag(leafData);
    m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::RAY_CAST,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape, m_targetShape,
                            targetShapeKey, targetTriangleShape,
                            &targetChildShapeFilterData);
    if (m_query->m_filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData = m_query->m_filterData;
      shapeFilterInputA.m_body = 0;
      shapeFilterInputA.m_rootShape = 0;
      shapeFilterInputA.m_parentShape = 0;
      shapeFilterInputA.m_shapeKey = ~0u;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData = targetChildShapeFilterData;
      shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = m_targetShape;
      shapeFilterInputB.m_shapeKey = targetShapeKey;
      shapeFilterInputB.m_shape = targetTriangleShape;
      if (!m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
  hkVector4f normal;
  hkcdRayCastResult hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
      ray, triangle.points[0], triangle.points[1], triangle.points[2],
      m_query->m_flags, fraction, normal);
  if (hitResult.m_value) {
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    hknpCollisionResult result;
    result.m_position.setZero();
    result.m_normal.setZero();
    result.m_fraction = DAT_142cbf224;
    result.m_queryType = hknpCollisionQueryType::RAY_CAST;
    result.m_hitResult = 0;
    result.m_queryBodyInfo.m_shapeMaterialId =
        m_query->m_filterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
        m_query->m_filterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
    result.m_hitBodyInfo.m_shapeMaterialId =
        targetChildShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
        targetChildShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData =
        targetChildShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body
                                        ? m_targetShapeInfo->m_body->m_id
                                        : hknpBodyId();
    hkVector4f rayEnd;
    rayEnd.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction,
                     fraction);
    hkVector4f_setRotatedDir(&result.m_normal,
                  m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
    hkVector4f_setTransformedPos(&result.m_position, *m_targetShapeInfo->m_shapeToWorld,
                  rayEnd);
    result.m_fraction = fraction.getReal();
    result.m_hitResult = hitResult.m_value;
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    m_collector->addHit(result);
  }
}


// src: PC_PDB_2019 0x141692b10
bool hknpExternMeshShapeInternals::RayCastQuery::processSimdTreeLeaf(unsigned int leafData, const hkcdRay &ray) {
  processLeaf(leafData, ray);
  return m_collector->hasHit();
}
}   // namespace f4m_141692b10

// @f4 0x141692fb0
// hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processSimdTreeLeaf   hknpexternmeshshapeinternals.h:551
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141692fc0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1416918b0
class hknpBody;
class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionDispatchType { enum Enum { CONVEX = 0 }; };
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

template<class T> class hkRelArray {
public:
    unsigned short m_size;
    unsigned short m_offset;
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};
class hkcdVertex : public hkVector4f {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum { IS_CONVEX = 1 };
    hkFlags<FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};
class hknpConvexShape : public hknpShape {
public: __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpConvexPolytopeShape : public hknpConvexShape {
public:
    struct Face;
    __declspec(align(16)) hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
public:

};
template<class T> class hknpSparseCompactMap {
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual bool isMutable() const;
    virtual void getTriangleVertices(int key,hkVector4f* vertices) const = 0;
    virtual unsigned short getTriangleShapeTag(int key) const = 0;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
    const hknpExternMeshShapeGeometry* getGeometry() const { return m_geometry; }
};
struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(0xffffffff),m_size(0) {}
    unsigned int makeKey(unsigned int key,int bits) const {
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | (((key+1) << (sizeof(unsigned int)*8-(m_size+bits)))-1);
    }
    void appendSubKey(unsigned int key,int bits) {
        m_key = makeKey(key,bits);
        m_size += bits;
    }
};
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
    void operator=(const hknpShapeQueryInfo& other) {
        m_body=other.m_body; m_rootShape=other.m_rootShape; m_parentShape=other.m_parentShape;
        m_shapeKeyPath=other.m_shapeKeyPath; m_shapeToWorld=other.m_shapeToWorld;
        m_shapeKeyMask=0; m_shapeIsScaled=other.m_shapeIsScaled; m_shapeScaleMode=other.m_shapeScaleMode;
        m_shapeScale=other.m_shapeScale; m_shapeScaleOffset=other.m_shapeScaleOffset;
        m_shapeConvexRadius=other.m_shapeConvexRadius;
    }
};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() : hkHandle(65535) {} };
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) {}
    void operator=(const hknpQueryFilterData& x) {
        m_materialId=x.m_materialId; m_collisionFilterInfo=x.m_collisionFilterInfo; m_userData=x.m_userData;
    }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const class hknpWorld&,struct hknpBodyIdPair*,int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const = 0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
    virtual void decode(unsigned short,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,const hknpShape*,unsigned int,const hknpShape*,hknpQueryFilterData*) const = 0;
};
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase {
public:
    void castShape(hknpCollisionQueryContext*,const hknpShapeCastQuery&,const hknpShapeQueryInfo&,const hknpShape*,const hknpQueryFilterData&,const hknpShapeQueryInfo&,const hkTransformf&,bool,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
struct ShapeCastQueryBase : BaseQuery {
    hkTransformf m_queryToMesh;
    hknpCollisionQueryContext* m_queryContext;
    const hknpShapeCastQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    hknpCollisionQueryCollector* m_startCollector;
    void processLeaf(int leafShapeKey);
};
}
__forceinline void hknpExternMeshShapeInternals::ShapeCastQueryBase::processLeaf(int leafShapeKey) {
    unsigned int targetShapeKey=m_targetShapeInfo->m_shapeKeyPath.makeKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hkVector4f vertices[3];
    m_targetShape->getGeometry()->getTriangleVertices(leafShapeKey,vertices);
    vertices[0].setInt24W(0); vertices[1].setInt24W(1); vertices[2].setInt24W(2);
    hknpTriangleShape* targetTriangleShape=m_queryContext->m_targetTriangle;
    {
        hkcdVertex* storedVertices = targetTriangleShape->m_vertices.begin();
        hkVector4f* planes = targetTriangleShape->m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1],vertices[0]);
        ac.setSub(vertices[2],vertices[0]);
        plane.setCross(ab,ac);
        hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(inverseLength);
        static_cast<hkVector4f&>(storedVertices[0]) = vertices[0];
        static_cast<hkVector4f&>(storedVertices[1]) = vertices[1];
        static_cast<hkVector4f&>(storedVertices[2]) = vertices[2];
        static_cast<hkVector4f&>(storedVertices[3]) = vertices[0];
        storedVertices[0].setInt24W(0);
        storedVertices[1].setInt24W(1);
        storedVertices[2].setInt24W(2);
        storedVertices[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
    targetTriangleShape->m_convexRadius=m_targetShape->m_convexRadius;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo=*m_targetShapeInfo;
    targetShapeInfo.m_parentShape=m_targetShape;
    targetShapeInfo.m_shapeKeyPath.appendSubKey(leafShapeKey,m_targetShape->getNumShapeKeyBits());
    hknpQueryFilterData targetChildShapeFilterData=*m_targetShapeFilterData;
    if (m_queryContext->m_shapeTagCodec) {
        unsigned short targetShapeTag=m_targetShape->getGeometry()->getTriangleShapeTag(leafShapeKey);
        m_targetShapeTagCodec->decode(targetShapeTag,hknpCollisionQueryType::SHAPE_CAST,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,m_targetShape,targetShapeKey,targetTriangleShape,&targetChildShapeFilterData);
        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData=m_query->m_filterData;
            shapeFilterInputA.m_body=m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape=m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape=m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape=m_query->m_shape;
            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData=targetChildShapeFilterData;
            shapeFilterInputB.m_body=m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape=m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape=m_targetShape;
            shapeFilterInputB.m_shapeKey=targetShapeKey;
            shapeFilterInputB.m_shape=targetTriangleShape;
            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST,!m_queryAndTargetSwapped,shapeFilterInputA,shapeFilterInputB)) return;
        }
    }
    m_queryContext->m_dispatcher->castShape(m_queryContext,*m_query,*m_queryShapeInfo,targetTriangleShape,targetChildShapeFilterData,targetShapeInfo,m_queryToMesh,m_queryAndTargetSwapped,m_collector,m_startCollector);
}

struct hkcdRay;
class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void addHit(const void* hit);
    virtual bool hasHit() const;
    virtual bool getEarlyOut() const;
};
namespace hknpExternMeshShapeInternals {
struct ShapeCastQueryUnscaled : ShapeCastQueryBase {
    bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay& ray, const hkVector4f& halfExtents);
};
}
// src: PC_PDB_2019 0x141692fc0
bool hknpExternMeshShapeInternals::ShapeCastQueryUnscaled::processSimdTreeLeaf(unsigned int leafData, const hkcdRay&, const hkVector4f&) {
    processLeaf(leafData);
    return m_collector->getEarlyOut();
}

static_assert(sizeof(hknpShape)==48,"Shape size");
static_assert(sizeof(hknpConvexShape)==64,"Convex shape size");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"Polytope shape size");
static_assert(sizeof(hknpTriangleShape)==80,"Triangle shape size");
static_assert(offsetof(hknpConvexShape,m_vertices)==48,"Vertices offset");
static_assert(offsetof(hknpConvexPolytopeShape,m_planes)==64,"Planes offset");
static_assert(sizeof(hknpCompositeShape)==96,"Composite shape size");
static_assert(sizeof(hknpExternMeshShape)==112,"Mesh shape size");
static_assert(offsetof(hknpExternMeshShape,m_geometry)==96,"Geometry offset");
static_assert(sizeof(hknpShapeKeyPath)==8,"Key path size");
static_assert(sizeof(hknpShapeQueryInfo)==96,"Shape query info size");
static_assert(sizeof(hknpQueryFilterData)==16,"Query filter data size");
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56,"Filter input size");
static_assert(sizeof(hknpCollisionQueryContext)==40,"Query context size");
static_assert(offsetof(hknpShapeCastQuery,m_shape)==32,"Query shape offset");
static_assert(sizeof(hknpExternMeshShapeInternals::ShapeCastQueryBase)==160,"Leaf query size");
}   // namespace f4m_141692fc0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416933d0
// hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> >::processSimdTreeLeaves   hknpexternmeshshapeinternals.h:169
namespace f4m_1416933e0 {
struct Key_1416933e0
{
    uint16_t unk00;
    uint32_t unk04;
    uint64_t unk08;

    Key_1416933e0() : unk00(0xffff), unk04(0), unk08(0) {}

    Key_1416933e0& operator=(const Key_1416933e0& other)
    {
        unk00 = other.unk00;
        unk04 = other.unk04;
        unk08 = other.unk08;
        return *this;
    }
};

struct Body_1416933e0
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;

    Body_1416933e0& operator=(const Body_1416933e0& other)
    {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk18 = other.unk18;
        return *this;
    }
};

struct Context_1416933e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int unk1c;
};

struct HitInfo_1416933e0
{
    Key_1416933e0 key;
    Body_1416933e0 body;
    uint64_t unk30;

    HitInfo_1416933e0() {}

    HitInfo_1416933e0(const Key_1416933e0& hitKey, const Context_1416933e0* context, void* shape, uint32_t shapeKey)
    {
        key = hitKey;
        body.unk00 = context->unk00;
        body.unk08 = context->unk08;
        body.unk10 = shape;
        body.unk18 = shapeKey;
        unk30 = 0;
    }
};

struct Filter_1416933e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual bool Accept(int type, bool flag, const HitInfo_1416933e0* first, const HitInfo_1416933e0* second);
};

struct FilterRef_1416933e0
{
    Filter_1416933e0* object;
    Key_1416933e0 key;
};

struct Listener_1416933e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void AddHit(uint16_t material, int type, uint64_t context0, uint64_t context8, void* shape, uint32_t key,
                        void* extra, const Key_1416933e0* hitKey);
};

struct MaterialSource_1416933e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint16_t GetMaterial(uint32_t index);
};

struct Shape_1416933e0
{
    void* unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    MaterialSource_1416933e0* unk60;
};

struct Collector_1416933e0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct KeyArray_1416933e0
{
    uint32_t* data;
    int size;
    int capacityAndFlags;
};

struct Captures_1416933e0
{
    Shape_1416933e0* shape;
    Collector_1416933e0* collector;
    FilterRef_1416933e0* filter;
    Body_1416933e0* body;
    Context_1416933e0* context;
    Listener_1416933e0* listener;
    Key_1416933e0* hitKey;
    KeyArray_1416933e0* keys;
};

extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void* allocator, KeyArray_1416933e0* array, int elementSize);

static __forceinline void AddKey_1416933e0(Captures_1416933e0* captures, uint32_t index)
{
    Context_1416933e0* context = captures->context;
    Shape_1416933e0* shape = captures->shape;
    const int contextBits = context->unk1c;
    const int keyBits = shape->unk12 + contextBits;
    uint32_t key = (((index + 1) << (sizeof(uint32_t) * 8 - keyBits)) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[contextBits] & context->unk18);
    if (captures->collector->unk08)
    {
        Key_1416933e0 hitKey = *captures->hitKey;
        uint16_t material = captures->shape->unk60->GetMaterial(index);
        captures->listener->AddHit(material, 5, captures->context->unk00, captures->context->unk08, captures->shape, key, 0,
                                   &hitKey);
        FilterRef_1416933e0* filter = captures->filter;
        if (filter->object)
        {
            HitInfo_1416933e0 first;
            first.key = captures->filter->key;
            first.body = *captures->body;
            first.unk30 = 0;
            HitInfo_1416933e0 second(hitKey, captures->context, captures->shape, key);
            if (!filter->object->Accept(5, true, &first, &second))
                return;
        }
    }
    KeyArray_1416933e0* keys = captures->keys;
    if (keys->size == (keys->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, keys, 4);
    keys->data[keys->size] = key;
    keys->size++;
}

// Adds the keys of up to four hits, given as the lanes of an index vector, highest lane first.
void hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves(Captures_1416933e0* captures, const __m128i* indices, int count)
{
    switch (count)
    {
    case 4:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0xff)));
    case 3:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0xaa)));
    case 2:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0x55)));
    case 1:
        AddKey_1416933e0(captures, _mm_cvtsi128_si32(*indices));
    }
}
}   // namespace f4m_1416933e0

// @f4 0x141694530
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141694540 {
struct KeyArray_1416933e0;

struct Entry_141694540
{
    __m128 position;      
    __m128 rotation;      
    uint32_t flags;       
    uint32_t unk24;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
};

struct EntryArray_141694540
{
    Entry_141694540* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*,KeyArray_1416933e0*,int);

void hkArray_pushBack(EntryArray_141694540* array, const Entry_141694540* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (KeyArray_1416933e0*)array, 0x40);

    Entry_141694540* slot = array->data + array->size;
    slot->position = entry->position;
    slot->rotation = entry->rotation;
    slot->flags = entry->flags;
    slot->unk30 = entry->unk30;

    ++array->size;
}
}   // namespace f4m_141694540

// @f4 0x141696960
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::rebuildSAH   hkcddynamictree.inl:344
namespace f4m_141696970 {
struct Owner_141696970 {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

struct Result_141696970 {
    uint32_t value;
};

void hkcdDynamicTree_Tree_rebuildBranchSAH(Owner_141696970* owner, uint32_t* found, uint32_t key, uint8_t flag, uint32_t arg1, uint32_t arg2);
void hkcdDynamicTree_Tree_compactIndices(Owner_141696970* owner);

Result_141696970* hkcdDynamicTree_Tree_rebuildSAH(Owner_141696970* owner, Result_141696970* result, uint32_t flags, uint32_t arg1, uint32_t arg2)
{
    uint32_t found;
    hkcdDynamicTree_Tree_rebuildBranchSAH(owner, &found, owner->unk20, (uint8_t)(flags & 1), arg1, arg2);
    if (found)
    {
        result->value = 1;
        return result;
    }
    if (flags & 2)
        hkcdDynamicTree_Tree_compactIndices(owner);
    result->value = 0;
    return result;
}
}   // namespace f4m_141696970

// @f4 0x1416969f0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::releaseAll   hkcddynamictreestorages.h:147
namespace f4m_141696a00 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint32_t unk10;
};

void hkcdDynamicTree_DynamicStorage_releaseAll(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t records = static_cast<uint32_t>(count & 0x3fffffff);
        uint32_t bytes = records * 3 * 16;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->unk10 = 0;
}
}   // namespace f4m_141696a00

// @f4 0x141696ac0
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141696ad0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141696ad0

// @f4 0x141696b20
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141696b30 {
// The plain layout of an hkArrayBase: the heap block, the element count and the
// capacity with its flag bits packed into the top two.  src: RTTI
// (hkContainerHeapAllocator::Allocator vtable at hkContainerHeapAllocator_s_alloc).
struct hkArrayLayout {
    void* data;                 // 0x00
    int32_t size;               // 0x08
    int32_t capacityAndFlags;   // 0x0c
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// Grow the block of an hkArray through its allocator; result is 1 when the
// block was reallocated.  src: reasoned name
extern "C" uint32_t* hkArrayUtil_reserve(uint32_t* result, void* allocator, hkArrayLayout* array, int32_t count, int32_t itemSize);

// Make room for count items of 24 bytes, doubling the capacity when possible.
// result is 0 when the array was already large enough.  src: reasoned name
uint32_t* hkArrayBase_Reserve24(hkArrayLayout* array, uint32_t* result, int32_t count)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t grown = capacity * 2;
        if (count < grown)
            count = grown;
        hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, array, count, 0x18);
    } else {
        *result = 0;
    }
    return result;
}
}   // namespace f4m_141696b30

// @f4 0x141696b80
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141696b90 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkcdDynamicTree {
public:
    // class key unknown (no RTTI)
    struct CodecRawUint {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(hkcdDynamicTree::CodecRawUint));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141696b90

// @f4 0x141696bd0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::reserveLeaves   hkcddynamictreestorages.h:150
namespace f4m_141696be0 {
void hkcdDynamicTree_DynamicStorage_reserveNodes(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes(object, result, count * 2);
    return result;
}
}   // namespace f4m_141696be0

// @f4 0x141696bf0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::reserveNodes   hkcddynamictreestorages.h:152
namespace f4m_141696c00 {
// Havok collision: grows the node storage of a dynamic AABB tree and links the new nodes into the free list.

// src: Havok (class name)
struct hkResult {
    enum {
        HK_SUCCESS = 0,  // src: Havok
        HK_FAILURE = 1   // src: Havok
    };

    hkResult(int result) : m_enum(result) {}
    bool isSuccess() const { return m_enum == HK_SUCCESS; }

    int m_enum;
};

// src: Havok (class name)
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 (symbol name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// Fills numBytes bytes at dst with value.
void hkString_memSet(void* dst, int value, int numBytes);

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int index) { return m_data[index]; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int doubled = capacity * 2;
            const int newCapacity = n < doubled ? doubled : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newCapacity, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    T* expandBy(int n)
    {
        const int oldSize = m_size;
        const int newSize = oldSize + n;
        const int capacity = getCapacity();
        if (capacity < newSize) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize < doubled ? doubled : newSize, sizeof(T));
        }
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
    // src: Havok (class name)
    struct AnisotropicMetric {
    };

    // src: Havok (class name)
    struct CodecRawUint {
        typedef uint32_t Index;

        // One node of the tree; while the node is free its first word links to the next free node.
        struct Node {
            Index m_nextFree;  // src: reasoned name
            uint32_t unk04;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };
    };

    // src: Havok (class name)
    template <int Unknown, class Metric, class Codec>
    struct DynamicStorage {
        typedef typename Codec::Node Node;
        typedef typename Codec::Index Index;

        hkResult reserveNodes(int numNodes);

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        Index m_firstFree;
    };

    // src: PC_PDB_2019 0x141696c00
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, CodecRawUint>::reserveNodes(int numNodes)
    {
        if (numNodes) {
            const int firstNew = m_nodes.getSize() < 1 ? 1 : m_nodes.getSize();
            if (!m_nodes.reserve(m_nodes.getSize() + numNodes + 1).isSuccess()) {
                return hkResult(hkResult::HK_FAILURE);
            }
            const int oldSize = m_nodes.getSize();
            Node* newNodes = m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
            hkString_memSet(newNodes, 0, (m_nodes.getSize() - oldSize) * sizeof(Node));
            const int last = m_nodes.getSize() - 1;
            for (int i = firstNew; i <= last; ++i) {
                m_nodes[i].m_nextFree = i < last ? Index(i + 1) : m_firstFree;
            }
            m_firstFree = firstNew;
        }
        return hkResult(hkResult::HK_SUCCESS);
    }
}
}   // namespace f4m_141696c00

// @f4 0x141696da0
// hkArray<unsigned int,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141696db0 {
// Havok heap allocator tag; carries no state.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
};

// Growable array header: data pointer, element count, capacity with flags.  // src: PDB 1.10.155
template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<unsigned int, hkContainerHeapAllocator>::swap  // src: PDB 1.10.155
void hkArray_swap_3(hkArray<unsigned int, hkContainerHeapAllocator>* self,
                   hkArray<unsigned int, hkContainerHeapAllocator>* a)
{
    unsigned int* data = self->m_data;
    self->m_data = a->m_data;
    a->m_data = data;

    int size = self->m_size;
    self->m_size = a->m_size;
    a->m_size = size;

    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_capacityAndFlags = a->m_capacityAndFlags;
    a->m_capacityAndFlags = capacityAndFlags;
}
}   // namespace f4m_141696db0

// @f4 0x141696dd0
// hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141696de0 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_swap_2(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141696de0

// @f4 0x141696e00
// hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141696e10 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141696e10

// @f4 0x141696e30
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>::tryAllocateNode   hkcddynamictreestorages.h:201
namespace f4m_141696e40 {
uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes(uint64_t, uint64_t, uint64_t);

int64_t hkcdDynamicTree_DynamicStorage_tryAllocateNode(int64_t *argument1,int *argument2)



{

  int value1;

  int64_t value2;

  int *value3;

  uint8_t auStackX_8 [8];

  

  if ((int)argument1[2] == 0) {

    value3 = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value1 = *value3;

    *argument2 = value1;

    if (value1 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value2 = argument1[2];

  *(uint32_t *)(argument1 + 2) = *(uint32_t *)(*argument1 + (int64_t)(int)value2 * 0x30);

  return (int64_t)(int)value2;

}
}   // namespace f4m_141696e40

// @f4 0x141696ea0
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin,hkContainerHeapAllocator>::trySetSize   hkarray.h:350
namespace f4m_141696eb0 {
// The Havok heap allocator used by the arrays below.
class Unknown14382a4d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void BufFree(void* data, int numBytes);
};

extern Unknown14382a4d0 hkContainerHeapAllocator_s_alloc;

inline Unknown14382a4d0& GetArrayAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Unknown141696eb0Result {
    int value;
};

// An array of 4-byte items: data, size, capacity with flags in the top bits.
struct Unknown141696eb0Inner {
    Unknown141696eb0Inner() : data(nullptr), size(0), capacityAndFlags(0x80000000) {}
    ~Unknown141696eb0Inner()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            GetArrayAllocator().BufFree(data, (capacityAndFlags & 0x3fffffff) * 4);
        }
        data = nullptr;
        capacityAndFlags = 0x80000000;
    }

    int* data;
    int size;
    int capacityAndFlags;
};

// A 0x40-byte element whose first member is an inner array.
struct Unknown141696eb0Item {
    Unknown141696eb0Inner unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void hkArrayUtil_reserve(Unknown141696eb0Result* result, Unknown14382a4d0* allocator, void* array, int capacity, int itemSize);

// An array of 0x40-byte items.
class Unknown141696eb0 {
public:
    Unknown141696eb0Item* data;
    int size;
    int capacityAndFlags;

    Unknown141696eb0Result* hkArray_trySetSize(Unknown141696eb0Result* result, int newSize);
};

__forceinline void DestroyItems(Unknown141696eb0Item* items, int count)
{
    for (int i = count - 1; i >= 0; i--) {
        items[i].~Unknown141696eb0Item();
    }
}

__forceinline void ConstructItems(Unknown141696eb0Item* items, int count)
{
    for (int i = 0; i < count; i++) {
        new (items + i) Unknown141696eb0Item();
    }
}

// Grows the storage if needed, destroys the items past the new size and builds the new ones.
Unknown141696eb0Result* Unknown141696eb0::hkArray_trySetSize(Unknown141696eb0Result* result, int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize) {
        int doubled = capacity * 2;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, this, newSize < doubled ? doubled : newSize, 0x40);
        if (result->value != 0) {
            return result;
        }
    } else {
        result->value = 0;
    }
    DestroyItems(data + newSize, size - newSize);
    ConstructItems(data + size, newSize - size);
    size = newSize;
    return result;
}
}   // namespace f4m_141696eb0
