#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include "hkAabb16.h"
#include "hkcdRay.h"
#include <stddef.h>

// @f4 0x1414e3ad0
// hknpHeightFieldShapeCinfo::hknpHeightFieldShapeCinfo   hknpheightfieldshape.cpp:341
namespace f4m_1414e3ae0 {
extern __m128 DAT_143828480;

struct ConfigState_1414e3ae0
{
    uint32_t kind;              
    uint32_t unk04;             
    uint32_t unk08;             
    uint32_t unk0c;             
    __m128 data;                
    uint32_t first;             
    uint32_t second;            
    uint32_t third;             
    uint32_t fourth;            
    float factor;               

    void initTail(__m128 values)
    {
        first = 2;
        second = 2;
        fourth = 0;
        data = values;
        factor = -1.0f;
        third = 2;
    }
};

ConfigState_1414e3ae0* hknpHeightFieldShapeCinfo_ctor(ConfigState_1414e3ae0* object)
{
    object->kind = 3;
    object->initTail(DAT_143828480);
    return object;
}
}   // namespace f4m_1414e3ae0

// @f4 0x1414e3d40
// hknpHeightFieldShape::buildMinMaxTree   hknpheightfieldshape.cpp:409
namespace f4m_1414e3d50 {
extern const hkSimdFloat32 DAT_143828480;  // HK_QUADREAL_1

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkArray<hkUint32> m_minMaxData;
        hkUint16 m_xResolution;
        hkUint16 m_zResolution;
    };

    void init(int xResolution, int zResolution, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    __forceinline void setMinMax(int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    void updateRegion(int minX, int minZ, int maxX, int maxZ, float* minHeight, float* maxHeight);

    hkArray<MinMaxLevel> m_levels;
    hkVector4f m_heightOffset;
    float m_heightScale;
    float m_inverseHeightScale;
};

class hknpHeightFieldShape
{
public:
    void buildMinMaxTree();

private:
    void hknpHeightFieldShape_getCellMinMax(int x, int z, int level, int stride, hkSimdFloat32& minHeight, hkSimdFloat32& maxHeight) const;

    unsigned char m_compositeShapeStorage[0x60];
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_xResolution;
    int m_zResolution;
    int m_xKeyBits;
    int m_zKeyBits;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
};

__forceinline void hknpMinMaxQuadTree::setMinMax(
    int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight)
{
    MinMaxLevel& level = m_levels[0];
    const int index = 4 * (x / 2 * level.m_zResolution + z / 2);
    const int child = (x & 1) + 2 * (z & 1);
    const hkSimdFloat32 inverseScale = hkSimdFloat32::fromFloat(m_inverseHeightScale);
    const hkSimdFloat32 offset = m_heightOffset.getComponent<0>();
    const hkSimdFloat32 relativeMin = minHeight - offset;
    const hkSimdFloat32 relativeMax = maxHeight - offset;
    const hkSimdFloat32 scaledMin = relativeMin * inverseScale - DAT_143828480;
    const hkSimdFloat32 scaledMax = relativeMax * inverseScale + DAT_143828480;
    hkUint16 quantizedMin;
    hkUint16 quantizedMax;
    scaledMin.storeSaturateUint16(&quantizedMin);
    scaledMax.storeSaturateUint16(&quantizedMax);

    switch (child) {
    case 0:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffff0000u) | quantizedMax;
        break;
    case 1:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 2:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 3:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffff0000u) | quantizedMax;
        break;
    }
}

// src: PC_PDB_2019 0x1414e3d50
void hknpHeightFieldShape::buildMinMaxTree()
{
    const int coarseness = m_minMaxTreeCoarseness;
    const int stride = 1 << coarseness;
    int xResolution = (m_xResolution - 1 + stride) / stride;
    int zResolution = (m_zResolution - 1 + stride) / stride;
    if (xResolution & 1) {
        ++xResolution;
    }
    if (zResolution & 1) {
        ++zResolution;
    }

    struct HeightRange
    {
        hkSimdFloat32 m_max;
        hkSimdFloat32 m_min;
    } heights;
    m_minMaxTreeCoarseness = 0xffff;
    hknpHeightFieldShape_getCellMinMax(0, 0, -1, 1, heights.m_min, heights.m_max);
    m_minMaxTreeCoarseness = coarseness;
    m_minMaxTree.init(xResolution, zResolution, heights.m_min, heights.m_max);

    for (int x = 0; x < xResolution; ++x) {
        for (int z = 0; z < zResolution; ++z) {
            hknpHeightFieldShape_getCellMinMax(x, z, m_minMaxTreeCoarseness, stride, heights.m_min, heights.m_max);
            m_minMaxTree.setMinMax(x, z, heights.m_min, heights.m_max);
        }
    }

    float minY;
    float maxY;
    m_minMaxTree.updateRegion(0, 0, m_minMaxTree.m_levels[0].m_xResolution - 1,
        m_minMaxTree.m_levels[0].m_zResolution - 1, &minY, &maxY);
    m_aabb.m_min.set(0.0f, minY, 0.0f, 0.0f);
    m_aabb.m_max.set(float(m_xResolution), maxY, float(m_zResolution), 0.0f);
    m_aabb.m_min.mul(m_scale);
    m_aabb.m_max.mul(m_scale);
}
}   // namespace f4m_1414e3d50

// @f4 0x1414e40c0
// hknpHeightFieldShape::getCoarseMinMax   hknpheightfieldshape.cpp:756
namespace f4m_1414e40d0 {
// src: PC_PDB_2019 (hknpMinMaxQuadTree; getMinMax kept copy 0x1414fb320, body as its verified source)
// getMinMax is __forceinline as Havok's HK_FORCE_INLINE (src: reasoned: an inline Havok member with HK_RESTRICT
// outputs; the game inlines it here although it is too large for the /Ob1 heuristic)
class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    __forceinline void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
    {
        const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
        if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
        {
            const int index = (x * coarseLevel.m_zRes + z) * 4;
            hkIntVector minMax;
            minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

            const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
            hkIntVector minIntVector;
            hkIntVector maxIntVector;
            hkVector4f minF;
            hkVector4f maxF;

            minIntVector.setConvertLowerU16ToU32(minMax);
            minIntVector.convertU32ToF32(minF);
            minOut->setAddMul(m_offset, minF, multiplier);
            maxIntVector.setConvertUpperU16ToU32(minMax);
            maxIntVector.convertU32ToF32(maxF);
            maxOut->setAddMul(m_offset, maxF, multiplier);
        }
    }

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 (hknpCompositeShape, 0x60 bytes; only the size matters here)
class hknpCompositeShape
{
public:
    virtual ~hknpCompositeShape();

    unsigned char m_shapeData[0x58];
};

// src: PC_PDB_2019 (hknpHeightFieldShape, 240 bytes)
class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkVector4f m_aabbMin;               // 0x60 hkAabb m_aabb
    hkVector4f m_aabbMax;               // 0x70
    hkVector4f m_floatToIntScale;       // 0x80
    hkVector4f m_intToFloatScale;       // 0x90
    int m_intSizeX;                     // 0xa0
    int m_intSizeZ;                     // 0xa4
    int m_numBitsX;                     // 0xa8
    int m_numBitsZ;                     // 0xac
    hknpMinMaxQuadTree m_minMaxTree;    // 0xb0
    int m_minMaxTreeCoarseness;         // 0xe0
    hkBool m_includeShapeKeyInSdfContacts;   // 0xe4
};

// src: PC_PDB_2019 0x1414e40d0
void hknpHeightFieldShape::getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    m_minMaxTree.getMinMax(level - m_minMaxTreeCoarseness, x, z, minOut, maxOut);
}
}   // namespace f4m_1414e40d0

// @f4 0x1414e41c0
// hknpHeightFieldShape::calcAabb   hknpheightfieldshape.cpp:456
namespace f4m_1414e41d0 {
// src: PC_PDB_2019 0x1414e41d0

extern __m128 DAT_143828470;    // zero in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10
};

class hkTransformf
{
public:
    hkVector4f m_rotation0;     // 0x00
    hkVector4f m_rotation1;     // 0x10
    hkVector4f m_rotation2;     // 0x20
    hkVector4f m_translation;   // 0x30
};

namespace hkAabbUtil
{
    void calcAabb( hkTransformf const& transform, hkAabb const& aabb,
                   hkSimdFloat32 const& margin, hkAabb& aabbOut );
}

class hknpHeightFieldShape
{
public:
    virtual void calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const;

    unsigned char m_shapeData[ 0x58 ];  // 0x08
    hkAabb m_aabb;                      // 0x60
};

void hknpHeightFieldShape::calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const
{
    hkSimdFloat32 margin;
    margin.m_real = DAT_143828470;
    hkAabbUtil::calcAabb( transform, m_aabb, margin, aabbOut );
}
}   // namespace f4m_1414e41d0

// @f4 0x1414e4200
// hknpHeightFieldShape::getShapeKeys   hknpheightfieldshape.cpp:565
namespace f4m_1414e4210 {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeKeyMask : hkBaseObject
{
    virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
    virtual int calcSize() const = 0;
};

struct hknpShapeType
{
    enum Enum : int;
};
struct hknpCdBody;
class hknpShapeSignals;
class hkcdVertex;
namespace hkcdGsk
{
struct Cache;
}
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };
    struct SdfQuery;
    struct SdfContactPoint;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex vertices[]) const;
    virtual int getSupportingFace(hkVector4fParameter surfacePoint, hkVector4fParameter direction,
                                  const hkcdGsk::Cache* cache, bool useB, hkUint32 previousFace,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape
{
private:
    hkUint8 m_compositeShapeState[0x30];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                     const GetShapeKeysConfig& config) const override;

private:
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_maxX;
    int m_maxZ;
    int m_numBitsX;
    int m_numBitsZ;
};

// src: PC_PDB_2019 0x1414e4210
int hknpHeightFieldShape::getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                                       const GetShapeKeysConfig& config) const
{
    int count = 0;
    int x;
    int z;
    int triangle;
    if (previousKey == ~hkUint32(0))
    {
        x = 0;
        z = 0;
        triangle = 0;
    }
    else
    {
        const int numBitsX = m_numBitsX;
        previousKey >>= static_cast<hkUint8>(32 - getNumShapeKeyBits());
        triangle = previousKey & 1;
        x = (previousKey >> 1) & ((1u << numBitsX) - 1);
        z = previousKey >> (numBitsX + 1);
        if (++triangle > 1)
        {
            triangle = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    return 0;
            }
        }
    }

    do
    {
        const hkUint32 subKey = (hkUint32(z) << (m_numBitsX + 1)) + triangle + x * 2;
        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((subKey + 1) << static_cast<hkUint8>(32 - getNumShapeKeyBits())) - 1))
        {
            const hknpShapeKeyPath& parent = config.m_parentShapeKeyPath;
            const int parentBits = parent.m_numBits;
            const int numBits = getNumShapeKeyBits() + parentBits;
            const hkUint32 childKey = ((subKey + 1) << (32ull - static_cast<hkUint64>(numBits))) - 1;
            ++count;
            *shapeKeysOut = childKey | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & parent.m_key);
            if (count == capacity)
                return capacity;
            ++shapeKeysOut;
        }
        if (++triangle > 1)
        {
            triangle = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    break;
            }
        }
    } while (true);
    return count;
}
}   // namespace f4m_1414e4210

// @f4 0x1414e5ec0
// hknpHeightFieldShape::queryAabbImpl   hknpheightfieldshapequeries.cxx:965
namespace f4m_1414e5ed0 {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anySetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct Vec4f_1414e5ed0 {
    __m128 m_quad;

    void setMin(const Vec4f_1414e5ed0& a, const Vec4f_1414e5ed0& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const Vec4f_1414e5ed0& a, const Vec4f_1414e5ed0& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const Vec4f_1414e5ed0& a, const Vec4f_1414e5ed0& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const Vec4f_1414e5ed0& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const Vec4f_1414e5ed0& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const Vec4f_1414e5ed0& a, const Vec4f_1414e5ed0& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct Aabb_1414e5ed0 {
    Vec4f_1414e5ed0 m_min;
    Vec4f_1414e5ed0 m_max;

    void setIntersection(const Aabb_1414e5ed0& aabb0, const Aabb_1414e5ed0& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anySetXYZ();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const Aabb_1414e5ed0& other, Aabb_1414e5ed0& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        Vec4f_1414e5ed0 newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        Vec4f_1414e5ed0 newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc_1414e5ed0 {
};

template <typename T, typename Allocator>
struct Array_1414e5ed0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery {
    const void* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    Aabb_1414e5ed0 m_aabb;
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const void* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct Shape_1414e5ed0 {
    unsigned char m_compositeShape[0x60];
    Aabb_1414e5ed0 m_aabb;                   // +0x60
    Vec4f_1414e5ed0 m_floatToIntScale;    // +0x80
    Vec4f_1414e5ed0 m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array_1414e5ed0<unsigned int, HeapAlloc_1414e5ed0>* hits, Aabb_1414e5ed0* nmpInOut) const;
};

typedef Array_1414e5ed0<unsigned int, HeapAlloc_1414e5ed0> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void hknpHeightFieldShape_queryAabb_f(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb_1414e5ed0* intAabb,
                   const Shape_1414e5ed0* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb_1414e5ed0* smallestNonHitAabb);
void hknpHeightFieldShape_queryAabb_2(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb_1414e5ed0* intAabb,
                   const Shape_1414e5ed0* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb_1414e5ed0* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape_1414e5ed0::queryAabbImpl  // src: PC_PDB_2019 0x1414e5ed0
void hknpHeightFieldShape_queryAabbImpl(Shape_1414e5ed0* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery* query, const hknpShapeQueryInfo* queryShapeInfo,
                                         const hknpQueryFilterData* targetShapeFilterData,
                                         const hknpShapeQueryInfo* targetShapeInfo,
                                         hknpShapeKeyArray* hits, Aabb_1414e5ed0* nmpInOut) {
    const Shape_1414e5ed0* heightField = heightFieldThis;
    Aabb_1414e5ed0 intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query->m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    Aabb_1414e5ed0 intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        Aabb_1414e5ed0 nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        hknpHeightFieldShape_queryAabb_f(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        hknpHeightFieldShape_queryAabb_2(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, nullptr);
    }
}
}   // namespace f4m_1414e5ed0

// @f4 0x1414e6080
// hknpHeightFieldShape::queryAabbImpl   hknpheightfieldshapequeries.cxx:1014
namespace f4m_1414e6090 {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anySetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct Vec4f_1414e6090 {
    __m128 m_quad;

    void setMin(const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const Vec4f_1414e6090& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const Vec4f_1414e6090& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct Aabb_1414e6090 {
    Vec4f_1414e6090 m_min;
    Vec4f_1414e6090 m_max;

    void setIntersection(const Aabb_1414e6090& aabb0, const Aabb_1414e6090& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anySetXYZ();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const Aabb_1414e6090& other, Aabb_1414e6090& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        Vec4f_1414e6090 newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        Vec4f_1414e6090 newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc_1414e6090 {
};

template <typename T, typename Allocator>
struct Array_1414e6090 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery {
    const void* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    Aabb_1414e6090 m_aabb;
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const void* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct Shape_1414e6090 {
    unsigned char m_compositeShape[0x60];
    Aabb_1414e6090 m_aabb;                   // +0x60
    Vec4f_1414e6090 m_floatToIntScale;    // +0x80
    Vec4f_1414e6090 m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array_1414e6090<unsigned int, HeapAlloc_1414e6090>* hits, Aabb_1414e6090* nmpInOut) const;
};

typedef Array_1414e6090<unsigned int, HeapAlloc_1414e6090> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void hknpHeightFieldShape_queryAabb_3(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb_1414e6090* intAabb,
                   const Shape_1414e6090* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb_1414e6090* smallestNonHitAabb);
void hknpHeightFieldShape_queryAabb_4(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb_1414e6090* intAabb,
                   const Shape_1414e6090* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb_1414e6090* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape_1414e6090::queryAabbImpl  // src: PC_PDB_2019 0x1414e6090
void hknpHeightFieldShape_queryAabbImpl_2(Shape_1414e6090* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery* query, const hknpShapeQueryInfo* queryShapeInfo,
                                         const hknpQueryFilterData* targetShapeFilterData,
                                         const hknpShapeQueryInfo* targetShapeInfo,
                                         hknpShapeKeyArray* hits, Aabb_1414e6090* nmpInOut) {
    const Shape_1414e6090* heightField = heightFieldThis;
    Aabb_1414e6090 intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query->m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    Aabb_1414e6090 intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        Aabb_1414e6090 nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        hknpHeightFieldShape_queryAabb_3(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        hknpHeightFieldShape_queryAabb_4(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, nullptr);
    }
}
}   // namespace f4m_1414e6090

// @f4 0x1414e7040
// hknpHeightFieldShape::getClosestPointsImpl   hknpheightfieldshapequeries.cxx:754
namespace f4m_1414e7050 {
extern const hkSimdFloat32 DAT_143828570;

struct hknpBody;
struct hknpCollisionQueryContext;
struct hknpShapeType { enum Enum : int; };
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& bounds) const;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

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

    __forceinline void setTransformWithScale(const hkTransformf& transform, hkTransformf& scaledTransform) const
    {
        scaledTransform.getRotation().getColumn<0>().setMul(m_shapeScale.getComponent<0>(), transform.getColumn<0>());
        scaledTransform.getRotation().getColumn<1>().setMul(m_shapeScale.getComponent<1>(), transform.getColumn<1>());
        scaledTransform.getRotation().getColumn<2>().setMul(m_shapeScale.getComponent<2>(), transform.getColumn<2>());
        scaledTransform.getTranslation().setAdd(transform.getTranslation(), m_shapeScaleOffset);
    }
};

class hknpHeightFieldShape
{
public:
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpHeightFieldShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

void hknpHeightFieldShape_getClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpHeightFieldShape_getClosestPoints_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414e7050
void hknpHeightFieldShape::getClosestPointsImpl(hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    if (!targetShapeInfo.m_shapeIsScaled)
    {
        hkTransformf queryToTargetWithScale;
        queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        hkVector4f localQueryAabbHalfExtents;
        hkVector4f localQueryAabbCenter;
        localQueryAabbCenter.setAdd(localQueryAabb.m_min, localQueryAabb.m_max);
        localQueryAabbCenter.mul(DAT_143828570);
        localQueryAabbHalfExtents.setSub(localQueryAabb.m_max, localQueryAabb.m_min);
        localQueryAabbHalfExtents.mul(DAT_143828570);
        hknpHeightFieldShape_getClosestPoints(queryContext, query, queryShapeInfo, localQueryAabbCenter, localQueryAabbHalfExtents,
            targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
    else
    {
        hkTransformf queryToWorldWithScale;
        queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
        hkAabb queryAabbWs;
        query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
        hkVector4f queryAabbCenterWs;
        queryAabbCenterWs.setAdd(queryAabbWs.m_max, queryAabbWs.m_min);
        queryAabbCenterWs.mul(DAT_143828570);
        hkVector4f queryAabbHalfExtentsWs;
        queryAabbHalfExtentsWs.setSub(queryAabbWs.m_max, queryAabbWs.m_min);
        queryAabbHalfExtentsWs.mul(DAT_143828570);
        hknpHeightFieldShape_getClosestPoints_2(queryContext, query, queryShapeInfo, queryAabbCenterWs, queryAabbHalfExtentsWs,
            targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace f4m_1414e7050

// @f4 0x1414e7220
// hknpHeightFieldShape::getClosestPointsToHeightfieldImpl   hknpheightfieldshapequeries.cxx:807
namespace f4m_1414e7230 {
struct hknpBody;
struct hknpCollisionQueryContext;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& bounds) const;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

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

    __forceinline void setTransformWithScale(const hkTransformf& transform, hkTransformf& scaledTransform) const
    {
        scaledTransform.getRotation().getColumn<0>().setMul(m_shapeScale.getComponent<0>(), transform.getColumn<0>());
        scaledTransform.getRotation().getColumn<1>().setMul(m_shapeScale.getComponent<1>(), transform.getColumn<1>());
        scaledTransform.getRotation().getColumn<2>().setMul(m_shapeScale.getComponent<2>(), transform.getColumn<2>());
        scaledTransform.getTranslation().setAdd(transform.getTranslation(), m_shapeScaleOffset);
    }
};

class hknpHeightFieldShape
{
public:
    static void getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// hknpHeightFieldShape_getClosestPointsToHeightfield<0>
void hknpHeightFieldShape_getClosestPointsToHeightfield_f(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// hknpHeightFieldShape_getClosestPointsToHeightfield<1>
void hknpHeightFieldShape_getClosestPointsToHeightfield_2(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414e7230
void hknpHeightFieldShape::getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    if (!targetShapeInfo.m_shapeIsScaled)
    {
        hkVector4f centerTmp;
        hkVector4f halfExtentsTmp;
        { // Q14: sibling scopes allow the AABB stack slot to be reused by the center/half-extents arguments
            hkTransformf queryToTargetWithScale;
            queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
            hkAabb localQueryAabb;
            query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
            localQueryAabb.getCenter(centerTmp);
            localQueryAabb.getHalfExtents(halfExtentsTmp);
        }
        { // Q14: sibling scope so localQueryAabbCenter shares the dead localQueryAabb stack slot
            hkVector4f localQueryAabbCenter = centerTmp;
            hkVector4f localQueryAabbHalfExtents = halfExtentsTmp;
            hknpHeightFieldShape_getClosestPointsToHeightfield_f(queryContext, query, queryShapeInfo, localQueryAabbCenter, localQueryAabbHalfExtents,
                targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
    else
    {
        hkVector4f centerTmp;
        hkVector4f halfExtentsTmp;
        { // Q14: sibling scopes allow the AABB stack slot to be reused by the center/half-extents arguments
            hkTransformf queryToWorldWithScale;
            queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
            hkAabb queryAabbWs;
            query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
            queryAabbWs.getCenter(centerTmp);
            queryAabbWs.getHalfExtents(halfExtentsTmp);
        }
        { // Q14: sibling scope so queryAabbHalfExtentsWs shares the dead queryAabbWs stack slot
            hkVector4f queryAabbCenterWs = centerTmp;
            hkVector4f queryAabbHalfExtentsWs = halfExtentsTmp;
            hknpHeightFieldShape_getClosestPointsToHeightfield_2(queryContext, query, queryShapeInfo, queryAabbCenterWs, queryAabbHalfExtentsWs,
                targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
}
}   // namespace f4m_1414e7230

// @f4 0x1414e7400
// hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimate   hknpheightfieldshape.cpp:775
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414e7410 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpHeightFieldShape {
public:
    char compositeShape[96];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    unsigned calcClosestDistanceSquaredLowerEstimate(const hkAabb &, const hkSimdFloat32 &, hkSimdFloat32 *__restrict) const;
};
extern unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate(const hknpHeightFieldShape *, const hkTransformf &, const hkAabb &, int,
    const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);

// src: PC_PDB_2019 0x1414e7410
unsigned hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimate(
    const hkAabb &queryAabb,
    const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *__restrict distSquaredOut) const {
    hkVector4f center, halfExtents;
    queryAabb.getHalfExtents(halfExtents);
    queryAabb.getCenter(center);

    hkSimdFloat32 y = center.getComponent<1>();
    hkSimdFloat32 lo = m_aabb.m_min.getComponent<1>();
    hkSimdFloat32 half = halfExtents.getComponent<1>();
    hkSimdFloat32 hi = m_aabb.m_max.getComponent<1>();
    hkSimdFloat32 proj;
    proj.setMin(hi + half, y);
    proj.setMax(lo - half, proj);
    hkSimdFloat32 dist;
    dist.setAbs(y - proj);
    hkSimdFloat32 distSq = dist * dist;
    if (distSq > maxSquaredDist)
        return 0;

    hkSimdFloat32 hfHeight = hi - lo;
    dist.add(hfHeight);
    dist.mul(dist);
    dist.sub(distSq);
    hkSimdFloat32 expand = dist.sqrt();

    hkVector4f queryMin, queryMax;
    queryMin.load<4>(&queryAabb.m_min(0));
    queryMax.load<4>(&queryAabb.m_max(0));
    hkAabb intersectAabb, intAabb;
    intersectAabb.m_min.setMax(m_aabb.m_min, queryMin);
    intersectAabb.m_min.setMin(m_aabb.m_max, intersectAabb.m_min);
    intersectAabb.m_max.setMax(m_aabb.m_min, queryMax);
    intersectAabb.m_max.setMin(m_aabb.m_max, intersectAabb.m_max);
    intersectAabb.expandBy(expand);
    intAabb.m_min.setMul(m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(m_floatToIntScale, intersectAabb.m_max);

    hkVector4f intDist;
    intDist.setSub(intAabb.m_max, intAabb.m_min);
    hkSimdFloat32 maxXZdist;
    maxXZdist.setMax(intDist.getComponent<0>(), intDist.getComponent<2>());
    const int level = 32 - hkMath::countLeadingZeros(
        hkUint32(_mm_cvtsi128_si32(_mm_cvttps_epi32(maxXZdist.m_real)) + 1));
    return hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate(this, hkTransformf::getIdentity(), intAabb, level,
                         center, halfExtents, maxSquaredDist, distSquaredOut);
}
}   // namespace f4m_1414e7410
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e75f0
// hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimateWithScale   hknpheightfieldshape.cpp:831
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1414e7600 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}
class hknpHeightFieldShape {
public:
    char compositeShape[96];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    unsigned calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf &, const hkTransformf &,
        const hkAabb &, const hkSimdFloat32 &, hkSimdFloat32 *__restrict) const;
};
extern unsigned hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_2(const hknpHeightFieldShape *, const hkTransformf &, const hkAabb &, int,
    const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);

// src: PC_PDB_2019 0x1414e7600
unsigned hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimateWithScale(
    const hkTransformf &heightfieldToWorld, const hkTransformf &worldToHeightfield, const hkAabb &queryAabbWs,
    const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *__restrict distSquaredOut) const {
    hkVector4f centerWs, halfExtentsWs;
    hkVector4f center, halfExtents;
    queryAabbWs.getHalfExtents(halfExtents);
    queryAabbWs.getCenter(center);
    centerWs = center;
    halfExtentsWs = halfExtents;
    hkAabb heightfieldAabbWs;
    hkAabbUtil::calcAabb(heightfieldToWorld, m_aabb, heightfieldAabbWs);
    hkSimdFloat32 y = center.getComponent<1>();
    hkSimdFloat32 lo = heightfieldAabbWs.m_min.getComponent<1>();
    hkSimdFloat32 hi = heightfieldAabbWs.m_max.getComponent<1>();
    hkSimdFloat32 half = halfExtents.getComponent<1>();
    hkSimdFloat32 proj;
    proj.setMin(hi + half, y);
    proj.setMax(lo - half, proj);
    hkSimdFloat32 dist;
    dist.setAbs(y - proj);
    hkSimdFloat32 distSq = dist * dist;
    if (distSq > maxSquaredDist)
        return 0;
    hkSimdFloat32 hfHeight = hi - lo;
    dist.add(hfHeight);
    dist.mul(dist);
    dist.sub(distSq);
    hkSimdFloat32 expand = dist.sqrt();
    hkAabb intersectAabbWs, intersectAabb, intAabb;
    intersectAabbWs.m_min.setMax(heightfieldAabbWs.m_min, queryAabbWs.m_min);
    intersectAabbWs.m_min.setMin(heightfieldAabbWs.m_max, intersectAabbWs.m_min);
    intersectAabbWs.m_max.setMax(heightfieldAabbWs.m_min, queryAabbWs.m_max);
    intersectAabbWs.m_max.setMin(heightfieldAabbWs.m_max, intersectAabbWs.m_max);
    intersectAabbWs.expandBy(expand);
    hkAabbUtil::calcAabb(worldToHeightfield, intersectAabbWs, intersectAabb);
    intAabb.m_min.setMul(m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(m_floatToIntScale, intersectAabb.m_max);
    hkVector4f intDist;
    intDist.setSub(intAabb.m_max, intAabb.m_min);
    hkSimdFloat32 maxXZdist;
    maxXZdist.setMax(intDist.getComponent<0>(), intDist.getComponent<2>());
    const int level = 32 - hkMath::countLeadingZeros(hkUint32(_mm_cvtsi128_si32(_mm_cvttps_epi32(maxXZdist.m_real)) + 1));
    return hknpHeightFieldShape_calcClosestDistanceSquaredLowerEstimate_2(this, heightfieldToWorld, intAabb, level, centerWs, halfExtentsWs, maxSquaredDist, distSquaredOut);
}
}   // namespace f4m_1414e7600
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1414e7d40
// hknpHeightFieldShapeUtils::fillQueryResult   hknpheightfieldshapeutils.inl:42
namespace f4m_1414e7d50 {
// Havok height-field shape query result assembly.
// Types and field names from the 1.10.155 PDB.

struct hkVector4f {
    __m128 m_quad;
};

struct hkRotationf {
    hkVector4f m_col[3];
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkSimdFloat32 {
    __m128 m_real;

    float getReal() const {
        return _mm_cvtss_f32(m_real);
    }
};

struct hknpBodyId {
    unsigned int m_value;

    hknpBodyId() {}
    hknpBodyId(unsigned int value) : m_value(value) {}
    hknpBodyId(const hknpBodyId& other) : m_value(other.m_value) {}
    hknpBodyId& operator=(const hknpBodyId& other) {
        m_value = other.m_value;
        return *this;
    }
};

struct hknpMaterialId {
    unsigned __int16 m_value;
};

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const void* m_shape;
    unsigned __int64 m_aabb[2];
    hknpBodyId m_id;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const hkTransformf* m_shapeToWorld;
};

struct hknpCollisionQuery {
    const void* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned __int8 m_levelOfDetail;
};

struct hknpRayCastQuery : hknpCollisionQuery {
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

// src: PDB 1.10.155
void hkVector4f_setTransformedPos(hkVector4f* out, const hkTransformf* transform, const hkVector4f* position);  // hkVector4f::setTransformedPos
void hkVector4f_setRotatedDir(hkVector4f* out, const hkRotationf* rotation, const hkVector4f* direction);  // hkVector4f::setRotatedDir

// Fills one collision query result from the shape query data.
// Real name: hknpHeightFieldShapeUtils::fillQueryResult  // src: PC_PDB_2019 0x1414e7d50
void hknpHeightFieldShapeUtils_fillQueryResult(hknpCollisionResult* resultOut, int queryType, const hkVector4f* pos,
                   const hkVector4f* normal, const hknpRayCastQuery* ray,
                   const hknpShapeQueryInfo* shapeInfo, const hkSimdFloat32* hitFraction,
                   unsigned int shapeKey, int bitsPerKey, const hknpQueryFilterData* shapeFilterData,
                   unsigned int hitResult) {
    resultOut->m_queryType = queryType;
    hkVector4f_setTransformedPos(&resultOut->m_position, shapeInfo->m_shapeToWorld, pos);
    hkVector4f_setRotatedDir(&resultOut->m_normal, &shapeInfo->m_shapeToWorld->m_rotation, normal);
    resultOut->m_fraction = hitFraction->getReal();
    resultOut->m_queryBodyInfo.m_shapeMaterialId = ray->m_filterData.m_materialId;
    resultOut->m_queryBodyInfo.m_shapeCollisionFilterInfo = ray->m_filterData.m_collisionFilterInfo;
    resultOut->m_queryBodyInfo.m_shapeUserData = ray->m_filterData.m_userData;
    resultOut->m_hitBodyInfo.m_bodyId = shapeInfo->m_body ? shapeInfo->m_body->m_id : hknpBodyId(0x7FFFFFFF);
    resultOut->m_hitBodyInfo.m_shapeKey = shapeKey;
    resultOut->m_hitBodyInfo.m_shapeMaterialId = shapeFilterData->m_materialId;
    resultOut->m_hitBodyInfo.m_shapeCollisionFilterInfo = shapeFilterData->m_collisionFilterInfo;
    resultOut->m_hitBodyInfo.m_shapeUserData = shapeFilterData->m_userData;
    resultOut->m_hitResult = hitResult;
}
}   // namespace f4m_1414e7d50

// @f4 0x1414e7e10
// hknpHeightFieldShapeUtils::rayCastFindStartCell   hknpheightfieldshapeutils.inl:65
namespace f4m_1414e7e20 {
namespace hknpHeightFieldShapeUtils
{
struct RayCastStartCell
{
    hkVector4f m_min;
    hkVector4f m_max;
    int m_level;
    int m_x;
    int m_z;
};

// src: PC_PDB_2019 0x1414e7e20
void rayCastFindStartCell(RayCastStartCell& startOut, hkVector4fParameter from,
                          hkVector4fParameter to, int sizeX, int sizeZ,
                          hkFloat32 minHeight, hkFloat32 maxHeight)
{
    const hkQuadFloat32Union& fromCoords = reinterpret_cast<const hkQuadFloat32Union&>(from.m_quad);
    const hkQuadFloat32Union& toCoords = reinterpret_cast<const hkQuadFloat32Union&>(to.m_quad);

    const int fromX = static_cast<int>(fromCoords.r[0]);
    const int maxX = sizeX - 1;
    const int x1 = hkMath::clamp(fromX, 0, maxX);
    const int fromZ = static_cast<int>(fromCoords.r[2]);
    const int maxZ = sizeZ - 1;
    const int z1 = hkMath::clamp(fromZ, 0, maxZ);
    const int x2 = hkMath::clamp(static_cast<int>(toCoords.r[0]), 0, maxX);
    const int z2 = hkMath::clamp(static_cast<int>(toCoords.r[2]), 0, maxZ);

    const hkUint32 leadingEqualBitsX = hkMath::countLeadingZeros(hkUint32(x1 ^ x2));
    const hkUint32 leadingEqualBitsZ = hkMath::countLeadingZeros(hkUint32(z1 ^ z2));
    const int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
    const int x = x1 >> level;
    const int z = z1 >> level;
    const int gridSize = 1 << level;

    startOut.m_level = level;
    startOut.m_x = x;
    startOut.m_z = z;
    startOut.m_min.set(static_cast<hkFloat32>(gridSize * x), minHeight,
                       static_cast<hkFloat32>(gridSize * z));
    startOut.m_max.set(static_cast<hkFloat32>(gridSize * (x + 1)), maxHeight,
                       static_cast<hkFloat32>(gridSize * (z + 1)));
}
}
}   // namespace f4m_1414e7e20

// @f4 0x1414e8040
// hknpHeightFieldShapeUtils::createRotationMasks   hknpheightfieldshapeutils.inl:87
namespace f4m_1414e8050 {
struct hkVector4f { __m128 m_quad; };
struct hkVector4fComparison { __m128 m_mask; };

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
};

extern const unsigned int hkVector4fComparison_maskToComparison_f[];

inline void setMask(hkVector4fComparison& c, int mask)
{
    c.m_mask = *(const __m128*)&hkVector4fComparison_maskToComparison_f[mask << 2];
}

// src: PC_PDB_2019 0x1414e8050
void createRotationMasks(const hkcdRay& ray, int& rotOffsetOut, hkVector4fComparison& mask0Out,
                         hkVector4fComparison& mask1Out, hkVector4fComparison& mask2Out,
                         hkVector4fComparison& mask3Out)
{
    int minMasks[4] = { 0, 1, 5, 4 };
    int signs = _mm_movemask_ps(_mm_cmplt_ps(ray.m_direction.m_quad, _mm_setzero_ps())) & 5;
    rotOffsetOut = 0;
    switch (signs)
    {
    case 1: rotOffsetOut = 1; break;
    case 5: rotOffsetOut = 2; break;
    case 4: rotOffsetOut = 3; break;
    case 0: rotOffsetOut = 0; break;
    }
    setMask(mask0Out, minMasks[rotOffsetOut]);
    setMask(mask1Out, minMasks[(rotOffsetOut + 1) & 3]);
    setMask(mask2Out, minMasks[(rotOffsetOut - 2) & 3]);
    setMask(mask3Out, minMasks[(rotOffsetOut - 1) & 3]);
}
}   // namespace f4m_1414e8050

// @f4 0x1414e9a90
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1414e9aa0 {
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

namespace anon_1414e9aa0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1414e9aa0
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
} // namespace anon_1414e9aa0
}   // namespace f4m_1414e9aa0

// @f4 0x1414ea4f0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1414ea500 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1414ea500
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
struct ChildCollection_1414ea500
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
struct Shape_1414ea500
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1414ea500* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1414ea500
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1414ea500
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
struct Context_1414ea500
{
    Context_1414ea500(const Context_1414ea500& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1414ea500 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1414ea500
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1414ea500
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1414ea500* shape,
                         unsigned int key, ChildShape_1414ea500* child, void** queryData);
};

struct Walker_1414ea500
{
    void* dispatcher;                       // 0x00
    ChildListener_1414ea500* listener;      // 0x08
    ChildShape_1414ea500* childShape;       // 0x10
};

struct ChildData_1414ea500
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1414ea500
{
    ChildData_1414ea500 lower;
    ChildData_1414ea500 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1414ea500* child, ChildData_1414ea500* data, ChildData_1414ea500* out0,
                   ChildData_1414ea500* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1414ea500* walker, Query_1414ea500* query, Context_1414ea500* context,
                   const Filter_1414ea500* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1414ea500* walker, const Query_1414ea500* query, const Context_1414ea500* context,
                   const Filter_1414ea500* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1414ea500* shape = (Shape_1414ea500*)query->shape;
    ChildCollection_1414ea500* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1414ea500 data;
        children->GetChild(i, &data);
        ChildShape_1414ea500* child = walker->childShape;
        ChildBounds_1414ea500 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1414ea500 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1414ea500 childQuery = *query;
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
}   // namespace f4m_1414ea500

// @f4 0x1414ea730
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_1414ea740 {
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
void QueryStaticCompoundShapeInstances(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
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
}   // namespace f4m_1414ea740

// @f4 0x1414eaa70
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1414eaa80 {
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
}   // namespace f4m_1414eaa80

// @f4 0x1414f3360
// hknpHeightFieldShape_queryAabb<hkArray<unsigned int,hkContainerHeapAllocator>,0>   hknpheightfieldshapequeries.cxx:862
namespace f4m_1414f3370 {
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

struct hknpAabbQueryUtil
{
    static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpBody* __restrict targetBody,
        hknpShapeKey targetShapeKey, hkArray<hkUint32>* collector)
    {
        collector->pushBack(targetShapeKey);
    }

    static __forceinline void addHit(const hknpBody* __restrict queryBody, const hknpQueryFilterData& queryFilterData,
        const hknpBody* __restrict targetBody, hknpShapeKey targetShapeKey, const hknpQueryFilterData& targetFilterData,
        hkArray<hkUint32>* collector)
    {
        collector->pushBack(targetShapeKey);
    }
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

    template <int N>
    __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& aabb,
        const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level, const hkAabb& queryAabb, hkAabb* leafAabb)
    {
        --stackSize;

        hkVector4 mid;
        aabb.getCenter(mid);

        hkVector4Comparison quadrant00, quadrant01, quadrant10, quadrant11;
        quadrant00.set(hkVector4ComparisonMask::MASK_NONE);
        quadrant01.set(hkVector4ComparisonMask::MASK_Z);
        quadrant10.set(hkVector4ComparisonMask::MASK_X);
        quadrant11.set(hkVector4ComparisonMask::MASK_XZ);

        hkAabb child00;
        child00.m_min.setSelect(quadrant00, mid, aabb.m_min);
        child00.m_max.setSelect(quadrant00, aabb.m_max, mid);
        child00.m_min.setComponent<1>(minY.getComponent<0>());
        child00.m_max.setComponent<1>(maxY.getComponent<0>());

        hkAabb child10;
        child10.m_min.setSelect(quadrant10, mid, aabb.m_min);
        child10.m_max.setSelect(quadrant10, aabb.m_max, mid);
        child10.m_min.setComponent<1>(minY.getComponent<1>());
        child10.m_max.setComponent<1>(maxY.getComponent<1>());

        hkAabb child11;
        child11.m_min.setSelect(quadrant11, mid, aabb.m_min);
        child11.m_max.setSelect(quadrant11, aabb.m_max, mid);
        child11.m_min.setComponent<1>(minY.getComponent<2>());
        child11.m_max.setComponent<1>(maxY.getComponent<2>());

        hkAabb child01;
        child01.m_min.setSelect(quadrant01, mid, aabb.m_min);
        child01.m_max.setSelect(quadrant01, aabb.m_max, mid);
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
        if (N == 0 ? child11.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child11, leafAabb))
        {
            QuadTreeWalkerStackElement& e = stack[stackSize++];
            e.m_level = level;
            e.m_x = x * 2 + 1;
            e.m_z = z * 2 + 1;
            e.m_aabb = child11;
        }
        if (N == 0 ? child01.overlaps(queryAabb) : hknpQueryAabbNmpUtil::checkOverlapWithNmp(queryAabb, child01, leafAabb))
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

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);

        Element& top() { return m_stack[m_stackSize - 1]; }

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
            QuadEvaluator& ev = m_evaluator;
            ev.getQuadInfoAt(top().m_x, top().m_z);
            m_quadHeights = ev.m_quadHeights;
            m_quadShapeTag = ev.m_quadShapeTag;
            m_quadTriangleFlip = ev.m_quadTriangleFlip;
            m_stackSize--;
            return &m_stack[m_stackSize];
        }

        // Q14: stand-in for the walker's next-leaf search against an AABB
        __forceinline Element* getNextLeafAabb(const hkAabb& aabb, hkAabb* __restrict leafAabb)
        {
            while (true)
            {
                if (!m_stackSize) return 0;
                if (!top().m_level)
                {
                    if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
                    {
                        return evalTop();
                    }
                    m_stackSize--;
                    continue;
                }

                // Q14: declaration order matches the game's stack slots for minY and maxY
                hkVector4 maxY;
                hkVector4 minY;
                minY.setBroadcast<1>(top().m_aabb.m_min);
                maxY.setBroadcast<1>(top().m_aabb.m_max);
                calcNextMinMax(top().m_level - 1, top().m_x, top().m_z, minY, maxY);

                hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb,
                    minY, maxY, top().m_x, top().m_z, top().m_level - 1, aabb, leafAabb);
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

template <typename T, int N>
void hknpHeightFieldShape_queryAabb(const hknpCollisionQueryContext& queryContext, const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData, T* collector, hkAabb* nmp);

// src: PC_PDB_2019 0x1414f3370
template <>
void hknpHeightFieldShape_queryAabb<hkArray<unsigned int, hkContainerHeapAllocator>, 0>(const hknpCollisionQueryContext& queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hkAabb& intAabb, const hknpHeightFieldShape* targetShape,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hkArray<unsigned int, hkContainerHeapAllocator>* collector, hkAabb* nmp)
{
    typedef QuadTreeWalker<0, 0>::Element Element;
    QuadTreeWalker<0, 0> quadTreeWalker(targetShape, intAabb.m_min, intAabb.m_max);

    const Element* leaf;
    while ((leaf = quadTreeWalker.getNextLeafAabb(intAabb, 0)) != 0)
    {
        hknpShapeKey primitiveKey0 = targetShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 0);
        hknpShapeKey targetShapeKey0 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0, targetShape->m_numShapeKeyBits);
        hknpShapeKey targetShapeKey1 = targetShapeInfo.m_shapeKeyPath.makeKey(primitiveKey0 + 1, targetShape->m_numShapeKeyBits);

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
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, query.m_filterData, targetShapeInfo.m_body, targetShapeKey0, targetChildShapeFilterData0, collector);
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, query.m_filterData, targetShapeInfo.m_body, targetShapeKey1, targetChildShapeFilterData1, collector);
        }
        else
        {
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0, collector);
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1, collector);
        }
    }
}
}   // namespace f4m_1414f3370

// @f4 0x1414f51c0
// hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>   hknpheightfieldshapeutils.inl:302
namespace f4m_1414f51d0 {
#define g_vectorfConstants g_vectorfConstants_f
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

struct hknpQueryAabbNmpUtil {
  static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child,
                                      hkAabb *nmp);
  template <int Mode>
  static __forceinline unsigned overlaps(const hkAabb &query,
                                         const hkAabb &child, hkAabb *nmp) {
    if (Mode)
      return checkOverlapWithNmp(query, child, nmp);
    return child.overlaps(query);
  }
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};

// src: PC_PDB_2019 0x1414f51d0
template <int Mode>
void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                             const hkAabb &aabb, const hkVector4f &minY,
                             const hkVector4f &maxY, int x, int z,
                             int nextlevel, const hkAabb &intAabb,
                             hkAabb *nmpInOut) {
  --stackSize;
  hkVector4f center;
  aabb.getCenter(center);
  hkVector4fComparison mask0, mask1, mask2, mask3;
  hkAabb aabb0, aabb1, aabb2, aabb3;
  mask3.set(hkVector4ComparisonMask::MASK_Z);
  mask2.set(hkVector4ComparisonMask::MASK_XZ);
  mask1.set(hkVector4ComparisonMask::MASK_X);
  mask0.set(hkVector4ComparisonMask::MASK_NONE);
  aabb0.m_min.setSelect(mask0, center, aabb.m_min);
  aabb0.m_max.setSelect(mask0, aabb.m_max, center);
  aabb0.m_min.setComponent<1>(minY.getComponent<0>());
  aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
  aabb1.m_min.setSelect(mask1, center, aabb.m_min);
  aabb1.m_max.setSelect(mask1, aabb.m_max, center);
  aabb1.m_min.setComponent<1>(minY.getComponent<1>());
  aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
  aabb2.m_min.setSelect(mask2, center, aabb.m_min);
  aabb2.m_max.setSelect(mask2, aabb.m_max, center);
  aabb2.m_min.setComponent<1>(minY.getComponent<2>());
  aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
  aabb3.m_min.setSelect<hkVector4ComparisonMask::MASK_Z>(center, aabb.m_min);
  aabb3.m_max.setSelect(mask3, aabb.m_max, center);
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

template void descendQuadTreeWithAabb<0>(QuadTreeWalkerStackElement *stack,
                                         int &stackSize, const hkAabb &aabb,
                                         const hkVector4f &minY,
                                         const hkVector4f &maxY, int x, int z,
                                         int nextlevel, const hkAabb &intAabb,
                                         hkAabb *nmpInOut);
} // namespace hknpHeightFieldShapeUtils
}   // namespace f4m_1414f51d0

// @f4 0x1414f5550
// hknpHeightFieldShapeUtils::descendQuadTreeWithExtendedRay<0>   hknpheightfieldshapeutils.inl:230
namespace f4m_1414f5560 {
#define g_vectorfConstants g_vectorfConstants_f
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};
namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask =
      right.getComponent<0>().greater(left.getComponent<0>());
  hkVector4f hi;
  hi.setSelect(mask, right, left);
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
void descendQuadTreeWithExtendedRay(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkcdRay &ray, const hkVector4f &rayHalfExtent,
    const hkSimdFloat32 &earlyOutHitFraction, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f5560
template <>
void descendQuadTreeWithExtendedRay<0>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkcdRay &ray, const hkVector4f &rayHalfExtent,
    const hkSimdFloat32 &earlyOutHitFraction, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld) {
  --stackSize;
  hkVector4f fractions[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  aabb.getCenter(center);
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
    subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkVector4f nearPoint, farPoint, nearTime, farTime;
    nearPoint.setSub(subAabb[i].m_min, rayHalfExtent);
    farPoint.setAdd(subAabb[i].m_max, rayHalfExtent);
    nearPoint.sub(ray.m_origin);
    farPoint.sub(ray.m_origin);
    nearPoint.mul(ray.m_invDirection);
    farPoint.mul(ray.m_invDirection);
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
}   // namespace f4m_1414f5560

// @f4 0x1414f5950
// hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<0>   hknpheightfieldshapeutils.inl:415
namespace f4m_1414f5960 {
#define g_vectorfConstants g_vectorfConstants_f
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f &a, hkVector4f &b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask =
      right.getComponent<0>().greater(left.getComponent<0>());
  hkVector4f hi;
  hi.setSelect(mask, right, left);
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
void descendQuadTreeWithClosestPoint(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
    const hkVector4f &minY, const hkVector4f &maxY, int x, int z, int nextlevel,
    const hkSimdFloat32 &maxSquaredDist, const hkVector4f &cvxHalfExtent,
    const hkVector4f &cvxCenter, const hkVector4f &intToFloatScale,
    const hkTransformf &heightfieldToWorld);
// src: PC_PDB_2019 0x1414f5960
template <>
void descendQuadTreeWithClosestPoint<0>(
    QuadTreeWalkerStackElement *stack, int &stackSize, const hkAabb &aabb,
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
  for (int i = 0; i < 4; ++i) {
    subAabb[i].m_min.setSelect(mask[i], center, aabb.m_min);
    subAabb[i].m_max.setSelect(mask[i], aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    scaledAabb.m_max.add(cvxHalfExtent);
    hkVector4f nearest;
    nearest.setMin(scaledAabb.m_max, cvxCenter);
    nearest.setMax(scaledAabb.m_min, nearest);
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
}   // namespace f4m_1414f5960

// @f4 0x1414f6990
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1414f69a0 {
// src: PC_PDB_2019 0x1414f69a0

class hkVector4f_1414f69a0 {
public:
    __m128 m_quad;
    hkVector4f_1414f69a0() {}
    hkVector4f_1414f69a0(const hkVector4f_1414f69a0& o) : m_quad(o.m_quad) {}
    hkVector4f_1414f69a0& operator=(const hkVector4f_1414f69a0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1414f69a0 {
public:
    __m128 m_real;
    hkSimdFloat32_1414f69a0() {}
    hkSimdFloat32_1414f69a0(const hkSimdFloat32_1414f69a0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1414f69a0& operator=(const hkSimdFloat32_1414f69a0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1414f69a0 {
public:
    hkVector4f_1414f69a0 m_col0;
    hkVector4f_1414f69a0 m_col1;
    hkVector4f_1414f69a0 m_col2;
};

class hkTransformf_1414f69a0 {
public:
    hkMatrix3f_1414f69a0 m_rotation;
    hkVector4f_1414f69a0 m_translation;

    void setInverse(const hkTransformf_1414f69a0& t) {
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

struct hknpQueryFilterData_1414f69a0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1414f69a0 {
    void* m_filter;
    hknpQueryFilterData_1414f69a0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1414f69a0;
class hknpBody_1414f69a0;
class hknpTriangleShape_1414f69a0;

struct hknpClosestPointsQuery_1414f69a0 : public hknpCollisionQuery_1414f69a0 {
    const hknpShape_1414f69a0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1414f69a0* m_body;
};

struct hknpShapeQueryInfo_1414f69a0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1414f69a0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1414f69a0* m_queryTriangle;
    hknpTriangleShape_1414f69a0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1414f69a0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1414f69a0 m_earlyOutThreshold;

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
    hknpCollisionQueryContext_1414f69a0* queryContext,
    const hknpClosestPointsQuery_1414f69a0& query,
    const hknpShapeQueryInfo_1414f69a0& queryShapeInfo,
    const hknpShape_1414f69a0* targetShape,
    const hknpQueryFilterData_1414f69a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1414f69a0& targetShapeInfo,
    const hkTransformf_1414f69a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1414f69a0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped(
    hknpCollisionQueryContext_1414f69a0* queryContext,
    const hknpClosestPointsQuery_1414f69a0& query,
    const hknpShapeQueryInfo_1414f69a0& queryShapeInfo,
    const hknpShape_1414f69a0* targetShape,
    const hknpQueryFilterData_1414f69a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1414f69a0& targetShapeInfo,
    const hkTransformf_1414f69a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1414f69a0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1414f69a0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1414f69a0* tmp = queryContext->m_queryTriangle;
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

    hkSwap_1414f69a0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1414f69a0

// @f4 0x1414f6b40
// hknpHeightFieldShape_castShape<1>   hknpheightfieldshapequeries.cxx:167
namespace f4m_1414f6b50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1414f6b50. The related unscaled traversal is at 0x1414f7840.
// Shared ray and SIMD types come from hkcdRay.h. These partial query and
// shape declarations cover the fields and virtual slots used by the cast.
struct hknpCollisionQueryContext;
struct hknpBody;
class hknpShapeKeyMask;
class hknpHeightFieldShape;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpCollisionFilter;

struct hkcdVertex;
struct hkGeometry;
struct hkDiagonalizedMassProperties;
struct hknpCdBody;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hknpAabbQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
class hkRefCountedProperties;
class hknpShapeSignals;
class hknpShapeCollector;
class hknpCollisionQueryCollector;
class hknpCollisionResult;

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual hknpShapeSignals* getMutationSignals() const = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex&) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;
    virtual int getFaceVertices(int, const hkVector4f&, hkcdVertex*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, unsigned, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const = 0;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(unsigned*, int, unsigned, const GetShapeKeysConfig&) const = 0;
    virtual uint32_t getLeafShapes(const unsigned*, int, hknpShapeCollector&) const = 0;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkAabb*) const = 0;
    virtual void queryAabbCollectorImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const = 0;
    virtual int selectLevelOfDetail(const void*, const hknpCdBody&, const hknpCdBody&, bool) const = 0;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const = 0;
    virtual void buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry&) const = 0;
    virtual void checkConsistency() const = 0;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpCompositeShape : public hknpShape
{
public:
    struct EdgeWeldingMap
    {
        int m_secondaryKeyMask, m_secondaryKeyBits;
        hkArray<hkUint16> m_primaryKeyToIndex;
        hkArray<hkUint16> m_valueAndSecondaryKeys;
    };
    EdgeWeldingMap m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};

struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    hkArray<MinMaxLevel> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier, m_invMultiplier;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int, int, hkVector4f&, hkUint16&, hkBool32&) const = 0;
    virtual void getCoarseMinMax(int, int, int, hkVector4f&, hkVector4f&) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

// Havok relative arrays store the byte displacement from the array header to the data.
struct RelativeVectors
{
    hkUint16 m_size, m_offset;
    hkVector4f* begin() { return reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(this) + m_offset); }
};

static __forceinline hkVector4f makePlane(hkVector4f ab, hkVector4f ac, const hkVector4f& a)
{
    hkVector4f plane;
    hkVector4f normal;
    normal.setCross(ab, ac);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    // Q14: Keep both edges by value and broadcast each product before reducing
    // the plane constant. This preserves the two inlined triangle calculations.
    const __m128 products = _mm_mul_ps(normal.m_quad, a.m_quad);
    const __m128 x = _mm_shuffle_ps(products, products, 0);
    const __m128 y = _mm_shuffle_ps(products, products, 0x55);
    const __m128 z = _mm_shuffle_ps(products, products, 0xaa);
    const hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_add_ps(_mm_add_ps(x, y), z));
    plane.setXYZ_W(normal, -distance);
    plane.mul(invLength);
    return plane;
}

class hknpTriangleShape : public hknpShape
{
public:
    __declspec(align(16)) RelativeVectors m_vertices;
    __declspec(align(16)) RelativeVectors m_planes;

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
    {
        hkVector4f ab, ac;
        ab.setSub(b, a);
        // Q14: Resolve the relative arrays between the two edge calculations.
        hkVector4f* verts = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        ac.setSub(c, a);
        const hkVector4f plane = makePlane(ab, ac, a);
        // Duplicate the first vertex in the fourth lane and encode the vertex IDs in W.
        verts[0] = a;
        verts[1] = b;
        verts[2] = c;
        verts[3] = a;
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(0);
        planes[0] = plane;
        planes[2] = plane;
        planes[3] = plane;
        planes[1].setNeg<4>(plane);
    }
};

// src: PC_PDB_2019 0x1415392d0 also uses these shape-key prefix masks.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;

    __forceinline unsigned int makeKey(unsigned int subKey, hkUint8 numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(hkUint32) * 8 - size)) - 1;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, hkUint8 numBits)
    {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& parent)
        : m_body(parent.m_body), m_rootShape(parent.m_rootShape), m_parentShape(parent.m_parentShape),
          m_shapeKeyPath(parent.m_shapeKeyPath), m_shapeToWorld(parent.m_shapeToWorld), m_shapeKeyMask(0)
    {
        m_shapeIsScaled = parent.m_shapeIsScaled;
        m_shapeScaleMode = parent.m_shapeScaleMode;
        m_shapeScale = parent.m_shapeScale;
        m_shapeScaleOffset = parent.m_shapeScaleOffset;
        m_shapeConvexRadius = parent.m_shapeConvexRadius;
    }
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    hkUint8 m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(int, const hknpBody*, const hknpShape*, hknpQueryFilterData&) const = 0;
    virtual void decode(hkUint16, int, const hknpBody*, const hknpShape*, const hknpShape*,
        hkUint32, const hknpShape*, hknpQueryFilterData&) const = 0;
};

class hknpCollisionFilter : public hkReferencedObject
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
    virtual int filterBodyPairs(const void*, void*, int) const = 0;
    virtual bool isCollisionEnabled(int, bool, const FilterInput&, const FilterInput&) const = 0;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
        hknpCollisionQueryCollector*, hknpCollisionQueryCollector*) const;
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

// src: PC_PDB_2019 0x1414f6b50 and the QuadTreeWalker<1,0> constructor at 0x1414f8660.
struct QuadTreeNode
{
    hkAabb m_aabb;
    int m_level, m_x, m_z;
};

struct QuadInfo
{
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
};

struct QuadTreeWalker
{
    QuadTreeNode m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    QuadInfo m_quad;
    const hknpHeightFieldShape* m_storage;
    QuadInfo m_cachedQuad;

    __forceinline QuadTreeNode* getNextLeafExtendedRay(const hkcdRay&, const hkVector4f&, const hkTransformf&,
        const hkVector4f&, const hkSimdFloat32&);
};

extern "C" void QuadTreeWalker_ctor(QuadTreeWalker*, const hknpHeightFieldShape*, const hkVector4f&, const hkVector4f&);

// Intersect three slabs with [0, fraction]. On return, fraction holds the entry time.
static __forceinline hkBool32 intersectRayAabb(const hkcdRay& ray, const hkAabb& expanded, hkSimdFloat32& fraction)
{
    hkAabb relative;
    relative.m_min.setSub(expanded.m_min, ray.m_origin);
    relative.m_max.setSub(expanded.m_max, ray.m_origin);
    hkVector4f nearPoint, farPoint, lower, upper;
    nearPoint.setMul(relative.m_min, ray.m_invDirection);
    farPoint.setMul(relative.m_max, ray.m_invDirection);
    lower.setMin(nearPoint, farPoint);
    upper.setMax(nearPoint, farPoint);
    hkSimdFloat32 entry = lower.horizontalMax<3>();
    hkSimdFloat32 exit = upper.horizontalMin<3>();
    entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    exit.setMin(exit, fraction);
    fraction = entry;
    return entry.isLessEqual(exit);
}

// Q14: Use the same mask for both height vectors. The two shuffles broadcast
// the selected component as in the Havok SIMD getComponent implementation.
static __forceinline hkSimdFloat32 extractHeight(hkVector4fComparison mask, hkVector4f values)
{
    hkVector4f component = values;
    component.zeroIfFalse(mask);
    __m128 lane = component.m_quad;
    lane = _mm_or_ps(lane, _mm_shuffle_ps(lane, lane, _MM_SHUFFLE(1, 0, 3, 2)));
    lane = _mm_or_ps(lane, _mm_shuffle_ps(lane, lane, _MM_SHUFFLE(2, 3, 0, 1)));
    return hkSimdFloat32::convert(lane);
}

static __forceinline void sortFartherFirst(hkVector4f& a, hkVector4f& b)
{
    const hkVector4f left = a, right = b;
    const hkVector4fComparison swap = left.getComponent<0>().less(right.getComponent<0>());
    a.setSelect(swap, right, left);
    b.setSelect(swap, left, right);
}

static __forceinline void descend(QuadTreeNode* stack, int& count, const hkAabb& boundsIn,
    const hkVector4f& minHeights, const hkVector4f& maxHeights, int x, int z, int level,
    const hkcdRay& ray, const hkVector4f& halfExtents, const hkSimdFloat32& earlyOut,
    const hkVector4f& scale, const hkTransformf& toWorld)
{
    --count;
    hkVector4fComparison masks[4];
    masks[0].set(hkVector4ComparisonMask::MASK_NONE);
    masks[1].set(hkVector4ComparisonMask::MASK_X);
    masks[2].set(hkVector4ComparisonMask::MASK_XZ);
    masks[3].set(hkVector4ComparisonMask::MASK_Z);
    hkVector4f entries[4];
    hkAabb childBounds[4];
    hkVector4f center;
    boundsIn.getCenter(center);
    for (int i = 0; i < 4; ++i)
    {
        // Select the child quadrant in XZ and replace Y with the two height samples.
        const hkVector4fComparison selectMask = masks[i];
        childBounds[i].m_min.setSelect(selectMask, center, boundsIn.m_min);
        // Q14: Separate the masked upper bound and midpoint before merging them.
        const __m128 centerHighBits = _mm_and_ps(boundsIn.m_max.m_quad, selectMask.m_mask);
        const __m128 centerLowBits = _mm_andnot_ps(selectMask.m_mask, center.m_quad);
        childBounds[i].m_max.m_quad = _mm_or_ps(centerHighBits, centerLowBits);

        hkVector4fComparison mask;
        mask.set(static_cast<hkVector4ComparisonMask::Mask>(hkVector4ComparisonMask::MASK_X << i));
        childBounds[i].m_min.setComponent<1>(extractHeight(mask, minHeights));
        childBounds[i].m_max.setComponent<1>(extractHeight(mask, maxHeights));

        hkAabb local, aabbWs;
        local.m_min.setMul(childBounds[i].m_min, scale);
        local.m_max.setMul(childBounds[i].m_max, scale);
        hkAabbUtil::calcAabb(toWorld, local, aabbWs);
        aabbWs.m_max.add(halfExtents);
        aabbWs.m_min.sub(halfExtents);

        hkSimdFloat32 fraction = earlyOut;
        hkBool32 hit = intersectRayAabb(ray, aabbWs, fraction);
        entries[i].setAll(fraction);
        entries[i].setInt24W(hit ? i : 8);
    }

    // Push farther children first so that the LIFO walk visits nearer cells first.
    sortFartherFirst(entries[0], entries[2]);
    sortFartherFirst(entries[1], entries[3]);
    sortFartherFirst(entries[0], entries[1]);
    sortFartherFirst(entries[2], entries[3]);
    sortFartherFirst(entries[1], entries[2]);
    for (int j = 0; j < 4; ++j)
    {
        const int idx = entries[j].getInt16W();
        if (idx < 4)
        {
            QuadTreeNode& child = stack[count++];
            child.m_level = level;
            child.m_x = 2 * x + (((idx + 1) >> 1) & 1);
            child.m_z = 2 * z + ((idx >> 1) & 1);
            child.m_aabb = childBounds[idx];
        }
    }
}

__forceinline QuadTreeNode* QuadTreeWalker::getNextLeafExtendedRay(const hkcdRay& ray, const hkVector4f& halfExtents,
    const hkTransformf& toWorld, const hkVector4f& scale, const hkSimdFloat32& earlyOut)
{
    while (m_stackSize > 0)
    {
        const QuadTreeNode& node = *(m_stack + m_stackSize - 1);
        const int nodeLevel = node.m_level;
        if (nodeLevel == 0)
        {
            if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ)
            {
                const QuadTreeNode& leaf = m_stack[static_cast<size_t>(m_stackSize) - 1];
                m_storage->getQuadInfoAt(leaf.m_x, leaf.m_z,
                    m_cachedQuad.m_heights, m_cachedQuad.m_shapeTag, m_cachedQuad.m_flip);
                m_quad.m_heights = m_cachedQuad.m_heights;
                m_quad.m_shapeTag = m_cachedQuad.m_shapeTag;
                m_quad.m_flip = m_cachedQuad.m_flip;
                return &m_stack[--m_stackSize];
            }
            --m_stackSize;
            continue;
        }

        // Q14: Keep the packed minima and maxima together for the four child tests.
        hkVector4f heights[2];
        const hkAabb& bounds = m_stack[m_stackSize - 1].m_aabb;
        heights[0].setAll(bounds.m_min.getComponent<1>());
        heights[1].setAll(bounds.m_max.getComponent<1>());
        if (nodeLevel - 1 >= m_shape->m_minMaxTreeCoarseness)
            m_shape->getCoarseMinMax(nodeLevel - 1, node.m_x, node.m_z, heights[0], heights[1]);

        const QuadTreeNode& top = *(m_stack + m_stackSize - 1);
        const QuadTreeNode& parent = m_stack[m_stackSize - 1];
        descend(m_stack, m_stackSize, parent.m_aabb, heights[0], heights[1], top.m_x, top.m_z,
            top.m_level - 1, ray, halfExtents, earlyOut, scale, toWorld);
    }
    return 0;
}

template<int ShapeType>
void hknpHeightFieldShape_castShape(hknpCollisionQueryContext*, const hknpShapeCastQuery*, const hknpShapeQueryInfo*,
    const hkcdRay&, const hkVector4f&, const hkcdRay&, const hkVector4f&, const hknpHeightFieldShape*,
    const hknpQueryFilterData*, const hknpShapeQueryInfo*, const hkTransformf&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414f6b50
// Walk the swept volume through the scaled height field. Recheck each leaf
// against the collector's current limit before dispatching its two triangles.
template<> void hknpHeightFieldShape_castShape<1>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo, const hkcdRay& rayInTargetSpace, const hkVector4f& rayHalfExtentsInTargetSpace,
    const hkcdRay& ray, const hkVector4f& rayHalfExtents, const hknpHeightFieldShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData, const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf& queryToTarget, const hkTransformf& targetToWorld, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    QuadTreeWalker quadTreeWalker;
    {
        hkVector4f rayEndInTargetSpace;
        hkAabb targetBounds;
        rayEndInTargetSpace.setAddMul(rayInTargetSpace.m_origin, rayInTargetSpace.m_direction,
            rayInTargetSpace.m_direction.getComponent<3>());
        targetBounds.m_min.setMin(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        targetBounds.m_min.sub(rayHalfExtentsInTargetSpace);
        targetBounds.m_max.setMax(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        targetBounds.m_max.add(rayHalfExtentsInTargetSpace);
        QuadTreeWalker_ctor(&quadTreeWalker, targetShape, targetBounds.m_min, targetBounds.m_max);
    }

    const bool stopAtFirstHit = (collector->m_hints & 1) != 0;
    hkVector4fComparison extractMask[4];
    extractMask[0].set(hkVector4ComparisonMask::MASK_NONE);
    extractMask[1].set(hkVector4ComparisonMask::MASK_X);
    extractMask[2].set(hkVector4ComparisonMask::MASK_Z);
    extractMask[3].set(hkVector4ComparisonMask::MASK_XZ);

    while (const QuadTreeNode* leaf = quadTreeWalker.getNextLeafExtendedRay(ray, rayHalfExtents, targetToWorld,
        targetShape->m_intToFloatScale, collector->m_earlyOutHitFraction))
    {
        {
            hkSimdFloat32 earlyOut = collector->m_earlyOutHitFraction;
            hkAabb expAabb, aabbWs;
            const hkAabb& bounds = leaf->m_aabb;
            const hkVector4f scale = targetShape->m_intToFloatScale;
            expAabb.m_min.setMul(bounds.m_min, scale);
            expAabb.m_max.setMul(bounds.m_max, scale);
            hkAabbUtil::calcAabb(targetToWorld, expAabb, aabbWs);
            aabbWs.m_max.add(rayHalfExtents);
            aabbWs.m_min.sub(rayHalfExtents);
            if (!intersectRayAabb(ray, aabbWs, earlyOut))
                continue;
        }

        hkVector4f vertices[4];
        for (int v = 0; v < 4; ++v)
        {
            // Q14: Select the corner first, then insert the height and apply the scale.
            const hkVector4fComparison& mask = extractMask[v];
            const hkVector4f upper = leaf->m_aabb.m_max;
            const __m128 selected = _mm_and_ps(mask.m_mask, upper.m_quad);
            const __m128 rest = _mm_andnot_ps(mask.m_mask, leaf->m_aabb.m_min.m_quad);
            vertices[v].m_quad = _mm_or_ps(selected, rest);
            vertices[v].setComponent<1>(quadTreeWalker.m_quad.m_heights.getComponent(v));
            vertices[v].mul(targetShape->m_intToFloatScale);
        }

        hknpQueryFilterData targetChildShapeFilterData = *targetShapeFilterData;
        const hkUint16 targetChildShapeTag = quadTreeWalker.m_quad.m_shapeTag;
        hknpShapeQueryInfo targetChildShapeInfo(*targetShapeInfo);
        targetChildShapeInfo.m_parentShape = targetShape;

        for (int i = 0; i < 2; ++i)
        {
            hknpTriangleShape* targetTriangleShape = queryContext->m_targetTriangle;
            targetTriangleShape->m_convexRadius = targetShape->m_convexRadius;
            if (i == 0)
            {
                const hkVector4f& flipVert = quadTreeWalker.m_quad.m_flip ? vertices[3] : vertices[2];
                targetTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
            }
            else
            {
                // Q14: Keep the shared second corner by value as the other endpoint changes.
                const hkVector4f corner2 = vertices[2];
                targetTriangleShape->_setVertices(quadTreeWalker.m_quad.m_flip ? vertices[0] : vertices[1],
                    corner2, vertices[3]);
            }

            targetChildShapeInfo.m_shapeKeyPath = targetShapeInfo->m_shapeKeyPath;
            unsigned key = (leaf->m_z << (targetShape->m_numBitsX + 1)) + leaf->m_x * 2 + i;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(key, targetShape->m_numShapeKeyBits);
            if (queryContext->m_shapeTagCodec)
            {
                const hknpShapeTagCodec* codec = queryContext->m_shapeTagCodec;
                codec->decode(targetChildShapeTag, 2, targetShapeInfo->m_body, targetShapeInfo->m_rootShape,
                    targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key, targetTriangleShape, targetChildShapeFilterData);
                if (query->m_filter)
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA = {{query->m_filterData.m_materialId,
                        query->m_filterData.m_collisionFilterInfo, query->m_filterData.m_userData}, queryShapeInfo->m_body,
                        queryShapeInfo->m_rootShape, queryShapeInfo->m_parentShape, queryShapeInfo->m_shapeKeyPath.m_key, query->m_shape};
                    hknpCollisionFilter::FilterInput shapeFilterInputB = {{targetChildShapeFilterData.m_materialId,
                        targetChildShapeFilterData.m_collisionFilterInfo, targetChildShapeFilterData.m_userData}, targetShapeInfo->m_body,
                        targetShapeInfo->m_rootShape, targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key, targetTriangleShape};
                    if (!query->m_filter->isCollisionEnabled(2, !queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                        continue;
                }
            }

            queryContext->m_dispatcher->castShape(queryContext, *query, *queryShapeInfo,
                targetTriangleShape, targetChildShapeFilterData, targetChildShapeInfo, queryToTarget,
                queryAndTargetSwapped, collector, startCollector);
            if (stopAtFirstHit && collector->hasHit())
                return;
        }
    }
}

static_assert(sizeof(hknpCollisionQueryContext) == 0x28, "query context");
static_assert(sizeof(hknpShapeCastQuery) == 0x80, "shape cast query");
static_assert(sizeof(hknpShapeQueryInfo) == 0x60, "query info");
static_assert(sizeof(hknpHeightFieldShape) == 0xf0, "height field");
static_assert(sizeof(QuadTreeNode) == 0x30, "walker stack element");
static_assert(offsetof(hknpTriangleShape, m_vertices) == 0x30, "triangle vertices");
static_assert(offsetof(hknpTriangleShape, m_planes) == 0x40, "triangle planes");
}   // namespace f4m_1414f6b50

// @f4 0x1414f7830
// hknpHeightFieldShape_castShape<0>   hknpheightfieldshapequeries.cxx:167
namespace f4m_1414f7840 {
// hknpHeightFieldShape_castShape<false> (target shape not scaled): walks the height field's min/max quad tree with
// the ray extended by the query's half extents, and casts the query shape against the two triangles of every leaf cell
// the ray enters. The walker (QuadTreeWalker<false,false>) is the anonymous-namespace class of the height field unit;
// its constructor stays out of line in the game (QuadTreeWalker_ctor_2), everything else is written here as the game inlines it.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionFilter;
class hkRefCountedProperties;
class hknpCollisionResult;
class hknpShapeSignals;
class hknpShapeCollector;
class hknpCollisionQueryCollector;
struct hkcdVertex;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpCdBody;
struct hkGeometry;
struct hkDiagonalizedMassProperties;

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual hknpShapeSignals* getMutationSignals() const = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex&) const = 0;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(uint32_t, hkVector4f&, uint32_t&) const = 0;
    virtual int32_t getFaceVertices(int, const hkVector4f&, hkcdVertex*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, unsigned, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const = 0;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(unsigned*, int, unsigned, const GetShapeKeysConfig&) const = 0;
    virtual int getLeafShapes(const unsigned*, unsigned int, hknpShapeCollector&) const = 0;
    virtual void castRayImpl(hknpCollisionQueryCollector*, const hknpRayCastQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryPointImpl(hknpCollisionQueryCollector*, const hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const = 0;
    virtual void queryAabbImpl(hknpCollisionQueryCollector*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkAabb*) const = 0;
    virtual void queryAabbCollectorImpl(hknpCollisionQueryCollector*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const = 0;
    virtual uint32_t selectLevelOfDetail(const void*, const hknpCdBody&, const hknpCdBody&, bool) const = 0;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const = 0;
    virtual void buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry&) const = 0;
    virtual void checkConsistency() const = 0;

    unsigned short m_flags;              // 0x10
    unsigned char m_numShapeKeyBits;     // 0x12
    unsigned char m_dispatchType;        // 0x13
    float m_convexRadius;                // 0x14
    hkUlong m_userData;                  // 0x18
    hkRefCountedProperties* m_properties; // 0x20
};

static_assert(sizeof(hknpShape) == 0x30, "hknpShape is 16-byte aligned");

class hknpCompositeShape : public hknpShape
{
public:
    struct EdgeWeldingMap
    {
        unsigned m_secondaryKeyMask;
        unsigned m_secondaryKeyBits;
        hkArray<unsigned short> m_primaryKeyToIndex;
        hkArray<unsigned short> m_valueAndSecondaryKeys;
    };
    EdgeWeldingMap m_edgeWeldingMap;      // 0x28
    unsigned m_shapeTagCodecInfo;         // 0x50
};

struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    hkArray<MinMaxLevel> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int, int, hkVector4f&, hkUint16&, hkBool32&) const = 0;
    virtual void getCoarseMinMax(int, int, int, hkVector4f&, hkVector4f&) const = 0;

    hkAabb m_aabb;                        // 0x60
    hkVector4f m_floatToIntScale;         // 0x80
    hkVector4f m_intToFloatScale;         // 0x90
    int m_intSizeX;                       // 0xa0
    int m_intSizeZ;                       // 0xa4
    int m_numBitsX;                       // 0xa8
    int m_numBitsZ;                       // 0xac
    hknpMinMaxQuadTree m_minMaxTree;      // 0xb0
    int m_minMaxTreeCoarseness;           // 0xe0
    hkBool m_includeShapeKeyInSdfContacts; // 0xe4
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT {};
template <int N> struct HeightCacheT { hkVector4f m_cache[N]; int m_numEntries; };

struct QuadTreeWalkerStackElement
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <typename TShape, typename TCache>
struct QuadCollector
{
    const TShape* m_shape;

    void collect4Heights(int x, int z, hkVector4f& heights, hkUint16& shapeTag, hkBool32& triangleFlip)
    {
        m_shape->getQuadInfoAt(x, z, heights, shapeTag, triangleFlip);
    }
};

template <typename TShape, typename TCache>
struct TriangleEvaluator : public QuadCollector<TShape, TCache>
{
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    hkBool32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        this->collect4Heights(x, z, m_heights, m_shapeTag, m_triangleFlip);
    }
};
}

#define HK_NULL 0

struct hknpQueryFilterData
{
    unsigned short m_materialId;        // 0x00
    unsigned int m_collisionFilterInfo; // 0x04
    hkUlong m_userData;                 // 0x08
};

extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];   // shape key prefix masks, indexed by the number of bits already in the key

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;

    __forceinline unsigned int makeKey(unsigned int subKey, hkUint8 numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(hkUint32) * 8 - size)) - 1;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, hkUint8 numBits)
    {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& parent)
        : m_body(parent.m_body), m_rootShape(parent.m_rootShape), m_parentShape(parent.m_parentShape),
          m_shapeKeyPath(parent.m_shapeKeyPath), m_shapeToWorld(parent.m_shapeToWorld), m_shapeKeyMask(0)
    {
        m_shapeIsScaled = parent.m_shapeIsScaled;
        m_shapeScaleMode = parent.m_shapeScaleMode;
        m_shapeScale = parent.m_shapeScale;
        m_shapeScaleOffset = parent.m_shapeScaleOffset;
        m_shapeConvexRadius = parent.m_shapeConvexRadius;
    }
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        SHAPE_CAST = 2,
    };
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;

    int m_hints;                       // 0x08
    hkSimdFloat32 m_earlyOutThreshold; // 0x10
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;   // 0x00
    hknpQueryFilterData m_filterData;      // 0x08
    uint8_t m_levelOfDetail;         // 0x18
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;    // 0x20
    hkcdRay m_ray;                         // 0x30
    hkPadSpu<float> m_accuracy;            // 0x60
    hkPadSpu<float> m_startTolerance;      // 0x64
    hkPadSpu<float> m_hitTolerance;        // 0x68
    hkPadSpu<const hknpBody*> m_body;      // 0x70
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;  // 0x00
        const hknpBody* m_body;            // 0x10
        const hknpShape* m_rootShape;      // 0x18
        const hknpShape* m_parentShape;    // 0x20
        unsigned int m_shapeKey;           // 0x28
        const hknpShape* m_shape;          // 0x30
    };

    virtual int filterBodyPairs(const void*, void*, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData&) const = 0;
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* childShape,
        hknpQueryFilterData& filterDataInOut) const = 0;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher; // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;             // 0x08
    hknpTriangleShape* m_queryTriangle;                   // 0x10
    hknpTriangleShape* m_targetTriangle;                  // 0x18
    unsigned int m_externallyAllocatedTriangles;          // 0x20
};

template <class T>
struct RelativeShapeArray
{
    unsigned short m_size;
    unsigned short m_offset;

    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};

static __forceinline hkVector4f makePlane(hkVector4f ab, hkVector4f ac, const hkVector4f& a)
{
    hkVector4f plane;
    hkVector4f normal;
    normal.setCross(ab, ac);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    // Q14: Form the plane-distance products before summing the XYZ lanes.
    hkVector4f products;
    products.m_quad = _mm_mul_ps(normal.m_quad, a.m_quad);
    plane.setXYZ_W(normal, -products.horizontalAdd<3>());
    plane.mul(invLength);
    return plane;
}

class hknpTriangleShape : public hknpShape
{
public:
    __declspec(align(16)) RelativeShapeArray<hkVector4f> m_vertices;  // 0x30
    char m_convexShapeTail[12];                 // 0x34
    RelativeShapeArray<hkVector4f> m_planes;    // 0x40

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
        hknpCollisionQueryCollector*) const;
};

__forceinline void hknpTriangleShape::_setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
{
    hkVector4f ab, ac;
    ab.setSub(b, a);
    hkVector4f* verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();
    ac.setSub(c, a);
    const hkVector4f plane = makePlane(ab, ac, a);
    verts[0] = a;
    verts[1] = b;
    verts[2] = c;
    verts[3] = a;
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(0);
    planes[0] = plane;
    planes[2] = plane;
    planes[3] = plane;
    planes[1].setNeg<4>(plane);
}

// the walker's constructor stays out of line in the game
void QuadTreeWalker_ctor_2(void* walker, const hknpHeightFieldShape* shape, const hkVector4f& min, const hkVector4f& max);

namespace hknpHeightFieldShapeUtils
{
__forceinline unsigned int shapeKeyFromCoordinates(int x, int z, const hknpHeightFieldShape* shape, int index)
{
    return (z << (shape->m_numBitsX + 1)) + (x * 2) + index;
}
}

namespace
{
using namespace hknpHeightFieldShapeUtils;

template <bool TA, bool TB>
class QuadTreeWalker
{
public:
    enum ENodeEval
    {
        NODE_EVAL_INVALID = 0,
        NODE_EVAL_DESCEND,
        NODE_EVAL_LEAF,
    };

    QuadTreeWalkerStackElement m_stack[48];   // 0x000
    int m_count;                              // 0x900
    const hknpHeightFieldShape* m_shape;      // 0x908
    hkVector4f m_heights;                     // 0x910
    unsigned short m_shapeTag;                // 0x920
    hkBool32 m_triangleFlip;              // 0x924
    TriangleEvaluator<hknpHeightFieldShape, NoCacheT> m_evaluator; // 0x930

    __forceinline QuadTreeWalkerStackElement& top() { return m_stack[m_count - 1]; }

    __forceinline ENodeEval evalTop();
    __forceinline void calcNextMinMax(hkVector4f* minY, hkVector4f* maxY);
    __forceinline QuadTreeWalkerStackElement* getNextLeafExtendedRay(const hkcdRay& ray, const hkVector4f& halfExtents,
        const hkSimdFloat32& accuracy);
};

typedef QuadTreeWalker<false, false> Walker00;

template <bool TA, bool TB>
__forceinline typename QuadTreeWalker<TA, TB>::ENodeEval QuadTreeWalker<TA, TB>::evalTop()
{
    if (top().m_level == 0)
    {
        if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top().m_x, top().m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return NODE_EVAL_LEAF;
        }
        return NODE_EVAL_INVALID;
    }
    return NODE_EVAL_DESCEND;
}

template <bool TA, bool TB>
__forceinline void QuadTreeWalker<TA, TB>::calcNextMinMax(hkVector4f* minY, hkVector4f* maxY)
{
    hkVector4f& minYOut = *minY;
    hkVector4f& maxYOut = *maxY;
    minYOut.setAll(top().m_aabb.m_min.getComponent<1>());
    maxYOut.setAll(top().m_aabb.m_max.getComponent<1>());
    if (top().m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
    {
        m_shape->getCoarseMinMax(top().m_level - 1, top().m_x, top().m_z, minYOut, maxYOut);
    }
}

__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4f rayInvDirection, hkAabb aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp; dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar; dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, hkAabb aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// Same lane broadcast as hkVector4f::getComponent(int), with a shared lane mask
// for the lower and upper Y bounds of each child.
__forceinline hkSimdFloat32 extractHeight(hkVector4f v, hkVector4fComparison cmp)
{
    __m128 selected = _mm_and_ps(v.m_quad, cmp.m_mask);
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1, 0, 3, 2)));
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2, 3, 0, 1)));
    return hkSimdFloat32::convert(selected);
}

__forceinline void sortByX(hkVector4f& a, hkVector4f& b)
{
    const hkVector4f left = a;
    const hkVector4f right = b;
    hkVector4fComparison less = left.getComponent<0>().less(right.getComponent<0>());
    a.setSelect(less, right, left);
    b.setSelect(less, left, right);
}

__forceinline void expandByExtents(const hkAabb& original, const hkVector4f& halfExtents, hkAabb& expAabb)
{
    expAabb.m_min.setSub(original.m_min, halfExtents);
    // Q14: Expand the upper corner in place.
    expAabb.m_max = original.m_max;
    expAabb.m_max.add(halfExtents);
}

// Q14: Select the upper X/Z corner of a child from the parent maximum and center.
static __forceinline __m128 selectLanes(__m128 mask, __m128 hi, const __m128& lo)
{
    return _mm_or_ps(_mm_and_ps(hi, mask), _mm_andnot_ps(mask, lo));
}

__forceinline void descendQuadTreeWithExtendedRay(QuadTreeWalkerStackElement* stack, int& count, const hkAabb& parentAabb,
    const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level, const hkcdRay& ray,
    const hkVector4f& halfExtents, const hkSimdFloat32& accuracy)
{
    --count;

    hkVector4fComparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_XZ);
    mask[3].set(hkVector4ComparisonMask::MASK_Z);

    hkVector4f fractions[4];
    hkAabb subAabb[4];
    hkVector4f center;
    parentAabb.getCenter(center);

    for (int i = 0; i < 4; i++)
    {
        subAabb[i].m_min.setSelect(mask[i], center, parentAabb.m_min);
        subAabb[i].m_max.m_quad = selectLanes(mask[i].m_mask, parentAabb.m_max.m_quad, center.m_quad);
        hkVector4fComparison cmp;
        cmp.set(static_cast<hkVector4ComparisonMask::Mask>(hkVector4ComparisonMask::MASK_X << i));
        hkSimdFloat32 minYi = extractHeight(minY, cmp);
        subAabb[i].m_min.setComponent<1>(minYi);
        hkSimdFloat32 maxYi = extractHeight(maxY, cmp);
        subAabb[i].m_max.setComponent<1>(maxYi);

        hkAabb expAabb;
        expandByExtents(subAabb[i], halfExtents, expAabb);
        hkSimdFloat32 fraction = accuracy;
        hkBool32 hit = hkcdIntersectRayAabb(ray, expAabb, &fraction);
        fractions[i].setAll(fraction);
        fractions[i].setInt24W(hit ? i : 8);
    }

    // Visit the nearest child first by pushing the farthest hit first.
    sortByX(fractions[0], fractions[2]);
    sortByX(fractions[1], fractions[3]);
    sortByX(fractions[0], fractions[1]);
    sortByX(fractions[2], fractions[3]);
    sortByX(fractions[1], fractions[2]);

    for (unsigned int i = 0; i < 4; i++)
    {
        int index = fractions[i].getInt16W();
        if (index < 4)
        {
            QuadTreeWalkerStackElement& e = stack[count++];
            e.m_level = level;
            e.m_x = x * 2 + (((index + 1) >> 1) & 1);
            e.m_z = z * 2 + ((index >> 1) & 1);
            e.m_aabb = subAabb[index];
        }
    }
}

template <bool TA, bool TB>
__forceinline QuadTreeWalkerStackElement* QuadTreeWalker<TA, TB>::getNextLeafExtendedRay(const hkcdRay& ray, const hkVector4f& halfExtents,
    const hkSimdFloat32& accuracy)
{
    while (m_count > 0)
    {
        ENodeEval eval = evalTop();
        if (eval == NODE_EVAL_DESCEND)
        {
            hkVector4f minY, maxY;
            calcNextMinMax(&minY, &maxY);
            descendQuadTreeWithExtendedRay(m_stack, m_count, top().m_aabb, minY, maxY, top().m_x, top().m_z,
                top().m_level - 1, ray, halfExtents, accuracy);
        }
        else if (eval == NODE_EVAL_LEAF)
        {
            return &m_stack[--m_count];
        }
        else
        {
            --m_count;
        }
    }
    return HK_NULL;
}

}

// src: PC_PDB_2019 0x1414f7840
template <char TTargetIsScaled>
void hknpHeightFieldShape_castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo, const hkcdRay& rayInTargetSpace, const hkVector4f& rayHalfExtentsInTargetSpace,
    const hkcdRay& ray, const hkVector4f& rayHalfExtents, const hknpHeightFieldShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData, const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf& queryToTarget, const hkTransformf& targetToWorld, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    QuadTreeWalker<false, false> quadTreeWalker;
    {
        hkVector4f rayEndInTargetSpace;
        rayEndInTargetSpace.setAddMul(rayInTargetSpace.m_origin, rayInTargetSpace.m_direction, rayInTargetSpace.m_direction.getComponent<3>());
        hkVector4f rayMinInTargetSpace;
        rayMinInTargetSpace.setMin(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        hkVector4f rayMaxInTargetSpace;
        rayMaxInTargetSpace.setMax(rayInTargetSpace.m_origin, rayEndInTargetSpace);
        rayMinInTargetSpace.sub(rayHalfExtentsInTargetSpace);
        rayMaxInTargetSpace.add(rayHalfExtentsInTargetSpace);
        QuadTreeWalker_ctor_2(&quadTreeWalker, targetShape, rayMinInTargetSpace, rayMaxInTargetSpace);
    }

    const bool stopAtFirstHit = (collector->m_hints & 1) != 0;
    hkVector4fComparison extractMask[4];
    extractMask[0].set(hkVector4ComparisonMask::MASK_NONE);
    extractMask[1].set(hkVector4ComparisonMask::MASK_X);
    extractMask[2].set(hkVector4ComparisonMask::MASK_Z);
    extractMask[3].set(hkVector4ComparisonMask::MASK_XZ);

    while (QuadTreeWalkerStackElement* leaf = quadTreeWalker.getNextLeafExtendedRay(ray, rayHalfExtents,
        collector->m_earlyOutThreshold))
    {
        {
            hkAabb expAabb;
            expandByExtents(leaf->m_aabb, rayHalfExtents, expAabb);
            hkSimdFloat32 fraction = collector->m_earlyOutThreshold;
            if (!hkcdIntersectRayAabb(ray, expAabb, &fraction))
            {
                continue;
            }
        }

        hkVector4f vertices[4];
        for (int v = 0; v < 4; ++v)
        {
            // Q14: Retain the unmasked minimum lanes, then insert the maximum lanes.
            hkVector4f& vertex = vertices[v];
            vertex = leaf->m_aabb.m_min;
            vertex.zeroIfTrue(extractMask[v]);
            vertex.m_quad = _mm_or_ps(_mm_and_ps(extractMask[v].m_mask, leaf->m_aabb.m_max.m_quad), vertex.m_quad);
            vertex.setComponent<1>(quadTreeWalker.m_heights.getComponent(v));
            vertex.mul(targetShape->m_intToFloatScale);
        }
        hknpQueryFilterData targetChildShapeFilterData = *targetShapeFilterData;
        const hkUint16 targetChildShapeTag = quadTreeWalker.m_shapeTag;
        hknpShapeQueryInfo targetChildShapeInfo(*targetShapeInfo);
        targetChildShapeInfo.m_parentShape = targetShape;
        for (int i = 0; i < 2; i++)
        {
            hknpTriangleShape* targetTriangleShape = queryContext->m_targetTriangle;
            targetTriangleShape->m_convexRadius = targetShape->m_convexRadius;
            if (i == 0)
            {
                targetTriangleShape->_setVertices(vertices[0], quadTreeWalker.m_triangleFlip ? vertices[3] : vertices[2], vertices[1]);
            }
            else
            {
                const hkVector4f& flipVert = quadTreeWalker.m_triangleFlip ? vertices[0] : vertices[1];
                targetTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
            }

            // The siblings share a parent key. Start each triangle from that prefix.
            targetChildShapeInfo.m_shapeKeyPath = targetShapeInfo->m_shapeKeyPath;
            targetChildShapeInfo.m_shapeKeyPath.appendSubKey(
                hknpHeightFieldShapeUtils::shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, targetShape, i), targetShape->m_numShapeKeyBits);

            if (queryContext->m_shapeTagCodec)
            {
                const hknpShapeTagCodec* codec = queryContext->m_shapeTagCodec;
                codec->decode(targetChildShapeTag, hknpCollisionQueryType::SHAPE_CAST,
                    targetShapeInfo->m_body, targetShapeInfo->m_rootShape, targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key,
                    targetTriangleShape, targetChildShapeFilterData);
                if (query->m_filter)
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA = {{query->m_filterData.m_materialId,
                        query->m_filterData.m_collisionFilterInfo, query->m_filterData.m_userData}, queryShapeInfo->m_body,
                        queryShapeInfo->m_rootShape, queryShapeInfo->m_parentShape, queryShapeInfo->m_shapeKeyPath.m_key, query->m_shape};
                    hknpCollisionFilter::FilterInput shapeFilterInputB = {{targetChildShapeFilterData.m_materialId,
                        targetChildShapeFilterData.m_collisionFilterInfo, targetChildShapeFilterData.m_userData}, targetShapeInfo->m_body,
                        targetShapeInfo->m_rootShape, targetShape, targetChildShapeInfo.m_shapeKeyPath.m_key, targetTriangleShape};
                    if (!query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !queryAndTargetSwapped,
                        shapeFilterInputA, shapeFilterInputB))
                    {
                        continue;
                    }
                }
            }
            queryContext->m_dispatcher->castShape(queryContext, *query, *queryShapeInfo, targetTriangleShape,
                targetChildShapeFilterData, targetChildShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
            if (stopAtFirstHit && collector->hasHit())
            {
                return;
            }
        }
    }
}

template void hknpHeightFieldShape_castShape<false>(hknpCollisionQueryContext*, const hknpShapeCastQuery*,
    const hknpShapeQueryInfo*, const hkcdRay&, const hkVector4f&, const hkcdRay&, const hkVector4f&, const hknpHeightFieldShape*,
    const hknpQueryFilterData*, const hknpShapeQueryInfo*, const hkTransformf&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

static_assert(sizeof(hknpHeightFieldShape) == 0xf0, "height field shape");
static_assert(offsetof(hknpHeightFieldShape, m_includeShapeKeyInSdfContacts) == 0xe4, "SDF options");
static_assert(sizeof(hknpShapeCastQuery) == 0x80, "cast query");
static_assert(sizeof(hknpShapeQueryInfo) == 0x60, "query info");
static_assert(offsetof(hknpCollisionQueryContext, m_dispatcher) == 0, "m_dispatcher");
static_assert(offsetof(hknpCollisionQueryContext, m_shapeTagCodec) == 8, "m_shapeTagCodec");
static_assert(offsetof(hknpCollisionQueryContext, m_queryTriangle) == 16, "m_queryTriangle");
static_assert(offsetof(hknpCollisionQueryContext, m_targetTriangle) == 24, "m_targetTriangle");
static_assert(offsetof(hknpShapeQueryInfo, m_body) == 0, "m_body");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeKeyPath) == 24, "m_shapeKeyPath");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeToWorld) == 32, "m_shapeToWorld");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeConvexRadius) == 48, "m_shapeConvexRadius");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeIsScaled) == 52, "m_shapeIsScaled");
static_assert(offsetof(hknpShapeQueryInfo, m_shapeScaleMode) == 56, "m_shapeScaleMode");
static_assert(offsetof(hknpTriangleShape, m_vertices) == 48, "m_vertices");
static_assert(offsetof(hknpTriangleShape, m_planes) == 64, "m_planes");
static_assert(offsetof(Walker00, m_count) == 2304, "m_count");
static_assert(offsetof(Walker00, m_shape) == 2312, "m_shape");
static_assert(offsetof(Walker00, m_heights) == 2320, "m_heights");
static_assert(offsetof(Walker00, m_shapeTag) == 2336, "m_shapeTag");
static_assert(offsetof(Walker00, m_triangleFlip) == 2340, "m_triangleFlip");
static_assert(offsetof(Walker00, m_evaluator) == 2352, "m_evaluator");
static_assert(sizeof(QuadTreeWalkerStackElement)==48,"stack element");
static_assert(offsetof(RelativeShapeArray<hkVector4f>, m_offset) == 2, "relative offset");
}   // namespace f4m_1414f7840

// @f4 0x1414f8650
// `anonymous namespace'::QuadTreeWalker<1,0>::QuadTreeWalker<1,0>   hknpheightfieldshape.cpp:88
namespace f4m_1414f8660 {
class hknpHeightFieldShape {
public:
  char shapeHeader[96];
  struct Bounds {
    hkVector4f m_min, m_max;
  } m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
};

namespace {
struct StackEntry {
  hkVector4f m_min, m_max;
  int m_level, m_x, m_z, m_child;
};
namespace hknpHeightFieldShapeUtils {
__forceinline void rayCastFindStartCell(StackEntry &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
} // namespace hknpHeightFieldShapeUtils
template <int flipX, int flipZ> class QuadTreeWalker {
  StackEntry m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  hkVector4f m_query[2];
  const hknpHeightFieldShape *m_heightField;

public:
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape,
                 const hkVector4f &posA, const hkVector4f &posB);
};
template <>
// src: PC_PDB_2019 0x1414f8660
QuadTreeWalker<1, 0>::QuadTreeWalker(
    const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA,
    const hkVector4f &posB)
    : m_heightField(shape) {
  hkVector4f lo, hi;
  m_shape = shape;
  lo.setMul(m_shape->m_aabb.m_min, shape->m_floatToIntScale);
  hi.setMul(m_shape->m_aabb.m_max, shape->m_floatToIntScale);
  hknpHeightFieldShapeUtils::rayCastFindStartCell(
      m_stack[0], posA, posB, m_shape->m_intSizeX, m_shape->m_intSizeZ,
      lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
  m_stack[0].m_child = 0;
  m_stackSize = 1;
}
} // namespace
}   // namespace f4m_1414f8660

// @f4 0x1414f88b0
// `anonymous namespace'::QuadTreeWalker<0,1>::QuadTreeWalker<0,1>   hknpheightfieldshape.cpp:88
namespace f4m_1414f88c0 {
class hknpHeightFieldShape {
public:
  char shapeHeader[96];
  struct Bounds {
    hkVector4f m_min, m_max;
  } m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
};

namespace {
struct StackEntry {
  hkVector4f m_min, m_max;
  int m_level, m_x, m_z, m_child;
};
namespace hknpHeightFieldShapeUtils {
__forceinline void rayCastFindStartCell(StackEntry &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
} // namespace hknpHeightFieldShapeUtils
template <int flipX, int flipZ> class QuadTreeWalker {
  StackEntry m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  hkVector4f m_query[2];
  const hknpHeightFieldShape *m_heightField;

public:
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape,
                 const hkVector4f &posA, const hkVector4f &posB);
};
template <>
// src: PC_PDB_2019 0x1414f88c0
QuadTreeWalker<0, 1>::QuadTreeWalker(
    const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA,
    const hkVector4f &posB)
    : m_heightField(shape) {
  hkVector4f lo, hi;
  m_shape = shape;
  lo.setMul(m_shape->m_aabb.m_min, shape->m_floatToIntScale);
  hi.setMul(m_shape->m_aabb.m_max, shape->m_floatToIntScale);
  hknpHeightFieldShapeUtils::rayCastFindStartCell(
      m_stack[0], posA, posB, m_shape->m_intSizeX, m_shape->m_intSizeZ,
      lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
  m_stack[0].m_child = 0;
  m_stackSize = 1;
}
} // namespace
}   // namespace f4m_1414f88c0

// @f4 0x1414f8b10
// `anonymous namespace'::QuadTreeWalker<0,0>::QuadTreeWalker<0,0>   hknpheightfieldshape.cpp:88
namespace f4m_1414f8b20 {
class hknpHeightFieldShape {
public:
  char shapeHeader[96];
  struct Bounds {
    hkVector4f m_min, m_max;
  } m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
};

namespace {
struct StackEntry {
  hkVector4f m_min, m_max;
  int m_level, m_x, m_z, m_child;
};
namespace hknpHeightFieldShapeUtils {
__forceinline void rayCastFindStartCell(StackEntry &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
} // namespace hknpHeightFieldShapeUtils
template <int flipX, int flipZ> class QuadTreeWalker {
  StackEntry m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  hkVector4f m_query[2];
  const hknpHeightFieldShape *m_heightField;

public:
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape,
                 const hkVector4f &posA, const hkVector4f &posB);
};
template <>
// src: PC_PDB_2019 0x1414f8b20
QuadTreeWalker<0, 0>::QuadTreeWalker(
    const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA,
    const hkVector4f &posB)
    : m_heightField(shape) {
  hkVector4f lo, hi;
  m_shape = shape;
  lo.setMul(m_shape->m_aabb.m_min, shape->m_floatToIntScale);
  hi.setMul(m_shape->m_aabb.m_max, shape->m_floatToIntScale);
  hknpHeightFieldShapeUtils::rayCastFindStartCell(
      m_stack[0], posA, posB, m_shape->m_intSizeX, m_shape->m_intSizeZ,
      lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
  m_stack[0].m_child = 0;
  m_stackSize = 1;
}
} // namespace
}   // namespace f4m_1414f8b20

// @f4 0x1414f8e90
// hknpHeightFieldShape::`scalar deleting destructor'
namespace f4m_1414f8ea0 {
struct Object_1414f8ea0
{
    void* vtable;                 
    uint8_t unk08;                
    uint8_t unk09;                
    uint16_t allocSize;           
    uint8_t unk0c[0x24];          
    uint8_t unk30[0x80];          
    uint8_t unkB0[0x40];          
};

struct Allocator_1414f8ea0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, unsigned int size);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

void hknpMinMaxQuadTree_dtor(void* member);
void hknpSparseCompactMap_dtor(void* member);
void hknpShape_dtor(Object_1414f8ea0* object);

Object_1414f8ea0* hknpHeightFieldShape_scalar_deleting_destructor(Object_1414f8ea0* object, unsigned int deleteFlags)
{
    hknpMinMaxQuadTree_dtor(&object->unkB0);
    hknpSparseCompactMap_dtor(&object->unk30);
    hknpShape_dtor(object);
    if (deleteFlags & 1)
    {
        unsigned int size = 0xf0;
        if (object->allocSize != 0xffff)
            size = object->allocSize;
        Allocator_1414f8ea0* allocator = *(Allocator_1414f8ea0**)((uint8_t*)TlsGetValue(hkMemoryRouter_s_memoryRouter) + 0x58);
        allocator->unk10(object, size);
    }
    return object;
}
}   // namespace f4m_1414f8ea0

// @f4 0x1414f8f10
// hkArrayBase<hkGeometry::Triangle>::_expandOne   hkarray.inl:361
namespace f4m_1414f8f20 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& hkArrayBase_expandOne(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1414f8f20

// @f4 0x1414f8f60
// hkArrayBase<hkVector4f>::_expandOne   hkarray.inl:361
namespace f4m_1414f8f70 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& hkArrayBase_expandOne_2(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1414f8f70

// @f4 0x1414f8fb0
// hkArrayBase<unsigned int>::_pushBack   hkarray.inl:274
namespace f4m_1414f8fc0 {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1414f8fc0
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

template void hkArrayBase<unsigned int>::_pushBack(hkMemoryAllocator& alloc, unsigned int const& t);
}   // namespace f4m_1414f8fc0

// @f4 0x1414f9000
// hknpTriangleShape::_setVertices   hknptriangleshape.inl:49
namespace f4m_1414f9010 {
class hkcdVertex : public hkVector4f {};

template <typename T>
class hkRelArray
{
public:
    T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
protected:
    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
};

class hknpConvexShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    hkRelArray<hkVector4f> m_planes;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void _setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);
};

// src: PC_PDB_2019 0x1414f9010
void hknpTriangleShape::_setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c)
{
    hkVector4f* __restrict verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();

    hkVector4f normal;
    hkVector4UtilImpl<hkFloat32>::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();

    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invNormalLen);

    verts[0] = a;
    verts[1] = b;
    verts[2] = c;
    verts[3] = a;
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(0);

    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
}
}   // namespace f4m_1414f9010

// @f4 0x1414f9160
// hknpAabbQueryUtil::addHit   hknpcollisionresult.inl:346
namespace f4m_1414f9170 {
struct IntArray_1414f9170 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_1414f9170* array, uint32_t allocatorTag);

void hknpAabbQueryUtil_addHit(void* arg1, void* arg2, int32_t value, IntArray_1414f9170* array)
{
    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1414f9170

// @f4 0x1414f91b0
// hknpAabbQueryUtil::addHit   hknpcollisionresult.inl:381
namespace f4m_1414f91c0 {
// src: Havok handle types and collision layout
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(int value)
        : hkHandle(value)
    {}
};

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialId>
{
    __forceinline explicit hknpMaterialId(int value)
        : hkHandle(value)
    {}
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionId>
{};

struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityId>
{};

class hknpShape;

// src: reasoned bounds and key layout
struct hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key2;
};

// src: PC_PDB_2019 body layout
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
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
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: initial fraction used in an AABB hit
extern const hkReal DAT_142cbf224;

// src: collision result passed to the hit collector
struct hknpCollisionQueryType
{
    enum Enum
    {
        AABB_QUERY = 5
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline BodyInfo()
            : m_materialId(hknpMaterialId::InvalidValue),
              m_shapeKey(0xffffffff),
              m_collisionFilterInfo(0),
              m_userData(0)
        {}

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    __forceinline hknpCollisionResult()
        : m_position(_mm_setzero_ps()),
          m_normal(_mm_setzero_ps()),
          m_fraction(DAT_142cbf224),
          m_hitFlags(0)
    {}

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkEnum<hknpCollisionQueryType::Enum, hkUint32> m_queryType;
    hkUint32 m_hitFlags;
};

// src: PC_PDB_2019 collector layout and virtual hit dispatch
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x1414f91c0
struct hknpAabbQueryUtil
{
    static void addHit(const hknpBody* __restrict queryBody,
                       const hknpBody* __restrict targetBody,
                       unsigned int targetShapeKey,
                       hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x1414f91c0
void hknpAabbQueryUtil::addHit(const hknpBody* __restrict queryBody,
                             const hknpBody* __restrict targetBody,
                             unsigned int targetShapeKey,
                             hknpCollisionQueryCollector* collector)
{
    // Q14: The result has an explicitly aligned stack allocation.
    __declspec(align(16)) hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_QUERY;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
}
}   // namespace f4m_1414f91c0

// @f4 0x1414f9260
// hknpAabbQueryUtil::addHit   hknpcollisionresult.inl:331
namespace f4m_1414f9270 {
struct IntArray_1414f9170;

struct IntArray_f9270_1414f9270 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_1414f9170*,uint32_t);

void hknpAabbQueryUtil_addHit_2(void* arg1, void* arg2, void* arg3, int32_t value, void* arg5, IntArray_f9270_1414f9270* array)
{
    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_1414f9170*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1414f9270

// @f4 0x1414f93a0
// hknpMinMaxQuadTree::buildTree   hknpminmaxquadtree.inl:114
namespace f4m_1414f93b0 {
struct hknpMinMaxQuadTree;

struct MinMaxLevel_1414f93b0
{
    uint8_t pad[0x10];
    uint16_t m_xRes;    // 0x10
    uint16_t m_yRes;    // 0x12
};

struct hknpMinMaxQuadTree
{
    MinMaxLevel_1414f93b0* m_coarseTreeData;   // hkArray data
    int m_size;
    int m_capacityAndFlags;
    uint32_t pad;
    float m_offset[4];
    float m_multiplier;
    float m_invMultiplier;

    void updateRegion(int minX, int minY, int maxX, int maxY, float* newMinOut, float* newMaxOut);
    void buildTree(float* newMinOut, float* newMaxOut);
};

// src: PC_PDB_2019 0x1414f93b0
void hknpMinMaxQuadTree::buildTree(float* newMinOut, float* newMaxOut)
{
    updateRegion(0, 0, m_coarseTreeData[0].m_xRes - 1, m_coarseTreeData[0].m_yRes - 1, newMinOut, newMaxOut);
}
}   // namespace f4m_1414f93b0

// @f4 0x1414f93e0
// `anonymous namespace'::QuadTreeWalker<1,0>::calcClosestDistanceSquaredLowerEstimate   hknpheightfieldshape.cpp:280
namespace f4m_1414f93f0 {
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
  hkVector4f bx, ax;
  bx.setBroadcast<0>(right);
  ax.setBroadcast<0>(left);
  hkVector4fComparison mask = ax.less(bx);
  hkVector4f hi;
  hi.setSelect(mask, right, left);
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
  center.setAdd(aabb.m_max, aabb.m_min);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    const hkVector4fComparison quadrant = mask[i];
    subAabb[i].m_min.setSelect(quadrant, center, aabb.m_min);
    subAabb[i].m_max.setSelect(quadrant, aabb.m_max, center);
    subAabb[i].m_min.setComponent<1>(minY.getComponent(i));
    subAabb[i].m_max.setComponent<1>(maxY.getComponent(i));
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(subAabb[i].m_min, intToFloatScale);
    scaledAabb.m_max.setMul(subAabb[i].m_max, intToFloatScale);
    hkAabb worldAabb;
    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, worldAabb);
    worldAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.m_quad = _mm_add_ps(worldAabb.m_max.m_quad, cvxHalfExtent.m_quad);
    hkVector4f nearest;
    nearest.setMin(upper, cvxCenter);
    nearest.setMax(worldAabb.m_min, nearest);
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
template <int WorldSpace, int Cache> struct QuadTreeWalker {
  __forceinline void calcNextMinMax(hkVector4f &minY, hkVector4f &maxY) const {
    const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
    minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
    maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
    if (node.m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
      m_shape->getMinMax(node.m_level - 1, node.m_x, node.m_z, &minY, &maxY);
  }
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
  bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                               const hkTransformf &heightfieldToWorld, int lowLevel,
                                               const hkVector4f &queryCenter, const hkVector4f &queryHalfExtent,
                                               const hkSimdFloat32 &maxSquaredDist,
                                               hkSimdFloat32 *__restrict distSquaredOut);
};

} // namespace

// src: PC_PDB_2019 0x1414f93f0
template <>
bool QuadTreeWalker<1, 0>::calcClosestDistanceSquaredLowerEstimate(const hkVector4f &intToFloatScale,
                                                                   const hkTransformf &heightfieldToWorld,
                                                                   int lowLevel, const hkVector4f &queryCenter,
                                                                   const hkVector4f &queryHalfExtent,
                                                                   const hkSimdFloat32 &maxSquaredDist,
                                                                   hkSimdFloat32 *__restrict distSquaredOut) {
  hkSimdFloat32 best = maxSquaredDist;
  bool found = false;
  while (m_stackSize) {
    const int count = m_stackSize;
    const QuadTreeWalkerStackElement &node = (m_stack + count)[-1];
    enum NodeType { Outside, Internal, Leaf };
    NodeType type;
    if (node.m_level == 0) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        m_collector.get(node.m_x, node.m_z);
        m_quad.m_heights = m_collector.quad.m_heights;
        m_quad.m_shapeTag = m_collector.quad.m_shapeTag;
        m_quad.m_flip = m_collector.quad.m_flip;
        type = Leaf;
      } else {
        type = Outside;
      }
    } else {
      type = Internal;
    }
    if (type == Leaf || node.m_level <= lowLevel) {
      hkAabb box = m_stack[m_stackSize - 1].m_aabb;
      if (type == Leaf) {
        box.m_min.setComponent<1>(m_quad.m_heights.horizontalMin<4>());
        box.m_max.setComponent<1>(m_quad.m_heights.horizontalMax<4>());
      }
      box.m_min.mul(intToFloatScale);
      box.m_max.mul(intToFloatScale);
      hkAabb worldAabb;
      hkAabbUtil::calcAabb(heightfieldToWorld, box, worldAabb);
      worldAabb.m_min.sub(queryHalfExtent);
      hkVector4f upper;
      upper.setAdd(queryHalfExtent, worldAabb.m_max);
      hkVector4f nearest;
      nearest.setMin(upper, queryCenter);
      nearest.setMax(worldAabb.m_min, nearest);
      nearest.sub(queryCenter);
      hkSimdFloat32 distance = nearest.lengthSquared<3>();
      if (distance < best) {
        best = distance;
        found = true;
        if (distance.isLessEqualZero())
          break;
      }
      --m_stackSize;
    } else if (type == Outside) {
      --m_stackSize;
    } else {
      hkVector4f maxY, minY;
      calcNextMinMax(minY, maxY);
      const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
      const int nextLevel = parent.m_level - 1;
      hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
          m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z, nextLevel,
          best, queryHalfExtent, queryCenter, intToFloatScale, heightfieldToWorld);
    }
  }
  *distSquaredOut = best;
  return found;
}
}   // namespace f4m_1414f93f0

// @f4 0x1414f9ac0
// `anonymous namespace'::QuadTreeWalker<0,0>::calcClosestDistanceSquaredLowerEstimate   hknpheightfieldshape.cpp:280
namespace f4m_1414f9ad0 {
// src: rebuilt from the listing, PDB line map and PDB facts (PC_PDB_2019; hknpheightfieldshape.cpp and
// hknpheightfieldshapeutils.inl are not in the SDK tree); hkcdAabbAabbDistanceSquared follows Havok 2014 SDK
// Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl:10-21; center calculation follows Havok 2014 SDK
// Common/Base/Types/Geometry/Aabb/hkAabb.inl:125-129
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f   // hkVector4fComparison_maskToComparison of this unit
#define HKMASKALIGN_SPECIAL_MEMBERS   // the SDK declares the mask table HK_ALIGN16 (hkSseVector4Comparison.inl)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// src: hkPlanarPrelude.h:22717-22739 hkVector4f::getComponent(int), best_attempts[0] 2026-12-17
// Q14: selectComponent passes the vector and mask by value and shares the mask across both height reads.
__forceinline hkSimdFloat32 selectComponent(hkVector4f v, hkVector4fComparison lane)
{
    __m128 selected = _mm_and_ps(lane.m_mask, v.m_quad);
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1, 0, 3, 2)));
    selected = _mm_or_ps(selected, _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2, 3, 0, 1)));
    return hkSimdFloat32::convert(selected);
}

namespace hkAabbUtil {
	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);   // callee 0x1417c3bd0
}

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl:10-21
__forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, hkVector4fParameter center, hkVector4fParameter halfExtents)
{
	hkAabb		aabb;
	aabb.m_min.setSub(a.m_min, halfExtents);
	aabb.m_max.setAdd(a.m_max, halfExtents);

	hkVector4f	projection;
	projection.setMin(aabb.m_max, center);
	projection.setMax(aabb.m_min, projection);

	return projection.distanceToSquared(center);
}

class hknpHeightFieldShape
{
public:
	virtual void FUN_vslot00();   // slots 0..29 are not used here
	virtual void FUN_vslot01();
	virtual void FUN_vslot02();
	virtual void FUN_vslot03();
	virtual void FUN_vslot04();
	virtual void FUN_vslot05();
	virtual void FUN_vslot06();
	virtual void FUN_vslot07();
	virtual void FUN_vslot08();
	virtual void FUN_vslot09();
	virtual void FUN_vslot10();
	virtual void FUN_vslot11();
	virtual void FUN_vslot12();
	virtual void FUN_vslot13();
	virtual void FUN_vslot14();
	virtual void FUN_vslot15();
	virtual void FUN_vslot16();
	virtual void FUN_vslot17();
	virtual void FUN_vslot18();
	virtual void FUN_vslot19();
	virtual void FUN_vslot20();
	virtual void FUN_vslot21();
	virtual void FUN_vslot22();
	virtual void FUN_vslot23();
	virtual void FUN_vslot24();
	virtual void FUN_vslot25();
	virtual void FUN_vslot26();
	virtual void FUN_vslot27();
	virtual void FUN_vslot28();
	virtual void FUN_vslot29();
	virtual void collect4Heights(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkUint32* triangleInfoOut) const;   // slot 30
	virtual void getQuadTreeMinMax(int level, int x, int z, hkVector4f* minYOut, hkVector4f* maxYOut) const;   // slot 31

	char m_pad08[0xa0 - 0x8];
	int m_intSizeX;   // 0xa0
	int m_intSizeZ;   // 0xa4
	char m_padA8[0xe0 - 0xa8];
	int m_minQuadTreeLevel;   // 0xe0
};

namespace hknpHeightFieldShapeUtils
{
	struct QuadTreeWalkerStackElement
	{
		hkAabb m_aabb;   // 0x0
		int m_level;   // 0x20
		int m_x;   // 0x24
		int m_z;   // 0x28
		float m_minSquaredDist;   // 0x2c
	};

	struct NoCacheT {};

	template <typename SHAPE, typename CACHE>
	struct QuadCollector
	{
		const SHAPE* m_shape;

		void collect4Heights(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkUint32* triangleInfoOut);
	};

	// src: PC_PDB_2019 0x1414fa5f0
	// @f4-second-body 0x1414fa5f0
	template <typename SHAPE, typename CACHE>
	__forceinline void QuadCollector<SHAPE, CACHE>::collect4Heights(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkUint32* triangleInfoOut)
	{
		m_shape->collect4Heights(x, z, heightsOut, infoOut, triangleInfoOut);
	}

	template <typename SHAPE, typename CACHE>
	struct TriangleEvaluator
	{
		QuadCollector<SHAPE, CACHE> m_collector;   // 0x0
		char m_pad08[0x10 - 0x8];
		hkVector4f m_heights;   // 0x10
		hkUint16 m_info;   // 0x20
		hkUint32 m_triangleInfo;   // 0x24

		void gatherHeightsAndInfo(int x, int z);
	};

	// src: PC_PDB_2019 0x1414fac00
	// @f4-second-body 0x1414fac00
	template <typename SHAPE, typename CACHE>
	__forceinline void TriangleEvaluator<SHAPE, CACHE>::gatherHeightsAndInfo(int x, int z)
	{
		m_collector.collect4Heights(x, z, &m_heights, &m_info, &m_triangleInfo);
	}

	// src: PC_PDB_2019 0x1414e8130
	// @f4-second-body 0x1414e8130
	__forceinline void sortByX(hkVector4f& a, hkVector4f& b)
	{
		hkVector4f tmpA = a;
		hkVector4f tmpB = b;
		hkVector4fComparison cmp = tmpA.getComponent<0>().less(tmpB.getComponent<0>());
		a.setSelect(cmp, tmpB, tmpA);
		b.setSelect(cmp, tmpA, tmpB);
	}


}

namespace
{
	enum ENodeEval
	{
		NODE_OUTSIDE = 0,
		NODE_INTERNAL = 1,
		NODE_LEAF = 2
	};

	template <int A, int B>
	class QuadTreeWalker
	{
	public:
		enum { TRANSFORM_TO_WORLD = B };
		hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement m_stack[48];   // 0x0
		int m_stackSize;   // 0x900
		const hknpHeightFieldShape* m_shape;   // 0x908
		hkVector4f m_heights;   // 0x910
		hkUint16 m_info;   // 0x920
		hkUint32 m_triangleInfo;   // 0x924
		char m_pad928[0x930 - 0x928];
		hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;   // 0x930

		hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& top();

		void calcNextMinMax(int rotOffset, hkVector4f* __restrict minY, hkVector4f* __restrict maxY);

		bool calcClosestDistanceSquaredLowerEstimate(const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld, int lowLevel,
			const hkVector4f& queryCenter, const hkVector4f& queryHalfExtent, const hkSimdFloat32& maxSquaredDist, hkSimdFloat32* distSquaredOut);
	};

	// src: PC_PDB_2019 0x1414fa340
	// @f4-second-body 0x1414fa340
	template <int A, int B>
	__forceinline void QuadTreeWalker<A, B>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minY, hkVector4f* __restrict maxY)
	{
		minY->setAll(m_stack[m_stackSize - 1].m_aabb.m_min.getComponent<1>());
		maxY->setAll(m_stack[m_stackSize - 1].m_aabb.m_max.getComponent<1>());
		int nextlevel = top().m_level - 1;
		if (nextlevel >= m_shape->m_minQuadTreeLevel)
		{
			m_shape->getQuadTreeMinMax(nextlevel, top().m_x, top().m_z, minY, maxY);
			switch (rotOffset)
			{
			case 1:
				minY->setPermutation<hkVectorPermutation::YZWX>(*minY);
				maxY->setPermutation<hkVectorPermutation::YZWX>(*maxY);
				break;
			case 2:
				minY->setPermutation<hkVectorPermutation::ZWXY>(*minY);
				maxY->setPermutation<hkVectorPermutation::ZWXY>(*maxY);
				break;
			case 3:
				minY->setPermutation<hkVectorPermutation::WXYZ>(*minY);
				maxY->setPermutation<hkVectorPermutation::WXYZ>(*maxY);
				break;
			default:
				break;
			}
		}
	}

	// src: PC_PDB_2019 0x1414fe250
	// @f4-second-body 0x1414fe250
	template <int A, int B>
	__forceinline hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& QuadTreeWalker<A, B>::top()
	{
		return m_stack[m_stackSize - 1];
	}

	// src: PC_PDB_2019 `anonymous namespace'::QuadTreeWalker<0,0>::calcClosestDistanceSquaredLowerEstimate (hknpHeightFieldShape.cpp:280-336)
	template <int A, int B>
	bool QuadTreeWalker<A, B>::calcClosestDistanceSquaredLowerEstimate(const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld, int lowLevel,
		const hkVector4f& queryCenter, const hkVector4f& queryHalfExtent, const hkSimdFloat32& maxSquaredDist, hkSimdFloat32* distSquaredOut)
	{
		hkSimdFloat32 maxCurrentSquaredDist = maxSquaredDist;
		bool res = false;
		while (m_stackSize)
		{
			// src: PC_PDB_2019 evalTop inlined at hknpHeightFieldShape.cpp:285, shared attempt 17 Dec (node and level)
			ENodeEval nodeEval;
			const hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& node = *(m_stack + m_stackSize - 1);
			const int level = node.m_level;
			if (level == 0)
			{
				if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ)
				{
					m_evaluator.gatherHeightsAndInfo(node.m_x, node.m_z);
					m_heights = m_evaluator.m_heights;
					m_info = m_evaluator.m_info;
					m_triangleInfo = m_evaluator.m_triangleInfo;
					nodeEval = NODE_LEAF;
				}
				else nodeEval = NODE_OUTSIDE;
			}
			else nodeEval = NODE_INTERNAL;
			if (nodeEval == NODE_LEAF || level <= lowLevel)
			{
				hkAabb scaledAabb;
				scaledAabb = (m_stack + m_stackSize - 1)->m_aabb;
				if (nodeEval == NODE_LEAF)
				{
					scaledAabb.m_min.setComponent<1>(m_heights.horizontalMin<4>());
					scaledAabb.m_max.setComponent<1>(m_heights.horizontalMax<4>());
				}
				scaledAabb.m_min.setMul(intToFloatScale, scaledAabb.m_min);
				scaledAabb.m_max.setMul(intToFloatScale, scaledAabb.m_max);

				hkSimdFloat32 dist;
				if (TRANSFORM_TO_WORLD)
				{
					hkAabb scaledAabbWs;
					hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWs);
					dist = hkcdAabbAabbDistanceSquared(scaledAabbWs, queryCenter, queryHalfExtent);
				}
				else
				{
					dist = hkcdAabbAabbDistanceSquared(scaledAabb, queryCenter, queryHalfExtent);
				}

				if (dist < maxCurrentSquaredDist)
				{
					maxCurrentSquaredDist = dist;
					res = true;
					if (dist.isLessEqualZero())
					{
						break;
					}
				}
				m_stackSize--;
			}
			else if (nodeEval == NODE_OUTSIDE)
			{
				m_stackSize--;
			}
			else
			{
				hkVector4f maxY;
				hkVector4f minY;
				calcNextMinMax(0, &minY, &maxY);
				// src: PC_PDB_2019 descendQuadTreeWithClosestPoint<0> inlined at hknpHeightFieldShape.cpp:331
				const int nextlevel = top().m_level - 1;
				const int parentIndex = m_stackSize - 1;
				const int z = top().m_z;
				const int x = top().m_x;
				m_stackSize--;

				hkVector4fComparison mask[4];
				mask[0].set(hkVector4ComparisonMask::MASK_NONE);
				mask[1].set(hkVector4ComparisonMask::MASK_X);
				mask[2].set(hkVector4ComparisonMask::MASK_XZ);
				mask[3].set(hkVector4ComparisonMask::MASK_Z);

				// Q14: read the parent maximum before the minimum for the two child selections.
				const hkVector4f parentMax = m_stack[parentIndex].m_aabb.m_max;
				const hkVector4f parentMin = m_stack[parentIndex].m_aabb.m_min;
				hkVector4f center;
				center.setAdd(parentMin, parentMax);
				center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

				hkAabb subAabb[4];
				hkVector4f distSquared[4];
				for (int i = 0; i < 4; i++)
				{
					const hkVector4fComparison& quadrant = mask[i];
					subAabb[i].m_min.setSelect(quadrant, center, parentMin);
					subAabb[i].m_max.setSelect(quadrant, parentMax, center);
					hkVector4fComparison yMask; yMask.set((hkVector4ComparisonMask::Mask)(hkVector4ComparisonMask::MASK_X << i));
					subAabb[i].m_min.setComponent<1>(selectComponent(minY, yMask));
					subAabb[i].m_max.setComponent<1>(selectComponent(maxY, yMask));

					hkAabb scaledAabb;
					scaledAabb.m_min.setMul(intToFloatScale, subAabb[i].m_min);
					scaledAabb.m_max.setMul(intToFloatScale, subAabb[i].m_max);

					if (TRANSFORM_TO_WORLD)
					{
						hkAabb scaledAabbWS;
						hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, scaledAabbWS);
						distSquared[i].setAll(hkcdAabbAabbDistanceSquared(scaledAabbWS, queryCenter, queryHalfExtent));
					}
					else
					{
						distSquared[i].setAll(hkcdAabbAabbDistanceSquared(scaledAabb, queryCenter, queryHalfExtent));
					}
					distSquared[i].setInt24W(i);
				}

				hknpHeightFieldShapeUtils::sortByX(distSquared[0], distSquared[2]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[1], distSquared[3]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[0], distSquared[1]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[2], distSquared[3]);
				hknpHeightFieldShapeUtils::sortByX(distSquared[1], distSquared[2]);

				for (int i = 0; i < 4; i++)
				{
					hkSimdFloat32 distSq = distSquared[i].getComponent<0>();
					if (distSq > maxCurrentSquaredDist)
					{
						continue;
					}
					int index = distSquared[i].getInt16W();
					hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement& newElement = m_stack[m_stackSize++];
					distSq.store<1>(&newElement.m_minSquaredDist);
					newElement.m_level = nextlevel;
					newElement.m_x = x * 2 + (((index + 1) >> 1) & 1);
					newElement.m_z = z * 2 + ((index >> 1) & 1);
					newElement.m_aabb.m_min = subAabb[index].m_min;
					newElement.m_aabb.m_max = subAabb[index].m_max;
				}
			}
		}
		*distSquaredOut = maxCurrentSquaredDist;
		return res;
	}

	template bool QuadTreeWalker<0, 0>::calcClosestDistanceSquaredLowerEstimate(const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld, int lowLevel,
		const hkVector4f& queryCenter, const hkVector4f& queryHalfExtent, const hkSimdFloat32& maxSquaredDist, hkSimdFloat32* distSquaredOut);
}
}   // namespace f4m_1414f9ad0

// @f4 0x1414fa150
// `anonymous namespace'::QuadTreeWalker<1,0>::calcNextMinMax   hknpheightfieldshape.cpp:104
namespace f4m_1414fa160 {
// src: PC_PDB_2019 0x1414fa160
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<1, 0>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setBroadcast<1>(top().m_min);
    hkVector4f maxY;
    maxY.setBroadcast<1>(top().m_max);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
}   // namespace f4m_1414fa160

// @f4 0x1414fa240
// `anonymous namespace'::QuadTreeWalker<0,1>::calcNextMinMax   hknpheightfieldshape.cpp:104
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414fa250 {
// src: PC_PDB_2019 0x1414fa250
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_4

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<0, 1>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setBroadcast<1>(top().m_min);
    hkVector4f maxY;
    maxY.setBroadcast<1>(top().m_max);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
}   // namespace f4m_1414fa250
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414fa330
// `anonymous namespace'::QuadTreeWalker<0,0>::calcNextMinMax   hknpheightfieldshape.cpp:104
namespace f4m_1414fa340 {
// src: PC_PDB_2019 0x1414fa340

class hkVector4f {
public:
    __m128 m_quad;

    void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }

    void setAll(const hkVector4f& v, int i) {
        if (i == 1) {
            m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        }
    }

    template <int A, int B, int C, int D>
    void setPermutation(const hkVector4f& v) {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(D, C, B, A));
    }
};

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<0, 0>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setAll(top().m_min, 1);
    hkVector4f maxY;
    maxY.setAll(top().m_max, 1);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<1, 2, 3, 0>(*minYOut);
                permMax.setPermutation<1, 2, 3, 0>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<2, 3, 0, 1>(*minYOut);
                permMax.setPermutation<2, 3, 0, 1>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<3, 0, 1, 2>(*minYOut);
                permMax.setPermutation<3, 0, 1, 2>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
}   // namespace f4m_1414fa340

// @f4 0x1414fa4a0
// hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape,hknpHeightFieldShapeUtils::HeightCacheT<3> >::collect4Heights   hknpheightfieldshapeutils.inl:544
namespace f4m_1414fa4b0 {
class hknpHeightFieldShape
{
public:
    virtual void unk00_1414fa4b0();
    virtual void unk08_1414fa4b0();
    virtual void unk10_1414fa4b0();
    virtual void unk18_1414fa4b0();
    virtual void unk20_1414fa4b0();
    virtual void unk28_1414fa4b0();
    virtual void unk30_1414fa4b0();
    virtual void unk38_1414fa4b0();
    virtual void unk40_1414fa4b0();
    virtual void unk48_1414fa4b0();
    virtual void unk50_1414fa4b0();
    virtual void unk58_1414fa4b0();
    virtual void unk60_1414fa4b0();
    virtual void unk68_1414fa4b0();
    virtual void unk70_1414fa4b0();
    virtual void unk78_1414fa4b0();
    virtual void unk80_1414fa4b0();
    virtual void unk88_1414fa4b0();
    virtual void unk90_1414fa4b0();
    virtual void unk98_1414fa4b0();
    virtual void unkA0_1414fa4b0();
    virtual void unkA8_1414fa4b0();
    virtual void unkB0_1414fa4b0();
    virtual void unkB8_1414fa4b0();
    virtual void unkC0_1414fa4b0();
    virtual void unkC8_1414fa4b0();
    virtual void unkD0_1414fa4b0();
    virtual void unkD8_1414fa4b0();
    virtual void unkE0_1414fa4b0();
    virtual void unkE8_1414fa4b0();
    virtual void get4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;
};

namespace hknpHeightFieldShapeUtils {

template <int T>
struct HeightCacheT;

template <>
struct HeightCacheT<3>
{
    struct CacheEntry
    {
        int32_t x;
        int32_t z;
    };

    CacheEntry keys[8][8];
    hkVector4f heights[8][8];
    unsigned short shapeTags[8][8];
    unsigned char triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        if (keys[xIndex][zIndex].x != x || keys[xIndex][zIndex].z != z)
        {
            return false;
        }

        *heightOut = heights[xIndex][zIndex];
        *shapeTagOut = shapeTags[xIndex][zIndex];
        *triangleFlipOut = triangleFlips[xIndex][zIndex] != 0;
        return true;
    }

    void put(int x, int z, const hkVector4f& height, unsigned short tag, unsigned int flip)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        keys[xIndex][zIndex].x = x;
        keys[xIndex][zIndex].z = z;
        heights[xIndex][zIndex] = height;
        shapeTags[xIndex][zIndex] = tag;
        triangleFlips[xIndex][zIndex] = flip != 0;
    }
};

template <class Shape, class Cache>
struct QuadCollector;

template <>
struct QuadCollector<hknpHeightFieldShape, HeightCacheT<3> >
{
    const hknpHeightFieldShape* m_obj;
    uint64_t unk08;
    HeightCacheT<3> m_cache;

    void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut);
};

}

// src: PC_PDB_2019 0x1414fa4b0
void hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> >::collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
{
    if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
    {
        m_obj->get4Heights(x, z, heightOut, shapeTagOut, triangleFlipOut);
        m_cache.put(x, z, *heightOut, *shapeTagOut, *triangleFlipOut);
    }
}
}   // namespace f4m_1414fa4b0

// @f4 0x1414fa7b0
// `anonymous namespace'::QuadTreeWalker<1,0>::evalTop   hknpheightfieldshape.cpp:134
namespace f4m_1414fa7c0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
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
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa7c0
template <>
ENodeEval QuadTreeWalker<1, 0>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
}   // namespace f4m_1414fa7c0

// @f4 0x1414fa880
// `anonymous namespace'::QuadTreeWalker<0,1>::evalTop   hknpheightfieldshape.cpp:134
namespace f4m_1414fa890 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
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
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa890
template <>
ENodeEval QuadTreeWalker<0, 1>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
}   // namespace f4m_1414fa890

// @f4 0x1414fa950
// `anonymous namespace'::QuadTreeWalker<0,0>::evalTop   hknpheightfieldshape.cpp:134
namespace f4m_1414fa960 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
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
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa960
template <>
ENodeEval QuadTreeWalker<0, 0>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
}   // namespace f4m_1414fa960

// @f4 0x1414faa20
// hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414faa30 {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa30
template <>
hkGeometry::Triangle& hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkGeometry::Triangle));
    return m_data[m_size++];
}
}   // namespace f4m_1414faa30

// @f4 0x1414faa70
// hkArray<hkVector4f,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414faa80 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace f4m_1414faa80

// @f4 0x1414faac0
// hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,hknpHeightFieldShapeUtils::HeightCacheT<3> >::gatherHeightsAndInfo   hknpheightfieldshapeutils.inl:634
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1414faad0 {
// Havok's HK_FORCE_INLINE is __forceinline on MSVC (hkBaseDefs.h 1.10.155-era Havok).
#define HK_FORCE_INLINE __forceinline

class hknpHeightFieldShape
{
public:
    virtual void dtr_hkBaseObject() = 0;                     // 0x00
    virtual void firstVirtualTableFunction() = 0;            // 0x08
    virtual void getClassType() = 0;                         // 0x10
    virtual void deleteThisReferencedObject() = 0;           // 0x18
    virtual void getType() = 0;                              // 0x20
    virtual void calcSize() = 0;                             // 0x28
    virtual void calcAabb() = 0;                             // 0x30
    virtual void getMutationSignals() = 0;                   // 0x38
    virtual void getNumberOfSupportVertices() = 0;           // 0x40
    virtual void getSupportVertices() = 0;                   // 0x48
    virtual void getSupportingVertex() = 0;                  // 0x50
    virtual void convertVertexIdsToVertices() = 0;           // 0x58
    virtual void getNumberOfFaces() = 0;                     // 0x60
    virtual void getFaceInfo() = 0;                          // 0x68
    virtual void getFaceVertices() = 0;                      // 0x70
    virtual void getSupportingFace() = 0;                    // 0x78
    virtual void calcMinAngleBetweenFaces() = 0;             // 0x80
    virtual void getSignedDistances() = 0;                   // 0x88
    virtual void getSignedDistanceContacts() = 0;            // 0x90
    virtual void createShapeKeyMask() = 0;                   // 0x98
    virtual void getShapeKeys() = 0;                         // 0xA0
    virtual void getLeafShapes() = 0;                        // 0xA8
    virtual void castRayImpl() = 0;                          // 0xB0
    virtual void queryPointImpl() = 0;                       // 0xB8
    virtual void queryAabbImpl() = 0;                        // 0xC0
    virtual void queryAabbImpl_2() = 0;                      // 0xC8
    virtual void selectLevelOfDetail() = 0;                  // 0xD0
    virtual void buildMassProperties() = 0;                  // 0xD8
    virtual void buildSurfaceGeometry() = 0;                 // 0xE0
    virtual void checkConsistency() = 0;                     // 0xE8
    // src: PDB 1.10.155
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                               unsigned int* triangleFlipOut) = 0;  // 0xF0
};

namespace hknpHeightFieldShapeUtils
{

// src: PDB 1.10.155
template <int N>
struct HeightCacheT
{
    struct CacheElement
    {
        int m_x;
        int m_z;
    };

    CacheElement m_elements[8][8];
    hkVector4f m_heights[8][8];
    unsigned short m_shapeTags[8][8];
    hkBool m_triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int ix = x & 7;
        int iz = z & 7;
        if (m_elements[ix][iz].m_x != x || m_elements[ix][iz].m_z != z)
            return false;
        heightOut->m_quad = m_heights[ix][iz].m_quad;
        *shapeTagOut = m_shapeTags[ix][iz];
        *triangleFlipOut = (bool)m_triangleFlips[ix][iz] ? 1u : 0u;
        return true;
    }

    void set(int x, int z, const hkVector4f* heights, unsigned short shapeTag, unsigned int triangleFlip)
    {
        int ix = x & 7;
        int iz = z & 7;
        m_elements[ix][iz].m_x = x;
        m_elements[ix][iz].m_z = z;
        m_heights[ix][iz].m_quad = heights->m_quad;
        m_shapeTags[ix][iz] = shapeTag;
        m_triangleFlips[ix][iz] = hkBool(triangleFlip != 0);
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct QuadCollector
{
    SHAPE* m_obj;
    CACHE m_cache;

    // src: PC_PDB_2019 0x1414fac00
    HK_FORCE_INLINE void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                                         unsigned int* triangleFlipOut)
    {
        if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
        {
            m_obj->getQuadInfoAt(x, z, heightOut, shapeTagOut, triangleFlipOut);
            m_cache.set(x, z, heightOut, *shapeTagOut, *triangleFlipOut);
        }
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct __declspec(align(16)) TriangleEvaluator : QuadCollector<SHAPE, CACHE>
{
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z);
};

// src: PC_PDB_2019 0x1414faad0
void TriangleEvaluator<hknpHeightFieldShape, HeightCacheT<3> >::gatherHeightsAndInfo(int x, int z)
{
    this->collect4Heights(x, z, &this->m_heights, &this->m_shapeTag, &this->m_triangleFlip);
}

}  // namespace hknpHeightFieldShapeUtils
}   // namespace f4m_1414faad0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414fabf0
// hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,hknpHeightFieldShapeUtils::NoCacheT>::gatherHeightsAndInfo   hknpheightfieldshapeutils.inl:634
namespace f4m_1414fac00 {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  ((Callback6V)(*(uint64_t *)(*(int64_t *)*argument1 + 0xf0)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1 + 2), (uint64_t)(argument1 + 4), (uint64_t)((int64_t)argument1 + 0x24));
  return;
}
}   // namespace f4m_1414fac00

// @f4 0x1414fac30
// hknpHeightFieldShapeUtils::HeightCacheT<3>::get   hknpheightfieldshapeutils.inl:656
namespace f4m_1414fac40 {
struct __declspec(align(16)) Vec4
{
    __m128 m_quad;
};

struct __declspec(align(16)) HeightCache
{
    struct Key
    {
        int m_iKey0;
        int m_iKey1;
    };

    Key m_keys[8][8];               // 0x000
    Vec4 m_values[8][8];            // 0x200
    unsigned short m_words[8][8];   // 0x600
    unsigned char m_flags[8][8];    // 0x680
};

// src: PC_PDB_2019 0x1414fac40
bool hknpHeightFieldShapeUtils_HeightCacheT_get(HeightCache* apCache, int aiKey0, int aiKey1, Vec4& arValue,
                   unsigned short& arusWord, int& aiFlag)
{
    int iRow = aiKey0 & 7;
    int iCol = aiKey1 & 7;

    if (apCache->m_keys[iRow][iCol].m_iKey0 != aiKey0 || apCache->m_keys[iRow][iCol].m_iKey1 != aiKey1)
        return false;

    arValue.m_quad = _mm_load_ps((const float*)&apCache->m_values[iRow][iCol]);
    arusWord = apCache->m_words[iRow][iCol];
    aiFlag = apCache->m_flags[iRow][iCol] != 0;
    return true;
}
}   // namespace f4m_1414fac40

// @f4 0x1414fb310
// hknpMinMaxQuadTree::getMinMax   hknpminmaxquadtree.inl:31
namespace f4m_1414fb320 {
extern __declspec(align(16)) const float DAT_142dbc410[4];

// Each lane is split into two signed-convertible 16-bit halves.
static __forceinline void ConvertUnsignedLanes(const hkIntVector& vector, hkVector4f& vOut)
{
    hkQuadUint hi = _mm_srli_epi32(vector.m_quad, 16);
    hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(vector.m_quad, 16), 16);
    __m128 fHi = _mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(DAT_142dbc410));
    __m128 fLo = _mm_cvtepi32_ps(lo);
    __m128 result = _mm_add_ps(fHi, fLo);
    vOut.m_quad = result;
}

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 0x1414fb320
void hknpMinMaxQuadTree::getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
    if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
    {
        const int index = (x * coarseLevel.m_zRes + z) * 4;
        hkIntVector minMax;
        minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

        const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
        hkIntVector minIntVector;
        hkIntVector maxIntVector;
        hkVector4f minF;
        hkVector4f maxF;

        minIntVector.setConvertLowerU16ToU32(minMax);
        ConvertUnsignedLanes(minIntVector, minF);
        minOut->setAddMul(m_offset, minF, multiplier);
        maxIntVector.setConvertUpperU16ToU32(minMax);
        ConvertUnsignedLanes(maxIntVector, maxF);
        maxOut->setAddMul(m_offset, maxF, multiplier);

    }
}
}   // namespace f4m_1414fb320

// @f4 0x1414fb8d0
// `anonymous namespace'::QuadTreeWalker<0,0>::getNextLeafAabb   hknpheightfieldshape.cpp:159
namespace f4m_1414fb8e0 {
#define g_vectorfConstants g_vectorfConstants_f
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[64];
}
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
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int,
                           GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int,
                            struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *,
                           const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &,
                           const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *,
                              const class hknpPointQuery &,
                              const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *,
                             const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &,
                                  const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &,
                                   class hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &,
                                        class hkGeometry *) const;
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
  virtual void getQuadInfoAt(int x, int z, hkVector4f *heights,
                             hkUint16 *shapeTag, hkBool32 *flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f *minY,
                         hkVector4f *maxY) const;
};

struct hknpQueryAabbNmpUtil {
  static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child,
                                      hkAabb *nmp);
  template <int Mode>
  static __forceinline unsigned overlaps(const hkAabb &query,
                                         const hkAabb &child, hkAabb *nmp) {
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
__forceinline void
descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                        const hkAabb &aabb, const hkVector4f &minY,
                        const hkVector4f &maxY, int x, int z, int nextlevel,
                        const hkAabb &intAabb, hkAabb *nmpInOut) {
  --stackSize;
  hkVector4f center;
  aabb.getCenter(center);
  hkVector4fComparison mask0, mask1, mask2, mask3;
  hkAabb aabb0, aabb1, aabb2, aabb3;
  mask0.set(hkVector4ComparisonMask::MASK_NONE);
  mask1.set(hkVector4ComparisonMask::MASK_X);
  mask2.set(hkVector4ComparisonMask::MASK_XZ);
  mask3.set(hkVector4ComparisonMask::MASK_Z);
  aabb0.m_min.setSelect(mask0, center, aabb.m_min);
  aabb0.m_max.setSelect(mask0, aabb.m_max, center);
  aabb0.m_min.setComponent<1>(minY.getComponent<0>());
  aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
  aabb1.m_min.setSelect(mask1, center, aabb.m_min);
  aabb1.m_max.setSelect(mask1, aabb.m_max, center);
  aabb1.m_min.setComponent<1>(minY.getComponent<1>());
  aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
  aabb2.m_min.setSelect(mask2, center, aabb.m_min);
  aabb2.m_max.setSelect(mask2, aabb.m_max, center);
  aabb2.m_min.setComponent<1>(minY.getComponent<2>());
  aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
  aabb3.m_min.setSelect(mask3, center, aabb.m_min);
  aabb3.m_max.setSelect(mask3, aabb.m_max, center);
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
// The traversal is called from outside this definition and has a distinct
// compiled entry.
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &queryAabb,
                                              hkAabb *__restrict nmp);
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
      shape->getQuadInfoAt(x, z, &quad.m_heights, &quad.m_shapeTag,
                           &quad.m_flip);
      return quad;
    }
  } m_collector;
};

// src: PC_PDB_2019 0x1414fb8e0
template <>
QuadTreeWalkerStackElement *
QuadTreeWalker<0, 0>::getNextLeafAabb(const hkAabb &queryAabb,
                                      hkAabb *__restrict nmp) {
  while (m_stackSize) {
    const QuadTreeWalkerStackElement &node = (m_stack + m_stackSize)[-1];
    if (!node.m_level) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        const QuadTreeWalkerStackElement &leaf = (m_stack + m_stackSize)[-1];
        const QuadInfo &quad = m_collector.get(leaf.m_x, leaf.m_z);
        const hkUint16 shapeTag = quad.m_shapeTag;
        --m_stackSize;
        m_quad.m_heights = quad.m_heights;
        m_quad.m_shapeTag = shapeTag;
        m_quad.m_flip = quad.m_flip;
        return &m_stack[m_stackSize];
      }
      --m_stackSize;
    } else {
      hkVector4f maxY, minY;
      minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
      maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
      if (m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1 >=
          m_shape->m_minMaxTreeCoarseness)
        m_shape->getMinMax(
            m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1,
            node.m_x, node.m_z, &minY, &maxY);
      const QuadTreeWalkerStackElement &parent = (m_stack + m_stackSize)[-1];
      hknpHeightFieldShapeUtils::descendQuadTreeWithAabb<0>(
          m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY,
          parent.m_x, parent.m_z, parent.m_level - 1, queryAabb, nmp);
    }
  }
  return 0;
}
}   // namespace f4m_1414fb8e0

// @f4 0x1414fbdf0
// `anonymous namespace'::QuadTreeWalker<1,0>::getNextLeafClosestPoint   hknpheightfieldshape.cpp:185
namespace f4m_1414fbe00 {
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
  void* m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const&, hkAabb&) const;
  virtual hknpShapeSignals* getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
  virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
  virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f&, int&) const;
  virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
  virtual int getSupportingFace(hkVector4f const&, hkVector4f const&, hkcdGsk::Cache const*, bool, unsigned int,
                                hkVector4f&, int&) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const&, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer&) const;
  virtual struct hknpShapeKeyMask* createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
  virtual int getLeafShapes(unsigned int const*, int, struct hknpShapeCollector*) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&,
                           const class hknpQueryFilterData&, const class hknpShapeQueryInfo&,
                           class hknpCollisionQueryCollector*) const;
  virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&,
                              const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              hknpCollisionQueryCollector*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&, const hknpShapeQueryInfo&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*,
                             hkAabb*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             hknpCollisionQueryCollector*, hkAabb*) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
  virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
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
  virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &bvToWorld, const hkAabb &aabb,
              hkAabb &aabbOut);
}

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f& a, hkVector4f& b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask = left.getComponent<0>().less(right.getComponent<0>());
  hkVector4f hi;
  hi.setSelect(mask, right, left);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f* values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& aabb,
                                const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32& maxSquaredDist, const hkVector4f& cvxHalfExtent,
                                const hkVector4f& cvxCenter, const hkVector4f& intToFloatScale,
                                const hkTransformf& heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  hkVector4f center;
  center.m_quad = _mm_add_ps(_mm_load_ps(aabb.m_max.m_quad.m128_f32), aabb.m_min.m_quad);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    const hkVector4fComparison quadrant = mask[i];
    hkVector4f childMin, childMax;
    childMin.setSelect(quadrant, center, aabb.m_min);
    childMax.setSelect(quadrant, aabb.m_max, center);
    childMin.setComponent<1>(minY.getComponent(i));
    childMax.setComponent<1>(maxY.getComponent(i));
    subAabb[i].m_min = childMin;
    subAabb[i].m_max = childMax;
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(childMin, intToFloatScale);
    scaledAabb.m_max.setMul(childMax, intToFloatScale);
    hkAabb worldAabb;
    hkAabbUtil::calcAabb(heightfieldToWorld, scaledAabb, worldAabb);
    worldAabb.m_min.sub(cvxHalfExtent);
    worldAabb.m_max.add(cvxHalfExtent);
    hkVector4f nearest;
    nearest.setMin(worldAabb.m_max, cvxCenter);
    nearest.setMax(worldAabb.m_min, nearest);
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
    QuadTreeWalkerStackElement& newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
class hknpCollisionQueryCollector;
namespace {
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalkerStackElement* getNextLeafClosestPoint(const hknpCollisionQueryCollector&, const hkVector4f&,
                                                      const hkVector4f&, const hkVector4f&,
                                                      const hkTransformf&);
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

} // namespace

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x1414fbe00
template <>
QuadTreeWalkerStackElement* QuadTreeWalker<1, 0>::getNextLeafClosestPoint(
    const hknpCollisionQueryCollector& collector, const hkVector4f& halfExtent, const hkVector4f& center,
    const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld) {
  while (m_stackSize) {
    const QuadTreeWalkerStackElement& node = (m_stack + m_stackSize)[-1];
    if (!node.m_level) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        const QuadTreeWalkerStackElement& leaf = (m_stack + m_stackSize)[-1];
        const QuadInfo& quad = m_collector.get(leaf.m_x, leaf.m_z);
        const hkUint16 shapeTag = quad.m_shapeTag;
        --m_stackSize;
        m_quad.m_heights = quad.m_heights;
        m_quad.m_shapeTag = shapeTag;
        m_quad.m_flip = quad.m_flip;
        return &m_stack[m_stackSize];
      }
      --m_stackSize;
    } else {
      hkSimdFloat32 maxDistance;
      maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector.m_earlyOutThreshold);
      maxDistance.mul(maxDistance);
      hkSimdFloat32 distance;
      distance.load<1>(&m_stack[m_stackSize - 1].m_minSquaredDist);
      if (distance > maxDistance) {
        --m_stackSize;
        continue;
      }
      hkVector4f maxY, minY;
      minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
      maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
      if (m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
        m_shape->getMinMax(m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1, node.m_x, node.m_z,
                           &minY, &maxY);
      const QuadTreeWalkerStackElement& parent = (m_stack + m_stackSize)[-1];
      const int nextLevel = parent.m_level - 1;
      hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
          m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
          nextLevel, maxDistance, halfExtent, center, intToFloatScale, heightfieldToWorld);
    }
  }
  return 0;
}
}   // namespace f4m_1414fbe00

// @f4 0x1414fc370
// `anonymous namespace'::QuadTreeWalker<0,0>::getNextLeafClosestPoint   hknpheightfieldshape.cpp:185
namespace f4m_1414fc380 {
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
  void* m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const&, hkAabb&) const;
  virtual hknpShapeSignals* getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
  virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
  virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f&, int&) const;
  virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
  virtual int getSupportingFace(hkVector4f const&, hkVector4f const&, hkcdGsk::Cache const*, bool, unsigned int,
                                hkVector4f&, int&) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const&, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer&) const;
  virtual struct hknpShapeKeyMask* createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
  virtual int getLeafShapes(unsigned int const*, int, struct hknpShapeCollector*) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&,
                           const class hknpQueryFilterData&, const class hknpShapeQueryInfo&,
                           class hknpCollisionQueryCollector*) const;
  virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&,
                              const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              hknpCollisionQueryCollector*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&, const hknpShapeQueryInfo&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*,
                             hkAabb*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             hknpCollisionQueryCollector*, hkAabb*) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
  virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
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
  virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};
static __forceinline void orderByX(hkVector4f& a, hkVector4f& b) {
  hkVector4f left = a;
  hkVector4f right = b;
  hkVector4fComparison mask = right.getComponent<0>().greater(left.getComponent<0>());
  hkVector4f hi;
  hi.setSelect(mask, right, left);
  hkVector4f lo;
  lo.setSelect(mask, left, right);
  a = hi;
  b = lo;
}
static __forceinline void sortByX(hkVector4f* values) {
  orderByX(values[0], values[2]);
  orderByX(values[1], values[3]);
  orderByX(values[0], values[1]);
  orderByX(values[2], values[3]);
  orderByX(values[1], values[2]);
}
template <int Mode>
static __forceinline void
descendQuadTreeWithClosestPoint(QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& aabb,
                                const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel,
                                const hkSimdFloat32& maxSquaredDist, const hkVector4f& cvxHalfExtent,
                                const hkVector4f& cvxCenter, const hkVector4f& intToFloatScale,
                                const hkTransformf& heightfieldToWorld) {
  --stackSize;
  hkVector4f distSquared[4];
  hkVector4fComparison mask[4];
  mask[0].set(hkVector4ComparisonMask::MASK_NONE);
  mask[1].set(hkVector4ComparisonMask::MASK_X);
  mask[2].set(hkVector4ComparisonMask::MASK_XZ);
  mask[3].set(hkVector4ComparisonMask::MASK_Z);
  hkAabb subAabb[4];
  const hkVector4f& minCorner = aabb.m_min;
  hkVector4f center;
  center.setAdd(aabb.m_max, minCorner);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  for (int i = 0; i < 4; ++i) {
    const hkVector4fComparison quadrant = mask[i];
    hkVector4f childMin, childMax;
    // Select the upper half on each axis marked by the quadrant.
    childMin.m_quad =
        _mm_or_ps(_mm_and_ps(center.m_quad, quadrant.m_mask), _mm_andnot_ps(quadrant.m_mask, minCorner.m_quad));
    childMax.setSelect(quadrant, aabb.m_max, center);
    childMin.setComponent<1>(minY.getComponent(i));
    childMax.setComponent<1>(maxY.getComponent(i));
    subAabb[i].m_min = childMin;
    subAabb[i].m_max = childMax;
    hkAabb scaledAabb;
    scaledAabb.m_min.setMul(childMin, intToFloatScale);
    scaledAabb.m_max.setMul(childMax, intToFloatScale);
    scaledAabb.m_min.sub(cvxHalfExtent);
    hkVector4f upper;
    upper.setAdd(cvxHalfExtent, scaledAabb.m_max);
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
    QuadTreeWalkerStackElement& newElement = stack[stackSize++];
    distSq.store<1>(&newElement.m_minSquaredDist);
    newElement.m_level = nextlevel;
    newElement.m_x = 2 * x + (((index + 1) >> 1) & 1);
    newElement.m_z = 2 * z + ((index >> 1) & 1);
    newElement.m_aabb = subAabb[index];
  }
}

} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
class hknpCollisionQueryCollector;
namespace {
template <int Mode, int Cache> struct QuadTreeWalker {
  QuadTreeWalkerStackElement* getNextLeafClosestPoint(const hknpCollisionQueryCollector&, const hkVector4f&,
                                                      const hkVector4f&, const hkVector4f&,
                                                      const hkTransformf&);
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

} // namespace

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x1414fc380
template <>
QuadTreeWalkerStackElement* QuadTreeWalker<0, 0>::getNextLeafClosestPoint(
    const hknpCollisionQueryCollector& collector, const hkVector4f& halfExtent, const hkVector4f& center,
    const hkVector4f& intToFloatScale, const hkTransformf& heightfieldToWorld) {
  while (m_stackSize) {
    const QuadTreeWalkerStackElement& node = (m_stack + m_stackSize)[-1];
    if (!node.m_level) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        const QuadTreeWalkerStackElement& leaf = (m_stack + m_stackSize)[-1];
        const QuadInfo& quad = m_collector.get(leaf.m_x, leaf.m_z);
        const hkUint16 shapeTag = quad.m_shapeTag;
        --m_stackSize;
        m_quad.m_heights = quad.m_heights;
        m_quad.m_shapeTag = shapeTag;
        m_quad.m_flip = quad.m_flip;
        return &m_stack[m_stackSize];
      }
      --m_stackSize;
    } else {
      hkSimdFloat32 maxDistance;
      maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector.m_earlyOutThreshold);
      maxDistance.mul(maxDistance);
      hkSimdFloat32 distance;
      distance.load<1>(&m_stack[m_stackSize - 1].m_minSquaredDist);
      if (distance > maxDistance) {
        --m_stackSize;
        continue;
      }
      hkVector4f maxY, minY;
      minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
      maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
      if (m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1 >= m_shape->m_minMaxTreeCoarseness)
        m_shape->getMinMax(m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1, node.m_x, node.m_z,
                           &minY, &maxY);
      const QuadTreeWalkerStackElement& parent = (m_stack + m_stackSize)[-1];
      hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<0>(
          m_stack, m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
          parent.m_level - 1, maxDistance, halfExtent, center, intToFloatScale, heightfieldToWorld);
    }
  }
  return 0;
}
}   // namespace f4m_1414fc380

// @f4 0x1414fd3d0
// `anonymous namespace'::QuadTreeWalker<0,0>::getNextLeafRay   hknpheightfieldshape.cpp:225
namespace f4m_1414fd3e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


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
  void* m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const&, hkAabb&) const;
  virtual hknpShapeSignals* getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
  virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
  virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f&, int&) const;
  virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
  virtual int getSupportingFace(hkVector4f const&, hkVector4f const&, hkcdGsk::Cache const*, bool,
                                unsigned int, hkVector4f&, int&) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
  virtual int getSignedDistanceContacts(struct hknpCdBody const&, float, int,
                                        hkBlockStream<SdfContactPoint>::Writer&) const;
  virtual struct hknpShapeKeyMask* createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
  virtual int getLeafShapes(unsigned int const*, int, struct hknpShapeCollector*) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&,
                           const class hknpQueryFilterData&, const class hknpShapeQueryInfo&,
                           class hknpCollisionQueryCollector*) const;
  virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&,
                              const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              hknpCollisionQueryCollector*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&,
                             const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             hkArray<unsigned>*, hkAabb*) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             hknpCollisionQueryCollector*, hkAabb*) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
  virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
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
  virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
  virtual void getMinMax(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement {
  hkAabb m_aabb;
  int m_level, m_x, m_z;
  float m_minSquaredDist;
};

template <int I>
static __forceinline void childBounds(const hkAabb& aabb, const hkVector4f& center,
                                      const hkVector4fComparison& mask, const hkVector4f& minY,
                                      const hkVector4f& maxY, hkAabb& child) {
  child.m_min.setSelect(mask, center, aabb.m_min);
  child.m_max.setSelect(mask, aabb.m_max, center);
  child.m_min.setComponent<1>(minY.getComponent<I>());
  child.m_max.setComponent<1>(maxY.getComponent<I>());
}

static __forceinline int intersectBundle(const hkcdRay& ray, const hkAabb& box0, const hkAabb& box1,
                                         const hkAabb& box2, const hkAabb& box3,
                                         const hkSimdFloat32& fraction) {
  hkVector4f nearTime0, nearTime1, nearTime2, nearTime3, farTime0, farTime1, farTime2, farTime3;
  hkVector4f lo0, lo1, lo2, lo3, hi0, hi1, hi2, hi3;
  lo0.setSub(box0.m_min, ray.m_origin);
  hi0.setSub(box0.m_max, ray.m_origin);
  lo0.mul(ray.m_invDirection);
  hi0.mul(ray.m_invDirection);
  lo1.setSub(box1.m_min, ray.m_origin);
  hi1.setSub(box1.m_max, ray.m_origin);
  lo1.mul(ray.m_invDirection);
  hi1.mul(ray.m_invDirection);
  lo2.setSub(box2.m_min, ray.m_origin);
  hi2.setSub(box2.m_max, ray.m_origin);
  lo2.mul(ray.m_invDirection);
  hi2.mul(ray.m_invDirection);
  lo3.setSub(box3.m_min, ray.m_origin);
  hi3.setSub(box3.m_max, ray.m_origin);
  lo3.mul(ray.m_invDirection);
  hi3.mul(ray.m_invDirection);

  nearTime0.setMin(lo0, hi0);
  farTime0.setMax(lo0, hi0);
  nearTime1.setMin(lo1, hi1);
  farTime1.setMax(lo1, hi1);
  nearTime2.setMin(lo2, hi2);
  farTime2.setMax(lo2, hi2);
  nearTime3.setMin(lo3, hi3);
  farTime3.setMax(lo3, hi3);

  // Transpose each group so one lane represents one child.
  {
    const __m128 xy01 = _mm_shuffle_ps(nearTime0.m_quad, nearTime1.m_quad, 0x44);
    const __m128 zw01 = _mm_shuffle_ps(nearTime0.m_quad, nearTime1.m_quad, 0xee);
    const __m128 xy23 = _mm_shuffle_ps(nearTime2.m_quad, nearTime3.m_quad, 0x44);
    const __m128 zw23 = _mm_shuffle_ps(nearTime2.m_quad, nearTime3.m_quad, 0xee);
    nearTime0.m_quad = _mm_shuffle_ps(xy01, xy23, 0x88);
    nearTime1.m_quad = _mm_shuffle_ps(xy01, xy23, 0xdd);
    nearTime2.m_quad = _mm_shuffle_ps(zw01, zw23, 0x88);
    nearTime3.m_quad = _mm_shuffle_ps(zw01, zw23, 0xdd);
  }
  {
    const __m128 xy01 = _mm_shuffle_ps(farTime0.m_quad, farTime1.m_quad, 0x44);
    const __m128 zw01 = _mm_shuffle_ps(farTime0.m_quad, farTime1.m_quad, 0xee);
    const __m128 xy23 = _mm_shuffle_ps(farTime2.m_quad, farTime3.m_quad, 0x44);
    const __m128 zw23 = _mm_shuffle_ps(farTime2.m_quad, farTime3.m_quad, 0xee);
    farTime0.m_quad = _mm_shuffle_ps(xy01, xy23, 0x88);
    farTime1.m_quad = _mm_shuffle_ps(xy01, xy23, 0xdd);
    farTime2.m_quad = _mm_shuffle_ps(zw01, zw23, 0x88);
    farTime3.m_quad = _mm_shuffle_ps(zw01, zw23, 0xdd);
  }
  hkVector4f limit;
  limit.setAll(fraction);
  hkVector4f entry, exit, nearZ, farZ;
  entry.setMax(nearTime0, nearTime1);
  nearZ.setMax(nearTime2, hkVector4f::getConstant<HK_QUADREAL_0>());
  exit.setMin(farTime0, farTime1);
  farZ.setMin(farTime2, limit);
  entry.setMax(entry, nearZ);
  exit.setMin(exit, farZ);
  return entry.lessEqual(exit).getMask();
}

static __forceinline void pushChild(QuadTreeWalkerStackElement* stack, int& count, const hkAabb& bounds,
                                    int level, int x, int z, int xOffset, int zOffset) {
  QuadTreeWalkerStackElement& child = stack[count++];
  child.m_level = level;
  child.m_x = 2 * x + ((xOffset >> 1) & 1);
  child.m_z = 2 * z + ((zOffset >> 1) & 1);
  child.m_aabb = bounds;
}

static __forceinline void
descendQuadTreeWithRay(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb,
                       const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int level,
                       const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction,
                       const hkVector4fComparison& mask0, const hkVector4fComparison& mask1,
                       const hkVector4fComparison& mask2, const hkVector4fComparison& mask3) {
  --*stackSize;
  hkVector4f center;
  center.setAdd(aabb.m_min, aabb.m_max);
  center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
  hkAabb box0, box1, box2, box3;
  childBounds<0>(aabb, center, mask0, minY, maxY, box0);
  childBounds<1>(aabb, center, mask1, minY, maxY, box1);
  childBounds<2>(aabb, center, mask2, minY, maxY, box2);
  childBounds<3>(aabb, center, mask3, minY, maxY, box3);

  // Push the far child first and at most one of the two side children.
  const int hits = intersectBundle(ray, box0, box1, box2, box3, earlyOutHitFraction);
  if (hits & 4)
    pushChild(stack, *stackSize, box2, level, x, z, rotOffset - 1, rotOffset - 2);
  if (hits & 2)
    pushChild(stack, *stackSize, box1, level, x, z, rotOffset - 2, rotOffset + 1);
  else if (hits & 8)
    pushChild(stack, *stackSize, box3, level, x, z, rotOffset, rotOffset - 1);
  if (hits & 1)
    pushChild(stack, *stackSize, box0, level, x, z, rotOffset + 1, rotOffset);
}
} // namespace hknpHeightFieldShapeUtils

using hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement;
namespace {
template <int WorldSpace, int Cache> struct QuadTreeWalker {
  QuadTreeWalkerStackElement*
  getNextLeafRay(const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction,
                 const hkVector4fComparison& mask0, const hkVector4fComparison& mask1,
                 const hkVector4fComparison& mask2, const hkVector4fComparison& mask3);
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

} // namespace

// src: PC_PDB_2019 0x1414fd3e0
template <>
QuadTreeWalkerStackElement*
QuadTreeWalker<0, 0>::getNextLeafRay(const hkcdRay& ray, int rotOffset,
                                     const hkSimdFloat32& earlyOutHitFraction,
                                     const hkVector4fComparison& mask0, const hkVector4fComparison& mask1,
                                     const hkVector4fComparison& mask2, const hkVector4fComparison& mask3) {
  while (m_stackSize > 0) {
    const QuadTreeWalkerStackElement& node = (m_stack + m_stackSize)[-1];
    if (!node.m_level) {
      if (node.m_x < m_shape->m_intSizeX && node.m_z < m_shape->m_intSizeZ) {
        const QuadTreeWalkerStackElement& leaf = (m_stack + m_stackSize)[-1];
        const QuadInfo& quad = m_collector.get(leaf.m_x, leaf.m_z);
        const hkUint16 shapeTag = quad.m_shapeTag;
        --m_stackSize;
        m_quad.m_heights = quad.m_heights;
        m_quad.m_shapeTag = shapeTag;
        m_quad.m_flip = quad.m_flip;
        return &m_stack[m_stackSize];
      }
      --m_stackSize;
    } else {
      hkVector4f maxY, minY;
      minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
      maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
      if (m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1 >= m_shape->m_minMaxTreeCoarseness) {
        m_shape->getMinMax(m_stack[static_cast<ptrdiff_t>(m_stackSize) - 1].m_level - 1, node.m_x, node.m_z,
                           &minY, &maxY);
        switch (rotOffset) {
        case 1:
          minY.setPermutation<hkVectorPermutation::YZWX>(minY);
          maxY.setPermutation<hkVectorPermutation::YZWX>(maxY);
          break;
        case 2:
          minY.setPermutation<hkVectorPermutation::ZWXY>(minY);
          maxY.setPermutation<hkVectorPermutation::ZWXY>(maxY);
          break;
        case 3:
          minY.setPermutation<hkVectorPermutation::WXYZ>(minY);
          maxY.setPermutation<hkVectorPermutation::WXYZ>(maxY);
          break;
        }
      }
      const QuadTreeWalkerStackElement& parent = (m_stack + m_stackSize)[-1];
      hknpHeightFieldShapeUtils::descendQuadTreeWithRay(
          m_stack, &m_stackSize, m_stack[m_stackSize - 1].m_aabb, minY, maxY, parent.m_x, parent.m_z,
          parent.m_level - 1, ray, rotOffset, earlyOutHitFraction, mask0, mask1, mask2, mask3);
    }
  }
  return 0;
}
}   // namespace f4m_1414fd3e0

// @f4 0x1414fdaf0
// hkcdIntersectRayBundleAabb   hkcdintersectrayaabb.inl:119
namespace f4m_1414fdb00 {
struct hkcdRay  // src: PC_PDB_2019 0x1414fdb00
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x1414fdb00
int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& aabb0, const hkAabb& aabb1,
    const hkAabb& aabb2, const hkAabb& aabb3, const hkSimdFloat32& earlyOutHitFraction)
{
    hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3, dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
    hkVector4f dFar0, dFar1, dFar2, dFar3, dNear0, dNear1, dNear2, dNear3;

    dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
    dNearTemp0.mul(ray.m_invDirection);
    dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
    dFarTemp0.mul(ray.m_invDirection);

    dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
    dNearTemp1.mul(ray.m_invDirection);
    dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
    dFarTemp1.mul(ray.m_invDirection);

    dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
    dNearTemp2.mul(ray.m_invDirection);
    dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
    dFarTemp2.mul(ray.m_invDirection);

    dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
    dNearTemp3.mul(ray.m_invDirection);
    dFarTemp3.setSub(aabb3.m_max, ray.m_origin);
    dFarTemp3.mul(ray.m_invDirection);


    dNear0.setMin(dNearTemp0, dFarTemp0);
    dFar0.setMax(dNearTemp0, dFarTemp0);
    dNear1.setMin(dNearTemp1, dFarTemp1);
    dFar1.setMax(dNearTemp1, dFarTemp1);
    dNear2.setMin(dNearTemp2, dFarTemp2);
    dFar2.setMax(dNearTemp2, dFarTemp2);
    dNear3.setMin(dNearTemp3, dFarTemp3);
    dFar3.setMax(dNearTemp3, dFarTemp3);

    hkVector4f hitFraction;
    hitFraction.setAll(earlyOutHitFraction);

    hkVector4Util::transpose(dNear0, dNear1, dNear2, dNear3);

    hkVector4Util::transpose(dFar0, dFar1, dFar2, dFar3);

    dNear0.setMax(dNear0, dNear1);
    dNear2.setMax(dNear2, DAT_143828470);
    dNear0.setMax(dNear0, dNear2);

    dFar0.setMin(dFar0, dFar1);
    dFar2.setMin(dFar2, hitFraction);
    dFar0.setMin(dFar0, dFar2);

    return dNear0.lessEqual(dFar0).getMask();
}
}   // namespace f4m_1414fdb00

// @f4 0x1414fdce0
// hkString::memSet16   hkstring.inl:317
namespace f4m_1414fdcf0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h and hkString.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

namespace hkString
{
    // src: PC_PDB_2019 0x1414fdcf0
    void memSet16(void* dst, const void* value, int numQuads);
}

// src: PC_PDB_2019 0x1414fdcf0 (function name)
void hkString::memSet16(void* dst, const void* value, int numQuads)
{
    const hkQuadFloat32* valueQuad = reinterpret_cast<const hkQuadFloat32*>(value);
    hkQuadFloat32* dstQuad = reinterpret_cast<hkQuadFloat32*>(dst);
    {
        hkQuadFloat32 v = *(valueQuad);
        for (int i = numQuads - 1; i >= 0; i--)
        {
            *(dstQuad++) = v;
        }
    }
}
}   // namespace f4m_1414fdcf0

// @f4 0x1414fdd20
// hkAabb::overlapsUpdateSmallestNonExtraHitAabb   hkaabb.inl:38
namespace f4m_1414fdd30 {
// src: PC_PDB_2019 0x1414fdd30

static auto s_fn = &hkAabb::overlapsUpdateSmallestNonExtraHitAabb;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_1414fdd30

// @f4 0x1414fdd90
// hkArray<unsigned int,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414fdda0 {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414fdda0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const& e);
}   // namespace f4m_1414fdda0

// @f4 0x1414fdde0
// hknpHeightFieldShapeUtils::HeightCacheT<3>::put   hknpheightfieldshapeutils.inl:669
namespace f4m_1414fddf0 {
// Record one sample of a height field into the shape's lookup cache. The cache is indexed by the
// low three bits of each grid coordinate, so samples that fall outside the cached window share a
// slot with the window entry they map onto. The element stores the raw grid coordinates it was
// written under, which lets a lookup tell a genuine hit from a wrap-around collision. The height
// is taken from the wider row of the height array, offset by four columns from the element row.
// The shape tag and the triangle-flip flag travel with the sample so a lookup can rebuild the
// triangle orientation without consulting the shape.
// src: PC_PDB_2019 0x1414fddf0

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& arOther) {
        m_quad = arOther.m_quad;
        return *this;
    }
};

class hkBool {
public:
    char m_bool;
};

class hknpHeightFieldShapeUtils {
public:
    struct CacheElement {
        int m_x;
        int m_z;
    };

    template<int tShapeTag>
    struct HeightCacheT {
        CacheElement m_elements[8][8];
        hkVector4f m_heights[8][8];
        unsigned short m_shapeTags[8][8];
        hkBool m_triangleFlips[8][8];
    };
};

extern "C" void hknpHeightFieldShapeUtils_HeightCacheT_put(hknpHeightFieldShapeUtils::HeightCacheT<2>* pCache, int x, int z, const hkVector4f& arHeight, unsigned short shapeTag, unsigned int triangleFlip) {
    const int iX = x & 7;
    const int iZ = z & 7;

    pCache->m_elements[iX][iZ].m_x = x;
    pCache->m_elements[iX][iZ].m_z = z;
    pCache->m_heights[iX][iZ] = arHeight;
    pCache->m_shapeTags[iX][iZ] = shapeTag;
    pCache->m_triangleFlips[iX][iZ].m_bool = (triangleFlip != 0);
}
}   // namespace f4m_1414fddf0

// @f4 0x1414fdf80
// hknpMinMaxQuadTree::setMinMax   hknpminmaxquadtree.inl:76
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414fdf90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMinMaxQuadTree::setMinMax (0x1414fdf90, 419 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setMinMax@hknpMinMaxQuadTree@@QEAAXHHAEBVhkSimdFloat32@@0@Z
// signature:  public: void __cdecl hknpMinMaxQuadTree::setMinMax(int,int,class hkSimdFloat32 const &,class hkSimdFloat32 const &)
// params:     int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max
// locals:     coarseLevel, invMultiplier, floatMin, index, floatMax  (names only: the PDB facts carry no local types)
// inlined:    storeSaturateUint16, operator+, operator*, operator-, getComponent, fromFloat, operator[]
// lines:      35 statement groups from the dev PDB line table (1.10.155 rva 0x14fdf80, relocations only)
//   +0x00..+0x09 hknpminmaxquadtree.inl:76  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x0a..+0x11 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12..+0x16 hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17..+0x1e hknpminmaxquadtree.inl:78  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x1f..+0x27 hknpminmaxquadtree.inl:80  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x28..+0x2b hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x2c..+0x2f hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x30..+0x31 hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x32..+0x35 hknpminmaxquadtree.inl:92  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x36..+0x38 hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x39..+0x3a hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x3b..+0x44 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x45..+0x4b hknpminmaxquadtree.inl:80  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x4c..+0x57 hknpminmaxquadtree.inl:92  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x58..+0x5a hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5b..+0x5c hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5d..+0x61 hknpminmaxquadtree.inl:89  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x62..+0x68 hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x69..+0x6b hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x6c..+0x74 hknpminmaxquadtree.inl:86  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x75..+0x84 hknpminmaxquadtree.inl:89  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x85..+0x96 hknpminmaxquadtree.inl:90  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x97..+0xb2 hknpminmaxquadtree.inl:92  8 ins  INLINED from hknpminmaxquadtree.inl
//   +0xb3..+0xc9 hknpminmaxquadtree.inl:106  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0xca..+0xe6 hknpminmaxquadtree.inl:107  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0xe7..+0xf1 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0xf2..+0x10b hknpminmaxquadtree.inl:102  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x10c..+0x121 hknpminmaxquadtree.inl:103  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x122..+0x12c hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12d..+0x144 hknpminmaxquadtree.inl:98  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x145..+0x15a hknpminmaxquadtree.inl:99  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x15b..+0x165 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x166..+0x17b hknpminmaxquadtree.inl:94  5 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17c..+0x197 hknpminmaxquadtree.inl:95  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0x198..+0x1a2 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   statement order: 76 85 82 78 80 85 82 77 92 85 77 85 80 92 86 80 89 86 80 86 89 90 92 106 107 110 102 103 110 98 99 110 94 95 110
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpHeightFieldShape.obj  (module hknpHeightFieldShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Collide/Shape/Composite/HeightField/hknpHeightFieldShape.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpMinMaxQuadTree;
// havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21  (size 0x30)
struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    // havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:26  (size 0x18)
    struct MinMaxLevel
    {
        hkArray<unsigned int,hkContainerHeapAllocator> m_minMaxData;   // 0x0
        unsigned short m_xRes;   // 0x10
        unsigned short m_zRes;   // 0x12
    };
    void setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max);   // the target
    hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator> m_coarseTreeData;   // 0x0
    hkVector4f m_offset;   // 0x10
    float m_multiplier;   // 0x20
    float m_invMultiplier;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpMinMaxQuadTree hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_coarseTreeData[offsetof(hkl_t0, m_coarseTreeData) == 0 ? 1 : -1];
typedef char hkl_off0_m_offset[offsetof(hkl_t0, m_offset) == 16 ? 1 : -1];
typedef char hkl_off0_m_multiplier[offsetof(hkl_t0, m_multiplier) == 32 ? 1 : -1];
typedef char hkl_off0_m_invMultiplier[offsetof(hkl_t0, m_invMultiplier) == 36 ? 1 : -1];
typedef hknpMinMaxQuadTree::MinMaxLevel hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_minMaxData[offsetof(hkl_t1, m_minMaxData) == 0 ? 1 : -1];
typedef char hkl_off1_m_xRes[offsetof(hkl_t1, m_xRes) == 16 ? 1 : -1];
typedef char hkl_off1_m_zRes[offsetof(hkl_t1, m_zRes) == 18 ? 1 : -1];
void hknpMinMaxQuadTree::setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max)
{
	hknpMinMaxQuadTree::MinMaxLevel& coarseLevel = m_coarseTreeData[0];
	const int index = (coarseLevel.m_zRes * (x / 2) + (z / 2)) * 4;
	hkSimdFloat32 invMultiplier = hkSimdFloat32::fromFloat(m_invMultiplier);
	hkSimdFloat32 offset = m_offset.getComponent<0>();
	hkSimdFloat32 floatMin = (min - offset) * invMultiplier - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkSimdFloat32 floatMax = (max - offset) * invMultiplier + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkUint16 vmin;
	hkUint16 vmax;
	floatMin.storeSaturateUint16(&vmin);
	floatMax.storeSaturateUint16(&vmax);
	switch ((x & 1) + (z & 1) * 2)
	{
	case 0:
		coarseLevel.m_minMaxData[index + 0] = (coarseLevel.m_minMaxData[index + 0] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 2] = (coarseLevel.m_minMaxData[index + 2] & 0xffff0000u) | vmax;
		break;
	case 1:
		coarseLevel.m_minMaxData[index + 0] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 0] & 0xffffu);
		coarseLevel.m_minMaxData[index + 2] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 2] & 0xffffu);
		break;
	case 2:
		coarseLevel.m_minMaxData[index + 1] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 1] & 0xffffu);
		coarseLevel.m_minMaxData[index + 3] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 3] & 0xffffu);
		break;
	case 3:
		coarseLevel.m_minMaxData[index + 1] = (coarseLevel.m_minMaxData[index + 1] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 3] = (coarseLevel.m_minMaxData[index + 3] & 0xffff0000u) | vmax;
		break;
	}
}
}   // namespace f4m_1414fdf90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
