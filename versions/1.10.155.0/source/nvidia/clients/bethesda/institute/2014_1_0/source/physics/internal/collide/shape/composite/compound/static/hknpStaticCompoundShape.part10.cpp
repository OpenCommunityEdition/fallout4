#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <stdint.h>
#include <utility>
#include "havok_base.h"
#include <cstdint>
#include <new>

// @f4 0x1415425c0
// hknpStaticCompoundShape::getInstanceAabb   hknpstaticcompoundshape.cpp:93
namespace f4m_1415425d0 {
// src: PC_PDB_2019 0x1415425d0
// hknpStaticCompoundShape::getInstanceAabb: looks the instance's node up in the shape's
// bounding volume tree and copies that node's AABB out.

typedef unsigned int hkUint32;
typedef unsigned char hkUint8;

class hkVector4f
{
public:
    float m_quad[4];
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{

// The tree stores six bytes per node.
class DynamicStorage6
{
public:
    void* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

template <class STORAGE>
class Tree : public STORAGE
{
public:
    void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;

private:
    hkAabb m_domain;
};

}

struct hknpShapeInstanceIdDiscriminant
{
};

template <typename T, int MAX_VALUE, typename DISC>
struct hkHandle
{
    T m_value;
};

// An instance of a compound shape. m_leafIndex holds the index of the instance's node in
// the bounding volume tree; the bits above the 24-bit index are not part of it.
struct hknpShapeInstance
{
    hkUint8 m_transformAndScale[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_tail[0x40];
};

class hknpStaticCompoundShapeData
{
public:
    void* m_vtable;
    hkUint32 m_referenceCount;
    hkUint32 m_padding;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> m_tree;
};

class hknpStaticCompoundShape
{
public:
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb& aabbOut) const;

private:
    hkUint8 m_inherited0x08[0x58];
    hknpShapeInstance* m_instances;
    hkUint8 m_inherited0x68[0x58];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

void hknpStaticCompoundShape::getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb& aabbOut) const
{
    const hknpShapeInstance& instance = m_instances[instanceId.m_value];
    m_boundingVolumeData->m_tree.getNodeAabb(instance.m_leafIndex & 0xC0FFFFFFu, aabbOut);
}
}   // namespace f4m_1415425d0

// @f4 0x141542600
// hknpStaticCompoundShape::castRayImpl   hknpstaticcompoundshape.cpp:143
namespace f4m_141542610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const char DAT_142dbd8a8[];
extern const unsigned char DAT_142c4a7c0[];
extern const unsigned char DAT_142dbdb98[];

extern const __m128 DAT_143828670;

extern "C" void hkcdTreeQueries_rayCastExternal(const void* tree, const void* ray, void* visitor);
extern "C" void hkcdTreeQueries_rayCastExternal_2(const void* tree, const void* ray, void* visitor);
extern "C" void hkcdTreeQueries_visible(const void* tree, const void* ray, void* visitor);
extern "C" void hkcdTreeQueries_visible_2(const void* tree, const void* ray, void* visitor);

struct hkMonitorStream
{
    unsigned char* m_begin;
    unsigned char* m_cursor;
    unsigned char* m_reserved;
    unsigned char* m_end;
};

struct hknpCollisionQueryContext
{
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    unsigned char m_rest[0x20];
};

struct hkcdRay
{
    unsigned char m_storage[0x30];
};

struct hknpRayCastQuery
{
    unsigned char m_rest[0x20];
    hkcdRay m_ray;
};

struct hknpQueryFilterData
{
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpShapeQueryInfo
{
    unsigned char m_rest[0x28];
    const void* m_shapeKeyMaskStorage;
};

struct hknpCollisionQueryCollector
{
    const void* m_vtable;
    int m_hints;
    float m_earlyOutThreshold;
};

struct hknpStaticCompoundShapeData
{
    unsigned char m_rest[0x10];
    unsigned char m_aabbTree[1];
};

struct ScaleAndTransformCollector
{
    const void* m_vtable;
    int m_hints;
    __m128 m_earlyOutThreshold;
};

struct RayCastVisitor
{
    const void* m_targetShape;
    const void* m_mask;
    const hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const void* m_shapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpCollisionQueryCollector* m_collector;
    ScaleAndTransformCollector m_scaleAndTransformCollector;
    unsigned char m_tail[0x30];
};

struct hknpStaticCompoundShape
{
    unsigned char m_rest[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;

    // src: PC_PDB_2019 0x141542610
    void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                     const hknpQueryFilterData& targetShapeFilterData,
                     const hknpShapeQueryInfo& targetShapeInfo,
                     hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 0x141542610
void hknpStaticCompoundShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                                          const hknpQueryFilterData& targetShapeFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          hknpCollisionQueryCollector* collector) const
{
    if (targetShapeInfo.m_shapeKeyMaskStorage != nullptr)
    {
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        unsigned char* cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142dbd8a8;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }

        RayCastVisitor visitor;
        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142dbdb98;
        visitor.m_mask = targetShapeInfo.m_shapeKeyMaskStorage;
        visitor.m_scaleAndTransformCollector.m_earlyOutThreshold = DAT_143828670;
        visitor.m_collector = collector;
        visitor.m_scaleAndTransformCollector.m_hints = 0;
        visitor.m_targetShape = this;
        visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        visitor.m_query = &query;
        visitor.m_queryContext = queryContext;
        visitor.m_targetShapeInfo = &targetShapeInfo;
        visitor.m_targetShapeFilterData = &targetShapeFilterData;

        if ((collector->m_hints & 1) != 0)
            hkcdTreeQueries_visible(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);
        else
            hkcdTreeQueries_rayCastExternal(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);

        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142c4a7c0;
        cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142c630d0;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }
    }
    else
    {
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        unsigned char* cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142dbd8a8;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }

        RayCastVisitor visitor;
        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142dbdb98;
        visitor.m_mask = targetShapeInfo.m_shapeKeyMaskStorage;
        visitor.m_scaleAndTransformCollector.m_earlyOutThreshold = DAT_143828670;
        visitor.m_collector = collector;
        visitor.m_scaleAndTransformCollector.m_hints = 0;
        visitor.m_targetShape = this;
        visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        visitor.m_query = &query;
        visitor.m_queryContext = queryContext;
        visitor.m_targetShapeInfo = &targetShapeInfo;
        visitor.m_targetShapeFilterData = &targetShapeFilterData;

        if ((collector->m_hints & 1) != 0)
            hkcdTreeQueries_visible_2(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);
        else
            hkcdTreeQueries_rayCastExternal_2(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);

        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142c4a7c0;
        cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142c630d0;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }
    }
}
}   // namespace f4m_141542610

// @f4 0x141543440
// hknpStaticCompoundShape::getClosestPointsImpl   hknpstaticcompoundshape.cpp:178
namespace f4m_141543450 {
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    __forceinline static hkMonitorStream& getInstance();
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinusEpsilon; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinusEpsilon;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;   // per-thread monitor stream

__forceinline hkMonitorStream& hkMonitorStream::getInstance() { return *hkMonitorStream_m_instance.getData(); }

namespace hknpShapeType { enum Enum : int; }
class hkRefCountedProperties;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionFilter;
struct hknpBody;

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_secondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <class T, class Id, int BlockSize, class Operations>
class hkFreeListArray
{
public:
    hkArray<T> m_elements;
    int m_firstFree;
};

struct hknpShapeSignals
{
    void* m_shapeMutated;
    void* m_shapeDestroyed;
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

namespace hkcdStaticTree { struct DynamicStorage5; }
struct hknpStaticCompoundShapeTree
{
    hkArray<hkUint8> m_nodes;
};

class hknpStaticCompoundShapeData : public hkReferencedObject
{
public:
    hknpStaticCompoundShapeTree m_aabbTree;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialIdDiscriminant;
struct hknpQueryFilterData
{
    hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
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

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShapeInternals;
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int UseMask>
    struct ClosestPointsToConvexQuery
    {
        const hknpStaticCompoundShape* m_shape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
    };

    template <int UseMask>
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

namespace hkcdTreeQueriesStacks { struct Dynamic; }
template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    template <class Tree, class Query>
    static hkSimdFloat32 closest(const Tree& tree, const hkAabb& aabb, Query& query, const hkSimdFloat32& maxDistanceSquared);
};

template <class Internals>
template <int UseMask>
__forceinline void hknpCompoundShapeInternals<Internals>::getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "TtCompoundGetClosestPoints";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }

    ClosestPointsToConvexQuery<UseMask> visitor;
    visitor.m_shape = targetShape;
    visitor.m_shapeKeyMask = targetShapeInfo.m_shapeKeyMask;
    visitor.m_queryContext = queryContext;
    visitor.m_query = &query;
    visitor.m_queryShapeInfo = &queryShapeInfo;
    visitor.m_targetShapeInfo = &targetShapeInfo;
    visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    visitor.m_targetShapeFilterData = &targetShapeFilterData;
    visitor.m_queryToTarget = queryToTarget;
    visitor.m_queryAndTargetSwapped = queryAndTargetSwapped;
    visitor.m_collector = collector;

    const hkVector4f& scale = queryShapeInfo.m_shapeScale;
    hkTransformf scaledQueryToTarget;
    scaledQueryToTarget.getColumn(0).setMul(scale.getComponent<0>(), visitor.m_queryToTarget.getColumn(0));
    scaledQueryToTarget.getColumn(1).setMul(scale.getComponent<1>(), visitor.m_queryToTarget.getColumn(1));
    scaledQueryToTarget.getColumn(2).setMul(scale.getComponent<2>(), visitor.m_queryToTarget.getColumn(2));
    scaledQueryToTarget.getTranslation().setAdd(queryShapeInfo.m_shapeScaleOffset, visitor.m_queryToTarget.getTranslation());

    hkAabb queryAabb;
    query.m_shape->calcAabb(scaledQueryToTarget, queryAabb);

    hkSimdFloat32 maxDistance;
    maxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), collector->m_earlyOutThreshold);
    hkSimdFloat32 maxDistanceSquared;
    maxDistanceSquared.setMul(maxDistance, maxDistance);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        targetShape->m_boundingVolumeData->m_aabbTree, queryAabb, visitor, maxDistanceSquared);

    if (mStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
        h->m_commandAndMonitor = "Et";
        h->setTime();
        mStream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

// src: PC_PDB_2019 0x141543450
void hknpStaticCompoundShape::getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (targetShapeInfo.m_shapeKeyMask)
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<1>(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
    else
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<0>(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace f4m_141543450

// @f4 0x141543e70
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_141543e80 {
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

namespace anon_141543e80 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141543e80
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
} // namespace anon_141543e80
}   // namespace f4m_141543e80

// @f4 0x1415448d0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1415448e0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1415448e0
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
struct ChildCollection_1415448e0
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
struct Shape_1415448e0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1415448e0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1415448e0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1415448e0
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
struct Context_1415448e0
{
    Context_1415448e0(const Context_1415448e0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1415448e0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1415448e0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1415448e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1415448e0* shape,
                         unsigned int key, ChildShape_1415448e0* child, void** queryData);
};

struct Walker_1415448e0
{
    void* dispatcher;                       // 0x00
    ChildListener_1415448e0* listener;      // 0x08
    ChildShape_1415448e0* childShape;       // 0x10
};

struct ChildData_1415448e0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1415448e0
{
    ChildData_1415448e0 lower;
    ChildData_1415448e0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1415448e0* child, ChildData_1415448e0* data, ChildData_1415448e0* out0,
                   ChildData_1415448e0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1415448e0* walker, Query_1415448e0* query, Context_1415448e0* context,
                   const Filter_1415448e0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1415448e0* walker, const Query_1415448e0* query, const Context_1415448e0* context,
                   const Filter_1415448e0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1415448e0* shape = (Shape_1415448e0*)query->shape;
    ChildCollection_1415448e0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1415448e0 data;
        children->GetChild(i, &data);
        ChildShape_1415448e0* child = walker->childShape;
        ChildBounds_1415448e0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1415448e0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1415448e0 childQuery = *query;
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
}   // namespace f4m_1415448e0

// @f4 0x141544b10
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_141544b20 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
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
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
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
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const uint8_t newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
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
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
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
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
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
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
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
}   // namespace f4m_141544b20

// @f4 0x141544e50
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_141544e60 {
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
}   // namespace f4m_141544e60

// @f4 0x141545e90
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbCastExternal<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1> >   hkcdtreequeries.inl:409
namespace f4m_141545ea0 {
struct hkMemoryAllocator_141545ea0 {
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

struct Elem_141545ea0 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141545ea0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141545ea0 {
    Elem_141545ea0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141545ea0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141545ea0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141545ea0* lifo = static_cast<hkLifoAllocator_141545ea0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141545ea0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141545ea0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141545ea0*>(cur);
        } else {
            mem = static_cast<Elem_141545ea0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141545ea0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141545ea0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141545ea0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141545ea0* lifo = static_cast<hkLifoAllocator_141545ea0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141545ea0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141545ea0)));
        }
    }
};

struct Ray_141545ea0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141545ea0 {
    void* collector;
    uint64_t pad08;
    Ray_141545ea0 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141545ea0
void hkcdTreeQueries_aabbCast_141545ea0(const void* tree, const Ray_141545ea0& ray, const __m128& halfExtents, void* collector) {
    Wrapper_141545ea0 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_141545ea0 stack(0x40);
    hkcdTreeQueries_unary(tree, &stack, &w);
}
}   // namespace f4m_141545ea0

// @f4 0x141545ff0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbCastExternal<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >   hkcdtreequeries.inl:409
namespace f4m_141546000 {
struct hkMemoryAllocator_141546000 {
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
void __fastcall hkcdTreeQueries_unary_2(const void* tree, void* stack, void* wrapper);
}

struct Elem_141546000 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141546000 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141546000 {
    Elem_141546000* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141546000* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141546000(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141546000* lifo = static_cast<hkLifoAllocator_141546000*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141546000))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141546000* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141546000*>(cur);
        } else {
            mem = static_cast<Elem_141546000*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141546000() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141546000* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141546000))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141546000* lifo = static_cast<hkLifoAllocator_141546000*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_141546000*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141546000)));
        }
    }
};

struct Ray_141546000 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141546000 {
    void* collector;
    uint64_t pad08;
    Ray_141546000 ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x141546000
void hkcdTreeQueries_aabbCast_141546000(const void* tree, const Ray_141546000& ray, const __m128& halfExtents, void* collector) {
    Wrapper_141546000 w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray_141546000 stack(0x40);
    hkcdTreeQueries_unary_2(tree, &stack, &w);
}
}   // namespace f4m_141546000

// @f4 0x1415462d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNearMiss<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hknpCollisionQueryCo   hkcdtreequeries.inl:250
namespace f4m_1415462e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415462e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415462e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415462e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415462e0 { uint8_t data[48]; };

struct DynamicStack_1415462e0 {
    Slot_1415462e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415462e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415462e0(int32_t cap);
    __forceinline ~DynamicStack_1415462e0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1415462e0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1415462e0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1415462e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415462e0(hkLifoAllocator_1415462e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415462e0(hkLifoAllocator_1415462e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1415462e0::DynamicStack_1415462e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415462e0* alloc = (hkLifoAllocator_1415462e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415462e0) + 0x7f) & ~0x7f;
    Slot_1415462e0* p = (Slot_1415462e0*)FastBlockAlloc_1415462e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415462e0::~DynamicStack_1415462e0() {
    Slot_1415462e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415462e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415462e0* alloc = (hkLifoAllocator_1415462e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1415462e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1415462e0));
    }
}

struct hkAabb_1415462e0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1415462e0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415462e0 aabb;
    hkAabb_1415462e0 nearMiss;
};

extern "C" void hkcdTreeQueries_unary_3(const void* tree, DynamicStack_1415462e0& stack, AabbNearMissWrap_1415462e0& wrap);

// src: PC_PDB_2019 0x1415462e0
void aabbOverlapsNearMiss_1415462e0(const void* tree, const hkAabb_1415462e0& aabb, void* query, hkAabb_1415462e0& nearMissOut) {
    AabbNearMissWrap_1415462e0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1415462e0 stack(64);
        hkcdTreeQueries_unary_3(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1415462e0

// @f4 0x141546450
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNearMiss<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int   hkcdtreequeries.inl:250
namespace f4m_141546460 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141546460 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141546460 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141546460*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141546460 { uint8_t data[48]; };

struct DynamicStack_141546460 {
    Slot_141546460* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141546460* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141546460(int32_t cap);
    __forceinline ~DynamicStack_141546460();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141546460 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141546460* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141546460* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141546460(hkLifoAllocator_141546460* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141546460(hkLifoAllocator_141546460* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141546460::DynamicStack_141546460(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141546460* alloc = (hkLifoAllocator_141546460*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141546460) + 0x7f) & ~0x7f;
    Slot_141546460* p = (Slot_141546460*)FastBlockAlloc_141546460(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141546460::~DynamicStack_141546460() {
    Slot_141546460* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141546460) + 0x7f) & ~0x7f;
    hkLifoAllocator_141546460* alloc = (hkLifoAllocator_141546460*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141546460(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141546460));
    }
}

struct hkAabb_141546460 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_141546460 {
    void* query;
    uint64_t unk08;
    hkAabb_141546460 aabb;
    hkAabb_141546460 nearMiss;
};

extern "C" void hkcdTreeQueries_unary_4(const void* tree, DynamicStack_141546460& stack, AabbNearMissWrap_141546460& wrap);

// src: PC_PDB_2019 0x141546460
void aabbOverlapsNearMiss_141546460(const void* tree, const hkAabb_141546460& aabb, void* query, hkAabb_141546460& nearMissOut) {
    AabbNearMissWrap_141546460 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_141546460 stack(64);
        hkcdTreeQueries_unary_4(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_141546460

// @f4 0x1415465d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNearMiss<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCo   hkcdtreequeries.inl:250
namespace f4m_1415465e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415465e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415465e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415465e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415465e0 { uint8_t data[48]; };

struct DynamicStack_1415465e0 {
    Slot_1415465e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415465e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415465e0(int32_t cap);
    __forceinline ~DynamicStack_1415465e0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1415465e0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1415465e0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1415465e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415465e0(hkLifoAllocator_1415465e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415465e0(hkLifoAllocator_1415465e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1415465e0::DynamicStack_1415465e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415465e0* alloc = (hkLifoAllocator_1415465e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415465e0) + 0x7f) & ~0x7f;
    Slot_1415465e0* p = (Slot_1415465e0*)FastBlockAlloc_1415465e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415465e0::~DynamicStack_1415465e0() {
    Slot_1415465e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415465e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415465e0* alloc = (hkLifoAllocator_1415465e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1415465e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1415465e0));
    }
}

struct hkAabb_1415465e0 {
    __m128 min;
    __m128 max;
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap_1415465e0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415465e0 aabb;
    hkAabb_1415465e0 nearMiss;
};

extern "C" void hkcdTreeQueries_unary_5(const void* tree, DynamicStack_1415465e0& stack, AabbNearMissWrap_1415465e0& wrap);

// src: PC_PDB_2019 0x1415465e0
void aabbOverlapsNearMiss_1415465e0(const void* tree, const hkAabb_1415465e0& aabb, void* query, hkAabb_1415465e0& nearMissOut) {
    AabbNearMissWrap_1415465e0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack_1415465e0 stack(64);
        hkcdTreeQueries_unary_5(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace f4m_1415465e0

// @f4 0x141546750
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hkArray<unsigned    hkcdtreequeries.inl:240
namespace f4m_141546760 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141546760 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141546760 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141546760*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141546760 { uint8_t data[48]; };

struct DynamicStack_141546760 {
    Slot_141546760* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141546760* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141546760(int32_t cap);
    __forceinline ~DynamicStack_141546760();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141546760 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141546760* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141546760* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141546760(hkLifoAllocator_141546760* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141546760(hkLifoAllocator_141546760* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141546760::DynamicStack_141546760(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141546760* alloc = (hkLifoAllocator_141546760*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141546760) + 0x7f) & ~0x7f;
    Slot_141546760* p = (Slot_141546760*)FastBlockAlloc_141546760(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141546760::~DynamicStack_141546760() {
    Slot_141546760* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141546760) + 0x7f) & ~0x7f;
    hkLifoAllocator_141546760* alloc = (hkLifoAllocator_141546760*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141546760(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141546760));
    }
}

struct hkAabb_141546760 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141546760 {
    void* query;
    uint64_t unk08;
    hkAabb_141546760 aabb;
};

extern "C" void hkcdTreeQueries_unary_6(const void* tree, DynamicStack_141546760& stack, AabbWrap_141546760& wrap);

// src: PC_PDB_2019 0x141546760
void aabbOverlaps_141546760(const void* tree, const hkAabb_141546760& aabb, void* query) {
    AabbWrap_141546760 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141546760 stack(64);
    hkcdTreeQueries_unary_6(tree, stack, wrap);
}
}   // namespace f4m_141546760

// @f4 0x141546890
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hknpCollisionQuer   hkcdtreequeries.inl:240
namespace f4m_1415468a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415468a0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415468a0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415468a0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415468a0 { uint8_t data[48]; };

struct DynamicStack_1415468a0 {
    Slot_1415468a0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415468a0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415468a0(int32_t cap);
    __forceinline ~DynamicStack_1415468a0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1415468a0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1415468a0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1415468a0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415468a0(hkLifoAllocator_1415468a0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415468a0(hkLifoAllocator_1415468a0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1415468a0::DynamicStack_1415468a0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415468a0* alloc = (hkLifoAllocator_1415468a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415468a0) + 0x7f) & ~0x7f;
    Slot_1415468a0* p = (Slot_1415468a0*)FastBlockAlloc_1415468a0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415468a0::~DynamicStack_1415468a0() {
    Slot_1415468a0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415468a0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415468a0* alloc = (hkLifoAllocator_1415468a0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1415468a0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1415468a0));
    }
}

struct hkAabb_1415468a0 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_1415468a0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415468a0 aabb;
};

extern "C" void hkcdTreeQueries_unary_7(const void* tree, DynamicStack_1415468a0& stack, AabbWrap_1415468a0& wrap);

// src: PC_PDB_2019 0x1415468a0
void aabbOverlaps_1415468a0(const void* tree, const hkAabb_1415468a0& aabb, void* query) {
    AabbWrap_1415468a0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_1415468a0 stack(64);
    hkcdTreeQueries_unary_7(tree, stack, wrap);
}
}   // namespace f4m_1415468a0

// @f4 0x1415469d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned    hkcdtreequeries.inl:240
namespace f4m_1415469e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415469e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415469e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415469e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415469e0 { uint8_t data[48]; };

struct DynamicStack_1415469e0 {
    Slot_1415469e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415469e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415469e0(int32_t cap);
    __forceinline ~DynamicStack_1415469e0();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_1415469e0 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1415469e0* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1415469e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415469e0(hkLifoAllocator_1415469e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415469e0(hkLifoAllocator_1415469e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_1415469e0::DynamicStack_1415469e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415469e0* alloc = (hkLifoAllocator_1415469e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415469e0) + 0x7f) & ~0x7f;
    Slot_1415469e0* p = (Slot_1415469e0*)FastBlockAlloc_1415469e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415469e0::~DynamicStack_1415469e0() {
    Slot_1415469e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415469e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415469e0* alloc = (hkLifoAllocator_1415469e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_1415469e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_1415469e0));
    }
}

struct hkAabb_1415469e0 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_1415469e0 {
    void* query;
    uint64_t unk08;
    hkAabb_1415469e0 aabb;
};

extern "C" void hkcdTreeQueries_unary_8(const void* tree, DynamicStack_1415469e0& stack, AabbWrap_1415469e0& wrap);

// src: PC_PDB_2019 0x1415469e0
void aabbOverlaps_1415469e0(const void* tree, const hkAabb_1415469e0& aabb, void* query) {
    AabbWrap_1415469e0 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_1415469e0 stack(64);
    hkcdTreeQueries_unary_8(tree, stack, wrap);
}
}   // namespace f4m_1415469e0

// @f4 0x141546b10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::aabbOverlapsNoEarlyExit<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQuer   hkcdtreequeries.inl:240
namespace f4m_141546b20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141546b20 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141546b20 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141546b20*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141546b20 { uint8_t data[48]; };

struct DynamicStack_141546b20 {
    Slot_141546b20* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141546b20* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141546b20(int32_t cap);
    __forceinline ~DynamicStack_141546b20();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator_141546b20 hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_141546b20* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator_141546b20* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141546b20(hkLifoAllocator_141546b20* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree_141546b20(hkLifoAllocator_141546b20* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack_141546b20::DynamicStack_141546b20(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141546b20* alloc = (hkLifoAllocator_141546b20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141546b20) + 0x7f) & ~0x7f;
    Slot_141546b20* p = (Slot_141546b20*)FastBlockAlloc_141546b20(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141546b20::~DynamicStack_141546b20() {
    Slot_141546b20* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141546b20) + 0x7f) & ~0x7f;
    hkLifoAllocator_141546b20* alloc = (hkLifoAllocator_141546b20*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree_141546b20(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot_141546b20));
    }
}

struct hkAabb_141546b20 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141546b20 {
    void* query;
    uint64_t unk08;
    hkAabb_141546b20 aabb;
};

extern "C" void hkcdTreeQueries_unary_9(const void* tree, DynamicStack_141546b20& stack, AabbWrap_141546b20& wrap);

// src: PC_PDB_2019 0x141546b20
void aabbOverlaps_141546b20(const void* tree, const hkAabb_141546b20& aabb, void* query) {
    AabbWrap_141546b20 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141546b20 stack(64);
    hkcdTreeQueries_unary_9(tree, stack, wrap);
}
}   // namespace f4m_141546b20

// @f4 0x1415472d0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShape   hkcdtreequeriesinternals.inl:123
namespace f4m_1415472e0 {
// src: PC_PDB_2019 0x1415472e0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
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

struct hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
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

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const NODE_CONTEXT& c0 = children[0];
            const NODE_CONTEXT& c1 = children[1];
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const int hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
            const int hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
            const int result = hit0 | hit1;
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperFiltered, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    AabbCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_1415472e0

// @f4 0x1415474b0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShape   hkcdtreequeriesinternals.inl:123
namespace f4m_1415474c0 {
// src: PC_PDB_2019 0x1415474c0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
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

struct hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x48];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
            const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
            const int result = hit0 | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>> AabbCastWrapperUnscaled;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperUnscaled, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    AabbCastWrapperUnscaled& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_1415474c0

// @f4 0x141547600
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompo   hkcdtreequeriesinternals.inl:123
namespace f4m_141547610 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

// src: reasoned from the compound shape key mask and its instance bit field
struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();
    const hknpStaticCompoundShape* m_shape;
    hkArray<const void*, hkContainerHeapAllocator> m_childMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_enabledInstances;

    bool isInstanceEnabled(int instanceIndex) const
    {
        return ((m_enabledInstances[instanceIndex / 32] >> (instanceIndex % 32)) & 1u) != 0;
    }
};

// src: PC_PDB_2019 0x141547610
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int QueryMode, class Collector>
    struct AabbOverlaps
    {
        const Collector* m_collector;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;
    };
};

// src: PC_PDB_2019 0x141547610
namespace hkcdStaticTree
{
class DynamicStorage6;
struct Codec3Axis6;

template <class Storage>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_nodeIndex;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

// src: PC_PDB_2019 0x141547610
namespace hkcdTreeQueriesStacks
{
struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NEITHER = 0,
        PROCESS_FIRST = 1,
        PROCESS_SECOND = 2
    };

    template <class Query>
    struct AabbOverlapsNearMissAabbWrapper
    {
        const Query* m_query;
        hkAabb m_queryAabb;
        hkAabb m_smallestNonHitAabb;

        template <class NodeContext>
        __forceinline hkBool32 overlaps(const NodeContext& child)
        {
            const hknpStaticCompoundShapeKeyMask* mask = m_query->m_shapeKeyMask;
            if (mask && !mask->isInstanceEnabled(child.m_nodeIndex))
                return false;

            return m_queryAabb.overlapsUpdateSmallestNonExtraHitAabb(child.m_aabb, m_smallestNonHitAabb);
        }
    };

    template <class Query, class Tree>
    struct IfProcessChildren
    {
        template <class NodeContext>
        static IfProcessChildrenResult call(Query& q, const NodeContext* c);

        struct Default
        {
            template <class NodeContext>
            static __forceinline int call(Query& q, const NodeContext* c)
            {
                const hkBool32 first = q.overlaps(c[0]);
                const hkBool32 second = q.overlaps(c[1]);
                return (first ? PROCESS_FIRST : PROCESS_NEITHER) | (second ? PROCESS_SECOND : PROCESS_NEITHER);
            }
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<
    1, hkArray<unsigned int, hkContainerHeapAllocator> > CompoundOverlapQuery;
typedef CompoundTreeQueries::AabbOverlapsNearMissAabbWrapper<CompoundOverlapQuery> CompoundNearMissQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext CompoundNodeContext;

// src: PC_PDB_2019 0x141547610
template <>
template <>
template <>
CompoundTreeQueries::IfProcessChildrenResult
CompoundTreeQueries::IfProcessChildren<CompoundNearMissQuery, hknpStaticCompoundShapeTree>::call(
    CompoundNearMissQuery& q, const CompoundNodeContext* c)
{
    return static_cast<IfProcessChildrenResult>(Default::call(q, c));
}
}   // namespace f4m_141547610

// @f4 0x141547770
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompo   hkcdtreequeriesinternals.inl:123
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141547780 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

// src: reasoned from the compound shape key mask and its instance bit field
struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();
    const hknpStaticCompoundShape* m_shape;
    hkArray<const void*, hkContainerHeapAllocator> m_childMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_enabledInstances;

    bool isInstanceEnabled(int instanceIndex) const
    {
        return ((m_enabledInstances[instanceIndex / 32] >> (instanceIndex % 32)) & 1u) != 0;
    }
};

// src: PC_PDB_2019 0x141547780
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int QueryMode, class Collector>
    struct AabbOverlaps
    {
        const Collector* m_collector;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;
    };
};

// src: PC_PDB_2019 0x141547780
namespace hkcdStaticTree
{
class DynamicStorage6;
struct Codec3Axis6;

template <class Storage>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_nodeIndex;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

// src: PC_PDB_2019 0x141547780
namespace hkcdTreeQueriesStacks
{
struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NEITHER = 0,
        PROCESS_FIRST = 1,
        PROCESS_SECOND = 2
    };

    template <class Query>
    struct AabbOverlapsNearMissAabbWrapper
    {
        const Query* m_query;
        hkAabb m_queryAabb;
        hkAabb m_smallestNonHitAabb;

        template <class NodeContext>
        __forceinline hkBool32 overlaps(const NodeContext& child)
        {
            const hknpStaticCompoundShapeKeyMask* mask = m_query->m_shapeKeyMask;
            if (mask && !mask->isInstanceEnabled(child.m_nodeIndex))
                return false;

            return m_queryAabb.overlapsUpdateSmallestNonExtraHitAabb(child.m_aabb, m_smallestNonHitAabb);
        }
    };

    template <class Query, class Tree>
    struct IfProcessChildren
    {
        template <class NodeContext>
        static IfProcessChildrenResult call(Query& q, const NodeContext* c);

        struct Default
        {
            template <class NodeContext>
            static __forceinline int call(Query& q, const NodeContext* c)
            {
                const hkBool32 first = q.overlaps(c[0]);
                const hkBool32 second = q.overlaps(c[1]);
                return (first ? PROCESS_FIRST : PROCESS_NEITHER) | (second ? PROCESS_SECOND : PROCESS_NEITHER);
            }
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<
    1, hkArray<unsigned int, hkContainerHeapAllocator> > CompoundOverlapQuery;
typedef CompoundTreeQueries::AabbOverlapsNearMissAabbWrapper<CompoundOverlapQuery> CompoundNearMissQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext CompoundNodeContext;

// src: PC_PDB_2019 0x141547780
CompoundTreeQueries::IfProcessChildrenResult hkcdTreeQueries_IfProcessChildren_call(
    CompoundNearMissQuery& q, const CompoundNodeContext* c)
{
    typedef CompoundTreeQueries::IfProcessChildren<CompoundNearMissQuery, hknpStaticCompoundShapeTree> Processor;
    return static_cast<CompoundTreeQueries::IfProcessChildrenResult>(Processor::Default::call(q, c));
}
}   // namespace f4m_141547780
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415478e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompo   hkcdtreequeriesinternals.inl:123
namespace f4m_1415478f0 {
// src: PC_PDB_2019 0x1415478f0
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<AabbOverlapsNearMissAabbWrapper<
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<hkUint32>>>,
// hknpStaticCompoundShapeTree>::call (processChildren forced inline).
// Havok 2014.1 unit (hknpStaticCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCollisionQueryCollector;

struct hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: nothing of the query is read here.
    template <int FLAGS, typename COLLECTOR>
    struct AabbOverlaps
    {
        hkUint8 m_pad0[0x10];
    };
};

// Private stand-in: AABB overlap test that also grows the near-miss AABB on the axes that miss.
__forceinline hkBool32 hkAabbOverlapsNearMissStandIn(const hkAabb& query, const hkAabb& aabb, hkAabb& nearMiss)
{
    hkVector4Comparison minOk, maxOk, both;
    hkVector4 nmMin, nmMax;
    auto kTmp5 = query.m_min.lessEqual(aabb.m_max);
        auto kTmp7 = query.m_max;
        maxOk = aabb.m_min.lessEqual(kTmp7);
        auto* pTmp2 = &aabb.m_max;
        nmMin.setMax(nearMiss.m_min, *pTmp2);
    minOk = kTmp5;
    auto& kTmp3 = aabb.m_min;
    nmMax.setMin(nearMiss.m_max, kTmp3);
        nearMiss.m_min.setSelect(minOk, nearMiss.m_min, nmMin);
        auto* pTmp3 = &nearMiss.m_max;
        nearMiss.m_max.setSelect(maxOk, *pTmp3, nmMax);
    hkBool32 result;
        both.setAnd(minOk, maxOk);
 return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    return result;
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
};


struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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

    // AABB-overlap wrapper that also shrinks a 'near miss' AABB around the nodes that do not overlap.
    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        __forceinline hkBool32 processAabb(const hkAabb& aabb) const
        {
            return hkAabbOverlapsNearMissStandIn(m_aabb, aabb, m_nearMissAabb);
        }

        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd1(const NODE_CONTEXT& n) const { return hkAabbOverlapsNearMissStandIn(m_aabb, n.m_aabb, m_nearMissAabb); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd2(const NODE_CONTEXT& n) const { return fwd1(n); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd3(const NODE_CONTEXT& n) const { return fwd2(n); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd4(const NODE_CONTEXT& n) const { return fwd3(n); }

        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            hkBool32 hits[2];
            auto& rTmp2 = hits[1];
            hits[0] = fwd1(children[0]);
            rTmp2 = fwd1(children[1]);
            auto& kTmp1 = hits[0];
            return (kTmp1 ? 1 : 0) | (hits[1] ? 2 : 0);
        }

        hkAabb m_aabb;
        mutable hkAabb m_nearMissAabb;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                auto* pTmp4 = &c;
                return q.template processChildren<TREE>(*pTmp4);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Default::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<hkUint32> > > NearMissWrapper;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<NearMissWrapper, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    NearMissWrapper& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    auto* pTmp1 = &q;
    return (IfProcessChildrenResult)Default::call(*pTmp1, c);
}
}   // namespace f4m_1415478f0

// @f4 0x1415479c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompo   hkcdtreequeriesinternals.inl:123
namespace f4m_1415479d0 {
// src: PC_PDB_2019 0x1415479d0
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<AabbOverlapsNearMissAabbWrapper<
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector>>,
// hknpStaticCompoundShapeTree>::call (processChildren forced inline).
// Havok 2014.1 unit (hknpStaticCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCollisionQueryCollector;

struct hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: nothing of the query is read here.
    template <int FLAGS, typename COLLECTOR>
    struct AabbOverlaps
    {
        hkUint8 m_pad0[0x10];
    };
};

// Private stand-in: AABB overlap test that also grows the near-miss AABB on the axes that miss.
__forceinline hkBool32 hkAabbOverlapsNearMissStandIn(const hkAabb& query, const hkAabb& aabb, hkAabb& nearMiss)
{
    hkVector4Comparison minOk, maxOk, both;
    hkVector4 nmMin, nmMax;
    auto kTmp5 = query.m_min.lessEqual(aabb.m_max);
        auto kTmp7 = query.m_max;
        maxOk = aabb.m_min.lessEqual(kTmp7);
        auto* pTmp2 = &aabb.m_max;
        nmMin.setMax(nearMiss.m_min, *pTmp2);
    minOk = kTmp5;
    auto& kTmp3 = aabb.m_min;
    nmMax.setMin(nearMiss.m_max, kTmp3);
        nearMiss.m_min.setSelect(minOk, nearMiss.m_min, nmMin);
        auto* pTmp3 = &nearMiss.m_max;
        nearMiss.m_max.setSelect(maxOk, *pTmp3, nmMax);
    hkBool32 result;
        both.setAnd(minOk, maxOk);
 return both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    return result;
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
};


struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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

    // AABB-overlap wrapper that also shrinks a 'near miss' AABB around the nodes that do not overlap.
    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        __forceinline hkBool32 processAabb(const hkAabb& aabb) const
        {
            return hkAabbOverlapsNearMissStandIn(m_aabb, aabb, m_nearMissAabb);
        }

        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd1(const NODE_CONTEXT& n) const { return hkAabbOverlapsNearMissStandIn(m_aabb, n.m_aabb, m_nearMissAabb); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd2(const NODE_CONTEXT& n) const { return fwd1(n); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd3(const NODE_CONTEXT& n) const { return fwd2(n); }
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 fwd4(const NODE_CONTEXT& n) const { return fwd3(n); }

        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            hkBool32 hits[2];
            auto& rTmp2 = hits[1];
            hits[0] = fwd1(children[0]);
            rTmp2 = fwd1(children[1]);
            auto& kTmp1 = hits[0];
            return (kTmp1 ? 1 : 0) | (hits[1] ? 2 : 0);
        }

        hkAabb m_aabb;
        mutable hkAabb m_nearMissAabb;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                auto* pTmp4 = &c;
                return q.template processChildren<TREE>(*pTmp4);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Default::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector> > NearMissWrapper;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<NearMissWrapper, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    NearMissWrapper& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    auto* pTmp1 = &q;
    return (IfProcessChildrenResult)Default::call(*pTmp1, c);
}
}   // namespace f4m_1415479d0

// @f4 0x141547aa0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompou   hkcdtreequeriesinternals.inl:123
namespace f4m_141547ab0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x141548d80

struct FilterBits {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject {
    char pad0[8];
    FilterBits* m_filter;
};

struct Aabb {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper {
    QueryObject* m_query;
    char pad0[8];
    Aabb m_aabb;
};

struct NodeContext {
    Aabb m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb& a, const Aabb& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper& q, const NodeContext& node)
{
    QueryObject* query = q.m_query;
    if (query->m_filter)
    {
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((query->m_filter->m_bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return overlaps(node.m_aabb, q.m_aabb) ? 1u : 0u;
}

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hkn in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks:)
extern "C" int hkcdTreeQueries_IfProcessChildren_call_2(Wrapper& q, const NodeContext* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace f4m_141547ab0

// @f4 0x141547ba0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompou   hkcdtreequeriesinternals.inl:123
namespace f4m_141547bb0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x141548d80

struct FilterBits_141547bb0 {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject_141547bb0 {
    char pad0[8];
    FilterBits_141547bb0* m_filter;
};

struct Aabb_141547bb0 {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper_141547bb0 {
    QueryObject_141547bb0* m_query;
    char pad0[8];
    Aabb_141547bb0 m_aabb;
};

struct NodeContext_141547bb0 {
    Aabb_141547bb0 m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb_141547bb0& a, const Aabb_141547bb0& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper_141547bb0& q, const NodeContext_141547bb0& node)
{
    QueryObject_141547bb0* query = q.m_query;
    if (query->m_filter)
    {
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((query->m_filter->m_bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return overlaps(node.m_aabb, q.m_aabb) ? 1u : 0u;
}

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hkn in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks:)
extern "C" int hkcdTreeQueries_IfProcessChildren_call_3(Wrapper_141547bb0& q, const NodeContext_141547bb0* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace f4m_141547bb0

// @f4 0x141547d60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeI   hkcdtreequeriesinternals.inl:123
namespace f4m_141547d70 {
struct hknpShapeKeyMask;
class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();

    const hknpStaticCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_childMasks;
    hkArray<hkUint32, hkContainerHeapAllocator> m_enabledNodes;

    __forceinline hkBool32 isNodeEnabled(int nodeIndex) const
    {
        return ((m_enabledNodes[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
    }

    static __forceinline hkBool32 isNodeEnabled(const hknpStaticCompoundShapeKeyMask* mask, int nodeIndex)
    {
        if (mask && !mask->isNodeEnabled(nodeIndex)) {
            return 0;
        }
        return 1;
    }
};

template <class Internals>
struct hknpCompoundShapeInternals
{
    template <bool IsStatic>
    struct ClosestPointsToConvexQuery
    {
        const hknpStaticCompoundShape* m_shape;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;

        __forceinline const hknpStaticCompoundShapeKeyMask* getShapeKeyMask() const
        {
            return m_shapeKeyMask;
        }
    };
};

namespace hkcdStaticTree
{
    class DynamicStorage6;

    template <class Storage>
    struct Tree
    {
        struct NodeContext
        {
            struct Child
            {
                hkAabb m_bounds;
                int m_nodeIndex;
                char m_nodeData[28];
            };
            Child m_children[2];
        };
    };
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { NONE, FIRST, SECOND, BOTH };

    template <class Query>
    struct ClosestFromAabbWrapper
    {
        hkPadSpu<Query*> m_query;
        char m_queryData[0x28];
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_maxDistanceSquared;
        int m_closerChild;

        __forceinline hkSimdFloat32 distanceSquared(const hkAabb& bounds) const
        {
            hkVector4f minimum, maximum, nearest, separation;
            minimum.setSub(bounds.m_min, m_halfExtents);
            maximum.setAdd(bounds.m_max, m_halfExtents);
            nearest.setMax(minimum, m_center);
            nearest.setMin(maximum, nearest);
            separation.setSub(m_center, nearest);
            return separation.lengthSquared<3>();
        }
    };

    template <class Wrapper, class Tree>
    struct IfProcessChildren
    {
        template <class NodeContext>
        static IfProcessChildrenResult call(Wrapper& wrapper, const NodeContext* node);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<true> CompoundQuery;
typedef CompoundTreeQueries::ClosestFromAabbWrapper<CompoundQuery> ClosestWrapper;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
template <class Wrapper, class Tree>
template <class NodeContext>
typename hkcdTreeQueries<Stack, StackSize, Flags>::IfProcessChildrenResult
hkcdTreeQueries<Stack, StackSize, Flags>::IfProcessChildren<Wrapper, Tree>::call(Wrapper& wrapper,
                                                                             const NodeContext* node)
{
    const hkSimdFloat32 firstDistance = wrapper.distanceSquared(node->m_children[0].m_bounds);
    const hkSimdFloat32 secondDistance = wrapper.distanceSquared(node->m_children[1].m_bounds);
    const int first = !firstDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[0].m_nodeIndex) ? FIRST : NONE)
        : NONE;
    const int second = !secondDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[1].m_nodeIndex) ? SECOND : NONE)
        : NONE;
    const int result = first | second;
    if (result == BOTH) {
        wrapper.m_closerChild = secondDistance.isLess(firstDistance) != 0;
    }
    return static_cast<IfProcessChildrenResult>(result);
}

template CompoundTreeQueries::IfProcessChildrenResult
CompoundTreeQueries::IfProcessChildren<ClosestWrapper, hknpStaticCompoundShapeTree>::call<StaticNodeContext>(
    ClosestWrapper&, const StaticNodeContext*);
}   // namespace f4m_141547d70

// @f4 0x141547f50
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeI   hkcdtreequeriesinternals.inl:123
namespace f4m_141547f60 {
// Builds on an earlier contributor 394 B plateau and the H208 hkcd recipe (one reused exit fraction, early-out read into a local); the
// instance-filter early return as a single conditional expression (found by the permuter) is what closed it.
// src: PC_PDB_2019 0x141547f60
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<RayCastWrapperExternal<hknpCompoundShapeInternals<
//   hknpStaticCompoundShapeInternals>::RayCast<1>>, hknpStaticCompoundShapeTree>::call<NodeContext>
// (processChildren and Member::call forced inline): both children skipped when the instance filter disables both,
// else the ray-vs-AABB test of the RayCast<0> port (0x14154d3b0).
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

class hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x38) are read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x28];
        hknpCollisionQueryCollector* m_collector;
    };
};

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
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exitFraction;
    exitFraction.setMin(tMax1.horizontalMin<3>(), w.m_query->m_collector->m_earlyOutHitFraction);
    const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
    int result = hit1 ? 2 : 0;
    const hkSimdReal early0 = w.m_query->m_collector->m_earlyOutHitFraction;
    exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
    const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
    result |= (int)hit0;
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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
            return !hknpIsInstanceEnabledStandIn(*this->m_query, children[0]) && !hknpIsInstanceEnabledStandIn(*this->m_query, children[1]) ? 0 : hkcdRayCastProcessChildrenStandIn(*this, children);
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1>> RayCastWrapperFiltered;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult
hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperFiltered, hknpStaticCompoundShapeTree>::call<hknpStaticCompoundShapeTree::NodeContext>(
    RayCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_141547f60

// @f4 0x1415480e0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeI   hkcdtreequeriesinternals.inl:123
namespace f4m_1415480f0 {
// src: PC_PDB_2019 0x1415480f0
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

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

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

};

class hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
hkcdDynamicQueries64::IfProcessChildrenResult hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpStaticCompoundShapeTree>::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return (IfProcessChildrenResult)Member::call(q, c);
}
}   // namespace f4m_1415480f0

// @f4 0x141549540
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShape   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141549550 {
// src: PC_PDB_2019 0x141549550
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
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

struct hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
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

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const NODE_CONTEXT& c0 = children[0];
            const NODE_CONTEXT& c1 = children[1];
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
            aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            const int hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
            const int hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
            const int result = hit0 | hit1;
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperFiltered, hknpStaticCompoundShapeTree>::Member::call<hknpStaticCompoundShapeTree::NodeContext>(
    AabbCastWrapperFiltered& q, const hknpStaticCompoundShapeTree::NodeContext* c)
{
    return q.processChildren<hknpStaticCompoundShapeTree>(c);
}
}   // namespace f4m_141549550
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141549720
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShape   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141549730 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext> (0x141549730, 328 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$call@UNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Member@?$IfProcessChildren@U?$AabbCastWrapperExternal@U?$ShapeCast@$0A@@?$hknpCompoundShapeInternals@VhknpStaticCompoundShapeInternals@@@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@UhknpStaticCompoundShapeTree@@@?$hkcdTreeQueries@UDynamic@hkcdTreeQueriesStacks@@$0EA@$0A@@@SAHAEAU?$AabbCastWrapperExternal@U?$ShapeCast@$0A@@?$hknpCompoundShapeInternals@VhknpStaticCompoundShapeInternals@@@@@2@PEBUNodeContext@?$Tree@VDynamicStorage6@hkcdStaticTree@@@hkcdStaticTree@@@Z
// signature:  public: static int __cdecl hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<struct hknpCompoundShapeInternals<class hknpStaticCompoundShapeInternals>::ShapeCast<0> >,struct hknpStaticCompoundShapeTree>::Member::call<struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext>(struct hkcdTreeQueries<struct hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<struct hknpCompoundShapeInternals<class hknpStaticCompoundShapeInternals>::ShapeCast<0> > &,struct hkcdStaticTree::Tree<class hkcdStaticTree::DynamicStorage6>::NodeContext const *)
// params:     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    processChildren
// lines:      1 statement groups from the dev PDB line table (1.10.155 rva 0x1549720, relocations only)
//   +0x00..+0x147 hkcdtreequeriesinternals.inl:133  88 ins  INLINED from hkcdtreequeriesinternals.inl
//   statement order: 133
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpStaticCompoundShape.obj  (module hknpStaticCompoundShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Physics/Collide/Shape/Composite/Compound/Static/hknpStaticCompoundShape.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133
// types:      51 defined here, 8 forward-declared, 3 enums
// enums:      hknpCollisionDispatchType::Enum, hknpShape::FlagsEnum, hknpShapeTagCodec::Type (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct hknpCompoundShapeInternals;
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
struct hkcdRay;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
struct hkcdTreeQueriesStacks;
class hknpBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompoundShape;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpCompoundShapeKeyMask;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpStaticCompoundShape;
struct hknpStaticCompoundShapeData;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpTriangleShape;
// havok/source/geometry/internal/types/hkcdray.h:26  (size 0x30)
struct hkcdRay
{
    hkVector4f m_origin;   // 0x0
    hkVector4f m_direction;   // 0x10
    hkVector4f m_invDirection;   // 0x20
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:32  (size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h:247  (size 0x6)
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:26  (size 0x10)
    template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
        hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:101  (size 0x10)
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:39  (size 0x30)
    template<> class Tree<hkcdStaticTree::DynamicStorage6> : public hkcdStaticTree::DynamicStorage6
    {
    public:
        struct NodeContext;
        struct Slot;
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:177  (size 0x30)
        struct Slot
        {
            hkAabb m_aabb;   // 0x0
            hkPadSpu<int> m_index;   // 0x20
        };
        // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:188  (size 0x40)
        struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot
        {
            const hkcdStaticTree::Codec3Axis6* m_node;   // 0x30
        };
        hkAabb m_domain;   // 0x10
    };
}
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl:14  (size 0x1)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic;   // member template (instances are only named here)
};
// havok/source/common/base/container/freelistarray/hkfreelistarray.h:63  (size 0x18)
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;   // 0x0
    int m_firstFree;   // 0x10
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
// havok/source/physics/physics/collide/shape/composite/hknpsparsecompactmap.h:32  (size 0x28)
template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
// havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h:20  (size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h:17  (size 0x80)
struct hknpShapeInstance
{
    hkTransformf m_transform;   // 0x0
    hkVector4f m_scale;   // 0x40
    hkRefPtr<hknpShape const > m_shape;   // 0x50
    unsigned short m_shapeTag;   // 0x58
    unsigned short m_destructionTag;   // 0x5a
    unsigned char m_padding[30];   // 0x5c
};
// havok/source/common/base/types/hkptrandint.h:14  (size 0x8)
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;   // 0x0
};
// havok/source/common/base/types/hksignalslots.h:37  (size 0x18)
struct hkSlot
{
    virtual ~hkSlot();   // the vptr at 0 (declared only)
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;   // 0x8
    void* m_object;   // 0x10
};
// havok/source/common/base/types/hksignalslots.h:63  (size 0x8)
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;   // 0x0
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
struct hkSignal0 : public hkSignal
{
};
// havok/source/common/base/types/hksignalslots.hxx:10  (size 0x8)
template<> struct hkSignal1<unsigned char> : public hkSignal
{
};
// havok/source/physics/physics/collide/shape/hknpshapesignals.h:17  (size 0x10)
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    // havok/source/physics/physics/collide/shape/hknpshapesignals.h:39  (size 0x8)
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    // havok/source/physics/physics/collide/shape/hknpshapesignals.h:40  (size 0x8)
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;   // 0x0
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;   // 0x8
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h:65  (size 0xc0)
class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;   // 0x60
    hkAabb m_aabb;   // 0x80
    hkBool m_isMutable;   // 0xa0
    hknpShapeSignals m_mutationSignals;   // 0xa8
};
// havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h:22  (size 0xd0)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;   // 0xc0
};
// Havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h:18  (size 0xd0)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape
{
public:
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:338  (size 0xd0)
template<> struct hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> : public hknpStaticCompoundShapeInternals
{
    // generic: one definition for 1 instance(s) here (hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>)
    // Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:488  (size 0x10)
    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;   // 0x0
        const hknpCompoundShapeInternalsKeyMask* m_mask;   // 0x8
    };
    // generic: one definition for 1 instance(s) here (hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>)
    // Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:814  (size 0x58)
    template<int V0> struct ShapeCast : public hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>
    {
        hknpCollisionQueryContext* m_queryContext;   // 0x10
        const hknpShapeCastQuery* m_query;   // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x20
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x28
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x30
        const hknpShapeTagCodec* m_targetShapeTagCodec;   // 0x38
        bool m_queryAndTargetSwapped;   // 0x40
        hknpCollisionQueryCollector* m_collector;   // 0x48
        hknpCollisionQueryCollector* m_startCollector;   // 0x50
    };
};
// Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h:68  (size 0x1)
template<> struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>
{
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:121  (size 0x1)
    template<class T0, class T1> struct IfProcessChildren
    {
        struct Member;
        // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:133  (size 0x1)
        struct Member
        {
            // the target is a member template instance: static int call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(T0 & q, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const * children)
            template<class N> static int call(T0 & q, N const * children);
        };
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:485  (size 0x8)
    template<class T0> struct BaseWrapper
    {
        T0& m_query;   // 0x0
    };
    // generic: one definition for 1 instance(s) here (hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >)
    // Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1108  (size 0x60)
    template<class T0> struct AabbCastWrapperExternal : public hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<T0 >
    {
        hkcdRay m_ray;   // 0x10
        hkVector4f m_halfExtent;   // 0x40
        int m_selectResult;   // 0x50
    };
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h:142  (size 0x1)
struct hknpShapeInstanceIdDiscriminant
{
};
namespace hkcdStaticTree {
    // Havok/geometry/internal/datastructures/statictree/hkcdstatictree.h:300  (size 0x30)
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:27  (size 0x30)
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6
{
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:53  (size 0x40)
struct hknpStaticCompoundShapeData : public hkReferencedObject
{
    hknpStaticCompoundShapeTree m_aabbTree;   // 0x10
};
// havok/source/physics/physics/collide/shape/hknpshapekeymask.h:16  (size 0x8)
struct hknpShapeKeyMask : public hkBaseObject
{
};
// havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h:203  (size 0x8)
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask
{
};
// Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:218  (size 0x30)
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;   // 0x8
    hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator> m_instanceMasks;   // 0x10
    hkArray<unsigned int,hkContainerHeapAllocator> m_filter;   // 0x20
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:65  (size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x0
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x8
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/hknptypes.h:397  (size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:160  (size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:213  (size 0x80)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;   // 0x20
    hkcdRay m_ray;   // 0x30
    hkPadSpu<float> m_accuracy;   // 0x60
    hkPadSpu<float> m_startTolerance;   // 0x64
    hkPadSpu<float> m_hitTolerance;   // 0x68
    hkPadSpu<hknpBody const *> m_body;   // 0x70
};
// havok/source/physics/physics/hknptypes.h:138  (size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;   // 0x4
};
// havok/source/physics/physics/collide/query/hknpcollisionquery.h:111  (size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;   // 0x0
    hkPadSpu<hknpShape const *> m_rootShape;   // 0x8
    hkPadSpu<hknpShape const *> m_parentShape;   // 0x10
    hknpShapeKeyPath m_shapeKeyPath;   // 0x18
    hkPadSpu<hkTransformf const *> m_shapeToWorld;   // 0x20
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;   // 0x28
    hkPadSpu<float> m_shapeConvexRadius;   // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;   // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;   // 0x38
    hkVector4f m_shapeScale;   // 0x40
    hkVector4f m_shapeScaleOffset;   // 0x50
};
// havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h:24  (size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};   // enumerators are not in the PDB facts
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
// havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h:17  (size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree>::Member hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >,hknpStaticCompoundShapeTree> hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 1 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 1 ? 1 : -1];
typedef hkcdTreeQueriesStacks hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hknpStaticCompoundShapeInternals hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 208 ? 1 : -1];
typedef hknpStaticCompoundShape hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 208 ? 1 : -1];
typedef char hkl_off5_m_boundingVolumeData[offsetof(hkl_t5, m_boundingVolumeData) == 192 ? 1 : -1];
typedef hknpCompoundShape hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 192 ? 1 : -1];
typedef char hkl_off6_m_instances[offsetof(hkl_t6, m_instances) == 96 ? 1 : -1];
typedef char hkl_off6_m_aabb[offsetof(hkl_t6, m_aabb) == 128 ? 1 : -1];
typedef char hkl_off6_m_isMutable[offsetof(hkl_t6, m_isMutable) == 160 ? 1 : -1];
typedef char hkl_off6_m_mutationSignals[offsetof(hkl_t6, m_mutationSignals) == 168 ? 1 : -1];
typedef hknpCompositeShape hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 96 ? 1 : -1];
typedef char hkl_off7_m_edgeWeldingMap[offsetof(hkl_t7, m_edgeWeldingMap) == 48 ? 1 : -1];
typedef char hkl_off7_m_shapeTagCodecInfo[offsetof(hkl_t7, m_shapeTagCodecInfo) == 88 ? 1 : -1];
typedef hknpShape hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 48 ? 1 : -1];
typedef char hkl_off8_m_flags[offsetof(hkl_t8, m_flags) == 16 ? 1 : -1];
typedef char hkl_off8_m_numShapeKeyBits[offsetof(hkl_t8, m_numShapeKeyBits) == 18 ? 1 : -1];
typedef char hkl_off8_m_dispatchType[offsetof(hkl_t8, m_dispatchType) == 19 ? 1 : -1];
typedef char hkl_off8_m_convexRadius[offsetof(hkl_t8, m_convexRadius) == 20 ? 1 : -1];
typedef char hkl_off8_m_userData[offsetof(hkl_t8, m_userData) == 24 ? 1 : -1];
typedef char hkl_off8_m_properties[offsetof(hkl_t8, m_properties) == 32 ? 1 : -1];
typedef hknpCollisionDispatchType hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 1 ? 1 : -1];
typedef hkRefCountedProperties hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 16 ? 1 : -1];
typedef char hkl_off10_m_entries[offsetof(hkl_t10, m_entries) == 0 ? 1 : -1];
typedef hknpSparseCompactMap<unsigned short> hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 40 ? 1 : -1];
typedef char hkl_off11_m_secondaryKeyMask[offsetof(hkl_t11, m_secondaryKeyMask) == 0 ? 1 : -1];
typedef char hkl_off11_m_sencondaryKeyBits[offsetof(hkl_t11, m_sencondaryKeyBits) == 4 ? 1 : -1];
typedef char hkl_off11_m_primaryKeyToIndex[offsetof(hkl_t11, m_primaryKeyToIndex) == 8 ? 1 : -1];
typedef char hkl_off11_m_valueAndSecondaryKeys[offsetof(hkl_t11, m_valueAndSecondaryKeys) == 24 ? 1 : -1];
typedef hknpShapeInstance hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 128 ? 1 : -1];
typedef char hkl_off12_m_transform[offsetof(hkl_t12, m_transform) == 0 ? 1 : -1];
typedef char hkl_off12_m_scale[offsetof(hkl_t12, m_scale) == 64 ? 1 : -1];
typedef char hkl_off12_m_shape[offsetof(hkl_t12, m_shape) == 80 ? 1 : -1];
typedef char hkl_off12_m_shapeTag[offsetof(hkl_t12, m_shapeTag) == 88 ? 1 : -1];
typedef char hkl_off12_m_destructionTag[offsetof(hkl_t12, m_destructionTag) == 90 ? 1 : -1];
typedef char hkl_off12_m_padding[offsetof(hkl_t12, m_padding) == 92 ? 1 : -1];
typedef hknpShapeInstanceIdDiscriminant hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 1 ? 1 : -1];
typedef hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 24 ? 1 : -1];
typedef char hkl_off14_m_elements[offsetof(hkl_t14, m_elements) == 0 ? 1 : -1];
typedef char hkl_off14_m_firstFree[offsetof(hkl_t14, m_firstFree) == 16 ? 1 : -1];
typedef hknpShapeSignals hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 16 ? 1 : -1];
typedef char hkl_off15_m_shapeMutated[offsetof(hkl_t15, m_shapeMutated) == 0 ? 1 : -1];
typedef char hkl_off15_m_shapeDestroyed[offsetof(hkl_t15, m_shapeDestroyed) == 8 ? 1 : -1];
typedef hknpShapeSignals::ShapeMutatedSignal hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef hkSignal1<unsigned char> hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 8 ? 1 : -1];
typedef hkSignal hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 8 ? 1 : -1];
typedef char hkl_off18_m_slots[offsetof(hkl_t18, m_slots) == 0 ? 1 : -1];
typedef hkSlot hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 24 ? 1 : -1];
typedef char hkl_off19_m_next[offsetof(hkl_t19, m_next) == 8 ? 1 : -1];
typedef char hkl_off19_m_object[offsetof(hkl_t19, m_object) == 16 ? 1 : -1];
typedef hkPtrAndInt<hkSlot,unsigned int,3> hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 8 ? 1 : -1];
typedef char hkl_off20_m_ptrAndInt[offsetof(hkl_t20, m_ptrAndInt) == 0 ? 1 : -1];
typedef hknpShapeSignals::ShapeDestroyedSignal hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 8 ? 1 : -1];
typedef hkSignal0 hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 8 ? 1 : -1];
typedef hknpStaticCompoundShapeData hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 64 ? 1 : -1];
typedef char hkl_off23_m_aabbTree[offsetof(hkl_t23, m_aabbTree) == 16 ? 1 : -1];
typedef hknpStaticCompoundShapeTree hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 48 ? 1 : -1];
typedef hkcdStaticTree::DefaultTreeStorage6 hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage6 hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 16 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis6 hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 6 ? 1 : -1];
typedef char hkl_off27_m_hiData[offsetof(hkl_t27, m_hiData) == 3 ? 1 : -1];
typedef char hkl_off27_m_loData[offsetof(hkl_t27, m_loData) == 4 ? 1 : -1];
typedef hkcdStaticTree::Codec3Axis hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 3 ? 1 : -1];
typedef char hkl_off28_m_xyz[offsetof(hkl_t28, m_xyz) == 0 ? 1 : -1];
typedef hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 16 ? 1 : -1];
typedef char hkl_off29_m_nodes[offsetof(hkl_t29, m_nodes) == 0 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 48 ? 1 : -1];
typedef char hkl_off30_m_domain[offsetof(hkl_t30, m_domain) == 16 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 88 ? 1 : -1];
typedef char hkl_off31_m_queryContext[offsetof(hkl_t31, m_queryContext) == 16 ? 1 : -1];
typedef char hkl_off31_m_query[offsetof(hkl_t31, m_query) == 24 ? 1 : -1];
typedef char hkl_off31_m_queryShapeInfo[offsetof(hkl_t31, m_queryShapeInfo) == 32 ? 1 : -1];
typedef char hkl_off31_m_targetShapeFilterData[offsetof(hkl_t31, m_targetShapeFilterData) == 40 ? 1 : -1];
typedef char hkl_off31_m_targetShapeInfo[offsetof(hkl_t31, m_targetShapeInfo) == 48 ? 1 : -1];
typedef char hkl_off31_m_targetShapeTagCodec[offsetof(hkl_t31, m_targetShapeTagCodec) == 56 ? 1 : -1];
typedef char hkl_off31_m_queryAndTargetSwapped[offsetof(hkl_t31, m_queryAndTargetSwapped) == 64 ? 1 : -1];
typedef char hkl_off31_m_collector[offsetof(hkl_t31, m_collector) == 72 ? 1 : -1];
typedef char hkl_off31_m_startCollector[offsetof(hkl_t31, m_startCollector) == 80 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 208 ? 1 : -1];
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0> hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 16 ? 1 : -1];
typedef char hkl_off33_m_targetShape[offsetof(hkl_t33, m_targetShape) == 0 ? 1 : -1];
typedef char hkl_off33_m_mask[offsetof(hkl_t33, m_mask) == 8 ? 1 : -1];
typedef hknpCompoundShapeInternalsKeyMask hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 48 ? 1 : -1];
typedef char hkl_off34_m_shape[offsetof(hkl_t34, m_shape) == 8 ? 1 : -1];
typedef char hkl_off34_m_instanceMasks[offsetof(hkl_t34, m_instanceMasks) == 16 ? 1 : -1];
typedef char hkl_off34_m_filter[offsetof(hkl_t34, m_filter) == 32 ? 1 : -1];
typedef hknpCompoundShapeKeyMask hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 8 ? 1 : -1];
typedef hknpShapeKeyMask hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 8 ? 1 : -1];
typedef hknpCollisionQueryContext hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 40 ? 1 : -1];
typedef char hkl_off37_m_dispatcher[offsetof(hkl_t37, m_dispatcher) == 0 ? 1 : -1];
typedef char hkl_off37_m_shapeTagCodec[offsetof(hkl_t37, m_shapeTagCodec) == 8 ? 1 : -1];
typedef char hkl_off37_m_queryTriangle[offsetof(hkl_t37, m_queryTriangle) == 16 ? 1 : -1];
typedef char hkl_off37_m_targetTriangle[offsetof(hkl_t37, m_targetTriangle) == 24 ? 1 : -1];
typedef char hkl_off37_m_externallyAllocatedTriangles[offsetof(hkl_t37, m_externallyAllocatedTriangles) == 32 ? 1 : -1];
typedef hknpShapeCastQuery hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 128 ? 1 : -1];
typedef char hkl_off38_m_shape[offsetof(hkl_t38, m_shape) == 32 ? 1 : -1];
typedef char hkl_off38_m_ray[offsetof(hkl_t38, m_ray) == 48 ? 1 : -1];
typedef char hkl_off38_m_accuracy[offsetof(hkl_t38, m_accuracy) == 96 ? 1 : -1];
typedef char hkl_off38_m_startTolerance[offsetof(hkl_t38, m_startTolerance) == 100 ? 1 : -1];
typedef char hkl_off38_m_hitTolerance[offsetof(hkl_t38, m_hitTolerance) == 104 ? 1 : -1];
typedef char hkl_off38_m_body[offsetof(hkl_t38, m_body) == 112 ? 1 : -1];
typedef hknpCollisionQuery hkl_t39;
typedef char hkl_size39[sizeof(hkl_t39) == 32 ? 1 : -1];
typedef char hkl_off39_m_filter[offsetof(hkl_t39, m_filter) == 0 ? 1 : -1];
typedef char hkl_off39_m_filterData[offsetof(hkl_t39, m_filterData) == 8 ? 1 : -1];
typedef char hkl_off39_m_levelOfDetail[offsetof(hkl_t39, m_levelOfDetail) == 24 ? 1 : -1];
typedef hknpQueryFilterData hkl_t40;
typedef char hkl_size40[sizeof(hkl_t40) == 16 ? 1 : -1];
typedef char hkl_off40_m_materialId[offsetof(hkl_t40, m_materialId) == 0 ? 1 : -1];
typedef char hkl_off40_m_collisionFilterInfo[offsetof(hkl_t40, m_collisionFilterInfo) == 4 ? 1 : -1];
typedef char hkl_off40_m_userData[offsetof(hkl_t40, m_userData) == 8 ? 1 : -1];
typedef hknpMaterialId hkl_t41;
typedef char hkl_size41[sizeof(hkl_t41) == 2 ? 1 : -1];
typedef hkcdRay hkl_t42;
typedef char hkl_size42[sizeof(hkl_t42) == 48 ? 1 : -1];
typedef char hkl_off42_m_origin[offsetof(hkl_t42, m_origin) == 0 ? 1 : -1];
typedef char hkl_off42_m_direction[offsetof(hkl_t42, m_direction) == 16 ? 1 : -1];
typedef char hkl_off42_m_invDirection[offsetof(hkl_t42, m_invDirection) == 32 ? 1 : -1];
typedef hknpShapeQueryInfo hkl_t43;
typedef char hkl_size43[sizeof(hkl_t43) == 96 ? 1 : -1];
typedef char hkl_off43_m_body[offsetof(hkl_t43, m_body) == 0 ? 1 : -1];
typedef char hkl_off43_m_rootShape[offsetof(hkl_t43, m_rootShape) == 8 ? 1 : -1];
typedef char hkl_off43_m_parentShape[offsetof(hkl_t43, m_parentShape) == 16 ? 1 : -1];
typedef char hkl_off43_m_shapeKeyPath[offsetof(hkl_t43, m_shapeKeyPath) == 24 ? 1 : -1];
typedef char hkl_off43_m_shapeToWorld[offsetof(hkl_t43, m_shapeToWorld) == 32 ? 1 : -1];
typedef char hkl_off43_m_shapeKeyMask[offsetof(hkl_t43, m_shapeKeyMask) == 40 ? 1 : -1];
typedef char hkl_off43_m_shapeConvexRadius[offsetof(hkl_t43, m_shapeConvexRadius) == 48 ? 1 : -1];
typedef char hkl_off43_m_shapeIsScaled[offsetof(hkl_t43, m_shapeIsScaled) == 52 ? 1 : -1];
typedef char hkl_off43_m_shapeScaleMode[offsetof(hkl_t43, m_shapeScaleMode) == 56 ? 1 : -1];
typedef char hkl_off43_m_shapeScale[offsetof(hkl_t43, m_shapeScale) == 64 ? 1 : -1];
typedef char hkl_off43_m_shapeScaleOffset[offsetof(hkl_t43, m_shapeScaleOffset) == 80 ? 1 : -1];
typedef hknpShapeKeyPath hkl_t44;
typedef char hkl_size44[sizeof(hkl_t44) == 8 ? 1 : -1];
typedef char hkl_off44_m_key[offsetof(hkl_t44, m_key) == 0 ? 1 : -1];
typedef char hkl_off44_m_size[offsetof(hkl_t44, m_size) == 4 ? 1 : -1];
typedef hknpShapeTagCodec hkl_t45;
typedef char hkl_size45[sizeof(hkl_t45) == 24 ? 1 : -1];
typedef char hkl_off45_m_type[offsetof(hkl_t45, m_type) == 16 ? 1 : -1];
typedef hknpCollisionQueryCollector hkl_t46;
typedef char hkl_size46[sizeof(hkl_t46) == 32 ? 1 : -1];
typedef char hkl_off46_m_hints[offsetof(hkl_t46, m_hints) == 8 ? 1 : -1];
typedef char hkl_off46_m_earlyOutThreshold[offsetof(hkl_t46, m_earlyOutThreshold) == 16 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > hkl_t47;
typedef char hkl_size47[sizeof(hkl_t47) == 96 ? 1 : -1];
typedef char hkl_off47_m_ray[offsetof(hkl_t47, m_ray) == 16 ? 1 : -1];
typedef char hkl_off47_m_halfExtent[offsetof(hkl_t47, m_halfExtent) == 64 ? 1 : -1];
typedef char hkl_off47_m_selectResult[offsetof(hkl_t47, m_selectResult) == 80 ? 1 : -1];
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::BaseWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > hkl_t48;
typedef char hkl_size48[sizeof(hkl_t48) == 8 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkl_t49;
typedef char hkl_size49[sizeof(hkl_t49) == 64 ? 1 : -1];
typedef char hkl_off49_m_node[offsetof(hkl_t49, m_node) == 48 ? 1 : -1];
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot hkl_t50;
typedef char hkl_size50[sizeof(hkl_t50) == 48 ? 1 : -1];
typedef char hkl_off50_m_aabb[offsetof(hkl_t50, m_aabb) == 0 ? 1 : -1];
typedef char hkl_off50_m_index[offsetof(hkl_t50, m_index) == 32 ? 1 : -1];

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > AabbCastQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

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

template<> template<>
int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<AabbCastQuery,hknpStaticCompoundShapeTree>::Member::call<StaticNodeContext>(AabbCastQuery& q, const StaticNodeContext* children)
{
    hkAabb e0, e1;
    e0.m_min.setSub(children[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(children[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(children[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(children[1].m_aabb.m_max, q.m_halfExtent);
    hkSimdFloat32 fraction0 = q.m_query.m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query.m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_141549730
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141549870
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeI   hkcdtreequeriesinternals.inl:133
namespace f4m_141549880 {
struct hknpShapeKeyMask;
class hknpStaticCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;

struct hknpStaticCompoundShapeKeyMask
{
    virtual ~hknpStaticCompoundShapeKeyMask();

    const hknpStaticCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_childMasks;
    hkArray<hkUint32, hkContainerHeapAllocator> m_enabledNodes;

    __forceinline hkBool32 isNodeEnabled(int nodeIndex) const
    {
        return ((m_enabledNodes[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
    }

    static __forceinline hkBool32 isNodeEnabled(const hknpStaticCompoundShapeKeyMask* mask, int nodeIndex)
    {
        if (mask && !mask->isNodeEnabled(nodeIndex)) {
            return 0;
        }
        return 1;
    }
};

template <class Internals>
struct hknpCompoundShapeInternals
{
    template <bool IsStatic>
    struct ClosestPointsToConvexQuery
    {
        const hknpStaticCompoundShape* m_shape;
        const hknpStaticCompoundShapeKeyMask* m_shapeKeyMask;

        __forceinline const hknpStaticCompoundShapeKeyMask* getShapeKeyMask() const
        {
            return m_shapeKeyMask;
        }
    };
};

namespace hkcdStaticTree
{
    class DynamicStorage6;

    template <class Storage>
    struct Tree
    {
        struct NodeContext
        {
            struct Child
            {
                hkAabb m_bounds;
                int m_nodeIndex;
                char m_nodeData[28];
            };
            Child m_children[2];
        };
    };
}

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int StackSize, int Flags>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { NONE, FIRST, SECOND, BOTH };

    template <class Query>
    struct ClosestFromAabbWrapper
    {
        hkPadSpu<Query*> m_query;
        char m_queryData[0x28];
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_maxDistanceSquared;
        int m_closerChild;

        __forceinline hkSimdFloat32 distanceSquared(const hkAabb& bounds) const
        {
            hkVector4f minimum, maximum, nearest, separation;
            minimum.setSub(bounds.m_min, m_halfExtents);
            maximum.setAdd(bounds.m_max, m_halfExtents);
            nearest.setMax(minimum, m_center);
            nearest.setMin(maximum, nearest);
            separation.setSub(m_center, nearest);
            return separation.lengthSquared<3>();
        }
    };

    template <class Wrapper, class Tree>
    struct IfProcessChildren
    {
        struct Member
        {
            template <class NodeContext>
            static int call(Wrapper& wrapper, const NodeContext* node);
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> CompoundTreeQueries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<true> CompoundQuery;
typedef CompoundTreeQueries::ClosestFromAabbWrapper<CompoundQuery> ClosestWrapper;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;

// src: PC_PDB_2019
template <class Stack, int StackSize, int Flags>
template <class Wrapper, class Tree>
template <class NodeContext>
int
hkcdTreeQueries<Stack, StackSize, Flags>::IfProcessChildren<Wrapper, Tree>::Member::call(Wrapper& wrapper,
                                                                             const NodeContext* node)
{
    const hkSimdFloat32 firstDistance = wrapper.distanceSquared(node->m_children[0].m_bounds);
    const hkSimdFloat32 secondDistance = wrapper.distanceSquared(node->m_children[1].m_bounds);
    const int first = !firstDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[0].m_nodeIndex) ? FIRST : NONE)
        : NONE;
    const int second = !secondDistance.isGreater(wrapper.m_maxDistanceSquared)
        ? (hknpStaticCompoundShapeKeyMask::isNodeEnabled(wrapper.m_query->getShapeKeyMask(),
                                                        node->m_children[1].m_nodeIndex) ? SECOND : NONE)
        : NONE;
    const int result = first | second;
    if (result == BOTH) {
        wrapper.m_closerChild = secondDistance.isLess(firstDistance) != 0;
    }
    return result;
}

template int
CompoundTreeQueries::IfProcessChildren<ClosestWrapper, hknpStaticCompoundShapeTree>::Member::call<StaticNodeContext>(
    ClosestWrapper&, const StaticNodeContext*);
}   // namespace f4m_141549880

// @f4 0x141549bf0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeI   hkcdtreequeriesinternals.inl:133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141549c00 {
// src: PC_PDB_2019 0x141549c00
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

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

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

};

class hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hknpStaticCompoundShapeTree>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* children)
{
    return q.processChildren<hknpStaticCompoundShapeTree>(children);
}
}   // namespace f4m_141549c00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154c380
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_14154c390 {
struct hkVector4_14154c390
{
    __m128 m_quad;
};

struct hkTransform_14154c390
{
    hkVector4_14154c390 m_col0;
    hkVector4_14154c390 m_col1;
    hkVector4_14154c390 m_col2;
    hkVector4_14154c390 m_translation;
};

struct QueryFilterData_14154c390
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_14154c390 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_14154c390 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_14154c390 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_14154c390* queryFilterData, void* targetShape, hkTransform_14154c390* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_14154c390* targetFilterData, void* queryInfo, const hkTransform_14154c390* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_14154c390 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_14154c390

// @f4 0x14154c960
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::insert<unsigned __int64>   hkcddynamictree.inl:19
namespace f4m_14154c970 {
struct hkgpMeshBase {
    struct Triangle;
};
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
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
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> hkUlong insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14154c970
hkUlong Tree<DynamicStoragePtr>::insert<hkUlong>(const hkAabb &aabb, hkUlong data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, data);
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14154c970

// @f4 0x14154cc30
// hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUlong>   hkcddynamictreemetrics.h:107
namespace f4m_14154cc40 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdRealf, SSE)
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
struct hkAabb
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
        __forceinline void getAabb(hkAabb& aabb) const { aabb = m_aabb; }

        hkAabb m_aabb;       // 00
        T m_parent;          // 20
        T m_children[2];     // 28
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUlong)
    struct CodecRawUlong : CodecRaw<unsigned __int64>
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

// src: PC_PDB_2019 0x14154cc40
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    hkAabb xAabb; x->getAabb(xAabb);
    hkAabb yAabb; y->getAabb(yAabb);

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

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUlong>(const MetricData& metricData, const hkcdDynamicTree::CodecRawUlong* __restrict x, const hkcdDynamicTree::CodecRawUlong* __restrict y) const;
}   // namespace f4m_14154cc40

// @f4 0x14154ccf0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1> >::processChildren<hknpStaticCompoundShapeTree,   hkcdtreequeriesinternals.inl:1133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154cd00 {
// src: PC_PDB_2019 0x14154cd00
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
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

struct hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
            int m_instanceId;
            hkUint8 m_pad24[0xc];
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

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
int AabbCastWrapperFiltered::processChildren<hknpStaticCompoundShapeTree, hknpStaticCompoundShapeTree::NodeContext>(const hknpStaticCompoundShapeTree::NodeContext* children) const
{
    const hknpStaticCompoundShapeTree::NodeContext& c0 = children[0];
    const hknpStaticCompoundShapeTree::NodeContext& c1 = children[1];
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const int hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
    const int hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
    const int result = hit0 | hit1;
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace f4m_14154cd00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154ced0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >::processChildren<hknpStaticCompoundShapeTree,   hkcdtreequeriesinternals.inl:1133
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154cee0 {
// src: PC_PDB_2019 0x14154cee0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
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

struct hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x48];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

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
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int AabbCastWrapperUnscaled::processChildren<hknpStaticCompoundShapeTree, hknpStaticCompoundShapeTree::NodeContext>(const hknpStaticCompoundShapeTree::NodeContext* children) const
{
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
    const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
    const int result = hit0 | (hit1 ? 2 : 0);
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace f4m_14154cee0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154d020
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> >::processChildren<hknpStaticCo   hkcdtreequeriesinternals.inl:1218
namespace f4m_14154d030 {
struct hknpStaticCompoundShapeTree;
class hknpStaticCompoundShapeInternals;
class hknpCompoundShape;

// src: RTTI
struct hknpShapeKeyMask
{
    virtual ~hknpShapeKeyMask();
};

// src: RTTI; member names describe the compound instance mask.
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_childMasks;
    hkArray<unsigned int> m_instanceBits;
};

// src: PC_PDB_2019 0x14154d030
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int FilterShapeKeys>
    struct ClosestPointsToConvexQuery
    {
        const hknpCompoundShape* m_shape;
        const hknpCompoundShapeKeyMask* m_shapeKeyMask;

        template <class Tree, class Node>
        hkBool32 filterNode(const Node& node) const
        {
            return !m_shapeKeyMask ||
                   ((m_shapeKeyMask->m_instanceBits[node.m_index / 32] >> (node.m_index % 32)) & 1);
        }
    };
};

// src: PC_PDB_2019 0x14154d030
namespace hkcdStaticTree
{
class DynamicStorage6;
struct Codec3Axis6;

template <class Storage>
class Tree
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

// src: PC_PDB_2019 0x14154d030
namespace hkcdTreeQueriesStacks
{
struct Dynamic;
}

// src: PC_PDB_2019 0x14154d030
template <class Stack, int StackCapacity, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct BaseWrapper
    {
        Query& m_query;
    };

    template <class Query>
    struct ClosestFromAabbWrapper : BaseWrapper<Query>
    {
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_extents;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        template <class Tree, class Node>
        int processChildren(const Node* nodes);
    };
};

// src: PC_PDB_2019 0x14154d030
inline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb, const hkVector4f& center,
                                            const hkVector4f& extents)
{
    hkVector4f min, max, closest, delta;
    min.setSub(aabb.m_min, extents);
    max.setAdd(aabb.m_max, extents);
    closest.setMax(min, center);
    closest.setMin(max, closest);
    delta.setSub(center, closest);
    return delta.lengthSquared<3>();
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext CompoundNodeContext;

// src: PC_PDB_2019 0x14154d030
template <>
template <>
template <>
int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> >::
    processChildren<hknpStaticCompoundShapeTree, CompoundNodeContext>(const CompoundNodeContext* nodes)
{
    const hkSimdFloat32 d0 = AabbAabbDistanceSquared(nodes[0].m_aabb, m_center, m_extents);
    const hkSimdFloat32 d1 = AabbAabbDistanceSquared(nodes[1].m_aabb, m_center, m_extents);

    const int rt =
        (d0.isLessEqual(m_distanceSquared) ? (m_query.filterNode<hknpStaticCompoundShapeTree>(nodes[0]) != 0) : 0) |
        (d1.isLessEqual(m_distanceSquared) ? (m_query.filterNode<hknpStaticCompoundShapeTree>(nodes[1]) ? 2 : 0) : 0);
    if (rt == 3)
        m_selectResult = static_cast<bool>(d1 < d0);
    return rt;
}
}   // namespace f4m_14154d030

// @f4 0x14154d3a0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> >::processChildren<hknpStaticCompoundShapeTree,hkc   hkcdtreequeriesinternals.inl:854
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154d3b0 {
// src: PC_PDB_2019 0x14154d3b0
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>>
// ::processChildren<hknpStaticCompoundShapeTree> (out of line).
// Havok 2014.1 unit (hknpStaticCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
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

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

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
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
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

};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hknpStaticCompoundShapeTree, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_14154d3b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154db70
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInter   hkcdstatictree.inl:300
namespace f4m_14154db80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals {};
class hknpBody;
class hkcdVertex;

struct hknpShapeType {
    enum Enum {
        CONVEX_POLYTOPE = 0
    };
};

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        GET_CLOSEST_POINTS = 3
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;       // 0x00
    hkUint32 m_collisionFilterInfo;    // 0x04
    hkUint64 m_userData;               // 0x08

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void append(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const int newSize = numBits + oldSize;
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

struct hknpShapeKeyMask {
    void* m_vtable;                            // 0x00
    hkUint64 m_pad08;                          // 0x08
    hknpShapeKeyMask** m_childMasks;           // 0x10
    hkUint64 m_pad18;                          // 0x18
    const hkUint32* m_enabledBits;             // 0x20
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const hknpShape* m_rootShape;             // 0x08
    const hknpShape* m_parentShape;           // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_shapeKeyMask;   // 0x28
    hkReal m_convexRadius;                    // 0x30
    hkUint32 m_isScaled;                      // 0x34
    hkUint32 m_scaleMode;                     // 0x38
    hkUint32 m_pad3c;                         // 0x3c
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_isScaled = o.m_isScaled;
        m_scaleMode = o.m_scaleMode;
        m_scale = o.m_scale;
        m_offset = o.m_offset;
        *reinterpret_cast<hkUint32*>(&m_convexRadius) = *reinterpret_cast<const hkUint32*>(&o.m_convexRadius);
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hkcdRay {
    hkVector4f m_origin;                       // 0x00
    hkVector4f m_direction;                    // 0x10 (w = fraction)
    hkVector4f m_invDirection;                 // 0x20 (w = int24 sign mask)

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f zero; zero.setZero();
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equal(zero));
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;                  // 0x20
    hkUint8 m_pad28[0x08];                     // 0x28
    hkcdRay m_ray;                             // 0x30
    hkUint8 m_pad60[0x20];                     // 0x60
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;      // 0x00
        const hknpBody* m_body;                // 0x10
        const hknpShape* m_rootShape;          // 0x18
        const hknpShape* m_parentShape;        // 0x20
        hkUint32 m_shapeKey;                   // 0x28
        hkUint32 m_pad2c;                      // 0x2c
        const hknpShape* m_shape;              // 0x30
    };

    virtual void vslot4() = 0;                 // 0x20
    virtual bool isCollisionEnabled(           // 0x28
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(    // 0x20
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(                       // 0x28
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector;

struct hknpCollisionQueryDispatcherBase {
    void castShape(
        struct hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& bToA,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;  // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;        // 0x08
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    virtual int getType() const = 0;                                         // 0x20
    virtual int calcSize() const = 0;                                        // 0x28
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;           // 0x30
    virtual void* getMutationSignals() = 0;                                  // 0x38
    virtual int getNumberOfSupportVertices() const = 0;                      // 0x40
    virtual const void* getSupportVertices(void*, int) const = 0;            // 0x48
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;    // 0x50
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0; // 0x58
    virtual int getNumberOfFaces() const = 0;                                // 0x60
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;              // 0x68
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;          // 0x70
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0; // 0x78
    virtual float calcMinAngleBetweenFaces() const = 0;                      // 0x80
    virtual void getSignedDistances(const void*, void*) const = 0;           // 0x88
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0; // 0x90
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;                // 0x98
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0; // 0xa0
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;        // 0xa8

    hkUint8 m_flags;             // 0x10
    hkUint8 m_type;              // 0x11
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
    hkUint8 m_pad18[0x18];       // 0x18
    union {
        struct {
            hkUint16 m_numVertices;      // 0x30
            hkUint16 m_verticesOffset;   // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeUtil {
    static void __cdecl calcScalingParameters(
        hknpShapeType::Enum type,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode scaleMode,
        hkVector4f* __restrict scaleInOut,
        hkReal* __restrict radiusInOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpShapeInstance {
    hkTransformf m_transform;    // 0x00
    hkVector4f m_scale;          // 0x40
    const hknpShape* m_shape;    // 0x50
    hkUint16 m_shapeTag;         // 0x58
    hkUint16 m_destructionTag;   // 0x5a
    hkUint8 m_pad5c[0x24];       // 0x5c

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad38[0x28];                     // 0x38
    hknpShapeInstance* m_instances;            // 0x60
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;
    };
};

template <typename STORAGE>
struct Tree {
    struct Slot {};

    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        hkInt32 m_index;                       // 0x20
        hkUint32 m_pad24[3];                   // 0x24
        const typename STORAGE::Node* m_node;  // 0x30

        __forceinline hkInt32 getInstanceId() const {
            return (m_node->m_dataHi << 16) | m_node->m_dataLo;
        }
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad00[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        const typename STORAGE::Node* m_node;  // 0x20
        hkInt32 m_index;                       // 0x28

        __forceinline hkInt32 getInstanceId() const {
            return m_node->m_data;
        }
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int STACK_SIZE, typename STACK_ITEM>
struct Dynamic {
    hkUint8 m_pad[0x20];
};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct AabbCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename OUTER, int MODE>
    struct UnaryTrampoline {
        template <typename TREE, typename STACKT, typename WRAPPER>
        static void processLeaf(
            const TREE& tree,
            STACKT& stack,
            WRAPPER& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct ShapeCast {
        const hknpCompoundShape* m_shape;                      // 0x00
        const hknpShapeKeyMask* m_shapeKeyMask;                // 0x08
        hknpCollisionQueryContext* m_queryContext;             // 0x10
        const hknpShapeCastQuery* m_query;                     // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;            // 0x20
        const hknpQueryFilterData* m_targetShapeFilterData;    // 0x28
        const hknpShapeQueryInfo* m_targetShapeInfo;           // 0x30
        const hknpShapeTagCodec* m_targetShapeTagCodec;        // 0x38
        bool m_queryAndTargetSwapped;                          // 0x40
        hknpCollisionQueryCollector* m_collector;              // 0x48
        hknpCollisionQueryCollector* m_startCollector;         // 0x50

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

__forceinline void setMulTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

__forceinline void setMulInverseMulBtoA(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&bTc);
    hkVector4f c0 = bTa.getRotation().getColumn<0>();
    hkVector4f c1 = bTa.getRotation().getColumn<1>();
    hkVector4f c2 = bTa.getRotation().getColumn<2>();
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
    c2.m_quad = _ctmp;
    int i = 3;
    do {
        const hkVector4f& b = src[i];
        const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55);
        const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x00);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa);
        const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
        const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
        const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
        dst[i].m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(bTc.getTranslation(), bTa.getTranslation());
    {
        const hkRotationf& br = bTa.getRotation();
        hkVector4f bc0 = br.getColumn<0>();
        hkVector4f bc1 = br.getColumn<1>();
        hkVector4f bc2 = br.getColumn<2>();
        const hkQuadFloat32 _t = _mm_unpacklo_ps(bc0.m_quad, bc1.m_quad);
        const hkQuadFloat32 _ct = _mm_shuffle_ps(_mm_unpackhi_ps(bc0.m_quad, bc1.m_quad), bc2.m_quad, 0xe4);
        bc0.m_quad = _mm_movelh_ps(_t, bc2.m_quad);
        bc1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(bc0.m_quad, _t), bc2.m_quad, 0xd4);
        bc2.m_quad = _ct;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0xaa);
        out.getTranslation().m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(bc1.m_quad, b1), _mm_mul_ps(bc0.m_quad, b0)), _mm_mul_ps(bc2.m_quad, b2));
    }
}

template <typename ShapeCastT>
__forceinline bool shapeCastFilterAllows(
    ShapeCastT* sc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = sc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = sc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = sc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = sc->m_query->m_filterData.m_userData;
    inputA.m_body = sc->m_queryShapeInfo->m_body;
    inputA.m_rootShape = sc->m_queryShapeInfo->m_rootShape;
    inputA.m_parentShape = sc->m_queryShapeInfo->m_parentShape;
    inputA.m_shapeKey = sc->m_queryShapeInfo->m_shapeKeyPath.m_key;
    inputA.m_shape = sc->m_query->m_shape;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = sc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = sc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = sc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !sc->m_queryAndTargetSwapped, inputA, inputB);
}

template <int USE_MASK, typename ShapeCastT>
__forceinline void castShapeBody(ShapeCastT* sc, const hknpShapeInstance& instance, hkInt32 instanceId)
{
    const hknpCompoundShape* compound = sc->m_shape;
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *sc->m_targetShapeFilterData;
    hknpShapeKeyPath path = sc->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), compound->m_numShapeKeyBits);

    if (sc->m_queryContext->m_shapeTagCodec != nullptr) {
        sc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::SHAPE_CAST,
            sc->m_targetShapeInfo->m_body,
            sc->m_targetShapeInfo->m_rootShape,
            compound,
            path.m_key,
            childShape,
            &filterData);

        if (!shapeCastFilterAllows(sc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    hkTransformf childToWorld;
    setMulTransform(childToWorld, *sc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

    const hkVector4f zeroVec = hkVector4f::getConstant<HK_QUADREAL_0>();
    const hkSimdFloat32 zeroFrac = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hknpShapeCastQuery localQuery = *sc->m_query;
    hkVector4f localDir;
    const hkRotationf& r = instance.m_transform.getRotation();
    hkVector4f c0 = r.getColumn<0>();
    hkVector4f c1 = r.getColumn<1>();
    hkVector4f c2 = r.getColumn<2>();
    {
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, (((3) << 6) | ((2) << 4) | ((1) << 2) | ((0))));
        c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, (((3) << 6) | ((1) << 4) | ((1) << 2) | ((0))));
        c2.m_quad = _ctmp;
    }
    const hkQuadFloat32 bq = sc->m_query->m_ray.m_direction.m_quad;
    const hkQuadFloat32 b0 = _mm_shuffle_ps(bq, bq, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(bq, bq, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(bq, bq, 0xaa);
    localQuery.m_ray.m_origin = zeroVec;
    localDir.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(c2.m_quad, b2));
    localQuery.m_ray.setDirection(localDir, zeroFrac);
    hknpShapeQueryInfo childInfo;

    childInfo = *sc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &childToWorld;
    childInfo.m_parentShape = sc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = nullptr;
    if (USE_MASK && sc->m_shapeKeyMask != nullptr) {
        childMask = sc->m_shapeKeyMask->m_childMasks[instanceId];
    }
    childInfo.m_shapeKeyMask = childMask;
    childInfo.m_convexRadius = childShape->m_convexRadius;

    const hkVector4f scale = instance.m_scale;
    if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        int scaleMode = ~(instance.getFlags() >> 5) & 1;
        childInfo.m_isScaled = 1;
        childInfo.m_scale = scale;
        childInfo.m_offset.setZero();
        childInfo.m_scaleMode = scaleMode;
        if (childShape->m_flags & 1) {
            const hkcdVertex* verts = childShape->getVertices();
            int numVerts = childShape->m_numVertices;
            hknpShapeUtil::calcScalingParameters(
                static_cast<hknpShapeType::Enum>(childShape->getType()),
                verts,
                numVerts,
                static_cast<hknpShape::ScaleMode>(scaleMode),
                &childInfo.m_scale,
                &childInfo.m_convexRadius,
                &childInfo.m_offset);
        }
    }

    hkTransformf bToA;
    setMulInverseMulBtoA(bToA, childToWorld, *sc->m_queryShapeInfo->m_shapeToWorld);

    sc->m_queryContext->m_dispatcher->castShape(
        sc->m_queryContext,
        localQuery,
        *sc->m_queryShapeInfo,
        childShape,
        filterData,
        childInfo,
        bToA,
        sc->m_queryAndTargetSwapped,
        sc->m_collector,
        sc->m_startCollector);
}

template <typename ShapeCastT, typename NodeContextT, int USE_MASK>
__forceinline void processShapeCastLeaf(ShapeCastT* sc, const NodeContextT& leaf)
{
    if (USE_MASK) {
        const hknpShapeKeyMask* leafMask = sc->m_shapeKeyMask;
        if (leafMask != nullptr) {
            const hkInt32 index = leaf.m_index;
            if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
                return;
            }
        }
    }

    const hknpCompoundShape* compound = sc->m_shape;
    const hkInt32 instanceId = leaf.getInstanceId();
    const hknpShapeInstance& instance = compound->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    castShapeBody<USE_MASK>(sc, instance, instanceId);
}


// src: PC_PDB_2019 0x14154db80
template <>
template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> >& visitor,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf) const
{
    processShapeCastLeaf<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext, 0>(visitor.m_query, leaf);
}
}   // namespace f4m_14154db80

// @f4 0x14154e1b0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundSh   hkcdstatictree.inl:300
namespace f4m_14154e1c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;

        hkAabb m_domain;
    };
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (hknpCollisionDispatchType::COMPOSITE != model->m_dispatchType)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeafNmp(const NODE_CONTEXT& leaf, hkAabb* nmp)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, nmp,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
        }

        hkAabb m_aabb;
        hkAabb m_nearMissAabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<QueryT> WrapperT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> TreeT;

// NearMissAabb wrapper version of 0x14154f870 (AabbOverlaps<1>: per-instance child key mask, shape read before the
// mask); the leaf passes &m_nearMissAabb as the nmp. Built on the matched out-of-line instance 0x141529770 (earlier
// contributors' H039/H050/H055/H187 work). The prelude's transpose is a private copy that reads column 2 through a
// local reference for the unpackhi shuffle (found by the source permuter on 0x14152f200); with the nmp live the
// prelude's own _setTransformedInversePos gives the game's order. The dispatch test is written constant-first here
// (Q14: statement form, found by the permuter; it moves the nmp d0/d1 loads). getNumShapeKeyBits() returns int.
// src: PC_PDB_2019 0x14154e1c0
template <>
template <>
void TreeT::processLeaf<WrapperT>(WrapperT& q, const TreeT::NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14154e1c0

// @f4 0x14154ed30
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundSh   hkcdstatictree.inl:300
namespace f4m_14154ed40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;

        hkAabb m_domain;
    };
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeafNmp(const NODE_CONTEXT& leaf, hkAabb* nmp)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, nmp,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
        }

        hkAabb m_aabb;
        hkAabb m_nearMissAabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<QueryT> WrapperT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> TreeT;

// NearMissAabb wrapper version of 0x1415502b0 (static twin of 0x14152b0b0): the leaf passes &m_nearMissAabb as the
// nmp. Built on the matched out-of-line instance 0x141529770 (earlier contributors' H039/H050/H055/H187 work). The
// prelude's transpose is a private copy that reads column 2 through a local reference for the unpackhi shuffle (found
// by the source permuter on 0x14152f200); with the nmp live the prelude's own _setTransformedInversePos gives the
// game's order. getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x14154ed40
template <>
template <>
void TreeT::processLeaf<WrapperT>(WrapperT& q, const TreeT::NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14154ed40

// @f4 0x14154f860
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompoundSha   hkcdstatictree.inl:300
namespace f4m_14154f870 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    hkTransformedInversePosStandIn(localCenter, localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;

        hkAabb m_domain;
    };
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT> WrapperT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> TreeT;

// Tree-level leaf entry of 0x141556810 (AabbOverlaps<1>: per-instance child key mask, shape read before the mask).
// Built on the matched out-of-line instance 0x141529770 (earlier contributors' H039/H050/H055/H187 work); the
// prelude's transpose and _setTransformedInversePos are private copies: inverse-pos transposes first and subtracts the
// translation after it, the first transpose reads column 2 through a local reference for the unpackhi shuffle (found
// by the source permuter), and getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x14154f870
template <>
template <>
void TreeT::processLeaf<WrapperT>(WrapperT& q, const TreeT::NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_14154f870

// @f4 0x1415502a0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompoundSha   hkcdstatictree.inl:300
namespace f4m_1415502b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    hkTransformedInversePosStandIn(localCenter, localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;

        hkAabb m_domain;
    };
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT> WrapperT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> TreeT;

// Tree-level leaf entry of 0x141557250 (static-compound twin of 0x14152bbd0). Built on the matched out-of-line
// instance 0x141529770 (earlier contributors' H039/H050/H055/H187 work); the prelude's transpose and
// _setTransformedInversePos are private copies: inverse-pos transposes first and subtracts the translation after it,
// the first transpose reads column 2 through a local reference for the unpackhi shuffle (found by the source
// permuter), and getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x1415502b0
template <>
template <>
void TreeT::processLeaf<WrapperT>(WrapperT& q, const TreeT::NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace f4m_1415502b0

// @f4 0x141551200
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeIntern   hkcdstatictree.inl:300
namespace f4m_141551210 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpBody;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;
struct hknpClosestPointsQuery;

struct hknpShapeType {
    enum Enum {
        CONVEX = 0
    };
};

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;       // 0x00
    hkUint32 m_collisionFilterInfo;    // 0x04
    hkUint64 m_userData;               // 0x08

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04

    __forceinline hknpShapeKeyPath()
    {
        m_size = 0;
        m_key = 0xffffffffu;
    }

    __forceinline void append(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const int newSize = oldSize + numBits;
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

struct hknpShapeKeyMask {
    void* m_vtable;                            // 0x00
    hkUint64 m_pad08;                          // 0x08
    hknpShapeKeyMask** m_childMasks;           // 0x10
    hkUint64 m_pad18;                          // 0x18
    const hkUint32* m_enabledBits;             // 0x20
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_MODE_0 = 0,
        SCALE_MODE_1 = 1
    };

    virtual hknpShapeType::Enum getType() const = 0;                         // 0x20
    virtual int calcSize() const = 0;                                        // 0x28

    hkUint8 m_flags;             // 0x10
    hkUint8 m_type;              // 0x11
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
};

class hkcdVertex;

struct hkRelArrayHdr {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape : public hknpShape {
public:
    hkUint8 m_pad18[0x18];       // 0x18
    union {
        struct {
            hkUint16 m_numVertices;      // 0x30
            hkUint16 m_verticesOffset;   // 0x32
        };
        hkRelArrayHdr m_vertices;
    };
};

struct hknpShapeUtil {
    static void calcScalingParameters(
        hknpShapeType::Enum shapeType,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode scaleMode,
        hkVector4f* __restrict scaleOut,
        hkReal* __restrict convexRadiusOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const hknpShape* m_rootShape;             // 0x08
    const hknpShape* m_parentShape;           // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_shapeKeyMask;   // 0x28
    union {
        hkReal m_convexRadius;
        hkUint32 m_convexRadiusRaw;
    };                                        // 0x30
    hkUint32 m_isScaled;                      // 0x34
    hknpShape::ScaleMode m_scaleMode;         // 0x38
    hkUint32 m_pad3c;                         // 0x3c
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_isScaled = o.m_isScaled;
        m_scaleMode = o.m_scaleMode;
        m_scale = o.m_scale;
        m_offset = o.m_offset;
        m_convexRadiusRaw = o.m_convexRadiusRaw;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;                  // 0x20
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;      // 0x00
        const hknpBody* m_body;                // 0x10
        const hknpShape* m_rootShape;          // 0x18
        const hknpShape* m_parentShape;        // 0x20
        hkUint32 m_shapeKey;                   // 0x28
        hkUint32 m_pad2c;                      // 0x2c
        const hknpShape* m_shape;              // 0x30
    };

    virtual void vslot4() = 0;                 // 0x20
    virtual bool isCollisionEnabled(           // 0x28
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(    // 0x20
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(                       // 0x28
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                  // 0x10
    virtual void addHit(const void* hit) = 0;  // 0x18
    virtual void vslot4() = 0;                 // 0x20

    hkInt32 m_hints;                           // 0x08
    hkSimdFloat32 m_earlyOutThreshold;         // 0x10
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;  // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;        // 0x08
};

struct hknpCollisionQueryDispatcherBase {
    void getClosestPoints(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& targetToQuery,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector) const;
};

struct hknpShapeInstance {
    hkTransformf m_transform;    // 0x00
    hkVector4f m_scale;          // 0x40
    const hknpShape* m_shape;    // 0x50
    hkUint16 m_shapeTag;         // 0x58
    hkUint16 m_destructionTag;   // 0x5a
    hkUint8 m_pad5c[0x24];       // 0x5c

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];                     // 0x18
    hknpShapeInstance* m_instances;            // 0x60
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;

        __forceinline hkInt32 getData() const {
            return (m_dataHi << 16) | m_dataLo;
        }
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        hkInt32 m_index;                       // 0x20
        hkUint32 m_pad24[3];                   // 0x24
        const typename STORAGE::Node* m_node;  // 0x30
    };

    struct Slot {
        hkUint32 m_index;
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad00[0x1e];                 // 0x00
        hkUint16 m_data;                       // 0x1e

        __forceinline hkInt32 getData() const {
            return m_data;
        }
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        const typename STORAGE::Node* m_node;  // 0x20
        hkUint64 m_pad28;                      // 0x28
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int STACK_SIZE, typename SLOT>
struct Dynamic {
    hkUint8 m_pad;
};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;                        // 0x00
        hkUint64 m_pad08;                      // 0x08
        hkAabb m_aabb0;                        // 0x10
        hkAabb m_aabb1;                        // 0x30
        hkSimdFloat32 m_maxDistSq;             // 0x50

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename OUTER, int DUMMY>
    struct UnaryTrampoline {
        template <typename TREE, typename STACK2, typename VISITOR>
        static void processLeaf(
            const TREE& tree,
            STACK2& stack,
            VISITOR& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct ClosestPointsToConvexQuery {
        const hknpCompoundShape* m_shape;                      // 0x00
        const hknpShapeKeyMask* m_shapeKeyMask;                // 0x08
        hknpCollisionQueryContext* m_queryContext;             // 0x10
        const hknpClosestPointsQuery* m_query;                 // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;            // 0x20
        const hknpShapeQueryInfo* m_targetShapeInfo;           // 0x28
        const hknpShapeTagCodec* m_targetShapeTagCodec;        // 0x30
        const hknpQueryFilterData* m_targetShapeFilterData;    // 0x38
        hkTransformf m_queryToTarget;                          // 0x40
        bool m_queryAndTargetSwapped;                          // 0x80
        hkUint8 m_pad81[7];                                    // 0x81
        hknpCollisionQueryCollector* m_collector;              // 0x88

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf, const hkAabb& aabb, hkSimdFloat32& maxDistanceSquaredOut);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> StaticClosest0;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> StaticClosest1;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> DynamicClosest0;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext DynamicNodeContext;

__forceinline void setMulTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

__forceinline void setMulInverseMulTransform(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&bTc);
    const hkVector4f c1Init = bTa.getRotation().getColumn<1>();
    const hkVector4f c2Init = bTa.getRotation().getColumn<2>();
    int i = 3;
    do {
        const hkVector4f& b = src[i];
        hkVector4f c0 = bTa.getRotation().getColumn<0>();
        hkVector4f c1 = c1Init;
        hkVector4f c2 = c2Init;
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
        c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
        c2.m_quad = _ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa);
        const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
        const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
        const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
        dst[i].m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(src[3], bTa.getTranslation());
    hkVector4f c0 = (&bTa.getRotation())[0].getColumn<0>();
    hkVector4f c1 = bTa.getRotation().getColumn<1>();
    hkVector4f c2 = bTa.getRotation().getColumn<2>();
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
    c2.m_quad = _ctmp;
    const hkQuadFloat32 b0 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0xaa);
    out.getTranslation().m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(c2.m_quad, b2));
}

template <bool USE_MASK>
struct ClosestMaskHelper {
    template <typename QUERY, typename NODE_CONTEXT>
    static __forceinline bool allowLeaf(QUERY*, const NODE_CONTEXT&) { return true; }
    template <typename QUERY>
    static __forceinline const hknpShapeKeyMask* getChildMask(QUERY*, hkInt32) { return nullptr; }
};

template <>
struct ClosestMaskHelper<true> {
    template <typename QUERY, typename NODE_CONTEXT>
    static __forceinline bool allowLeaf(QUERY* q, const NODE_CONTEXT& leaf) {
        if (q->m_shapeKeyMask != nullptr) {
            const hkInt32 index = leaf.m_index;
            if (((q->m_shapeKeyMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
                return false;
            }
        }
        return true;
    }
    template <typename QUERY>
    static __forceinline const hknpShapeKeyMask* getChildMask(QUERY* q, hkInt32 instanceId) {
        if (q->m_shapeKeyMask != nullptr) {
            return q->m_shapeKeyMask->m_childMasks[instanceId];
        }
        return nullptr;
    }
};

template <typename QUERY>
__forceinline bool closestFilterAllows(
    QUERY* q,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = q->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = q->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = q->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = q->m_query->m_filterData.m_userData;
    const hknpShapeQueryInfo* qInfo = q->m_queryShapeInfo;
    inputA.m_body = qInfo->m_body;
    inputA.m_rootShape = qInfo->m_rootShape;
    inputA.m_parentShape = qInfo->m_parentShape;
    inputA.m_shapeKey = qInfo->m_shapeKeyPath.m_key;
    inputA.m_shape = q->m_query->m_shape;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    const hknpShapeQueryInfo* tInfo = q->m_targetShapeInfo;
    inputB.m_body = tInfo->m_body;
    inputB.m_rootShape = tInfo->m_rootShape;
    inputB.m_parentShape = q->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS, !q->m_queryAndTargetSwapped, inputA, inputB);
}

template <bool USE_MASK, typename QUERY, typename NODE_CONTEXT>
__forceinline void processClosestLeaf(
    QUERY* q,
    const NODE_CONTEXT& leaf,
    hkSimdFloat32& maxDistanceSquaredOut)
{
    if (!ClosestMaskHelper<USE_MASK>::allowLeaf(q, leaf)) {
        return;
    }

    const hkInt32 instanceId = leaf.m_node->getData();
    const hknpShapeInstance& instance = q->m_shape->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    {
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *q->m_targetShapeFilterData;
    hknpShapeKeyPath path = q->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), q->m_shape->m_numShapeKeyBits);

    if (q->m_queryContext->m_shapeTagCodec != nullptr) {
        q->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::CLOSEST_POINTS,
            q->m_targetShapeInfo->m_body,
            q->m_targetShapeInfo->m_rootShape,
            q->m_shape,
            path.m_key,
            childShape,
            &filterData);

        if (!closestFilterAllows(q, filterData, path.m_key, childShape)) {
            return;
        }
    }

    hkTransformf childToWorld;
    setMulTransform(childToWorld, *q->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

    hknpShapeQueryInfo childInfo;
    childInfo = *q->m_targetShapeInfo;
    childInfo.m_parentShape = q->m_shape;
    childInfo.m_shapeKeyPath = path;
    childInfo.m_shapeToWorld = &childToWorld;
    childInfo.m_shapeKeyMask = ClosestMaskHelper<USE_MASK>::getChildMask(q, instanceId);

    const hkUint32 flags = instance.getFlags();
    childInfo.m_convexRadius = childShape->m_convexRadius;
    if ((flags & 8) != 0) {
        childInfo.m_scale = instance.m_scale;
        childInfo.m_isScaled = 1;
        const hknpShape::ScaleMode mode = static_cast<hknpShape::ScaleMode>((~(flags >> 5)) & 1);
        childInfo.m_scaleMode = mode;
        childInfo.m_offset.setZero();
        if ((childShape->m_flags & 1) != 0) {
            const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(childShape);
            hknpShapeUtil::calcScalingParameters(
                childShape->getType(),
                convex->m_vertices.begin(),
                convex->m_numVertices,
                mode,
                &childInfo.m_scale,
                &childInfo.m_convexRadius,
                &childInfo.m_offset);
        }
    }

    hkTransformf childToQuery;
    childToQuery._setMulInverseMul(instance.m_transform, q->m_queryToTarget);

    q->m_queryContext->m_dispatcher->getClosestPoints(
        q->m_queryContext,
        *q->m_query,
        *q->m_queryShapeInfo,
        childShape,
        filterData,
        childInfo,
        childToQuery,
        q->m_queryAndTargetSwapped,
        q->m_collector);
    }

    hkSimdFloat32 d = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    d.setMax(d, q->m_collector->m_earlyOutThreshold);
    d.mul(d);
    maxDistanceSquaredOut = d;
}

template <> template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<StaticClosest0> >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<StaticClosest0>& wrapper,
    const StaticNodeContext& leaf) const
{
    processClosestLeaf<false>(wrapper.m_query, leaf, wrapper.m_maxDistSq);
}
}   // namespace f4m_141551210

// @f4 0x1415529e0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::VisibilityWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>:   hkcdstatictree.inl:300
namespace f4m_1415529f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern hkUint32 hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;


struct hkMonitorStreamLite {
    struct Entry {
        const char* m_name;
        hkUint32 m_ticks;
        hkUint32 m_pad0c;
    };
    void* m_pad00;
    Entry* m_end;
    void* m_pad10;
    Entry* m_capacityEnd;
};

__forceinline void timerMark(hkMonitorStreamLite* ms, const char* name)
{
    if (ms->m_end < ms->m_capacityEnd) {
        hkMonitorStreamLite::Entry* e = ms->m_end;
        e->m_name = name;
        e->m_ticks = static_cast<hkUint32>(__rdtsc());
        ms->m_end = e + 1;
    }
}

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        GET_CLOSEST_POINTS = 3
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;
    hkInt32 m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void append(hkUint32 key, int numBits) {
        const hkInt32 oldSize = m_size;
        const hkUint8 newSize = static_cast<hkUint8>(oldSize + numBits);
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

class hknpBody;

struct hknpShapeKeyMask {
    void* m_vtable;
    hkUint64 m_pad08;
    hknpShapeKeyMask** m_childMasks;
    hkUint64 m_pad18;
    const hkUint32* m_enabledBits;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkUint32 m_parentShapeSize;
    hkUint32 m_f34;
    hkUint32 m_f38;
    hkUint32 m_pad3c;
    hkVector4f m_v40;
    hkVector4f m_v50;

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_f34 = o.m_f34;
        m_f38 = o.m_f38;
        m_v40 = o.m_v40;
        m_v50 = o.m_v50;
        m_parentShapeSize = o.m_parentShapeSize;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hkUint8 m_pad19[7];
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpRayCastQuery : public hknpCollisionQuery {
    hkcdRay m_ray;
    hkVector4f m_v50;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        hkUint32 m_pad2c;
        const hknpShape* m_shape;
    };

    virtual void vslot4() = 0;
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const void* hit) = 0;
    virtual bool hasHit() const = 0;

    hkInt32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual void* getMutationSignals() = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const void* getSupportVertices(void*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const void*, void*) const = 0;
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0;
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const = 0;

    hkUint8 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_pad5c[0x24];

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];
    hknpShapeInstance* m_instances;
};

struct hknpCompoundShapeRayCastChildCollector {
    void* m_vtable;
    hkInt32 m_hints;
    hkUint32 m_pad0c;
    hkSimdFloat32 m_earlyOutThreshold;
    hkVector4f m_scale;
    hkVector4f m_invScale;
    const hkTransformf* m_childToWorld;
    hknpCollisionQueryCollector* m_parentCollector;
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;
    };
};

template <typename STORAGE>
struct Tree {
    struct Slot {
        hkUint32 m_data;
    };
    struct NodeContext {
        hkAabb m_aabb;
        hkInt32 m_index;
        hkUint32 m_pad24[3];
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int N, typename SLOT>
struct Dynamic {};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct RayCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename QUERY>
    struct VisibilityWrapper {
        QUERY* m_query;
        hkUint8 m_pad08[0x38];
        hkBool m_keepGoing;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline {
        template <typename TREE, typename STACK2, typename VISITOR>
        static void processLeaf(
            const TREE& tree,
            STACK2& stack,
            VISITOR& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct RayCast {
        const hknpCompoundShape* m_shape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hknpCompoundShapeRayCastChildCollector m_childCollector;

        template <typename NODE_CONTEXT>
        bool processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> StaticRayCast1;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> StaticRayCast0;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> DynamicRayCast0;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext DynamicNodeContext;

__forceinline void setMulTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

template <typename RAYCAST>
__forceinline bool rayFilterAllows(
    RAYCAST* rc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = rc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = rc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = rc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = rc->m_query->m_filterData.m_userData;
    inputA.m_body = nullptr;
    inputA.m_rootShape = nullptr;
    inputA.m_parentShape = nullptr;
    inputA.m_shapeKey = 0xffffffffu;
    inputA.m_shape = nullptr;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = rc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = rc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = rc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, inputA, inputB);
}

template <bool USE_MASK, typename RAYCAST>
__forceinline void castRayIntoInstance(
    RAYCAST* rc,
    const hknpShapeInstance& instance,
    hkInt32 instanceId,
    const hknpShape* childShape,
    const hknpQueryFilterData& filterData,
    const hknpShapeKeyPath& path)
{
    const hkVector4f scale = instance.m_scale;
    hkVector4f invScale;
    invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);
    hkTransformf childToWorld;
    setMulTransform(childToWorld, *rc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);
    const hknpRayCastQuery* query = rc->m_query;
    hknpCollisionQueryCollector* collector = rc->m_collector;
    hknpRayCastQuery localQuery = *query;

    hkVector4f localOrigin;
    {
        hkVector4f t0;
        t0.setSub(query->m_ray.m_origin, instance.m_transform.getTranslation());
        const hkMatrix3f& r = instance.m_transform.getRotation();
        hkVector4f c0 = r.getColumn<0>();
        hkVector4f c1 = r.getColumn<1>();
        hkVector4f c2 = r.getColumn<2>();
        const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
        c2.m_quad = ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
        localOrigin.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(b2, c2.m_quad));
    }
    localOrigin.mul(invScale);

    hkVector4f localDir;
    localDir._setRotatedInverseDir(instance.m_transform.getRotation(), query->m_ray.m_direction);
    localDir.mul(invScale);
    localQuery.m_ray.setDirection(localDir, collector->m_earlyOutThreshold);
    localQuery.m_ray.m_origin = localOrigin;
    hkTransformf identity;
    identity = *reinterpret_cast<const hkTransformf*>(&g_vectorfConstants[HK_QUADREAL_1000]);
    hknpShapeQueryInfo childInfo;
    childInfo = *rc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &identity;
    childInfo.m_parentShape = rc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = (USE_MASK && rc->m_shapeKeyMask != nullptr) ? rc->m_shapeKeyMask->m_childMasks[instanceId] : nullptr;
    childInfo.m_shapeKeyMask = childMask;

    hknpCompoundShapeRayCastChildCollector& cc = rc->m_childCollector;
    cc.m_parentCollector = collector;
    cc.m_childToWorld = &childToWorld;
    cc.m_scale = scale;
    cc.m_invScale = invScale;
    cc.m_hints = collector->m_hints;
    cc.m_earlyOutThreshold = collector->m_earlyOutThreshold;

    childShape->castRayImpl(
        rc->m_queryContext,
        localQuery,
        filterData,
        childInfo,
        reinterpret_cast<hknpCollisionQueryCollector*>(&cc));
}

__forceinline hkInt32 readInstanceId(const StaticNodeContext& leaf) {
    const hkcdStaticTree::DynamicStorage6::Node* node = leaf.m_node;
    return (node->m_dataHi << 16) | node->m_dataLo;
}

__forceinline hkInt32 readInstanceId(const DynamicNodeContext& leaf) {
    return leaf.m_node->m_data;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* leafMask, const StaticNodeContext& leaf) {
    if (USE_MASK && leafMask != nullptr) {
        const hkInt32 index = leaf.m_index;
        if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
            return false;
        }
    }
    return true;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* /*leafMask*/, const DynamicNodeContext& /*leaf*/) {
    return true;
}

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline void processRayCastLeaf(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    if (!checkLeafMask<USE_MASK>(rc->m_shapeKeyMask, leaf)) {
        return;
    }

    const hkInt32 instanceId = readInstanceId(leaf);
    const hknpShapeInstance& instance = rc->m_shape->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    {
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *rc->m_targetShapeFilterData;
    hknpShapeKeyPath path = rc->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), rc->m_shape->m_numShapeKeyBits);

    if (rc->m_queryContext->m_shapeTagCodec != nullptr) {
        rc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::RAY_CAST,
            rc->m_targetShapeInfo->m_body,
            rc->m_targetShapeInfo->m_rootShape,
            rc->m_shape,
            path.m_key,
            childShape,
            &filterData);

        if (!rayFilterAllows(rc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    castRayIntoInstance<USE_MASK>(rc, instance, instanceId, childShape, filterData, path);
    }
}

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline bool processRayCastLeafKeepGoing(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    processRayCastLeaf<USE_MASK>(rc, leaf);
    return !rc->m_collector->hasHit();
}

__forceinline hkBool selectKeepGoing(bool kg, hkBool32 fallback)
{
    return hkBool(kg ? (1 != 0) : (fallback != 0));
}

template <> template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<StaticRayCast0> >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<StaticRayCast0>& wrapper,
    const StaticNodeContext& leaf) const {
    if (wrapper.m_keepGoing) {
        StaticRayCast0* rc = wrapper.m_query;
        hkMonitorStreamLite* ms = static_cast<hkMonitorStreamLite*>(TlsGetValue(hkMonitorStream_m_instance));
        timerMark(ms, "TtprocessLeaf");
        const bool keepGoing = processRayCastLeafKeepGoing<false>(rc, leaf);
        timerMark(ms, DAT_142c630d0);
        wrapper.m_keepGoing = selectKeepGoing(keepGoing, hkFalse32);
    }
}
}   // namespace f4m_1415529f0

// @f4 0x141556800
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hkArray<unsigned int,hkContainerHeapAl   hkcdtreequeriesinternals.inl:555
namespace f4m_141556810 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    hkTransformedInversePosStandIn(localCenter, localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

// AabbOverlaps<1> = 0x141557250 plus the per-instance child key mask passed down (shape read before the mask). Wrapper leaf = the AabbOverlaps<0,hkArray> leaf, built on the matched out-of-line instance 0x141529770 (earlier
// contributors' H039/H050/H055/H187 work). Inlined here, the prelude's transpose and _setTransformedInversePos are
// written out as private copies: inverse-pos transposes first and subtracts the translation after it, the first
// transpose reads column 2 through a local reference for the unpackhi shuffle (found by the source permuter), and
// getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x141556810
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT>::processLeaf<NodeContextT>(const NodeContextT& leaf)
{
    this->m_query->processLeaf(leaf);
}
}   // namespace f4m_141556810

// @f4 0x141556cd0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hknpCollisionQueryCollector> >::proces   hkcdtreequeriesinternals.inl:555
namespace f4m_141556ce0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkBool32 m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6;

template <class STORAGE>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        const hknpBody* targetBody = output->m_targetShapeInfo->m_body;
        const hknpAabbQuery& query = *output->m_query;
        hknpCollisionResult hit;
        hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        hit.m_position.setZero();
        hit.m_normal.setZero();
        hit.m_fraction = 3.40282e38f;
        const hknpBody* queryBody = output->m_queryShapeInfo->m_body;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_hitResult = 0;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = keyPath.getKey();
        hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
        collector->addHit(hit);
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hknpCollisionQueryCollector> QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

// Static NoEarlyExit-wrapper leaf for AabbOverlaps<1,collector>: the matched dynamic twin 0x14152f6a0 (earlier
// contributors' work, built on the out-of-line instance 0x141529770 and an earlier contributor's collector hit block)
// with the static tree and the per-instance child key mask of the matched 0x141556810.
// The hit record ends in a 4-byte query type plus a 4-byte zero flag (stand-in name m_hitResult), stored
// separately: the two stores merge into one qword store and the shared zero decides the register of the child
// info zero.
// src: PC_PDB_2019 0x141556ce0
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT>::processLeaf<NodeContextT>(const NodeContextT& leaf)
{
    this->m_query->processLeaf(leaf);
}
}   // namespace f4m_141556ce0

// @f4 0x141557240
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapAl   hkcdtreequeriesinternals.inl:555
namespace f4m_141557250 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    hkTransformedInversePosStandIn(localCenter, localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

// Static-compound twin of 0x14152f200 (node data from Codec3Axis6). Wrapper leaf = the AabbOverlaps<0,hkArray> leaf, built on the matched out-of-line instance 0x141529770 (earlier
// contributors' H039/H050/H055/H187 work). Inlined here, the prelude's transpose and _setTransformedInversePos are
// written out as private copies: inverse-pos transposes first and subtracts the translation after it, the first
// transpose reads column 2 through a local reference for the unpackhi shuffle (found by the source permuter), and
// getNumShapeKeyBits() returns int in this unit.
// src: PC_PDB_2019 0x141557250
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT>::processLeaf<NodeContextT>(const NodeContextT& leaf)
{
    this->m_query->processLeaf(leaf);
}
}   // namespace f4m_141557250

// @f4 0x1415576f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector> >::proces   hkcdtreequeriesinternals.inl:555
namespace f4m_141557700 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_queryType;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6;

template <class STORAGE>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        const hknpBody* targetBody = output->m_targetShapeInfo->m_body;
        const hknpAabbQuery& query = *output->m_query;
        hknpCollisionResult hit;
        hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        hit.m_position.setZero();
        hit.m_normal.setZero();
        hit.m_fraction = 3.40282e38f;
        const hknpBody* queryBody = output->m_queryShapeInfo->m_body;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = keyPath.getKey();
        hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
        collector->addHit(hit);
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector> QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

// Static NoEarlyExit-wrapper leaf for AabbOverlaps<0,collector>: the matched dynamic twin 0x14152f6a0 (earlier
// contributors' work, built on the out-of-line instance 0x141529770 and an earlier contributor's collector hit block)
// with the static tree (Codec3Axis6 node data).
// src: PC_PDB_2019 0x141557700
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT>::processLeaf<NodeContextT>(const NodeContextT& leaf)
{
    this->m_query->processLeaf(leaf);
}
}   // namespace f4m_141557700

// @f4 0x141563670
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hkArray<unsigned int,hkContainerHeapA   hkcdtreequeriesinternals.inl:567
namespace f4m_141563680 {
struct Filter {
    uint64_t pad0[4];
    uint32_t* bits;
};

struct Inner {
    uint64_t pad0;
    Filter* filter;
};

struct BoxA {
    Inner* inner;
    __m128 minA;
    __m128 maxA;
    __m128 minB;
    __m128 maxB;
};

struct BoxB {
    __m128 min;
    __m128 max;
    int32_t id;
};

int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode(BoxA* a, BoxB* b)
{
    Filter* filter = a->inner->filter;
    if (filter)
    {
        int id = b->id;
        if (((filter->bits[id / 32] >> (id % 32)) & 1) == 0)
        {
            return 0;
        }
    }

    __m128 mask2 = _mm_cmple_ps(a->minA, b->max);
    __m128 mask1 = _mm_cmple_ps(b->min, a->maxA);

    __m128 newMin = _mm_max_ps(a->minB, b->max);
    __m128 newMax = _mm_min_ps(a->maxB, b->min);

    a->minB = _mm_or_ps(_mm_andnot_ps(mask2, newMin), _mm_and_ps(a->minB, mask2));
    a->maxB = _mm_or_ps(_mm_and_ps(a->maxB, mask1), _mm_andnot_ps(mask1, newMax));

    return (_mm_movemask_ps(_mm_and_ps(mask1, mask2)) & 7) == 7;
}
}   // namespace f4m_141563680

// @f4 0x141563730
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hknpCollisionQueryCollector> >::proce   hkcdtreequeriesinternals.inl:567
namespace f4m_141563740 {
// src: PC_PDB_2019 0x141563740
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<...>::processNode

struct BitFilter { char pad0[0x20]; unsigned int* m_bits; };
struct QueryObj { char pad0[8]; BitFilter* m_filter; };
struct NodeSlot { hkAabb m_aabb; int m_key; char pad2[0x0c]; };
struct NodeContext : NodeSlot { const void* m_node; char pad3[8]; };
struct Wrapper { QueryObj* m_query; char pad0[8]; hkAabb m_aabb; hkAabb m_nearMissAabb; };

extern "C" unsigned int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_2(Wrapper* self, const NodeContext& node)
{
    QueryObj* q = self->m_query;
    BitFilter* filter = q->m_filter;
    if (filter)
    {
        unsigned int* bits = filter->m_bits;
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return self->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(node.m_aabb, self->m_nearMissAabb);
}
}   // namespace f4m_141563740

// @f4 0x1415637f0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapA   hkcdtreequeriesinternals.inl:567
namespace f4m_141563800 {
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

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_3(Bounds *self, Input *in)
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
}   // namespace f4m_141563800

// @f4 0x141563860
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector> >::proce   hkcdtreequeriesinternals.inl:567
namespace f4m_141563870 {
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

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_3(Bounds *self, Input *in)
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
}   // namespace f4m_141563870

// @f4 0x141564510
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCastExternal<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> >   hkcdtreequeries.inl:342
namespace f4m_141564520 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct hkMemoryAllocator_1415c2b10 {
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
void __fastcall hkcdTreeQueries_unary_10(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415c2b10 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415c2b10 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415c2b10 {
    Elem_1415c2b10* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415c2b10* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415c2b10(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415c2b10* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415c2b10*>(cur);
        } else {
            mem = static_cast<Elem_1415c2b10*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415c2b10() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415c2b10* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_1415c2b10*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415c2b10)));
        }
    }
};

struct Ray_1415c2b10 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415c2b10 {
    void* collector;
    uint64_t pad08;
    Ray_1415c2b10 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141564520
void hkcdTreeQueries_rayCast_141564520(const void* tree, const Ray_1415c2b10& ray, void* collector) {
    Wrapper_1415c2b10 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_1415c2b10 stack(0x40);
    hkcdTreeQueries_unary_10(tree, &stack, &w);
}
}   // namespace f4m_141564520

// @f4 0x141564670
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::rayCastExternal<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> >   hkcdtreequeries.inl:342
namespace f4m_141564680 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct hkMemoryAllocator_1415c2b10 {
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
void __fastcall hkcdTreeQueries_unary_11(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415c2b10 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415c2b10 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415c2b10 {
    Elem_1415c2b10* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415c2b10* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415c2b10(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415c2b10* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415c2b10*>(cur);
        } else {
            mem = static_cast<Elem_1415c2b10*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415c2b10() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415c2b10* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415c2b10))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415c2b10* lifo = static_cast<hkLifoAllocator_1415c2b10*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_1415c2b10*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415c2b10)));
        }
    }
};

struct Ray_1415c2b10 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415c2b10 {
    void* collector;
    uint64_t pad08;
    Ray_1415c2b10 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141564680
void hkcdTreeQueries_rayCast_141564680(const void* tree, const Ray_1415c2b10& ray, void* collector) {
    Wrapper_1415c2b10 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_1415c2b10 stack(0x40);
    hkcdTreeQueries_unary_11(tree, &stack, &w);
}
}   // namespace f4m_141564680

// @f4 0x14156ed60
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::visible<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> >   hkcdtreequeries.inl:300
namespace f4m_14156ed70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkMemoryAllocator_1415d4ca0 {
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
void __fastcall hkcdTreeQueries_unary_12(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415d4ca0 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415d4ca0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415d4ca0 {
    Elem_1415d4ca0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415d4ca0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415d4ca0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415d4ca0* lifo = static_cast<hkLifoAllocator_1415d4ca0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415d4ca0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415d4ca0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415d4ca0*>(cur);
        } else {
            mem = static_cast<Elem_1415d4ca0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415d4ca0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415d4ca0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415d4ca0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415d4ca0* lifo = static_cast<hkLifoAllocator_1415d4ca0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_1415d4ca0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415d4ca0)));
        }
    }
};

struct Ray_1415d4ca0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415d4ca0 {
    void* collector;
    uint64_t pad08;
    Ray_1415d4ca0 ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14156ed70
bool hkcdTreeQueries_visible_14156ed70(const void* tree, const Ray_1415d4ca0& ray, void* collector) {
    Wrapper_1415d4ca0 w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray_1415d4ca0 stack(0x40);
        hkcdTreeQueries_unary_12(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace f4m_14156ed70

// @f4 0x14156eec0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::visible<hknpStaticCompoundShapeTree,hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> >   hkcdtreequeries.inl:300
namespace f4m_14156eed0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkMemoryAllocator_1415d4ca0 {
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
void __fastcall hkcdTreeQueries_unary_13(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415d4ca0 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415d4ca0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415d4ca0 {
    Elem_1415d4ca0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415d4ca0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415d4ca0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415d4ca0* lifo = static_cast<hkLifoAllocator_1415d4ca0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415d4ca0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415d4ca0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415d4ca0*>(cur);
        } else {
            mem = static_cast<Elem_1415d4ca0*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415d4ca0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415d4ca0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415d4ca0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415d4ca0* lifo = static_cast<hkLifoAllocator_1415d4ca0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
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
            reinterpret_cast<hkMemoryAllocator_1415d4ca0*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415d4ca0)));
        }
    }
};

struct Ray_1415d4ca0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415d4ca0 {
    void* collector;
    uint64_t pad08;
    Ray_1415d4ca0 ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14156eed0
bool hkcdTreeQueries_visible_14156eed0(const void* tree, const Ray_1415d4ca0& ray, void* collector) {
    Wrapper_1415d4ca0 w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray_1415d4ca0 stack(0x40);
        hkcdTreeQueries_unary_13(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace f4m_14156eed0

// @f4 0x141570b80
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::operator=
namespace f4m_141570b90 {
struct MemoryManager;

struct MemoryDispatch
{
    void* unusedMethods[3];
    void* (*allocateBuffer)(MemoryManager* manager, int32_t* size);
    void (*freeBuffer)(MemoryManager* manager, void* memory, int32_t size);
};

struct MemoryManager
{
    const MemoryDispatch* dispatch;
};

extern MemoryManager hkContainerHeapAllocator_s_alloc;

struct PointerArray
{
    void** entries;
    int32_t count;
    int32_t capacityFlags;
    uint64_t arrayMetadata;
    uint32_t state;
};

PointerArray* Tree_SAHTask_op_assign(PointerArray* destination, const PointerArray* source)
{
    const int32_t flags = destination->capacityFlags;
    const int32_t capacity = flags & 0x3fffffff;
    if (capacity < source->count)
    {
        if (flags >= 0)
            hkContainerHeapAllocator_s_alloc.dispatch->freeBuffer(&hkContainerHeapAllocator_s_alloc, destination->entries,
                                             capacity * sizeof(void*));

        int32_t bytes = source->count * int32_t(sizeof(void*));
        destination->entries = static_cast<void**>(
            hkContainerHeapAllocator_s_alloc.dispatch->allocateBuffer(&hkContainerHeapAllocator_s_alloc, &bytes));
        destination->capacityFlags = bytes / int32_t(sizeof(void*));
    }

    const int32_t count = source->count;
    void** entries = destination->entries;
    destination->count = count;
    void* const* input = source->entries;
    int64_t remaining = count;
    if (count <= 0)
    {
        destination->arrayMetadata = source->arrayMetadata;
        destination->state = source->state;
        return destination;
    }
    {
        const uintptr_t sourceOffset =
            reinterpret_cast<uintptr_t>(input) - reinterpret_cast<uintptr_t>(entries);
        do
        {
            void* entry = *reinterpret_cast<void* const*>(sourceOffset + reinterpret_cast<uintptr_t>(entries));
            *entries++ = entry;
        } while (--remaining);
    }

    destination->arrayMetadata = source->arrayMetadata;
    destination->state = source->state;
    return destination;
}
}   // namespace f4m_141570b90

// @f4 0x141572570
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::collectLeaves   hkcdstatictree.inl:192
namespace f4m_141572580 {
// src: PC_PDB_2019 0x141572580

// The Havok heap allocator interface; only the block release entry (slot 4) is
// used by the shared types in this unit.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// The heap singleton the tree's arrays were allocated from.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* arrayData, int elementSize);
};

// A growable array; the top two bits of the capacity word are flags.
template <typename T, typename Allocator>
class hkArray
{
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }

        m_data[m_size++] = e;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

class hkAabb
{
public:
    float m_min[4];             // 0x00
    float m_max[4];             // 0x10
};

namespace hkcdStaticTree
{

// Six bytes per tree node: the top bit of byte 3 marks an internal node, the
// bits below it hold the high part of the node's data.
class DynamicStorage6
{
public:
    class Node
    {
    public:
        unsigned char m_child[3];       // 0x00
        unsigned char m_flags;          // 0x03
        unsigned short m_data;          // 0x04

        bool isLeaf() const
        {
            return (signed char)m_flags >= 0;
        }

        int getData() const
        {
            return ((m_flags & 0x7f) << 16) | m_data;
        }
    };

    const Node* m_nodes;        // 0x00
    int m_numNodes;             // 0x08
    int m_pad0c;                // 0x0c
};

namespace hkMath
{
    template <typename T>
    T max2(T a, T b)
    {
        return a > b ? a : b;
    }
}

// A static AABB tree; the leaves under an internal node are the consecutive
// indices that start at it, so a range walk collects them without recursion.
template <typename Storage>
class Tree : public Storage
{
public:
    void collectLeaves(int node, hkArray<int, hkContainerHeapAllocator>& indices) const;

    hkAabb m_domain;            // 0x10
};

template <typename Storage>
void Tree<Storage>::collectLeaves(int node, hkArray<int, hkContainerHeapAllocator>& indices) const
{
    int endNode = node;

    while (node <= endNode)
    {
        const typename Storage::Node& n = m_nodes[node];

        if (!n.isLeaf())
        {
            endNode = hkMath::max2(endNode, node + 2 * n.getData());
        }
        else
        {
            indices.pushBack(node);
        }

        ++node;
    }
}

template class Tree<DynamicStorage6>;

}
}   // namespace f4m_141572580

// @f4 0x141572630
// hknpStaticCompoundShapeKeyMask::commitChanges   hknpstaticcompoundshapeinternals.h:104
namespace f4m_141572640 {
struct hknpStaticCompoundShapeTree;
namespace hkcdStaticTree
{
template <int Mode> struct Filtering
{
    template <typename Tree> static bool computeFilter(const Tree& tree, unsigned int* words);
};
}
struct hknpShapeKeyMask
{
    virtual ~hknpShapeKeyMask();
    virtual void setShapeKeyEnabled(unsigned int key, bool enabled);
    virtual bool isShapeKeyEnabled(unsigned int key) const;
    virtual bool commitChanges();
};
struct hknpStaticCompoundShape;
struct hknpStaticCompoundShapeKeyMask : public hknpShapeKeyMask
{
    const hknpStaticCompoundShape* m_shape;
    hkArrayBase<hknpShapeKeyMask*> m_childMasks;
    unsigned int* m_filterWords;
    virtual bool commitChanges();
};

// src: PC_PDB_2019 0x141572640
bool hknpStaticCompoundShapeKeyMask::commitChanges()
{
    for (int i = 0; i < m_childMasks.getSize(); ++i)
    {
        hknpShapeKeyMask* child = m_childMasks[i];
        if (child)
        {
            unsigned int* words = m_filterWords;
            const char* instances = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(m_shape) + 96);
            int leafIndex = *reinterpret_cast<const int*>(instances + static_cast<short>(i) * 128 + 60) & 0xc0ffffff;
            int enabled = child->commitChanges() != 0;
            const int wordIndex = leafIndex / 32;
            const int bitIndex = leafIndex % 32;
            words[wordIndex] = (words[wordIndex] & ~(1 << bitIndex)) | (enabled << bitIndex);
        }
    }
    const char* tree = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(m_shape) + 192);
    return hkcdStaticTree::Filtering<1>::computeFilter(*reinterpret_cast<const hknpStaticCompoundShapeTree*>(tree + 16), m_filterWords);
}
}   // namespace f4m_141572640

// @f4 0x141572710
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::compactIndices   hkcddynamictree.inl:820
namespace f4m_141572720 {
// Node stored in the dynamic tree; 64 bytes per slot.
struct CodecRawUlong  // src: PDB 1.10.155
{
	unsigned __int64 m_aabbMin;
	unsigned __int64 m_aabbMax;
	unsigned __int64 m_child[2];
	unsigned __int64 m_pad[4];
};

struct hkArrayRawUlong  // src: PDB 1.10.155
{
	CodecRawUlong* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
struct DynamicTree  // src: PDB 1.10.155
{
	hkArrayRawUlong m_nodes;
	unsigned __int64 m_firstFree;
	unsigned int m_numLeaves;
	unsigned int m_path;
	unsigned __int64 m_root;

	void hkcdDynamicTree_Tree_compactIndices();
};

extern "C" unsigned __int64 hkContainerHeapAllocator_s_alloc;

extern void hkcdDynamicTree_Tree_copyTo(DynamicTree* aSource, DynamicTree* aDest);
extern void hkArray_swap(hkArrayRawUlong* aFirst, hkArrayRawUlong* aSecond);

// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::compactIndices  // src: PDB 1.10.155
void DynamicTree::hkcdDynamicTree_Tree_compactIndices()
{
	if (m_root != 0)
	{
		DynamicTree copy;
		copy.m_nodes.m_size = 0;
		copy.m_nodes.m_data = nullptr;
		copy.m_firstFree = 0;
		copy.m_root = 0;
		copy.m_numLeaves = 0;
		copy.m_path = 0;
		copy.m_nodes.m_capacityAndFlags = 0x80000000;

		hkcdDynamicTree_Tree_copyTo(this, &copy);
		hkArray_swap(&copy.m_nodes, &m_nodes);

		int capacityAndFlags = copy.m_nodes.m_capacityAndFlags;
		std::swap(copy.m_firstFree, m_firstFree);
		copy.m_nodes.m_size = 0;
		m_root = 1;
		if (capacityAndFlags >= 0)
		{
			typedef void (*BufFree)(void* aAllocator, void* aBlock, unsigned int aSize);
			((BufFree)((unsigned __int64*)hkContainerHeapAllocator_s_alloc)[4])(
				&hkContainerHeapAllocator_s_alloc, copy.m_nodes.m_data, (unsigned int)((capacityAndFlags & 0x3fffffff) * 64));
		}
	}
}
}   // namespace f4m_141572720

// @f4 0x141572f70
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::getNodeAabb   hkcdstatictree.inl:149
namespace f4m_141572f80 {
namespace hkcdStaticTree {
struct Codec3Axis {
    hkUint8 m_bounds[3];
    hkUint8 m_deltaHigh;
    hkUint16 m_deltaLow;
    int getDelta() const { return ((m_deltaHigh & 0x7f) << 16) | m_deltaLow; }
    static void unpack(const hkAabb& parent, const Codec3Axis& packed, hkAabb& aabb);
};
class DynamicStorage6 {
public:
    hkArray<Codec3Axis> m_nodes;
};
template <class Storage> class Tree : public Storage {
public:
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};

// src: PC_PDB_2019 0x141572f80
template <>
void Tree<DynamicStorage6>::getNodeAabb(int node, hkAabb& aabb) const {
    hkAabb currentAabb = m_domain;
    int currentNode = 0;
    if (node != 0) {
        do {
            const Codec3Axis* nodes = m_nodes.begin();
            const Codec3Axis& packed = nodes[currentNode];
            int childrenIndex[2];
            childrenIndex[0] = currentNode + 1;
            childrenIndex[1] = currentNode + packed.getDelta() * 2;
            hkLong chooseRight = node >= childrenIndex[1];
            hkAabb childAabb;
            Codec3Axis::unpack(currentAabb, nodes[childrenIndex[chooseRight]], childAabb);
            currentAabb = childAabb;
            currentNode = childrenIndex[chooseRight];
        } while (currentNode != node);
    }
    aabb = currentAabb;
}
}
}   // namespace f4m_141572f80

// @f4 0x141573570
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::internalInsert   hkcddynamictree.inl:1067
namespace f4m_141573580 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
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
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[int(newNode)]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).m_children[1] == child, newChild);
		}
	protected:
		void internalInsert(Index leafIndex, Index insertionPoint);
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
		if (insertionPoint)
		{
			Node* newParent = &this->getNode(this->allocateNode());
			Node* sibling = &this->getNode(insertionPoint);
			if (sibling->isInternal())
			{
				typename STORAGE::MetricData metric; this->metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &this->getNode(sibling->m_children[0]), &this->getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					sibling = children[this->metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const Index newParentIndex = this->getIndex(newParent);
			if (sibling->m_parent)
			{
				replaceChild(sibling->m_parent, this->getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->m_parent);
			newParent->setChild(0, this->getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			this->getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			this->getNode(leafIndex).setParent(0);
		}
		}

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x141573580
	template <>
	void Tree<DynamicStoragePtr>::internalInsert(Index leafIndex, Index insertionPoint)
	{
		hkAabb leafAabb; getNode(leafIndex).getAabb(leafAabb);
		internalInsert(leafIndex, insertionPoint, leafAabb);
	}
}
}   // namespace f4m_141573580

// @f4 0x1415737d0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::internalInsert   hkcddynamictree.inl:1075
namespace f4m_1415737e0 {
// Source: disassembly of 0x1415737e0 + library pdb_class (Tree<DynamicStoragePtr>, DynamicStoragePtr, DefaultDynamicStorage, DynamicStorage<0,AnisotropicMetric,CodecRawUlong>, CodecRaw<unsigned __int64>, CodecRawUlong, AnisotropicMetric) + shared hkPlanarPrelude.h (hkAabb, hkVector4, hkArray)

namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }

		__forceinline const hkAabb& getAabb() const { return m_aabb; }
		__forceinline void include(const hkAabb& a) { m_aabb.includeAabb(a); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUlong : public CodecRaw<unsigned __int64>
	{
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int count);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			Index i = m_firstFree;
			m_firstFree = m_nodes[(int)i].getNext();
			return i;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x1415737e0
	template <>
	void Tree<DynamicStoragePtr>::internalInsert(unsigned __int64 leafIndex, unsigned __int64 insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Index newIndex = allocateNode();
			Node* sibling = &getNode(insertionPoint);
			Node& newParent = getNode(newIndex);
			if (sibling->isInternal())
			{
				hkVector4 leafCenter; leafAabb.getCenter2(leafCenter);
				hkVector4 leafExtents; leafAabb.getExtents(leafExtents);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					hkAabb a0 = children[0]->m_aabb;
					hkAabb a1 = children[1]->m_aabb;
					hkVector4 c0; a0.getCenter2(c0);
					hkVector4 e0; a0.getExtents(e0);
					hkVector4 c1; a1.getCenter2(c1);
					hkVector4 e1; a1.getExtents(e1);
					c0.setSub(c0, leafCenter);
					e0.setAdd(e0, leafExtents);
					c1.setSub(c1, leafCenter);
					e1.setAdd(e1, leafExtents);
					hkSimdReal metric[2];
					metric[0] = c0.dot<3>(c0) * e0.horizontalAdd<3>();
					metric[1] = c1.dot<3>(c1) * e1.horizontalAdd<3>();
					sibling = children[metric[0] > metric[1] ? 1 : 0];
				} while (sibling->isInternal());
			}
			Index newParentIndex = getIndex(newParent);
			Index parent = sibling->m_parent;
			if (parent)
			{
				getNode(parent).m_children[getNode(parent).m_children[1] == getIndex(*sibling)] = newParentIndex;
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent.m_parent = sibling->m_parent;
			newParent.m_children[0] = getIndex(*sibling);
			newParent.m_children[1] = leafIndex;
			sibling->m_parent = newParentIndex;
			getNode(leafIndex).m_parent = newParentIndex;
			const hkAabb aabb = sibling->m_aabb;
			newParent.m_aabb.setUnion(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).m_parent = 0;
		}
	}
}
}   // namespace f4m_1415737e0

// @f4 0x141573a90
// hknpCompoundShapeInternalsKeyMask::isShapeKeyEnabled   hknpcompoundshapeinternals.h:303
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141573aa0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

template<class T>
struct hkFreeListArrayElement
{
    T m_value;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkUint8 m_pad[0x80 - sizeof(hkTransformf)];
};

struct hknpCompoundShape
{
    hkUint8 m_pad00[0x12];
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_pad13[0x60 - 0x13];
    struct Instances
    {
        hkArray<hkFreeListArrayElement<hknpShapeInstance> > m_elements;
    } m_instances;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpShapeKeyMask
{
public:
    virtual ~hknpShapeKeyMask() {}
    virtual void vfn_1() {}
    virtual void vfn_2() {}
    virtual void vfn_3() {}
    virtual bool isShapeKeyEnabled(unsigned int key) const = 0;
};

class hknpCompoundShapeInternalsKeyMask : public hknpShapeKeyMask
{
public:
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<hkUint32> m_filter;

    virtual bool isShapeKeyEnabled(unsigned int key) const;
};

// src: PDB 1.10.155
bool hknpCompoundShapeInternalsKeyMask::isShapeKeyEnabled(unsigned int key) const
{
    const hknpCompoundShape* shape = m_shape;
    int id = (short)(key >> (32 - shape->getNumShapeKeyBits()));
    hknpShapeKeyMask* instanceMask = m_instanceMasks[id];
    if (instanceMask)
    {
        unsigned int subKey = key << shape->getNumShapeKeyBits();
        return instanceMask->isShapeKeyEnabled(subKey);
    }
    int leaf = shape->m_instances.m_elements[id].m_value.m_transform.getTranslation().getInt24W();
    return ((m_filter[leaf / 32] >> (leaf % 32)) & 1) ? true : false;
}
}   // namespace f4m_141573aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141573d30
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hkArray<unsigned int,hkContainerHeapAllocator> >::processInstance   hknpcompoundshapeinternals.h:629
namespace f4m_141573d40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);

__forceinline void _transformAabbIntoLocalSpace(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; worldToLocalRotation._setTranspose(localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6;

template <class STORAGE>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkAabbUtil::_transformAabbIntoLocalSpace(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        void processInstance(const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, hkAabb* nmpAabb)
        {
            const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
            hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, model, instanceIndex, instanceValue, mask, &m_data, nmpAabb, m_collector);
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

// src: PC_PDB_2019 0x141573d40
template void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<unsigned int, hkContainerHeapAllocator> >::processInstance(
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, hkAabb* nmpAabb);
}   // namespace f4m_141573d40

// @f4 0x141574820
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapAllocator> >::processInstance   hknpcompoundshapeinternals.h:629
namespace f4m_141574830 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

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

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);

__forceinline void _transformAabbIntoLocalSpace(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; worldToLocalRotation._setTranspose(localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6;

template <class STORAGE>
struct Tree
{
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        collector->pushBack(keyPath.getKey());
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkAabbUtil::_transformAabbIntoLocalSpace(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        hkAabb nmp;
        if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
        {
            nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
            nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
        }
        else
        {
            hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
            hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
            hkVector4f d; d.setMin(d0, d1);
            hkSimdFloat32 dist = d.horizontalMin<3>();
            if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                dist.mul(instanceValue.m_scale.horizontalMin<3>());
            }
            nmp = output->m_aabb;
            nmp.expandBy(dist);
        }
        nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
        nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
    }
}

class hknpStaticCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        void processInstance(const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, hkAabb* nmpAabb)
        {
            hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, model, instanceIndex, instanceValue, 0, &m_data, nmpAabb, m_collector);
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

// src: PC_PDB_2019 0x141574830
template void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> >::processInstance(
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, hkAabb* nmpAabb);
}   // namespace f4m_141574830

// @f4 0x141577bd0
// hkcdStaticTree::Codec3Axis6::setData   hkcdstatictreecodecs.h:264
namespace f4m_141577be0 {
// Two fields of a block, both filled from one signed value. The byte field holds seven bits taken
// from above the sixteenth bit of the value; the word field holds the low sixteen bits.
struct Fields
{
    uint8_t head[3];
    unsigned char seven;
    uint16_t low;
};

// hkcdStaticTree_Codec3Axis6_setData  // src: unknown
//
// Splits a packed value between the two fields: the seven bits above the sixteenth go to the byte
// field, which leaves its own top bit clear, and the low sixteen bits go to the word field. The
// upper part is taken with a signed shift, so a negative value reaches the byte field as its own
// bits rather than as a wrapped-around magnitude.
void hkcdStaticTree_Codec3Axis6_setData(Fields* fields, int packed)
{
    fields->seven = (unsigned char)((packed >> 16) & 0x7f);
    fields->low = (unsigned short)packed;
}
}   // namespace f4m_141577be0

// @f4 0x141577be0
// hkcdStaticTree::Codec3Axis6::setDelta   hkcdstatictreecodecs.h:258
namespace f4m_141577bf0 {
// Two fields of a block, both filled from one signed value. The byte field sits at +3 and the word
// field at +4, so three bytes of the block precede them.
struct Fields
{
    uint8_t head[3];
    unsigned char tag;
    uint16_t low;
};

// hkcdStaticTree_Codec3Axis6_setDelta  // src: unknown
//
// Takes one signed value, drops its lowest bit, and splits what is left between the two fields: the
// low sixteen bits go to the word field, and the eight bits above the sixteenth go to the byte field
// with its top bit written as one. The routine at 0x141577be0 fills the same two fields from a value
// it does not shift, and writes that top bit as zero. The upper part here is taken with a signed
// shift, so a negative value reaches the byte field as its own bits rather than as a wrapped-around
// magnitude.
void hkcdStaticTree_Codec3Axis6_setDelta(Fields* fields, int packed)
{
    int shifted = packed >> 1;
    fields->tag = (unsigned char)((shifted >> 16) | 0x80);
    fields->low = (unsigned short)shifted;
}
}   // namespace f4m_141577bf0

// @f4 0x141577c20
// hknpCompoundShapeInternalsKeyMask::setShapeKeyEnabled   hknpcompoundshapeinternals.h:279
namespace f4m_141577c30 {
struct hknpCompoundShapeInstance
{
    char pad0[0x3c];
    int id;
    char pad1[0x80 - 0x40];
};

struct hknpCompoundShape
{
    char pad0[0x12];
    unsigned char bitsPerKey;
    char pad1[0x60 - 0x13];
    hkArray<hknpCompoundShapeInstance> instances;
};

struct hknpShapeKeyMask
{
    virtual void v0();
    virtual void v1();
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
};

struct hknpCompoundShapeKeyMask
{
    virtual void v0();
    virtual void v1();
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
};

struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<unsigned int> m_filter;
    virtual void setShapeKeyEnabled(unsigned int key, bool isEnabled);
};

// src: PC_PDB_2019 0x141577c30
void hknpCompoundShapeInternalsKeyMask::setShapeKeyEnabled(unsigned int key, bool isEnabled)
{
    unsigned int bits = m_shape->bitsPerKey;
    short idx = (short)(key >> (32 - bits));
    hknpShapeKeyMask* instanceMask = m_instanceMasks[idx];
    if (instanceMask)
    {
        instanceMask->setShapeKeyEnabled(key << bits, isEnabled);
        return;
    }
    unsigned int* filter = m_filter.begin();
    int id = m_shape->instances[idx].id & 0xc0ffffff;
    int w = id / 32;
    int bit = id % 32;
    unsigned int mask = ~(1u << bit);
    unsigned int value = (unsigned int)isEnabled << bit;
    filter[w] = (filter[w] & mask) | value;
}
}   // namespace f4m_141577c30
