#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include "havok_base.h"
#include <stdlib.h>
#include "hkcdRay.h"

// @f4 0x14157b2b0
// hknpCompressedMeshShape::getShapeKeys   hknpcompressedmeshshape.cpp:432
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157b2c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];   // src: reasoned parent key prefix masks

// src: reasoned compressed tree storage layout
namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_x;
        unsigned char m_y;
        unsigned char m_z;
    };

    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    template <typename CodecType>
    class DynamicStorage
    {
    public:
        typedef CodecType Node;
        hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
    };

    typedef DynamicStorage<Codec3Axis4> DynamicStorage4;
    typedef DynamicStorage<Codec3Axis5> DynamicStorage5;

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        hkAabb m_domain;
    };
}

// src: PC_PDB_2019 mesh tree symbols and reasoned primitive layout
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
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

        unsigned char m_indices[4];
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int primitiveKey)
        {
            m_section = primitiveKey >> 8;
            m_primitive = (primitiveKey >> 1) & 0x7f;
            m_triangle = primitiveKey & 1;
        }

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned __int64 getFirst() const { return static_cast<unsigned __int64>(m_data) >> 8; }
            const Primitive* begin(const Primitive* base) const { return base + getFirst(); }
            unsigned int m_data;
        };

        struct DataRuns
        {
            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PC_PDB_2019 mesh tree specialization
struct hknpCompressedMeshShapeTreeDataRun;

template <typename KeyType, typename PlayerType, int NumBits0, int NumBits1>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    unsigned int getFirstKey() const
    {
        return m_sections.getSize() ? 0 : 0xffffffff;
    }

    // src: PC_PDB_2019 0x1415e6310
    unsigned int getNextKey(unsigned int primitiveKey) const;

    hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(unsigned int primitiveKey) const
    {
        hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
        const hkcdStaticMeshTreeBase::Primitive* primitives = 0;
        const Section* section = expKey.m_section != -1 ? &m_sections[expKey.m_section] : 0;
        if (expKey.m_section != -1)
        {
            primitives = m_primitives.begin() + section->m_primitives.getFirst();
        }
        return primitives[expKey.m_primitive].getType();
    }


};


typedef hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21> MeshConfig;
typedef hkcdStaticMeshTree<MeshConfig, hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : public MeshTree
{
};

// src: PC_PDB_2019 shape key path type and reasoned prefix encoding
struct hknpShapeKeyPath
{
    unsigned int makeKey(unsigned int subKey, int numSubKeyBits) const
    {
        const int size = m_size;
        const unsigned int numBits = size + numSubKeyBits;
        const unsigned __int64 shift = 32ull - numBits;
        return (((subKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[size] & m_key);
    }

    unsigned int m_key;
    int m_size;
};

// src: RTTI and PC_PDB_2019 mask implementations
struct hknpShapeKeyMask : public hkBaseObject
{
public:
    virtual void setShapeKeyEnabled(unsigned int key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(unsigned int key) const = 0;
    virtual int calcSize() const = 0;
};

template <typename ElementType>
struct hknpSparseCompactMap
{
    // src: reasoned compact-map layout for the edge welding data
    const unsigned int* m_primaryKeyTable;
    const unsigned short* m_secondaryKeyTable;
    const ElementType* m_values;
    int m_primaryKeyCount;
    int m_secondaryKeyCount;
    int m_valueCount;
};

// src: PC_PDB_2019 shape hierarchy and GetShapeKeysConfig layout
class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
    unsigned int m_shapeInfo;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;

};

class hknpCompressedMeshShapeData : public hkReferencedObject
{
public:
    hknpCompressedMeshShapeTree m_meshTree;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const;

    unsigned int getPrimitiveKey(unsigned int shapeKey) const
    {
        return shapeKey >> (unsigned char)(32 - m_numShapeKeyBits);
    }

    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157b2c0
int hknpCompressedMeshShape::getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const
{
    const hknpCompressedMeshShapeData* data = m_data;
    int numKeysInBuffer = 0;
    unsigned int primitiveKey = previousKey == 0xffffffff
        ? data->m_meshTree.getFirstKey()
        : data->m_meshTree.getNextKey(getPrimitiveKey(previousKey));

    for (;;)
    {
        while (primitiveKey != 0xffffffff)
        {
            if (data->m_meshTree.getPrimitiveType(primitiveKey) != hkcdStaticMeshTreeBase::Primitive::INVALID)
            {
                break;
            }
            primitiveKey = data->m_meshTree.getNextKey(primitiveKey);
        }
        if (primitiveKey == 0xffffffff)
        {
            return numKeysInBuffer;
        }

        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((primitiveKey + 1) << static_cast<unsigned char>(32 - m_numShapeKeyBits)) - 1))
        {
            *shapeKeysOut = config.m_parentShapeKeyPath.makeKey(primitiveKey, m_numShapeKeyBits);
            ++numKeysInBuffer;
            if (numKeysInBuffer == capacity)
            {
                return capacity;
            }
            ++shapeKeysOut;

            data = m_data;
            primitiveKey = m_data->m_meshTree.getNextKey(primitiveKey);
        }
        else
        {
            data = m_data;
            primitiveKey = data->m_meshTree.getNextKey(primitiveKey);
        }
    }
}


static_assert(offsetof(hknpCompressedMeshShape, m_data) == 0x60, "mesh data");
static_assert(offsetof(hknpShape, m_numShapeKeyBits) == 0x12, "key bits");
static_assert(offsetof(hknpCompressedMeshShapeData, m_meshTree) == 0x10, "tree");
static_assert(offsetof(MeshTree, m_sections) == 0x40, "sections");
static_assert(offsetof(MeshTree, m_primitives) == 0x50, "primitives");
static_assert(offsetof(hkcdStaticMeshTreeBase::Section, m_primitives) == 0x50, "section primitives");
static_assert(sizeof(hkcdStaticMeshTreeBase::Primitive) == 4, "primitive stride");
static_assert(offsetof(hknpShape::GetShapeKeysConfig, m_mask) == 8, "mask");
static_assert(offsetof(hknpShapeKeyPath, m_size) == 4, "key size");
static_assert(sizeof(hkcdStaticMeshTreeBase::Section) == 0x60, "section stride");
static_assert(offsetof(hknpShapeKeyPath, m_key) == 0, "path prefix");
static_assert(offsetof(hknpShape::GetShapeKeysConfig, m_parentShapeKeyPath) == 0, "parent path");
static_assert(sizeof(hknpShapeKeyPath) == 8, "path size");
}   // namespace f4m_14157b2c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415824b0
// `anonymous namespace'::hknpCastShapeFuncs::castShapeConvex   hknpcollisionquerydispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415824c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdDiscriminant {};
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const void* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkMath_hkSse_floatHalf)), e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkMath_hkSse_floatThree)), ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());
        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f p;
    const hkVector4f qv0 = queryVerts[0];
    p.setMul(curBToA.getColumn<0>(), qv0.getComponent<0>());
    p.addMul(curBToA.getColumn<1>(), qv0.getComponent<1>());
    p.addMul(curBToA.getColumn<2>(), qv0.getComponent<2>());
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            hkVector4f v;
            v.setMul(*src, info.m_scale);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, *src);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x1415824c0
void hknpCastShapeFuncs_castShapeConvex(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& bToA,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = bToA;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, output);
            hkSimdFloat32 dist;
            dist.setSub(output.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(output.m_closestPointOnA, output.m_normalInA, radB);
            hitNormal.setNeg<4>(output.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot<3>(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(bToA.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace f4m_1415824c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141587f50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::binary<hknpCompressedMeshShapeTree,hknpCompressedMeshShapeTree,hkcdTreeQueriesStacks::Dynamic<64,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64   hkcdtreequeries.inl:93
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141587f60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

struct hknpCollisionQueryCollector : hkBaseObject
{
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

namespace hkAabbUtil
{
	// src: PC_PDB_2019 0x1417c3bd0
	void calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
	{
		hkVector4 extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

		// Expand both packed nodes. Their two nibbles give squared inward
		// offsets from the corresponding faces of the parent box.
		hkIntVector bitsA;
		hkIntVector bitsB;
		{
			hkIntVector bytes;
			bytes.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&a));
			bitsA.setSplit8To32(bytes);
			bytes.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&b));
			bitsB.setSplit8To32(bytes);
		}

		hkIntVector iminA, imaxA, iminB, imaxB;
		iminA.setShiftRight32<4>(bitsA);
		imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
		iminB.setShiftRight32<4>(bitsB);
		imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4 minA, maxA, minB, maxB;
		iminA.convertS32ToF32(minA);
		imaxA.convertS32ToF32(maxA);
		iminB.convertS32ToF32(minB);
		imaxB.convertS32ToF32(maxB);
		minA.mul(minA);
		maxA.mul(maxA);
		minB.mul(minB);
		maxB.mul(maxB);

		aabbA.m_min.setAddMul(parent.m_min, minA, extent);
		aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
		aabbB.m_min.setAddMul(parent.m_min, minB, extent);
		aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
	}
};

// src: PDB 1.10.155
struct Codec3Axis4 : Codec3Axis
{
	unsigned char m_data;

	// src: PC_PDB_2019 0x1415e8c90
	__forceinline unsigned int isInternal() const { return m_data & 1; }

	// src: PC_PDB_2019 0x1415e5e70
	__forceinline int getDelta() const { return m_data & 0xfe; }
};

// src: PDB 1.10.155
struct Codec3Axis5 : Codec3Axis
{
	unsigned char m_hiData;
	unsigned char m_loData;

	// src: PC_PDB_2019 0x1415e8ca0
	__forceinline unsigned int isInternal() const { return m_hiData & 0x80; }

	// src: PC_PDB_2019 0x1415e5e60
	__forceinline int getData() const { return (m_hiData << 8) | m_loData; }

	__forceinline int getDelta() const { return (((m_hiData & 0x7f) << 8) | m_loData) * 2; }
};

// src: PDB 1.10.155
template<typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }

	__forceinline CodecType* getNode(int index) { return &m_nodes[index]; }
	__forceinline const CodecType* getNode(int index, bool useCache) const { (void)useCache; return &m_nodes[index]; }
};

// src: PDB 1.10.155
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

// src: PDB 1.10.155
class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

// src: PDB 1.10.155
template<typename StorageType>
class Tree : public StorageType
{
public:
	struct Slot
	{
		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline const Slot& operator=(const Slot& other)
		{
			m_aabb = other.m_aabb;
			m_index = other.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		const typename StorageType::Codec* m_node;

		__forceinline const NodeContext& operator=(const NodeContext& other)
		{
			Slot::operator=(other);
			m_node = other.m_node;
			return *this;
		}
		__forceinline const typename StorageType::Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }

	__forceinline unsigned int isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->getNode(0, useCache);
		context.m_index = 0;
	}

	void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

	template<typename SlotType>
	__forceinline void setContextFromSlot(const SlotType& slot, NodeContext& context, bool useCache) const
	{
		context.m_aabb = slot.m_aabb;
		context.m_index = slot.m_index;
		context.m_node = this->getNode(context.m_index, useCache);
	}

	template<typename SlotType>
	__forceinline void setSlotFromContext(const NodeContext& context, SlotType& slot) const
	{
		slot.m_aabb = context.m_aabb;
		slot.m_index = context.m_index;
	}
};

// src: PC_PDB_2019 0x1415e4db0
template<>
__forceinline void Tree<DynamicStorage5>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
	children[0].m_index = context.m_index + 1;
	children[1].m_index = context.m_index + context.m_node->getDelta();
	children[0].m_node = this->getNode(children[0].m_index, useCache);
	children[1].m_node = this->getNode(children[1].m_index, useCache);
	Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	// Q14: Pop the logical stack before copying out the trivially destructible pair.
	// The caller reads this entry immediately, before any push can reuse its storage.
	__forceinline const ElementType& popSlot()
	{
		static_assert(__has_trivial_destructor(ElementType), "The slot must not require destruction");
		const ElementType& result = this->back();
		--this->m_size;
		return result;
	}

	ElementType* m_localMemory;
	int m_initialCapacity;
};

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline void load(const float* parms)
		{
			// The origin and scale are packed as six consecutive floats.
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned char m_indices[4];
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			__forceinline unsigned int getFirstShared() const { return m_data >> 8; }
			__forceinline unsigned int getFirstLocal() const { return m_data & 0xff; }

			unsigned int m_data;
		};
		struct Primitives
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};
		struct DataRuns
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};

		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;

	// src: PC_PDB_2019 0x1415e61d0
	__forceinline const Section& getLeafTree(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
	{
		return m_sections[context.m_node->getData()];
	}
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	unsigned char m_index;
	unsigned char m_count;
};

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
};

// src: PDB 1.10.155
template<>
struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> : hkcdStaticMeshTreeBase
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTreeType;

	struct Decoder
	{
		// src: PC_PDB_2019 0x141601ec0
		__forceinline void setSection(int sectionIndex)
		{
			// Q14: Resolve the section before updating either cached index.
			m_section = &m_mesh->m_sections[sectionIndex];
			m_nodeSectionIndex = sectionIndex;
			m_sectionIndex = sectionIndex;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = &m_mesh->m_sharedVertices[m_section->m_page << 16];
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			// Convert the shared index base to the section's local numbering.
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}

		// src: PC_PDB_2019 0x141601db0
		__forceinline void setSection(const hkcdStaticMeshTreeBase::Section*& section)
		{
			const int sectionIndex = static_cast<int>(section - m_mesh->m_sections.begin());
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				setSection(sectionIndex);
			}
		}

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const MeshTreeType* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		// src: PC_PDB_2019 0x1415e4290
		__forceinline unsigned int enterSubTrees(const MeshTreeType& meshA, const hkcdStaticMeshTreeBase::Section*& sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&, const MeshTreeType& meshB, const hkcdStaticMeshTreeBase::Section*& sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&)
		{
			m_decoders[0].setSection(sectionA);
			m_decoders[1].setSection(sectionB);
			return 1;
		}

		// src: PC_PDB_2019 0x1415e8f10
		__forceinline void leaveSubTrees(const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&, const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&) const
		{
		}

		Decoder m_decoders[2];
	};

	hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpBody;
struct hknpShape;
struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	unsigned __int64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpCompressedMeshShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

namespace hknpCompressedMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3890
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		// Scale A in query space, then transform B into the same space.
		hkAabb scaledA = aabbA;
		scaledA.m_min.mul(m_queryShapeInfo->m_shapeScale);
		scaledA.m_max.mul(m_queryShapeInfo->m_shapeScale);

		hkAabb targetInA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, targetInA);

		hkVector4f centerB;
		targetInA.getCenter(centerB);
		hkVector4f halfExtents;
		targetInA.getHalfExtents(halfExtents);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(scaledA.m_min, halfExtents);
		aabbSum.m_max.setAdd(scaledA.m_max, halfExtents);

		hkVector4f projection;
		projection.setMax(aabbSum.m_min, centerB);
		projection.setMin(aabbSum.m_max, projection);
		return centerB.distanceToSquared(projection);
	}

	// src: PC_PDB_2019 0x1415bad60
	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared;
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		const hkAabb boundsA = a.m_aabb;
		return distanceSquared(boundsA, b.m_aabb).isLessEqual(maxDistanceSquared);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
// src: PDB 1.10.155
template<int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }

	__forceinline ElementType& push()
	{
		return m_stack.expandOne();
	}

	__forceinline const ElementType& pop()
	{
		return m_stack.popSlot();
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;

		SlotPair() { }
		SlotPair(const typename TreeA::Slot& nodeA, const typename TreeB::Slot& nodeB) : m_nodeA(nodeA), m_nodeB(nodeB) { }
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> TreeType;
typedef hkcdStaticMeshTreeBase::Section Section;
typedef hknpCompressedMeshShapeTree Mesh;
typedef MeshQueries::SlotPair<Mesh, Mesh> SlotPairType;
typedef hkcdTreeQueriesStacks::Dynamic<64, SlotPairType> MeshStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled ScaledQuery;

static_assert(sizeof(hkcdStaticTree::Codec3Axis5) == 5, "Packed node size");
static_assert(sizeof(Mesh) == 160, "Mesh tree size");
static_assert(sizeof(Section) == 96, "Section size");
static_assert(offsetof(Section, m_firstPackedVertex) == 72, "Packed vertex index offset");
static_assert(offsetof(Section, m_page) == 92, "Page offset");
static_assert(sizeof(TreeType::NodeContext) == 64, "Node context size");
static_assert(offsetof(TreeType::NodeContext, m_node) == 48, "Node pointer offset");
static_assert(sizeof(SlotPairType) == 96, "Deferred pair size");
static_assert(sizeof(MeshStack) == 32, "Stack size");
static_assert(sizeof(ScaledQuery) == 528, "Scaled query size");
static_assert(offsetof(ScaledQuery, m_collector) == 520, "Collector offset");

// src: PC_PDB_2019 0x141587f60
template<> template<>
void MeshQueries::binary<Mesh, Mesh, MeshStack, ScaledQuery>(
	bool self, const Mesh& treeA, const Mesh& treeB, MeshStack& stackInstance, ScaledQuery& query,
	const TreeType::NodeContext* rootContextA, const TreeType::NodeContext* rootContextB)
{
	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	const int stackBase = stackInstance.getSize();

	// Leave any caller-owned entries on the stack when this traversal finishes.
	TreeType::NodeContext contextA;
	if (rootContextA)
		contextA = *rootContextA;
	else
		treeA.initializeRootContext(contextA, true);

	TreeType::NodeContext contextB;
	if (rootContextB)
		contextB = *rootContextB;
	else
		treeB.initializeRootContext(contextB, true);

	TreeType::Slot slotA;
	treeA.setSlotFromContext(contextA, slotA);
	TreeType::Slot slotB;
	treeB.setSlotFromContext(contextB, slotB);

	if (!self && !query.processNodes(contextA, contextB))
		return;

	for (;;)
	{
		if (self && contextA.m_node == contextB.m_node)
		{
			if (contextA.m_node->isInternal())
			{
				TreeType::NodeContext children[2];
				treeA.fetchChildren(contextA, children, true);
				TreeType::Slot slots[2];
				treeA.setSlotFromContext(children[0], slots[0]);
				treeA.setSlotFromContext(children[1], slots[1]);

				stackInstance.push() = SlotPairType(slots[1], slots[1]);
				if (query.processNodes(children[0], children[1]))
					stackInstance.push() = SlotPairType(slots[0], slots[1]);

				// Q14: Both slots advance to the left child before the contexts are copied.
				slotA = slots[0];
				slotB = slots[0];
				contextA = children[0];
				contextB = children[0];
				continue;
			}
		}
		else if (contextA.m_node->isInternal())
		{
			TreeType::NodeContext childrenA[2];
			treeA.fetchChildren(contextA, childrenA, true);

			if (contextB.m_node->isInternal())
			{
				TreeType::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);
				hknpCompressedMeshShapeTree::Slot slotsB0;
				hknpCompressedMeshShapeTree::Slot slotsB1;

				const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
				const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
				const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);

				const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);
				treeB.setSlotFromContext(childrenB[0], slotsB0);
				treeB.setSlotFromContext(childrenB[1], slotsB1);
				// Push in reverse order so the first surviving pair is visited next.
				if (c11)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[1], pair.m_nodeA);
					pair.m_nodeB = slotsB1;
				}
				if (c10)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[1], pair.m_nodeA);
					pair.m_nodeB = slotsB0;
				}
				if (c01)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[0], pair.m_nodeA);
					pair.m_nodeB = slotsB1;
				}
				if (c00)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[0], pair.m_nodeA);
					pair.m_nodeB = slotsB0;
				}
			}
			else
			{
				const unsigned int c0 = query.processNodes(childrenA[0], contextB);

				if (query.processNodes(childrenA[1], contextB))
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[1], pair.m_nodeA);
					pair.m_nodeB = slotB;
				}
				if (c0)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[0], pair.m_nodeA);
					pair.m_nodeB = slotB;
				}
			}
		}
		else
		{
			// Q14: Keep the target split in its own block when A is a leaf.
			if (contextB.m_node->isInternal())
				goto splitTarget;
			{
				// A pair of mesh leaves starts a section query on the same stack.
				const Section* sectionA = &treeA.getLeafTree(contextA);
				const Section* sectionB = &treeB.getLeafTree(contextB);
				if (query.enterSubTrees(treeA, sectionA, contextA, treeB, sectionB, contextB))
				{
					MeshQueries::binary<Section, Section, MeshStack, ScaledQuery>(
						self, *sectionA, *sectionB, stackInstance, query, 0, 0);
				}
				query.leaveSubTrees(*sectionA, treeA, *sectionB, treeB);
			}
			goto resumeTraversal;

		splitTarget:
			{
				TreeType::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);
				TreeType::Slot slotsB0, slotsB1;
				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);
				treeB.setSlotFromContext(childrenB[0], slotsB0);
				treeB.setSlotFromContext(childrenB[1], slotsB1);
				if (c1)
				{
					SlotPairType& pair = stackInstance.push();
					pair.m_nodeA = slotA;
					pair.m_nodeB = slotsB1;
				}
				if (c0)
				{
					SlotPairType& pair = stackInstance.push();
					pair.m_nodeA = slotA;
					pair.m_nodeB = slotsB0;
				}
			}
		}

	resumeTraversal:
		if (stackInstance.getSize() <= stackBase)
			return;

		const SlotPairType& slotPair = stackInstance.pop();
		slotA = slotPair.m_nodeA;
		slotB = slotPair.m_nodeB;
		treeA.setContextFromSlot(slotA, contextA, true);
		treeB.setContextFromSlot(slotB, contextB, true);
	}
}
}   // namespace f4m_141587f60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141596a00
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hknpCompressedMeshShapeInternals::ShapeCastQueryScaled,hknpCompressedMeshShapeTree>::Member::call<hkcdStaticTree::Tree<hkcdStati   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141596a10 {
// Builds on an earlier contributor's 397 B draft and on this account's 13-row checkpoint of the sibling 0x1415947f0
// (bool hits give the game's setbe). What closed it: ONE exit fraction variable reused for both children (so the
// child-1 mask is decided before the variable is overwritten, while the collector pointer is still live), and the
// second early-out fraction read into a local first (the two reads stay separate memory operands).
// src: PC_PDB_2019 0x141596a10
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren, reached through
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<ShapeCastQueryScaled, ...>::Member::call (forced inline).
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
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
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
int hkcdDynamicQueries64::IfProcessChildren<hknpCompressedMeshShapeInternals::ShapeCastQueryScaled, hknpCompressedMeshShapeTree>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* c)
{
    return q.processChildren<hknpCompressedMeshShapeTree>(c);
}
}   // namespace f4m_141596a10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159cd70
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hkcdStaticMeshTreeBase::Section,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>   hknpcompressedmeshshapeinternalsqueries.inl:686
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159cd80 {
// Builds on an earlier contributor's 397 B draft of the sibling 0x1415947f0 (2026-12-04).
// src: PC_PDB_2019 0x14159cd80
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<Section, NodeContext> (out of line).
// Same body as this account's matched sibling 0x141596a10 (reused exit fraction variable, second early-out read
// into a local).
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
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children)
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

template int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hkcdStaticMeshTreeBase::Section, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* children);
}   // namespace f4m_14159cd80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159d620
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>   hknpcompressedmeshshapeinternalsqueries.inl:686
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159d630 {
// Builds on an earlier contributor's 397 B draft of the sibling 0x1415947f0 (2026-12-04).
// src: PC_PDB_2019 0x14159d630
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree, NodeContext> (out of line).
// Same body as this account's matched sibling 0x141596a10 (reused exit fraction variable, second early-out read
// into a local).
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
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children)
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

template int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* children);
}   // namespace f4m_14159d630
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ba640
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processNode<hkcdStaticMeshTreeBase::Section,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>   hknpcompressedmeshshapeinternalsqueries.inl:704
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415ba650 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??$processNode@USection@hkcdStaticMeshTreeBase@@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@ShapeCastQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
	template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
	template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdRay;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
	struct Codec3Axis;
}
namespace hkcdStaticTree {
	struct Codec3Axis4;
}
namespace hkcdStaticTree {
	struct Codec3Axis5;
}
namespace hkcdStaticTree {
	class DynamicStorage4;
}
namespace hkcdStaticTree {
	class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
namespace hkcdStaticTree {
	struct Codec3Axis
	{
		unsigned char m_xyz[3];
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_hiData;
		unsigned char m_loData;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		hkAabb m_domain;
	};
}
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters;
	struct Primitive;
	struct Section;
	template<class T0> struct PrimitiveDataRunBase
	{
		T0 m_value;
		unsigned char m_index;
		unsigned char m_count;
	};
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;
};
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
	struct BaseUnaryQuery;
	struct Decoder;
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* __restrict m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		int m_firstSharedIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};
	struct BaseUnaryQuery
	{
		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21u>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;
	};
	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;
};
namespace hkcdStaticTree {
	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_data;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
	{
	public:
		struct NodeContext;
		struct Slot;
		struct Slot
		{
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot
		{
			const hkcdStaticTree::Codec3Axis4* m_node;
		};
		hkAabb m_domain;
	};
}
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	unsigned char m_numShapeKeyBits;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
	unsigned int m_secondaryKeyMask;
	uint32_t m_sencondaryKeyBits;
	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
	unsigned int m_shapeTagCodecInfo;
};
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hkBitField m_quadIsFlat;
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	struct BaseUnaryQuery;
	struct KeyMask;
	struct ShapeCastQueryBase;
	struct ShapeCastQueryScaled;
	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;
	};
	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery
	{
		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* __restrict m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		char m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* __restrict m_startCollector;
	};
	struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase
	{
		unsigned int hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const;
		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
namespace hkAabbUtil {
	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);
}
unsigned int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const
{
	hkSimdFloat32 fraction;
	fraction = m_collector->m_earlyOutThreshold;
	hkAabb targetAabbWs;
	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);
	int hit;
	hit = 0;
	int zero = 0;
	hkAabb extAabb;
	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
	hkVector4f d0;
	d0.setSub(extAabb.m_min, m_ray.m_origin);
	hkVector4f d1 = extAabb.m_max;
	d1.setSub(d1, m_ray.m_origin);
	hkVector4f t0 = d0;
	t0.setMul(t0, m_ray.m_invDirection);
	hkVector4f t1 = d1;
	t1.setMul(t1, m_ray.m_invDirection);
	hkVector4f tmin;
	tmin.setMin(t0, t1);
	hkVector4f tmax;
	tmax.setMax(t0, t1);
	hkSimdFloat32 entry = tmin.horizontalMax<3>();
	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkSimdFloat32 exit = tmax.horizontalMin<3>();
	hkSimdFloat32 limit = fraction;
	exit.setMin(exit, limit);
	if (entry.isLessEqual(exit))
	{
		hit = 1;
	}
	return entry.isLessEqual(exit);
}
}   // namespace f4m_1415ba650
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bac90
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processNode<hknpCompressedMeshShapeTree,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>   hknpcompressedmeshshapeinternalsqueries.inl:704
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415baca0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

// target: ??$processNode@USection@hkcdStaticMeshTreeBase@@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@ShapeCastQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@Z

// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP

// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS

#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built

#endif


template<class T0> class hknpSparseCompactMap;

template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;

namespace hkcdStaticTree {

	template<class T0> struct DynamicStorage;

}

namespace hkcdStaticTree {

	template<class T0> class Tree;

}

template<class T0, class T1> struct hkcdStaticMeshTree;

template<class T0> struct hkBitFieldStorage;

template<class T0> class hkBitFieldBase;

template<class T0> class hkRelArray;

struct hkAabb16;

class hkBitField;

class hkRefCountedProperties;

struct hkcdFourAabb;

struct hkcdRay;

struct hkcdSimdTree;

struct hkcdStaticMeshTreeBase;

namespace hkcdStaticTree {

	struct Codec3Axis;

}

namespace hkcdStaticTree {

	struct Codec3Axis4;

}

namespace hkcdStaticTree {

	struct Codec3Axis5;

}

namespace hkcdStaticTree {

	class DynamicStorage4;

}

namespace hkcdStaticTree {

	class DynamicStorage5;

}

class hkcdVertex;

class hknpBody;

struct hknpBodyId;

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyQualityId;

struct hknpBodyQualityIdBaseDiscriminant;

struct hknpClosestPointsQuery;

struct hknpCollisionDispatchType;

class hknpCollisionFilter;

struct hknpCollisionFlags;

struct hknpCollisionQuery;

class hknpCollisionQueryCollector;

struct hknpCollisionQueryContext;

class hknpCollisionQueryDispatcherBase;

class hknpCompositeShape;

class hknpCompressedMeshShape;

struct hknpCompressedMeshShapeData;

struct hknpCompressedMeshShapeInternals;

struct hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeTreeDataRun;

struct hknpCompressedMeshShapeTreeDataRunData;

class hknpConvexPolytopeShape;

class hknpConvexShape;

struct hknpMaterialId;

struct hknpMaterialIdBaseDiscriminant;

struct hknpMotionId;

struct hknpMotionIdBaseDiscriminant;

struct hknpQueryFilterData;

class hknpShape;

struct hknpShapeCastQuery;

struct hknpShapeKeyMask;

struct hknpShapeKeyPath;

struct hknpShapeQueryInfo;

class hknpShapeTagCodec;

class hknpTriangleShape;

struct hkcdRay

{

	hkVector4f m_origin;

	hkVector4f m_direction;

	hkVector4f m_invDirection;

};

namespace hkcdStaticTree {

	struct Codec3Axis

	{

		unsigned char m_xyz[3];

	};

}

namespace hkcdStaticTree {

	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis

	{

		unsigned char m_hiData;

		unsigned char m_loData;

	};

}

namespace hkcdStaticTree {

	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>

	{

		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;

	};

}

namespace hkcdStaticTree {

	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>

	{

	public:

	};

}

namespace hkcdStaticTree {

	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
		struct NodeContext : Slot { const hkcdStaticTree::Codec3Axis5* m_node; };
		hkAabb m_domain;
	};

}

struct hknpCompressedMeshShapeTreeDataRunData

{

	unsigned short m_data;

};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>

{

	struct CodecParameters;

	struct Primitive;

	struct Section;

	template<class T0> struct PrimitiveDataRunBase

	{

		T0 m_value;

		unsigned char m_index;

		unsigned char m_count;

	};

	struct CodecParameters

	{

		hkVector4f m_origin;

		hkVector4f m_scale;

	};

	int m_numPrimitiveKeys;

	int m_bitsPerKey;

	unsigned int m_maxKeyValue;

	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;

	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;

	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;

};

template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>

{

};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>

{

};

template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase

{

	struct BaseUnaryQuery;

	struct Decoder;

	struct Decoder

	{

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;

		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;

		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;

		const hkcdStaticMeshTreeBase::Section* m_section;

		const hkcdStaticMeshTreeBase::Primitive* m_primitives;

		const unsigned int* m_packedVertices;

		const unsigned __int64* __restrict m_sharedVertices;

		const unsigned short* m_sharedVerticesIndex;

		int m_firstSharedIndex;

		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;

		int m_sectionIndex;

		int m_nodeSectionIndex;

	};

	struct BaseUnaryQuery

	{

		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21u>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;

	};

	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;

	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;

	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;

};

namespace hkcdStaticTree {

	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis

	{

		unsigned char m_data;

	};

}

namespace hkcdStaticTree {

	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>

	{

		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;

	};

}

namespace hkcdStaticTree {

	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>

	{

	public:

	};

}

namespace hkcdStaticTree {

	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4

	{

	public:

		struct NodeContext;

		struct Slot;

		struct Slot

		{

			hkAabb m_aabb;

			hkPadSpu<int> m_index;

		};

		struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot

		{

			const hkcdStaticTree::Codec3Axis4* m_node;

		};

		hkAabb m_domain;

	};

}

template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >

{

	hkArray<unsigned int,hkContainerHeapAllocator> m_words;

	int m_numBits;

};

template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >

{

public:

	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;

};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >

{

public:

};

struct hknpCollisionDispatchType

{

	enum Enum {};

};

class hknpShape : public hkReferencedObject

{

public:

	enum FlagsEnum {};

	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;

	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;

	unsigned char m_numShapeKeyBits;

	float m_convexRadius;

	unsigned __int64 m_userData;

	hkRefCountedProperties* m_properties;

	unsigned char pad_0028[0x8];

};

template<> class hknpSparseCompactMap<unsigned short>

{

public:

	unsigned int m_secondaryKeyMask;

	uint32_t m_sencondaryKeyBits;

	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;

	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;

};

class hknpCompositeShape : public hknpShape

{

public:

	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;

	unsigned int m_shapeTagCodecInfo;

};

class hknpCompressedMeshShape : public hknpCompositeShape

{

public:

	hkBitField m_quadIsFlat;

	hknpCompressedMeshShapeData* m_data;

	hkBitField m_triangleIsInterior;

	int m_numTriangles;

	int m_numConvexShapes;

};

struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape

{

	struct BaseUnaryQuery;

	struct KeyMask;

	struct ShapeCastQueryBase;

	struct ShapeCastQueryScaled;

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery

	{

		int m_bitsShift;

		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;

	};

	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery

	{

		hkTransformf m_queryToMesh;

		hknpCollisionQueryContext* m_queryContext;

		const hknpShapeCastQuery* m_query;

		const hknpShapeQueryInfo* m_queryShapeInfo;

		const hknpQueryFilterData* __restrict m_targetShapeFilterData;

		const hknpShapeTagCodec* m_targetShapeTagCodec;

		const hknpShapeQueryInfo* m_targetShapeInfo;

		const hknpCompositeShape* m_targetShape;

		char m_queryAndTargetSwapped;

		hknpCollisionQueryCollector* m_collector;

		hknpCollisionQueryCollector* __restrict m_startCollector;

	};

	struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase

	{

		template<class T0, class T1> unsigned int processNode(const T1& node) const;

		hkcdRay m_ray;

		hkVector4f m_halfExtent;

		hkTransformf m_targetToWorldWithScale;

		int m_selectResult;

	};

};

class hknpCollisionQueryCollector : public hkBaseObject

{

public:

	int m_hints;

	hkSimdFloat32 m_earlyOutThreshold;

};

namespace hkAabbUtil {

	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);

}

template<> unsigned int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& node) const

{

	hkSimdFloat32 fraction;

	fraction = m_collector->m_earlyOutThreshold;

	hkAabb targetAabbWs;

	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);

	int hit;

	hit = 0;

	int zero = 0;

	hkAabb extAabb;

	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);

	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);

	hkVector4f d0;

	d0.setSub(extAabb.m_min, m_ray.m_origin);

	hkVector4f d1 = extAabb.m_max;

	d1.setSub(d1, m_ray.m_origin);

	hkVector4f t0 = d0;

	t0.setMul(t0, m_ray.m_invDirection);

	hkVector4f t1 = d1;

	t1.setMul(t1, m_ray.m_invDirection);

	hkVector4f tmin;

	tmin.setMin(t0, t1);

	hkVector4f tmax;

	tmax.setMax(t0, t1);

	hkSimdFloat32 entry = tmin.horizontalMax<3>();

	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

	hkSimdFloat32 exit = tmax.horizontalMin<3>();

	hkSimdFloat32 limit = fraction;

	exit.setMin(exit, limit);

	if (entry.isLessEqual(exit))

	{

		hit = 1;

	}

	return entry.isLessEqual(exit);

}
}   // namespace f4m_1415baca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ddc60
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::balance   hkcddynamictree.inl:970
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415ddc70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];

    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    Index getChild(int side) const { return m_children[side]; }
};

struct CodecRawUlong : CodecRaw<hkUlong> {};
struct DynamicStoragePtr {
    hkArray<CodecRawUlong> m_nodes;
    hkUlong m_firstFree;
};

template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    const CodecRawUlong* getNode(hkUlong node) const { return this->m_nodes.begin() + node; }

    __forceinline int getLevel(hkUlong node) const {
        int level = 0;
        while (getNode(node)->m_parent) {
            node = getNode(node)->m_parent;
            ++level;
        }
        return level;
    }

    __forceinline hkUlong nextRightNode(hkUlong node, hkUlong root) const {
        hkUlong parent;
        while ((parent = getNode(node)->m_parent) != root && getNode(parent)->getChild(1) == node) {
            node = parent;
        }
        hkUlong next = parent ? getNode(parent)->getChild(1) : node;
        node = parent == root && next == node ? 0 : next;
        return node;
    }

    __forceinline hkUlong nextLeftNode(hkUlong node, hkUlong root) const {
        if (getNode(node)->isInternal())
            return getNode(node)->getChild(0);
        return nextRightNode(node, root);
    }

    __forceinline int getHeight(hkUlong node) const {
        int maxHeight = 0;
        if (node) {
            const hkUlong parent = node;
            int level = getLevel(parent);
            if (getNode(node)->isInternal()) {
                node = getNode(node)->getChild(0);
                while (node) {
                    if (!getNode(node)->isInternal())
                        maxHeight = hkMath::max2(maxHeight, getLevel(node) - level);
                    node = nextLeftNode(node, parent);
                }
            } else {
                maxHeight = hkMath::max2(maxHeight, getLevel(node) - level);
            }
        }
        return maxHeight;
    }

    hkUlong rotateLeft(hkUlong node);
    hkUlong rotateRight(hkUlong node);
    void balance(int maxDelta, hkUlong node);
};

template <>
// src: PC_PDB_2019 0x1415ddc70
void Tree<DynamicStoragePtr>::balance(int maxDelta, hkUlong node)
{
    if (!node) {
        node = m_root;
        if (!node)
            return;
    }
    const CodecRawUlong* p = getNode(node);
    if (!p->isInternal())
        return;

    balance(maxDelta, p->getChild(0));
    balance(maxDelta, p->getChild(1));

    int prevHdAbs = 0;
    while (node) {
        p = getNode(node);
        int hd = getHeight(p->getChild(0)) - getHeight(p->getChild(1));
        if (abs(hd) <= prevHdAbs || abs(hd) <= maxDelta)
            break;
        prevHdAbs = abs(hd);
        node = hd < 0 ? rotateLeft(node) : rotateRight(node);
    }
}
}
}   // namespace f4m_1415ddc70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e0750
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::computeCost   hkcddynamictree.inl:286
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415e0760 {
// src: PC_PDB_2019 0x1415e0760
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdInternal (debug), hkcdDynamicTree::Tree
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    typedef unsigned __int64 NodeId;

    template<class T> struct CodecRaw
    {
        hkAabb m_aabb;
        T m_parent;
        T m_children[2];

        inline unsigned int isInternal() const { return (unsigned int)m_children[0]; }
        inline T getChild(int i) const { return m_children[i]; }
    };

    struct CodecRawUlong : CodecRaw<NodeId> {};

    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong> m_nodes;
        NodeId m_firstFree;
    };

    template<class Storage> struct Tree : Storage
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        NodeId m_root;

        inline const CodecRawUlong* getNode(NodeId n) const
        {
            return m_nodes.begin() + n;
        }

        inline NodeId nextRightNode(NodeId n, NodeId stop) const
        {
            if (n)
            {
                NodeId parent = getNode(n)->m_parent;
                while (parent != stop && getNode(parent)->getChild(1) == n)
                {
                    n = parent;
                    parent = getNode(n)->m_parent;
                }
                NodeId rightNode = parent ? getNode(parent)->getChild(1) : n;
                if (parent != stop || rightNode != n)
                    return rightNode;
            }
            return 0;
        }

        inline NodeId nextLeftNode(NodeId n, NodeId stop = 0) const
        {
            if (!n)
                return 0;
            if (getNode(n)->isInternal())
                return getNode(n)->getChild(0);
            return nextRightNode(n, stop);
        }

        __forceinline int countLeaves(NodeId n) const
        {
            int count = 0;
            if (n)
            {
                const NodeId parent = n;
                if (getNode(n)->isInternal())
                {
                    for (n = getNode(n)->getChild(0); n; n = nextLeftNode(n, parent))
                        count += !getNode(n)->isInternal();
                }
                else
                    count = 1;
            }
            return count;
        }

        inline hkSimdFloat32 surfaceArea(NodeId n) const
        {
            const hkAabb& box = getNode(n)->m_aabb;
            hkVector4f l, u;
            l.setSub(box.m_max, box.m_min);
            u.setPermutation<hkVectorPermutation::YZXW>(l);
            return l.dot<3>(u);
        }

        hkSimdFloat32 computeCost() const;
    };

    // src: PC_PDB_2019 0x1415e0760 hkcdDynamicTree.inl
    template<> hkSimdFloat32 Tree<DynamicStoragePtr>::computeCost() const
    {
        hkSimdFloat32 cost;
        cost.setZero();
        hkSimdFloat32 minSA;
        minSA.setFromFloat(1.0e-7f);
        for (NodeId n = m_root; n; n = nextLeftNode(n))
        {
            const CodecRawUlong* node = getNode(n);
            if (node->isInternal())
            {
                const hkSimdFloat32 saN = surfaceArea(n);
                if (saN > minSA)
                {
                    const hkSimdFloat32 saL = surfaceArea(node->getChild(0));
                    const hkSimdFloat32 saR = surfaceArea(node->getChild(1));
                    hkSimdFloat32 cL, cR;
                    cL.setFromFloat(float(countLeaves(node->getChild(0))));
                    cR.setFromFloat(float(countLeaves(node->getChild(1))));
                    cost = cost + (saL / saN) * cL + (saR / saN) * cR;
                }
            }
        }
        return cost;
    }
}
}   // namespace f4m_1415e0760
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e8a40
// hknpCompressedMeshShapeInternals::ShapeCastQueryBase::initialize   hknpcompressedmeshshapeinternalsqueries.inl:516
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415e8a50 {
// src: PC_PDB_2019 0x1415e8a50
// target: ?initialize@ShapeCastQueryBase@hknpCompressedMeshShapeInternals@@QEAAXPEAUhknpCollisionQueryContext@@AEBUhknpShapeCastQuery@@AEBUhknpShapeQueryInfo@@AEBVhknpCompositeShape@@PEBUhknpCompressedMeshShapeTree@@AEBUhknpQueryFilterData@@2AEBVhkTransformf@@_NPEAVhknpCollisionQueryCollector@@8@Z
// unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
extern __declspec(align(16)) hkFloat32 DAT_14382ab70[4];
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
	template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
	template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
	struct Codec3Axis;
}
namespace hkcdStaticTree {
	struct Codec3Axis4;
}
namespace hkcdStaticTree {
	struct Codec3Axis5;
}
namespace hkcdStaticTree {
	class DynamicStorage4;
}
namespace hkcdStaticTree {
	class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
namespace hkcdStaticTree {
	struct Codec3Axis
	{
		unsigned char m_xyz[3];
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_data;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
	public:
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_hiData;
		unsigned char m_loData;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
	{
	public:
		hkAabb m_domain;
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		hkAabb m_domain;
	};
}
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters;
	struct Primitive;
	struct Section;
	template<class T0> struct PrimitiveDataRunBase
	{
		T0 m_value;
		unsigned char m_index;
		unsigned char m_count;
	};
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct DataRuns;
		struct Primitives;
		struct SharedVertices;
		struct SharedVertices
		{
			unsigned int m_data;
		};
		struct Primitives
		{
			unsigned int m_data;
		};
		struct DataRuns
		{
			unsigned int m_data;
		};
		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;
		hkcdStaticMeshTreeBase::Section::Primitives m_primitives;
		hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};
	struct Primitive
	{
		unsigned char m_indices[4];
	};
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};
	template<class T, int XBITS, int YBITS>
	struct VertexCODEC
	{
		static inline void setupParameters(const hkAabb& domain, CodecParameters& params)
		{
			hkVector4f invBitScales;
			invBitScales.m_quad = _mm_load_ps(DAT_14382ab70);
			params.m_scale.setSub(domain.m_max, domain.m_min);
			// Q14: statement order and mul operand order for scale/origin emission
			params.m_origin = domain.m_min;
			invBitScales.mul(params.m_scale);
			params.m_scale = invBitScales;
		}
	};
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;
};
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
	struct BaseUnaryQuery;
	struct Decoder;
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		void initialize(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* mesh);
	};
	struct BaseUnaryQuery
	{
		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;
	};
	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
	unsigned int m_secondaryKeyMask;
	unsigned int m_sencondaryKeyBits;
	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
	unsigned int m_shapeTagCodecInfo;
};
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};
struct hknpShapeKeyMask : public hkBaseObject
{
};
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	struct BaseUnaryQuery;
	struct KeyMask;
	struct ShapeCastQueryBase;
	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;
		void initialize(const hknpCompressedMeshShapeTree* mesh, const hknpCompressedMeshShapeInternals::KeyMask* mask);
	};
	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery
	{
		void initialize(hknpCollisionQueryContext * queryContext, hknpShapeCastQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpCompositeShape const & targetShape, hknpCompressedMeshShapeTree const * mesh, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkTransformf const & queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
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
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<unsigned int,hkContainerHeapAllocator> m_filter;
	};
};
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>
{
};
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<hknpShape const *> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<hknpBody const *> m_body;
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpShapeKeyPath
{
	unsigned int m_key;
	int m_size;
};
struct hknpShapeQueryInfo
{
	hkPadSpu<hknpBody const *> m_body;
	hkPadSpu<hknpShape const *> m_rootShape;
	hkPadSpu<hknpShape const *> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<hkTransformf const *> m_shapeToWorld;
	hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
inline void hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder::initialize(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* mesh)
{
    m_mesh = mesh;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::setupParameters(mesh->m_domain, m_sharedParms);
}
inline void hknpCompressedMeshShapeInternals::BaseUnaryQuery::initialize(const hknpCompressedMeshShapeTree* mesh, const hknpCompressedMeshShapeInternals::KeyMask* mask)
{
    m_decoder.initialize(mesh);
    m_bitsShift = 32 - mesh->m_bitsPerKey;
    m_mask = mask;
}
void hknpCompressedMeshShapeInternals::ShapeCastQueryBase::initialize(hknpCollisionQueryContext * queryContext, hknpShapeCastQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpCompositeShape const & targetShape, hknpCompressedMeshShapeTree const * mesh, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkTransformf const & queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector)
{
    BaseUnaryQuery::initialize(mesh, static_cast<const hknpCompressedMeshShapeInternals::KeyMask*>((const hknpShapeKeyMask*)targetShapeInfo.m_shapeKeyMask));
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_query = &query; m_targetShape = &targetShape; m_queryContext = queryContext; m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
    m_startCollector = startCollector;
    m_queryToMesh = queryToMesh;
}
}   // namespace f4m_1415e8a50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
