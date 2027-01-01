#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
}
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"

// @f4 0x1414e4690
// hknpHeightFieldShape::getSignedDistances   hknpheightfieldshape.cpp:493
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414e46a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f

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
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *__restrict) const;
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
  virtual int selectLevelOfDetail(const struct hknpSolverInfo &, const hknpCdBody &, int) const;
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
  // Contact writes leave the grid constants live until the next shape query.
  virtual void getSignedDistances(const SdfQuery &, SdfContactPoint *__restrict) const;
  hkAabb m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
  int m_numBitsX, m_numBitsZ;
  char m_minMaxTree[48];
  int m_minMaxTreeCoarseness;
  hkBool m_includeShapeKeyInSdfContacts;
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
};

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
class hkMonitorStream {
public:
  struct Command {
    const char *m_command;
  };
  struct TimerCommand : Command {
    unsigned m_time0, m_time1;
  };
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
  hkBool m_isBufferAllocatedOnTheHeap;
  static hkMonitorStream &getInstance() {
    return *hkMonitorStream_m_instance.getData();
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hknpShape::SdfQuery {
  const hkVector4f *m_sphereCenters;
  int m_numSpheres;
  float m_spheresRadius;
};
struct hknpShape::SdfContactPoint {
  hkVector4f m_position, m_normal;
  float m_distance;
  hkUint16 m_vertexId;
  unsigned m_queryShapeKey, m_shapeKey;
  hkUint16 m_shapeTag;
};
extern const __m128 DAT_14382a210;
struct HeightFieldQuadCache {
  const hknpHeightFieldShape *m_shape;
  struct Data {
    struct Cell {
      int x, z;
    };
    __declspec(align(16)) Cell m_cells[8][8];
    hkVector4f m_heights[8][8];
    hkUint16 m_tags[8][8];
    hkBool m_flips[8][8];
  } m_data;
  struct QuadInfo {
    hkVector4f heights;
    hkUint16 tag;
    hkBool32 flip;
  } m_quad;
  explicit HeightFieldQuadCache(const hknpHeightFieldShape *shape) : m_shape(shape) {
    __m128 *cells = reinterpret_cast<__m128 *>(m_data.m_cells);
    for (int i = 0; i < 32; ++i)
      cells[i] = DAT_14382a210;
  }

  __forceinline void get(int x, int z) {
    int ix = x & 7, iz = z & 7;
    Data &cache = m_data;
    if (cache.m_cells[ix][iz].x == x && cache.m_cells[ix][iz].z == z) {
      m_quad.heights = cache.m_heights[ix][iz];
      m_quad.tag = cache.m_tags[ix][iz];
      m_quad.flip = cache.m_flips[ix][iz];
    } else {
      m_shape->getQuadInfoAt(x, z, &m_quad.heights, &m_quad.tag, &m_quad.flip);
      store(cache, x, z);
    }
  }

  __forceinline void store(Data &cache, int x, int z) {
    const hkBool32 flip = m_quad.flip;
    const hkUint16 tag = m_quad.tag;
    int ix = x & 7, iz = z & 7;
    cache.m_cells[ix][iz].x = x;
    cache.m_cells[ix][iz].z = z;
    cache.m_heights[ix][iz] = m_quad.heights;
    cache.m_tags[ix][iz] = tag;
    cache.m_flips[ix][iz] = flip != 0;
  }
};
static inline hkVector4f samplePlane(hkVector4f fraction, hkVector4f heights, hkBool32 flipped) {
  hkVector4fComparison flip;
  flip.set(flipped ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);
  hkVector4f reversed;
  reversed.m_quad = _mm_shuffle_ps(heights.m_quad, heights.m_quad, 0x4e);
  heights.setSelect(flip, heights, reversed);
  const hkSimdFloat32 x = fraction.getComponent<0>();
  hkVector4f complement, uv;
  complement.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fraction);
  uv.setSelect(flip, fraction, complement);
  hkSimdFloat32 z = uv.getComponent<2>();
  const hkSimdFloat32 h01 = heights.getComponent<2>();
  hkVector4fComparison upperTri = z.less(x);
  const hkSimdFloat32 h11 = heights.getComponent<3>();
  const hkSimdFloat32 h00 = heights.getComponent<0>();
  const hkSimdFloat32 h10 = heights.getComponent<1>();
  hkVector4f upper, lower, slope;
  hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  upper.set(h10 - h00, h11 - h10, zero, zero);
  lower.set(h11 - h01, h01 - h00, zero, zero);
  slope.setSelect(upperTri, upper, lower);
  hkSimdFloat32 dx = slope.getComponent<0>(), dz = slope.getComponent<1>();
  hkSimdFloat32 y;
  y.m_real =
      _mm_add_ps(_mm_add_ps(_mm_mul_ps(dx.m_real, x.m_real), h00.m_real), _mm_mul_ps(z.m_real, dz.m_real));
  hkSimdFloat32 signedDz;
  signedDz.setSelect(flip, dz, -dz);
  hkVector4f plane;
  plane.set(dx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), signedDz, y);
  plane.setNeg<4>(plane);
  return plane;
}
// src: PC_PDB_2019 0x1414e46a0
void hknpHeightFieldShape::getSignedDistances(const SdfQuery &query,
                                              SdfContactPoint *__restrict contactsOut) const {
  hkMonitorStream &monitor = hkMonitorStream::getInstance();
  monitor.timer("TtGetHfDistances");
  HeightFieldQuadCache cache(this);
  bool includeKey = m_includeShapeKeyInSdfContacts;
  for (int i = 0; i < query.m_numSpheres; ++i) {
    SdfContactPoint &point = contactsOut[i];
    hkVector4f center = query.m_sphereCenters[i];
    point.m_position = center;
    hkVector4fComparison maxcomp = m_aabb.m_max.greaterEqual(center);
    hkVector4fComparison mincomp = center.greaterEqual(m_aabb.m_min);
    hkVector4fComparison inside;
    inside.setAnd(mincomp, maxcomp);
    point.m_vertexId = hkUint16(i);
    if (!inside.allAreSet<hkVector4ComparisonMask::MASK_XZ>()) {
      point.m_shapeKey = ~0u;
      point.m_shapeTag = 0xffff;
      point.m_normal = hkVector4f::getConstant<HK_QUADREAL_0100>();
      point.m_distance = 3.40282e38f;
      continue;
    }
    hkVector4f grid;
    grid.setMul(m_floatToIntScale, center);
    hkIntVector cell;
    cell.setConvertF32toU32(grid);
    int x = cell.getComponent<0>(), z = cell.getComponent<2>();
    hkVector4f base;
    cell.convertU32ToF32(base);
    hkVector4f normal;
    normal.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0100>(), grid.getComponent<1>());
    grid.sub(base);
    cache.get(x, z);
    const hkUint16 tag = cache.m_quad.tag;
    normal.add(samplePlane(grid, cache.m_quad.heights, cache.m_quad.flip));
    const hkSimdFloat32 gridDistance = normal.getComponent<3>();
    hkSimdFloat32 distance = gridDistance;
    distance.mul(m_intToFloatScale.getComponent<1>());
    normal.mul(m_floatToIntScale);
    normal.normalize<3>();
    hkSimdFloat32 radius = hkSimdFloat32::fromFloat(query.m_spheresRadius);
    distance.subMul(normal.getComponent<1>(), radius);
    if (includeKey)
      point.m_shapeKey = (unsigned(z) << (m_numBitsX + 1)) + unsigned(x) * 2;
    else
      point.m_shapeKey = ~0u;
    point.m_shapeTag = tag;
    point.m_normal = normal;
    hkVector4f pos;
    pos.setSubMul(center, normal, distance + radius);
    point.m_position = pos;
    distance.store<1>(&point.m_distance);
  }
  monitor.timer(DAT_142c630d0);
}
}   // namespace f4m_1414e46a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414fce50
// `anonymous namespace'::QuadTreeWalker<0,0>::getNextLeafExtendedRay   hknpheightfieldshape.cpp:252
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414fce60 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_f

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f


struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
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

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&, const class hknpQueryFilterData&, const class hknpShapeQueryInfo&, class hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShapeCinfo;
class hknpHeightFieldShape : public hknpCompositeShape {
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo&);
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
    virtual void getMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};



namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
template<bool Descending>
static __forceinline hkVector4fComparison compareByX(hkVector4f a, hkVector4f b) {
  hkVector4f leftX, rightX;
  leftX.setBroadcast<0>(a);
  rightX.setBroadcast<0>(b);
  if (Descending) return rightX.less(leftX);
  return leftX.less(rightX);
}
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask = compareByX<true>(right, left);
  a.setSelect(mask, right, left);
  b.setSelect(mask, left, right);
}
static __forceinline void sortByX(hkVector4f *values) {
  hkVector4f left0 = values[0];
  hkVector4f right0 = values[2];
  hkVector4f x0, y0;
  x0.setBroadcast<0>(left0);
  y0.setBroadcast<0>(right0);
  hkVector4fComparison cmp0 = x0.less(y0);
  hkVector4f hi0;
  hi0.setSelect(cmp0, right0, left0);
  hkVector4f lo0;
  lo0.setSelect(cmp0, left0, right0);
  values[0] = hi0;
  values[2] = lo0;
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
static __forceinline void descendQuadTreeWithExtendedRay(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkcdRay &ray, const hkVector4f &rayHalfExtent,
    const hkSimdFloat32 &earlyOutHitFraction) {
  --stackSize;
  hkVector4f center;
  center.setAdd(aabb.m_min, aabb.m_max);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  hkVector4f fractions[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
    subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkVector4f nearPoint, farPoint, nearTime, farTime;
    hkAabb expanded;
    expanded.m_max.setAdd(rayHalfExtent, subAabb[i].m_max);
    expanded.m_min.setSub(subAabb[i].m_min, rayHalfExtent);
    expanded.m_min.sub(ray.m_origin);
    expanded.m_max.sub(ray.m_origin);
    nearPoint.setMul(ray.m_invDirection, expanded.m_min);
    farPoint.setMul(ray.m_invDirection, expanded.m_max);
    nearTime.setMin(nearPoint, farPoint);
    farTime.setMax(nearPoint, farPoint);
    hkSimdFloat32 entry, exit;
    entry.setMax(nearTime.horizontalMax<3>(),
                 hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    exit.setMin(farTime.horizontalMin<3>(), earlyOutHitFraction);
    fractions[i].setAll(entry);
    fractions[i].setInt24W(entry <= exit ? i : 8);
  }
  sortByX(fractions);
  for (int i = 0; i < 4; ++i) {
    int index = fractions[i].getInt16W();
    if (index >= 4)
      continue;
    QuadTreeWalkerStackElement &newElement = stack[stackSize++];
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
struct QuadTreeWalker {
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    struct QuadInfo {
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkBool32 m_flip;
    } m_quad;
    struct QuadCollector {
        const hknpHeightFieldShape* shape;
        QuadInfo quad;
        inline const QuadInfo& get(int x, int z) {
            shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag, &quad.m_flip);
            return quad;
        }
    } m_collector;
};

QuadTreeWalkerStackElement* QuadTreeWalker_getNextLeafExtendedRay(QuadTreeWalker& walker, const hkcdRay& ray, const hkVector4f& rayHalfExtent, const hkSimdFloat32& earlyOutHitFraction) {
    while (walker.m_stackSize > 0) {
        const QuadTreeWalkerStackElement& node = (walker.m_stack + walker.m_stackSize)[-1];
        if (!node.m_level) {
            if (node.m_x < walker.m_shape->m_intSizeX && node.m_z < walker.m_shape->m_intSizeZ) {
                const QuadTreeWalkerStackElement& leaf = (walker.m_stack + walker.m_stackSize)[-1];
                const QuadTreeWalker::QuadInfo& quad = walker.m_collector.get(leaf.m_x, leaf.m_z);
                const hkUint16 shapeTag = quad.m_shapeTag;
                --walker.m_stackSize;
                walker.m_quad.m_heights = quad.m_heights;
                walker.m_quad.m_shapeTag = shapeTag;
                walker.m_quad.m_flip = quad.m_flip;
                return &walker.m_stack[walker.m_stackSize];
            }
            --walker.m_stackSize;
        } else {
            hkVector4f maxY, minY;
            minY.setBroadcast<1>(walker.m_stack[walker.m_stackSize - 1].m_aabb.m_min);
            maxY.setBroadcast<1>(walker.m_stack[walker.m_stackSize - 1].m_aabb.m_max);
            if (walker.m_stack[static_cast<ptrdiff_t>(walker.m_stackSize) - 1].m_level - 1 >= walker.m_shape->m_minMaxTreeCoarseness)
                walker.m_shape->getMinMax(walker.m_stack[static_cast<ptrdiff_t>(walker.m_stackSize) - 1].m_level - 1, node.m_x, node.m_z, &minY, &maxY);
            const QuadTreeWalkerStackElement& parent = (walker.m_stack + walker.m_stackSize)[-1];
            hknpHeightFieldShapeUtils::descendQuadTreeWithExtendedRay(
                walker.m_stack, walker.m_stackSize, walker.m_stack[walker.m_stackSize - 1].m_aabb, minY, maxY,
                parent.m_x, parent.m_z, parent.m_level - 1, ray, rayHalfExtent, earlyOutHitFraction);
        }
    }
    return 0;
}
}   // namespace f4m_1414fce60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
