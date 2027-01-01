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

// @f4 0x141542dd0
// hknpStaticCompoundShape::createShapeKeyMask   hknpstaticcompoundshape.cpp:198
namespace f4m_141542de0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hknpStaticCompoundShapeKeyMask_ctor(void* allocated, void* arg);

struct Object_141542de0
{
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData_141542de0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    Object_141542de0* allocator;  
};

void* hknpStaticCompoundShape_createShapeKeyMask(void* arg)
{
    TlsData_141542de0* tls = (TlsData_141542de0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result = tls->allocator->unk08(0x30);
    if (result)
        return hknpStaticCompoundShapeKeyMask_ctor(result, arg);
    return result;
}
}   // namespace f4m_141542de0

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

// @f4 0x141545b10
// hkMemoryAllocator::_bufAlloc<hkAabb>   hkmemoryallocator.h:187
namespace f4m_141545b20 {
extern "C" void* hkMemoryAllocator_bufAlloc(void* self, uint32_t* value)
{
    uint32_t arg = *value << 5;
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint32_t*)>(vtable[3])(self, &arg);
    *value = static_cast<uint32_t>(static_cast<int32_t>(arg) / 32);
    return result;
}
}   // namespace f4m_141545b20

// @f4 0x141545b50
// hkMemoryAllocator::_bufAlloc<unsigned __int64>   hkmemoryallocator.h:187
namespace f4m_141545b60 {
// hkMemoryAllocator: vtable pointer is its only member.  // src: PDB 1.10.155
struct hkMemoryAllocatorVtbl;

struct hkMemoryAllocator
{
	hkMemoryAllocatorVtbl* vtable;
};

// bufAlloc occupies vtable slot 3 (offset 0x18).  // src: PDB 1.10.155
struct hkMemoryAllocatorVtbl
{
	void* (*unknown0)();
	void* (*unknown1)();
	void* (*unknown2)();
	void* (*bufAlloc)(hkMemoryAllocator* self, int* reqNumInOut);
};

// hkMemoryAllocator::_bufAlloc<unsigned __int64>  // src: PDB 1.10.155
unsigned long long* hkMemoryAllocator_bufAlloc_2(hkMemoryAllocator* self, int* reqNumInOut)
{
	int n = 8 * *reqNumInOut;
	void* mem = self->vtable->bufAlloc(self, &n);
	*reqNumInOut = n / 8;
	return (unsigned long long*)mem;
}
}   // namespace f4m_141545b60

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

// @f4 0x141548c70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompou   hkcdtreequeriesinternals.inl:132
namespace f4m_141548c80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x141548d80

struct FilterBits_141548c80 {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject_141548c80 {
    char pad0[8];
    FilterBits_141548c80* m_filter;
};

struct Aabb_141548c80 {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper_141548c80 {
    QueryObject_141548c80* m_query;
    char pad0[8];
    Aabb_141548c80 m_aabb;
};

struct NodeContext_141548c80 {
    Aabb_141548c80 m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb_141548c80& a, const Aabb_141548c80& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper_141548c80& q, const NodeContext_141548c80& node)
{
    QueryObject_141548c80* query = q.m_query;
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
extern "C" int IfProcessChildren_Default_call(Wrapper_141548c80& q, const NodeContext_141548c80* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace f4m_141548c80

// @f4 0x141548d70
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompoundShapeInternals<hknpStaticCompou   hkcdtreequeriesinternals.inl:132
namespace f4m_141548d80 {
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

extern "C" int IfProcessChildren_Default_call_2(Wrapper& q, const NodeContext* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace f4m_141548d80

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

// @f4 0x14154a760
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castRayImpl<1>   hknpcompoundshapeinternals.h:1161
namespace f4m_14154a770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char DAT_142c630d0;
extern char DAT_142dbdb98;
extern char DAT_142c4a7c0;
extern __m128 DAT_143828670;
extern uint32_t hkMonitorStream_m_instance;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void hkcdTreeQueries_visible(void* table, void* source, ScaleAndTransformCollector* collector);
void hkcdTreeQueries_rayCastExternal(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void hknpCompoundShapeInternals_castRayImpl(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &DAT_142dbdb98;
    collector.field_50 = DAT_143828670;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        hkcdTreeQueries_visible(target->table->field_10, source->field_20, &collector);
    else
        hkcdTreeQueries_rayCastExternal(target->table->field_10, source->field_20, &collector);
    collector.vtable = &DAT_142c4a7c0;

    RecordTimer(timers, &DAT_142c630d0);
}
}   // namespace f4m_14154a770

// @f4 0x14154a8a0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castRayImpl<0>   hknpcompoundshapeinternals.h:1161
namespace f4m_14154a8b0 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char DAT_142c630d0;
extern char DAT_142dbdb98;
extern char DAT_142c4a7c0;
extern __m128 DAT_143828670;
extern uint32_t hkMonitorStream_m_instance;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void hkcdTreeQueries_visible_2(void* table, void* source, ScaleAndTransformCollector* collector);
void hkcdTreeQueries_rayCastExternal_2(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void hknpCompoundShapeInternals_castRayImpl_2(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &DAT_142dbdb98;
    collector.field_50 = DAT_143828670;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        hkcdTreeQueries_visible_2(target->table->field_10, source->field_20, &collector);
    else
        hkcdTreeQueries_rayCastExternal_2(target->table->field_10, source->field_20, &collector);
    collector.vtable = &DAT_142c4a7c0;

    RecordTimer(timers, &DAT_142c630d0);
}





}   // namespace f4m_14154a8b0

// @f4 0x14154b3c0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::collectLeavesWithCollector<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::LeafIndexCollector>   hkcdstatictree.inl:169
namespace f4m_14154b3d0 {
// Node in the tree's packed six-byte storage. // src: PDB 1.10.155
struct hkcdStaticTreeNode
{
    unsigned char unused[3];
    signed char m_hiData;
    unsigned short m_loData;
};

// Array of leaf indices gathered by the collector. // src: PDB 1.10.155
struct hkIntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Collects leaf indices while walking the tree. // src: PDB 1.10.155
struct LeafIndexCollector
{
    hkIntArray* m_indicesArray;
};

// Static collision tree with dynamically stored nodes. // src: PDB 1.10.155
struct hkcdStaticTree
{
    hkcdStaticTreeNode* m_nodeData;
};

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(void* allocator, void** data, int itemSize);

// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::collectLeavesWithCollector
// // src: PDB 1.10.155
void collectLeavesWithCollector(hkcdStaticTree* tree, int node, LeafIndexCollector* collector)
{
    int currentNode = node;
    int lastNode = node;
    int cursor = node;
    do
    {
        uintptr_t nodeAddr = (uintptr_t)(cursor * 6) + (uintptr_t)tree->m_nodeData;
        signed char hiData = *(signed char*)(nodeAddr + 3);
        if (hiData < 0)
        {
            int childIndex = currentNode + 2 * (*(unsigned short*)(nodeAddr + 4) | (((unsigned char)hiData & 0x7F) << 16));
            if (lastNode > childIndex)
                childIndex = lastNode;
            lastNode = childIndex;
        }
        else
        {
            hkIntArray* indices = collector->m_indicesArray;
            if (indices->m_size == (indices->m_capacityAndFlags & 0x3FFFFFFF))
                hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (void**)&indices->m_data, 4);
            indices->m_data[indices->m_size++] = currentNode;
        }
        ++currentNode;
        ++cursor;
    } while (currentNode <= lastNode);
}
}   // namespace f4m_14154b3d0

// @f4 0x14154b650
// hkcdStaticTree::Filtering<1>::computeFilter<hknpStaticCompoundShapeTree>   hkcdstatictree.inl:336
namespace f4m_14154b660 {
// The query record passed to hkcdStaticTree_Filtering_computeFilter.
struct Query_14154b660
{
    __m128  a;      // 0x00
    __m128  b;      // 0x10
    int32_t flags;  // 0x20
    uint8_t unk24[0xc];
    void*   owner;  // 0x30
};

struct Object_14154b660;
bool hkcdStaticTree_Filtering_computeFilter(Object_14154b660* object, Query_14154b660* query, void* result);

struct Object_14154b660
{
    bool hkcdStaticTree_Filtering_computeFilter_2(void* result);

    void*    owner;   // 0x00
    uint32_t enabled; // 0x08
    uint8_t  unk0C[4];
    __m128   a;       // 0x10
    __m128   b;       // 0x20
};

bool Object_14154b660::hkcdStaticTree_Filtering_computeFilter_2(void* result)
{
    if (enabled)
    {
        Query_14154b660 query;
        query.a = a;
        query.b = b;
        query.flags = 0;
        query.owner = owner;
        return hkcdStaticTree_Filtering_computeFilter(this, &query, result);
    }
    return false;
}
}   // namespace f4m_14154b660

// @f4 0x14154be00
// hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>   hkarrayutil.inl:66
namespace f4m_14154be10 {
// src: PC_PDB_2019 0x14154be10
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14154be10
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class Arr_14154be10
{
public:
	__int64* m_data;
	int m_size;
	int m_capacityAndFlags;

	~Arr_14154be10()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(__int64));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14154be10
{
	Arr_14154be10 m_items;
	char m_pad[0x30];
};

template void hkArrayUtil::destruct<Elem_14154be10>(Elem_14154be10* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14154be10

// @f4 0x14154be80
// hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>   hkarrayutil.inl:66
namespace f4m_14154be90 {
// One element of the array being released.  src: reasoned name
// (an array block: data, size, capacity packed with flags; the element stride
// is 32 bytes)
struct ArrayEntry {
    void* data;                 // 0x00
    uint32_t size;              // 0x08
    int32_t capacityAndFlags;   // 0x0c (bit 31: do not deallocate)
    uint8_t unknown010[0x10];   // 0x10
};

// The engine's global memory allocator.  src: reasoned name
// (the object at hkContainerHeapAllocator_s_alloc; its vtable entry +0x20 releases a block)
struct MemoryAllocator {
    virtual void v0();                              // 0x00
    virtual void v1();                              // 0x08
    virtual void v2();                              // 0x10
    virtual void v3();                              // 0x18
    virtual void bufFree(void* block, int bytes);   // 0x20
};

extern "C" MemoryAllocator hkContainerHeapAllocator_s_alloc;

// Releases every element's block and marks the element as not owning memory.
// src: reasoned name (array block release helper)
void hkArrayUtil_destruct(ArrayEntry* entries, int count)
{
    MemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;

    for (int i = count - 1; i >= 0; --i)
    {
        ArrayEntry& entry = entries[i];
        entry.size = 0;
        if (entry.capacityAndFlags >= 0)
            allocator->bufFree(entry.data,
                               static_cast<int>((entry.capacityAndFlags & 0x3fffffffu) * 8));
        entry.data = 0;
        entry.capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
}
}   // namespace f4m_14154be90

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

// @f4 0x14154c500
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<1>   hknpcompoundshapeinternals.h:1228
namespace f4m_14154c510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];
extern "C" const __m128 DAT_143828470;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpStaticCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpStaticCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void getTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_rotation.m_col0.m_quad = _mm_mul_ps(sx, T.m_rotation.m_col0.m_quad);
        out.m_rotation.m_col1.m_quad = _mm_mul_ps(sy, T.m_rotation.m_col1.m_quad);
        out.m_rotation.m_col2.m_quad = _mm_mul_ps(sz, T.m_rotation.m_col2.m_quad);
        out.m_translation.m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.m_translation.m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

class hknpStaticCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };

    template <int FILTER>
    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x14154c510
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<1>(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpStaticCompoundShape& compoundShape = *static_cast<const hknpStaticCompoundShape*>(targetShape);
    ClosestPointsToConvexQuery<1> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.getTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(DAT_143828470, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, DAT_142c630d0);
}
}   // namespace f4m_14154c510

// @f4 0x14154c6b0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<0>   hknpcompoundshapeinternals.h:1228
namespace f4m_14154c6c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];
extern "C" const __m128 DAT_143828470;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpStaticCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpStaticCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void getTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_rotation.m_col0.m_quad = _mm_mul_ps(sx, T.m_rotation.m_col0.m_quad);
        out.m_rotation.m_col1.m_quad = _mm_mul_ps(sy, T.m_rotation.m_col1.m_quad);
        out.m_rotation.m_col2.m_quad = _mm_mul_ps(sz, T.m_rotation.m_col2.m_quad);
        out.m_translation.m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.m_translation.m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

class hknpStaticCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };

    template <int FILTER>
    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x14154c6c0
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<0>(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpStaticCompoundShape& compoundShape = *static_cast<const hknpStaticCompoundShape*>(targetShape);
    ClosestPointsToConvexQuery<0> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.getTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(DAT_143828470, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, DAT_142c630d0);
}
}   // namespace f4m_14154c6c0

// @f4 0x14154c8a0
// hkAllocateStack<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>   hkmemoryrouter.h:370
namespace f4m_14154c8b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[6]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_14154c8b0

// @f4 0x14154c8f0
// hkDeallocateStack<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>   hkmemoryrouter.h:383
namespace f4m_14154c900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class ScrapHeap
{
public:
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* bottom;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

void hkDeallocateStack_f(void* block, int count)
{
    int size = (count * 48 + 127) & ~127;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int alignedSize = (size + 15) & ~15;
    if (size <= heap->maxSize && (char*)block + alignedSize == heap->top && heap->bottom != block)
    {
        heap->top = (char*)block;
        return;
    }
    hkLifoAllocator_slowBlockFree(heap, block, alignedSize);
}
}   // namespace f4m_14154c900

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

// @f4 0x14156f1b0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>   hkcdtreequeriesstacks.inl:61
namespace f4m_14156f1c0 {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap_14156f1c0 {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap_14156f1c0* heap, int size);

enum { DONT_DEALLOCATE = 0x80000000 };

struct ScratchArray_14156f1c0 {
    void* data;
    int zero;
    int capacityFlags;
    void* data2;
    uint32_t count;
};

ScratchArray_14156f1c0* hkcdTreeQueriesStacks_Dynamic_ctor(ScratchArray_14156f1c0* self, int n) {
    self->capacityFlags = 0x80000000;
    uint32_t count = n > 0x40 ? n : 0x40;
    self->data = 0;
    self->zero = 0;
    self->count = count;
    void* mem = 0;
    if (count != 0) {
        ScratchHeap_14156f1c0* heap = (ScratchHeap_14156f1c0*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (count * 0x30 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = hkLifoAllocator_allocateFromNewSlab(heap, bytes);
        }
    }
    self->data = mem;
    self->data2 = mem;
    self->capacityFlags = count | 0x80000000;
    return self;
}
}   // namespace f4m_14156f1c0

// @f4 0x14156f300
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::Tree<hkcdDynamicTree::DynamicStoragePtr>   hkcddynamictree.h:109
namespace f4m_14156f310 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct TreeNode64 { char data[64]; };

struct hkArrayNodes
{
    hkArrayNodes() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(TreeNode64));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    TreeNode64* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynamicTree_14156f310
{
    DynamicTree_14156f310();

    hkArrayNodes m_nodes;       // 0x00
    void* m_firstFree;          // 0x10
    void* m_numLeaves;          // 0x18
    void* m_root;               // 0x20
};

// src: PC_PDB_2019 0x14156f310
DynamicTree_14156f310::DynamicTree_14156f310()
{
    m_firstFree = 0;
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
}
}   // namespace f4m_14156f310

// @f4 0x14156f4d0
// hkArray<hkAabb,hkContainerHeapAllocator>::hkArray<hkAabb,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_14156f4e0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_14156f4e0()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element_14156f4e0 {
    char bytes[0x20];
};

struct Array_14156f4e0 {
    Element_14156f4e0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14156f4e0 (hkArray<hkAabb,hkContainerHeapAllocator>::hkArray<hkAabb,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_14156f4e0* hkArray_ctor(Array_14156f4e0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_14156f4e0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_14156f4e0);
        data = (Element_14156f4e0*)getAllocator_14156f4e0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_14156f4e0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_14156f4e0

// @f4 0x14156f6f0
// hkLocalArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::hkLocalArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>   hklocalarray.h:35
namespace f4m_14156f700 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator_14156f700
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_14156f700* allocator, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkLocalArray_14156f700
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
    void* localMemory;          // 0x10
    int initialCapacity;        // 0x18

    hkLocalArray_14156f700* hkLocalArray_ctor(int n);
};

hkLocalArray_14156f700* hkLocalArray_14156f700::hkLocalArray_ctor(int n)
{
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
    initialCapacity = n;
    data = 0;
    size = 0;
    void* mem = 0;
    if (n != 0)
    {
        hkLifoAllocator_14156f700* a = (hkLifoAllocator_14156f700*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (n * 48 + 127) & ~127;
        char* p = a->cur;
        char* next = p + bytes;
        if (bytes > a->slabSize || next > a->end)
            p = (char*)hkLifoAllocator_allocateFromNewSlab(a, bytes);
        else
            a->cur = next;
        mem = p;
    }
    data = mem;
    localMemory = mem;
    capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return this;
}
}   // namespace f4m_14156f700

// @f4 0x14156fc00
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>::~DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
namespace f4m_14156fc10 {
// hkArray of 64-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void Unk01() = 0;
	virtual void Unk02() = 0;
	virtual void Unk03() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

struct Element64
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
};

struct hkArray64
{
	void hkcdDynamicTree_DefaultDynamicStorage_dtor();

	Element64* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray64::hkcdDynamicTree_DefaultDynamicStorage_dtor()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element64));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fc10

// @f4 0x14156fc60
// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>   hkcdtreequeriesstacks.inl:62
namespace f4m_14156fc70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkLifoAllocator_1415703d0
{
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

struct Element_1415703d0
{
    char bytes[0x30];
};

struct hkLocalArray_1415703d0
{
    Element_1415703d0* data;            // 0x00
    int size;                           // 0x08
    int capacityAndFlags;               // 0x0c
    Element_1415703d0* localMemory;     // 0x10
    int localCapacity;                  // 0x18

    void hkcdTreeQueriesStacks_Dynamic_dtor();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1415703d0* allocator, void* block, int size);

// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6 in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hk)
void hkLocalArray_1415703d0::hkcdTreeQueriesStacks_Dynamic_dtor()
{
    Element_1415703d0* local = localMemory;
    if (local == data)
        size = 0;
    int bytes = (localCapacity * (int)sizeof(Element_1415703d0) + 127) & 0xffffff80;
    hkLifoAllocator_1415703d0* allocator = (hkLifoAllocator_1415703d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        hkLifoAllocator_slowBlockFree(allocator, local, aligned);
    else
        allocator->current = (char*)local;
    int flags = capacityAndFlags;
    size = 0;
    if (flags >= 0) {
        hkContainerAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(data, (flags & 0x3fffffff) * (int)sizeof(Element_1415703d0));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fc70

// @f4 0x14156fd20
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::~DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
namespace f4m_14156fd30 {
class hkMemoryAllocator_14156fd30
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator_14156fd30 hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct Element_14156fd30
{
    char data[0x40];
};

struct hkArray_14156fd30
{
    Element_14156fd30* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void hkcdDynamicTree_DynamicStorage_dtor();
};

// Clears the array and frees its buffer unless it is marked do-not-deallocate.
void hkArray_14156fd30::hkcdDynamicTree_DynamicStorage_dtor()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator_14156fd30& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_14156fd30));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fd30

// @f4 0x14156fd80
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::~DynamicStorage<hkcdStaticTree::Codec3Axis6>   hkcdstatictreestorages.h:32
namespace f4m_14156fd90 {
// The heap allocator's virtual table.  src: RTTI (hkMemoryAllocator)
struct hkAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* allocator, void* p, int numBytes);
};

// The allocator singleton the engine's heap containers use.  src: RTTI (hkContainerHeapAllocator)
struct hkContainerHeapAllocator {
    hkAllocatorVtable* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// The header shared by every hkArray<T>.  src: RTTI (class key)
struct hkArrayBase {
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
};

void hkcdStaticTree_DynamicStorage_dtor(hkArrayBase* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, array->data,
                                      (array->capacityAndFlags & 0x3fffffff) * 6);
        array->data = 0;
        array->capacityAndFlags = 0x80000000;
        return;
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fd90

// @f4 0x14156fe00
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::~Tree<hkcdDynamicTree::DynamicStoragePtr>
namespace f4m_14156fe10 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_Tree_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156fe10

// @f4 0x14156fe60
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::~Tree<hkcdStaticTree::DynamicStorage6>   hkcdstatictree.h:64
namespace f4m_14156fe70 {
// The heap allocator's virtual table.  src: RTTI (hkMemoryAllocator)
struct hkAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* allocator, void* p, int numBytes);
};

// The allocator singleton the engine's heap containers use.  src: RTTI (hkContainerHeapAllocator)
struct hkContainerHeapAllocator {
    hkAllocatorVtable* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// The header shared by every hkArray<T>.  src: RTTI (class key)
struct hkArrayBase {
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
};

void hkcdStaticTree_Tree_dtor(hkArrayBase* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, array->data,
                                      (array->capacityAndFlags & 0x3fffffff) * 6);
        array->data = 0;
        array->capacityAndFlags = 0x80000000;
        return;
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fe70

// @f4 0x14156fec0
// hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator>::~hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14156fed0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor();
};

void BufferStub::hkArray_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_14156fed0

// @f4 0x14156ff20
// hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14156ff30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Triple {
    uint16_t values[3];
};

template <class T>
struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            hkContainerHeapAllocator_s_alloc.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct TripleArray : hkArray<Triple> {
    void hkArray_dtor_2();
};

// Empties the array and releases its storage.
void TripleArray::hkArray_dtor_2() {
    clearAndDeallocate();
}
}   // namespace f4m_14156ff30

// @f4 0x14156ff80
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14156ff90 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_3(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156ff90

// @f4 0x14156ffe0
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,hkContainerHeapAllocat   hkarray.inl:533
namespace f4m_14156fff0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_4(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156fff0

// @f4 0x141570040
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin,hkContainerHeapAllocator   hkarray.inl:533
namespace f4m_141570050 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141570050 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141570050 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry_141570050 {
    ItemList_141570050 items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray_141570050 {
    Entry_141570050* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141570050* Allocator_141570050()
{
    return reinterpret_cast<MemoryAllocator_141570050*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_5(EntryArray_141570050* array)
{
    Entry_141570050* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_141570050& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_141570050()->Free(entry.items.data, (capacity & 0x3fffffff) * 8);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141570050()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141570050

// @f4 0x141570100
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask,hkContainerHeapAllocat   hkarray.inl:533
namespace f4m_141570110 {
// The global heap object. Its first qword is the vtable; slot 4 frees a block.
struct GlobalHeap {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t byteCount);
};
extern GlobalHeap hkContainerHeapAllocator_s_alloc;

// A growable array: data pointer, element count, and capacity. The high bit of the capacity
// marks storage the array does not own.
struct ArrayStorage {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

// Each element is 0x20 bytes and starts with an ArrayStorage of 8-byte items.
struct ArrayEntry {
    ArrayStorage items;
    uint8_t reserved[0x10];
};

// Empties the array, freeing every owned inner block from the last entry down.
void hkArray_dtor_6(ArrayStorage* self)
{
    GlobalHeap* heap = &hkContainerHeapAllocator_s_alloc;
    ArrayEntry* entries = (ArrayEntry*)self->data;
    for (int i = (int)self->size - 1; i >= 0; --i) {
        ArrayStorage* items = &entries[i].items;
        uint32_t capacity = items->capacity;
        items->size = 0;
        if (!(capacity & 0x80000000u)) {
            heap->Free(items->data, (capacity & 0x3fffffffu) * 8);
        }
        items->data = nullptr;
        items->capacity = 0x80000000u;
    }

    uint32_t capacity = self->capacity;
    self->size = 0;
    if (!(capacity & 0x80000000u)) {
        heap->Free(self->data, (capacity & 0x3fffffffu) * 0x20);
    }
    self->data = nullptr;
    self->capacity = 0x80000000u;
}
}   // namespace f4m_141570110

// @f4 0x1415701c0
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1415701d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_7(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415701d0

// @f4 0x141570220
// hkArray<unsigned __int64,hkContainerHeapAllocator>::~hkArray<unsigned __int64,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141570230 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_dtor_8();
};

void BufferStub::hkArray_dtor_8()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141570230

// @f4 0x141570300
// hkInplaceArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,32,hkContainerHeapAllocator>::~hkInplaceArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,32,hk   hkarray.h:389
namespace f4m_141570310 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141570310

// @f4 0x141570360
// hkInplaceArray<unsigned __int64,64,hkContainerHeapAllocator>::~hkInplaceArray<unsigned __int64,64,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141570370 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkInplaceArray_dtor_2();
};

void BufferStub::hkInplaceArray_dtor_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141570370

// @f4 0x1415703c0
// hkLocalArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~hkLocalArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>   hklocalarray.h:54
namespace f4m_1415703d0 {
struct hkLifoAllocator_1415703d0
{
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

struct Element_1415703d0
{
    char bytes[0x30];
};

struct hkLocalArray_1415703d0
{
    Element_1415703d0* data;            // 0x00
    int size;                           // 0x08
    int capacityAndFlags;               // 0x0c
    Element_1415703d0* localMemory;     // 0x10
    int localCapacity;                  // 0x18

    void hkLocalArray_dtor();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator_1415703d0* allocator, void* block, int size);

void hkLocalArray_1415703d0::hkLocalArray_dtor()
{
    Element_1415703d0* local = localMemory;
    if (local == data)
        size = 0;
    int bytes = (localCapacity * (int)sizeof(Element_1415703d0) + 127) & 0xffffff80;
    hkLifoAllocator_1415703d0* allocator = (hkLifoAllocator_1415703d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        hkLifoAllocator_slowBlockFree(allocator, local, aligned);
    else
        allocator->current = (char*)local;
    int flags = capacityAndFlags;
    size = 0;
    if (flags >= 0) {
        hkContainerAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(data, (flags & 0x3fffffff) * (int)sizeof(Element_1415703d0));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415703d0

// @f4 0x141570480
// hkcdStaticTree::DefaultTreeStorage6::~DefaultTreeStorage6   hkcdstatictree.h:306
namespace f4m_141570490 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkcdStaticTree_DefaultTreeStorage6_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141570490

// @f4 0x1415704e0
// hkcdStaticTree::DynamicStorage6::~DynamicStorage6   hkcdstatictreestorages.h:107
namespace f4m_1415704f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkcdStaticTree_DynamicStorage6_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415704f0

// @f4 0x141570540
// hkcdDynamicTree::DynamicStoragePtr::~DynamicStoragePtr
namespace f4m_141570550 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DynamicStoragePtr_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141570550

// @f4 0x1415705a0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::~SAHBin
namespace f4m_1415705b0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void Tree_SAHBin_dtor();
};

void BufferStub::Tree_SAHBin_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1415705b0

// @f4 0x141570600
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::~SAHTask
namespace f4m_141570610 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void Tree_SAHTask_dtor();
};

void BufferStub::Tree_SAHTask_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141570610

// @f4 0x141570770
// hknpStaticCompoundShapeData::~hknpStaticCompoundShapeData
namespace f4m_141570780 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const DAT_142c4a7c0[];

struct HkBaseObject {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hknpStaticCompoundShapeData_dtor(HkBaseObject* object)
{
    int32_t count = object->count;
    object->unk18 = 0;
    if (count >= 0)
    {
        uint32_t entries = static_cast<uint32_t>(count & 0x3fffffff);
        uint32_t bytes = entries * 3 * 2;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(object->data, bytes);
    }
    object->vtable = DAT_142c4a7c0;
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141570780

// @f4 0x1415707e0
// hknpStaticCompoundShapeTree::~hknpStaticCompoundShapeTree
namespace f4m_1415707f0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hknpStaticCompoundShapeTree_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 6);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415707f0

// @f4 0x141570840
// hknpStaticCompoundShapeData::operator new   hknpcompoundshapeinternals.h:55
namespace f4m_141570850 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpStaticCompoundShapeData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141570850

// @f4 0x141570870
// hknpStaticCompoundShapeKeyMask::operator new   hknpstaticcompoundshapeinternals.h:55
namespace f4m_141570880 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hknpStaticCompoundShapeKeyMask_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
}
}   // namespace f4m_141570880

// @f4 0x1415708a0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::operator delete   hkcddynamictree.h:425
namespace f4m_1415708b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Tree_SAHBin_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace f4m_1415708b0

// @f4 0x1415708e0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::operator delete   hkcddynamictree.h:405
namespace f4m_1415708f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Tree_SAHTask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_1415708f0

// @f4 0x141570920
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::operator delete   hknpcompoundshapeinternals.h:368
namespace f4m_141570930 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompoundShapeInternals_ScaleAndTransformCollector_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);
    }
}
}   // namespace f4m_141570930

// @f4 0x141570960
// hknpCompoundShapeInternalsKeyMask::operator delete   hknpcompoundshapeinternals.h:222
namespace f4m_141570970 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompoundShapeInternalsKeyMask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace f4m_141570970

// @f4 0x1415709a0
// hknpCompoundShapeKeyMask::operator delete   hknpcompoundshape.h:205
namespace f4m_1415709b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompoundShapeKeyMask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1415709b0

// @f4 0x1415709e0
// hknpShapeKeyMask::operator delete   hknpshapekeymask.h:18
namespace f4m_1415709f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpShapeKeyMask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace f4m_1415709f0

// @f4 0x141570a20
// hknpStaticCompoundShapeData::operator delete   hknpcompoundshapeinternals.h:55
namespace f4m_141570a30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpStaticCompoundShapeData_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141570a30

// @f4 0x141570a70
// hknpStaticCompoundShapeKeyMask::operator delete   hknpstaticcompoundshapeinternals.h:55
namespace f4m_141570a80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpStaticCompoundShapeKeyMask_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace f4m_141570a80

// @f4 0x141570ab0
// hkArray<unsigned __int64,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141570ac0 {
// Reference: saved FNV hkserverprocesshandler.cpp PtrArray::copyFromArray; target uses global allocator and eight-byte elements.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned __int64* data;int count,capacity;Array& hkArray_op_assign(const Array&);};
Array& Array::hkArray_op_assign(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<unsigned __int64>(n);capacity=n;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_141570ac0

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

// @f4 0x141570d90
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::`scalar deleting destructor'
namespace f4m_141570da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class Allocator_141570da0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t bytes);     // 0x20
};

extern Allocator_141570da0 hkContainerHeapAllocator_s_alloc;

struct ArrayHolder_141570da0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void* Tree_SAHBin_scalar_deleting_destructor(uint32_t flags);

    void* m_data;                       // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    char pad10[0x40 - 0x10];
};

void* ArrayHolder_141570da0::Tree_SAHBin_scalar_deleting_destructor(uint32_t flags)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        Allocator_141570da0& alloc = hkContainerHeapAllocator_s_alloc;
        alloc.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 8);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, 0x40);
    return this;
}
}   // namespace f4m_141570da0

// @f4 0x141570e10
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::`scalar deleting destructor'
namespace f4m_141570e20 {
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

hkArr* target_141570e20(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141570e20

// @f4 0x141570e90
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::`scalar deleting destructor'
namespace f4m_141570ea0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char m_stackState[0x58];
    hkMemoryAllocator* m_heap;
};

// src: reasoned name (scalar deleting destructor of a 0x50-byte Havok object freed to the thread's heap)
hkBaseObject* hkObject50_ScalarDeletingDestructor(hkBaseObject* object, unsigned int flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(object, 0x50);
    }
    return object;
}
}   // namespace f4m_141570ea0

// @f4 0x141570ed0
// hknpCompoundShapeInternalsKeyMask::`scalar deleting destructor'
namespace f4m_141570ee0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompoundShapeInternalsKeyMask_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141570ee0(void* self, uint32_t flags) {
    hknpCompoundShapeInternalsKeyMask_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141570ee0

// @f4 0x141570f20
// hknpCompoundShapeKeyMask::`scalar deleting destructor'
namespace f4m_141570f30 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCompoundShapeKeyMask_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141570f30

// @f4 0x141570f60
// hknpShapeKeyMask::`scalar deleting destructor'
namespace f4m_141570f70 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpShapeKeyMask_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_141570f70

// @f4 0x141571040
// hknpStaticCompoundShapeKeyMask::`scalar deleting destructor'
namespace f4m_141571050 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompoundShapeInternalsKeyMask_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141571050(void* self, uint32_t flags) {
    hknpCompoundShapeInternalsKeyMask_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141571050

// @f4 0x141571110
// hkArrayBase<unsigned __int64>::_append   hkarray.inl:406
namespace f4m_141571120 {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141571120
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy141571120(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571120
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase141571120<T>::_append(hkMemoryAllocator& alloc, const T* a, int numElems)
{
    int newSize = m_size + numElems;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy141571120(m_data + m_size, a, numElems);
    m_size = newSize;
}

template class hkArrayBase141571120<Element141571120>;
}   // namespace f4m_141571120

// @f4 0x1415711b0
// hkArrayBase<hknpShapeKeyMask *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415711c0 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1415711c0

// @f4 0x141571210
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571220 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hkcdStaticTree {
public:
    // class key unknown (no RTTI)
    struct Codec3Axis6 {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkcdStaticTree::Codec3Axis6>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkcdStaticTree::Codec3Axis6)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141571220

// @f4 0x141571260
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571270 {
class MemoryAllocator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(void* buffer, int32_t numBytes);
};

struct Element64
{
    unsigned char unknown000[0x40];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_2(MemoryAllocator& allocator);

    Element64* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_2(MemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.unknown020(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element64));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_141571270

// @f4 0x1415712c0
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415712d0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_3(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_3(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1415712d0

// @f4 0x141571320
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571330 {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    void clear() throw() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
    }
};

struct Entry64 {
    hkArray<uint64_t> items;
    uint64_t extra0;
    uint64_t extra1;
    uint64_t extra2;
    uint64_t extra3;
    uint64_t extra4;
    uint64_t extra5;
};

void hkArrayBase_clearAndDeallocate_4(hkArray<Entry64>* array, hkMemoryAllocator* allocator) throw()
{
    Entry64* base = array->data;
    for (int32_t i = array->size - 1; i >= 0; --i) {
        base[i].~Entry64();
    }
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        allocator->bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * sizeof(Entry64));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141571330

// @f4 0x1415713f0
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571400 {
// src: PC_PDB_2019 0x141571400 (twin 0x141571400)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_141571400 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141571400 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t f[2];

    ~Elem_141571400() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141571400*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 8);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141571400 {
    Elem_141571400* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_5(hkMemoryAllocator_141571400& alloc) {
        Elem_141571400* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141571400();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141571400)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141571400(hkArrayBase_141571400* a, hkMemoryAllocator_141571400& alloc) {
    a->hkArrayBase_clearAndDeallocate_5(alloc);
}
}   // namespace f4m_141571400

// @f4 0x1415714c0
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415714d0 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_6(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_6(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_1415714d0

// @f4 0x141571510
// hkArrayBase<unsigned __int64>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141571520 {
typedef void* Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_7(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_7(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141571520

// @f4 0x141571570
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_expandBy   hkarray.inl:351
namespace f4m_141571580 {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* hkArrayBase_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::hkArrayBase_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_141571580

// @f4 0x1415715e0
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_expandBy   hkarray.inl:351
namespace f4m_1415715f0 {
// src: reasoned name
struct Element40 {
    char unknown00[0x40];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData40 {
    Element40* data;
    int size;
    int capacity;

    Element40* hkArrayBase_expandBy_2(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element40* ArrayData40::hkArrayBase_expandBy_2(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element40));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_1415715f0

// @f4 0x141571650
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_expandOne   hkarray.inl:361
namespace f4m_141571660 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141571660

// @f4 0x1415716a0
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::_expandOne   hkarray.inl:361
namespace f4m_1415716b0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_2(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1415716b0

// @f4 0x1415716f0
// hkArrayBase<unsigned __int64>::_pushBack   hkarray.inl:274
namespace f4m_141571700 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141571700

// @f4 0x141571740
// hkArrayBase<hknpShapeKeyMask *>::_reserve   hkarray.inl:76
namespace f4m_141571750 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571750

// @f4 0x141571790
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::_reserve   hkarray.inl:76
namespace f4m_1415717a0 {
// A hash slot filled in by the insertion helper.
struct HashSlot
{
    uint32_t value;
};

// The table whose live-entry count sits at 0x0C.
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

// Looks up a proportional hash slot, inserting or clearing it as needed.
HashSlot* hkArrayBase_reserve_2(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 6);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1415717a0

// @f4 0x1415717e0
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_reserve   hkarray.inl:76
namespace f4m_1415717f0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415717f0

// @f4 0x141571830
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::_reserve   hkarray.inl:76
namespace f4m_141571840 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571840

// @f4 0x141571880
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::_reserve   hkarray.inl:76
namespace f4m_141571890 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_5(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571890

// @f4 0x1415718d0
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::_reserve   hkarray.inl:76
namespace f4m_1415718e0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_6(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415718e0

// @f4 0x141571920
// hkArrayBase<unsigned __int64>::_reserve   hkarray.inl:76
namespace f4m_141571930 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_7(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571930

// @f4 0x141571970
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::_reserveExactly   hkarray.inl:65
namespace f4m_141571980 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141571980

// @f4 0x1415719d0
// hkArrayBase<unsigned int>::_setSize   hkarray.inl:319
namespace f4m_1415719e0 {
// src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill) for a 4-byte element): reserves max(n, twice the capacity)
// through hkArrayUtil::_reserve when needed, fills the new elements with the given value, and sets the size to n.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element1415719e0
{
    char data[0x4];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct1415719e0(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1415719e0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1415719e0<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct1415719e0(m_data + m_size, n - m_size, fill);
    m_size = n;
}

template class hkArrayBase1415719e0<Element1415719e0>;
}   // namespace f4m_1415719e0

// @f4 0x141571a60
// hkArrayBase<hknpShapeKeyMask *>::_setSize   hkarray.inl:319
namespace f4m_141571a70 {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void hkArrayBase_setSize(PointerArray* array, ArrayAllocator* allocator, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace f4m_141571a70

// @f4 0x141571af0
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::_setSize   hkarray.inl:310
namespace f4m_141571b00 {
// src: Havok (hkArrayBase<T>::_setSize for a 6-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141571b00
{
    char data[0x6];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141571b00
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141571b00<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141571b00<Element141571b00>;
}   // namespace f4m_141571b00

// @f4 0x141571b50
// hkArrayBase<unsigned __int64>::_setSize   hkarray.inl:319
namespace f4m_141571b60 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

extern void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

struct hkPointerArray141571b60
{
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n, void* const& fill);
};

// src: reasoned name (Havok hkArrayBase::_setSize for an 8-byte element: grow, then fill the new slots)
void hkPointerArray141571b60::_setSize(hkMemoryAllocator& alloc, int n, void* const& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 8);
    }
    int count = n - m_size;
    void** dst = m_data + m_size;
    for (int i = 0; i < count; i++)
        dst[i] = fill;
    m_size = n;
}
}   // namespace f4m_141571b60

// @f4 0x141571d20
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::addHit   hknpcompoundshapeinternals.h:412
namespace f4m_141571d30 {
// src: PC_PDB_2019 0x141571d30

class hkTransformf;

class hkVector4f
{
public:
    __m128 m_quad;

    inline void mul(hkVector4f const& a)
    {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    inline void _setTransformedPos(hkTransformf const& t, hkVector4f const& v);
    inline void _setRotatedDir(hkTransformf const& t, hkVector4f const& v);
    inline void normalize();
};

class hkTransformf
{
public:
    hkVector4f m_rotation[3];   // col0, col1, col2
    hkVector4f m_translation;
};

extern __m128 hkMath_hkSse_floatThree;    // 1.5  (rsqrt Newton constant)
extern __m128 hkMath_hkSse_floatHalf;    // 0.5  (rsqrt Newton constant)

struct hknpCollisionResult;

class hknpCollisionQueryCollector
{
public:
    virtual void v0() = 0;                     // slot 0
    virtual void v1() = 0;                     // slot 1
    virtual void v2() = 0;                     // slot 2
    virtual void addHit(hknpCollisionResult const& hit) = 0;  // slot 3

    void* m_field8;                            // 0x08..0x10
    hkVector4f m_field10;                      // 0x10..0x20
};

struct hknpCollisionResult
{
    hkVector4f m_position;     // 0x00
    hkVector4f m_normal;       // 0x10
    float m_fraction;          // 0x20
    float m_fraction_pad;      // 0x24
    unsigned char m_queryBodyInfo[16]; // 0x28..0x38
    unsigned char m_queryBodyInfo2[8]; // 0x38..0x40
    unsigned char m_hitBodyInfo[24];   // 0x40..0x58
    int m_queryType;           // 0x58
    int m_queryType2;          // 0x5c
};

class hknpStaticCompoundShapeInternals
{
};

void hkVector4f::_setTransformedPos(hkTransformf const& t, hkVector4f const& v)
{
    __m128 vy = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 vx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 vz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, t.m_rotation[1].m_quad),
                                             _mm_mul_ps(vx, t.m_rotation[0].m_quad)),
                                   _mm_mul_ps(vz, t.m_rotation[2].m_quad)),
                        t.m_translation.m_quad);
}

void hkVector4f::_setRotatedDir(hkTransformf const& t, hkVector4f const& v)
{
    __m128 vy = _mm_shuffle_ps(v.m_quad, v.m_quad, 0x55);
    __m128 vx = _mm_shuffle_ps(v.m_quad, v.m_quad, 0);
    __m128 vz = _mm_shuffle_ps(v.m_quad, v.m_quad, 0xaa);
    m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vy, t.m_rotation[1].m_quad),
                                   _mm_mul_ps(vx, t.m_rotation[0].m_quad)),
                        _mm_mul_ps(vz, t.m_rotation[2].m_quad));
}

void hkVector4f::normalize()
{
    __m128 n2 = _mm_mul_ps(m_quad, m_quad);
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(n2, n2, 0x55), _mm_shuffle_ps(n2, n2, 0)), _mm_shuffle_ps(n2, n2, 0xaa));
    __m128 r = _mm_rsqrt_ps(len2);
    r = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(len2, r), r)), _mm_mul_ps(r, hkMath_hkSse_floatHalf));
    m_quad = _mm_mul_ps(m_quad, r);
}

template <class TR>
class hknpCompoundShapeInternals
{
public:
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;                    // 0x20
        hkVector4f m_invScale;                 // 0x30
        hkTransformf const* m_transform;       // 0x40
        hknpCollisionQueryCollector* m_childCollector; // 0x48

        virtual void addHit(hknpCollisionResult const& flippedHit);
    };
};

template <class TR>
void hknpCompoundShapeInternals<TR>::ScaleAndTransformCollector::addHit(hknpCollisionResult const& flippedHit)
{
    hknpCollisionResult hit = flippedHit;
    hit.m_position.mul(m_scale);
    hit.m_position._setTransformedPos(*m_transform, hit.m_position);
    hit.m_normal.mul(m_invScale);
    hit.m_normal._setRotatedDir(*m_transform, hit.m_normal);
    hit.m_normal.normalize();
    m_childCollector->addHit(hit);
    m_field10.m_quad = m_childCollector->m_field10.m_quad;
}

template class hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>;
}   // namespace f4m_141571d30

// @f4 0x141571e30
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::allocateNode   hkcddynamictreestorages.h:190
namespace f4m_141571e40 {
struct PoolEntry {
    int64_t next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct GrowTag {
    uint64_t unk00;
};

// A pool of 64-byte entries chained into a free list by index.
struct EntryPool {
    PoolEntry* entries;
    uint64_t unk08;
    int64_t freeHead;
};

void hkcdDynamicTree_DynamicStorage_reserveNodes(EntryPool* pool, GrowTag* tag, uint32_t count);

// Takes a free entry index, growing the pool first when none is free.
int64_t hkcdDynamicTree_DynamicStorage_allocateNode(EntryPool* pool) {
    if (!pool->freeHead) {
        GrowTag tag;
        hkcdDynamicTree_DynamicStorage_reserveNodes(pool, &tag, 1);
    }
    int64_t head = pool->freeHead;
    pool->freeHead = pool->entries[static_cast<int32_t>(head)].next;
    return head;
}
}   // namespace f4m_141571e40

// @f4 0x141571e90
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::LeafIndexCollector::append   hkcdstatictree.h:129
namespace f4m_141571ea0 {
struct Array
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct Container
{
    Array* array;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, Array* array, int entrySize);

void Tree_LeafIndexCollector_append(Container* object, void* owner, uint32_t value)
{
    Array* array = object->array;
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(uint32_t));
    array->entries[array->count++] = value;
}
}   // namespace f4m_141571ea0

// @f4 0x141571f60
// hknpCompoundShapeInternalsKeyMask::calcSize   hknpcompoundshapeinternals.h:326
namespace f4m_141571f70 {
struct Obj_141571f70
{
    int hknpCompoundShapeInternalsKeyMask_calcSize();
};

int Obj_141571f70::hknpCompoundShapeInternalsKeyMask_calcSize()
{
    return 0x30;
}
}   // namespace f4m_141571f70

// @f4 0x141571f70
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::clear   hkcdstatictreestorages.h:38
namespace f4m_141571f80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkcdStaticTree_DynamicStorage_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141571f80

// @f4 0x141571f80
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::clear   hkcddynamictree.h:126
namespace f4m_141571f90 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern uint64_t hkContainerHeapAllocator_s_alloc[];

namespace hkcdDynamicTree {

struct DynamicStoragePtr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint64_t m_firstFree;
};

template <typename Storage>
struct Tree : public Storage {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned __int64 m_root;

    void clear();
};

// src: PC_PDB_2019 0x141571f90
template <>
void Tree<DynamicStoragePtr>::clear() {
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000u);
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
}

}
}   // namespace f4m_141571f90

// @f4 0x141572050
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::clear   hkarray.inl:90
namespace f4m_141572060 {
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
    // src: PC_PDB_2019 0x141572060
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

    template<typename DynamicStoragePtrAGE>
    struct Tree : public DynamicStoragePtrAGE
    {
        typedef typename DynamicStoragePtrAGE::Index Index;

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

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::clear();
}   // namespace f4m_141572060

// @f4 0x1415720f0
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::clear   hkarray.inl:90
namespace f4m_141572100 {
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
    // src: PC_PDB_2019 0x141572100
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

    template<typename DynamicStoragePtrAGE>
    struct Tree : public DynamicStoragePtrAGE
    {
        typedef typename DynamicStoragePtrAGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            Index                                    unk10;
            Index                                    unk18;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::clear();
}   // namespace f4m_141572100

// @f4 0x1415721b0
// hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1415721c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415721c0)

struct hkMemoryAllocator_1415721c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1415721c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415721c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415721c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415721c0<Elem_1415721c0>;
}   // namespace f4m_1415721c0

// @f4 0x141572210
// hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572220 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdStaticTree { struct Codec3Axis6 { uint8_t m_xyz[3]; uint8_t m_data; uint16_t m_pad; }; }

// src: PC_PDB_2019 0x141572220
template <>
void hkArray<hkcdStaticTree::Codec3Axis6, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->clear();
    releaseMemory();
}
}   // namespace f4m_141572220

// @f4 0x141572270
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572280 {
// src: PC_PDB_2019 0x140060630 (twin 0x141572280)

struct hkMemoryAllocator_141572280 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141572280 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141572280 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141572280*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141572280<Elem_141572280>;
}   // namespace f4m_141572280

// @f4 0x1415722d0
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1415722e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415722e0)

struct hkMemoryAllocator_1415722e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1415722e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1415722e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415722e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415722e0<Elem_1415722e0>;
}   // namespace f4m_1415722e0

// @f4 0x141572330
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572340 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141572340 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141572340 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry_141572340 {
    ItemList_141572340 items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray_141572340 {
    Entry_141572340* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator_141572340* Allocator_141572340()
{
    return reinterpret_cast<MemoryAllocator_141572340*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate(EntryArray_141572340* array)
{
    Entry_141572340* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_141572340& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_141572340()->Free(entry.items.data, (capacity & 0x3fffffff) * 8);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141572340()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141572340

// @f4 0x1415723f0
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572400 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct SAHTask { hkArray<uint64_t, hkContainerHeapAllocator> m_nodes; uint64_t m_a, m_b; };
};
}
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask DSAHTask;

// src: PC_PDB_2019 0x141572400
template <>
void hkArray<DSAHTask, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141572400

// @f4 0x1415724b0
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1415724c0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415724c0)

struct hkMemoryAllocator_1415724c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1415724c0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415724c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415724c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415724c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415724c0<Elem_1415724c0>;
}   // namespace f4m_1415724c0

// @f4 0x141572510
// hkArray<unsigned __int64,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141572520 {
// src: PC_PDB_2019 0x140060630 (twin 0x141572520)

struct hkMemoryAllocator_141572520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141572520 {
    uint64_t f;
};

template <typename T>
struct hkArray_141572520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141572520*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141572520<Elem_141572520>;
}   // namespace f4m_141572520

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

// @f4 0x141572620
// hknpCompoundShapeInternalsKeyMask::commitChanges   hknpcompoundshapeinternals.h:295
namespace f4m_141572630 {
class hknpCompoundShapeInternalsKeyMask
{
public:
    virtual bool commitChanges();
};

// src: PC_PDB_2019 0x141572630
bool hknpCompoundShapeInternalsKeyMask::commitChanges()
{
    return false;
}
}   // namespace f4m_141572630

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

// @f4 0x1415727f0
// hkArrayBase<unsigned __int64>::copyFromArray   hkarray.inl:119
namespace f4m_141572800 {
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& hkArrayBase_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_copyFromArray(Allocator& allocator,const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)allocator.Free(data,(capacity&0x3fffffff)*8);int bytes=other.count*8;data=(unsigned __int64*)allocator.AllocBytes(&bytes);capacity=bytes/8;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_141572800

// @f4 0x1415729b0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::exchange   hkcddynamictreestorages.h:146
namespace f4m_1415729c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkArray_swap();

void hkcdDynamicTree_DynamicStorage_exchange(Object* apThis, Arg1* apArg1)
{
	hkArray_swap();
	unsigned __int64 v0 = apArg1->u10;
	unsigned __int64 v1 = apThis->u10;
	apThis->u10 = v0;
	apArg1->u10 = v1;
}
}   // namespace f4m_1415729c0

// @f4 0x1415729e0
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_1415729f0 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1415729f0 (struct hkcdDynamicTree::CodecRawUlong * hkArray<struct hkcdDynamicTree::CodecRawUlong,struct hkContainerHeapAllocator>::expandBy(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        uint8_t unknown000[0x40];
    };
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldsize = m_size;
    _reserve(alloc, m_size + n);
    m_size += n;
    return m_data + oldsize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T* expandBy(int n);
};

template <typename T, typename Allocator>
T* hkArray<T, Allocator>::expandBy(int n)
{
    return hkArrayBase<T>::_expandBy(AllocatorType().get(this), n);
}

template hkcdDynamicTree::CodecRawUlong* hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_1415729f0

// @f4 0x141572a50
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,hkContainerHeapAllocator>::expandBy   hkarray.h:352
namespace f4m_141572a60 {
struct hkArray_141572a60 {
    char* data;                  // 0x00
    int32_t size;                // 0x08
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, hkArray_141572a60* self, int newCapacity, int elemSize);

char* hkArray_expandBy(hkArray_141572a60* self, int count)
{
    int oldSize = self->size;
    int needed = oldSize + count;
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < needed)
    {
        int grown = capacity * 2;
        int newCapacity = needed < grown ? grown : needed;
        uint32_t result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 0x40);
    }
    self->size += count;
    return self->data + (int64_t)oldSize * 0x40;
}
}   // namespace f4m_141572a60

// @f4 0x141572b30
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141572b40 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141572b40

// @f4 0x141572b80
// hkArray<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141572b90 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_2(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_141572b90

// @f4 0x141572bd0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren   hkcdstatictree.inl:263
namespace f4m_141572be0 {
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren(const NodeContext&, NodeContext*, bool) const
// src: PC_PDB_2019 0x141572be0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage6, Codec3Axis, Codec3Axis6, Slot and NodeContext: their members and
//      layouts; the unpack and getDelta bodies are read from the game's code, no header of them is shipped)

// v_mask (Codec3Axis::v_mask, the 4-bit mask) has no name in the symbol map: its address is the placeholder below.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: m_xyz, the static unpack)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        /// the children's boxes: A takes the high nibbles of its three bytes, B the same of its own; the squared nibble
        /// scales the parent's extent
        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4 extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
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

    struct Codec3Axis6 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint16 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
    };

    struct DynamicStorage6Base
    {
        const Codec3Axis6* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis6, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage6 : public DynamicStorage6Base
    {
    };

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis6* m_node;
        };

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

        hkAabb m_domain;
    };
}

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
    children[0].m_node = getNode(children[0].m_index, useCache);
    children[1].m_node = getNode(children[1].m_index, useCache);
    hkcdStaticTree::Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}   // namespace f4m_141572be0

// @f4 0x141572ec0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::getHits   hknpcompoundshapeinternals.h:407
namespace f4m_141572ed0 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits: calls virtual function 6 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141572ed0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_141572ed0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141572ed0* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits();
};

void Object_141572ed0::hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits()
{
    inner->Unk06();
}
}   // namespace f4m_141572ed0

// @f4 0x141572ed0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getIndex   hkcddynamictree.h:267
namespace f4m_141572ee0 {
// One 0x40-byte entry of the array below (its contents are not known here).
struct ArrayEntry_141572ee0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// An array whose entries start at the pointer at +0x0.
struct EntryArray_141572ee0
{
	ArrayEntry_141572ee0* m_entries;  // 00

	__int64 hkcdDynamicTree_Tree_getIndex(const ArrayEntry_141572ee0* a_entry) const;
};

// Index of an entry from its address.
__int64 EntryArray_141572ee0::hkcdDynamicTree_Tree_getIndex(const ArrayEntry_141572ee0* a_entry) const
{
	return a_entry - m_entries;
}
}   // namespace f4m_141572ee0

// @f4 0x141572ee0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<1>::getInstance   hknpcompoundshapeinternals.h:500
namespace f4m_141572ef0 {
// src: reasoned; a 128-byte entry
struct Entry_141572ef0 {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table_141572ef0 {
    char unk00[0x60];
    Entry_141572ef0* entries;  // 60
};

struct Handle_141572ef0 {
    Table_141572ef0* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table. Name unknown.
Entry_141572ef0* hknpCompoundShapeInternals_Accessor_getInstance(const Handle_141572ef0* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace f4m_141572ef0

// @f4 0x141572ef0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>::getInstance   hknpcompoundshapeinternals.h:500
namespace f4m_141572f00 {
// src: reasoned; a 128-byte entry
struct Entry_141572f00 {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table_141572f00 {
    char unk00[0x60];
    Entry_141572f00* entries;  // 60
};

struct Handle_141572f00 {
    Table_141572f00* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table (a second accessor). Name unknown.
Entry_141572f00* hknpCompoundShapeInternals_Accessor_getInstance_2(const Handle_141572f00* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace f4m_141572f00

// @f4 0x141572f00
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<1>::getInstanceMask   hknpcompoundshapeinternals.h:529
namespace f4m_141572f10 {
// src: reasoned layout: a pointer array at +0x10
struct List_141572f10 {
    void* unk00;    // 00
    void* unk08;    // 08
    void** items;   // 10
};

struct Owner_141572f10 {
    void* unk00;           // 00
    List_141572f10* list;  // 08
};

// src: reasoned; item i of the owned list, or null without a list. Name unknown.
void* hknpCompoundShapeInternals_Accessor_getInstanceMask(const Owner_141572f10* owner, int i)
{
    List_141572f10* list = owner->list;
    if (list) {
        return list->items[i];
    }
    return 0;
}
}   // namespace f4m_141572f10

// @f4 0x141572f20
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>::getInstanceMask   hknpcompoundshapeinternals.h:529
namespace f4m_141572f30 {
int hknpCompoundShapeInternals_Accessor_getInstanceMask_2()
{
    return 0;
}
}   // namespace f4m_141572f30

// @f4 0x141572f30
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::getNode   hkcdstatictreestorages.h:65
namespace f4m_141572f40 {
struct Entry6 {
    uint8_t bytes[6];
};

struct Holder {
    Entry6* entries;
};

// Returns the entry at `index` from the holder's contiguous entry array.
Entry6* hkcdStaticTree_DynamicStorage_getNode(Holder* holder, int index) {
    return holder->entries + index;
}
}   // namespace f4m_141572f40

// @f4 0x141572f40
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::getNode   hkcdstatictreestorages.h:51
namespace f4m_141572f50 {
// src: reasoned; a 6-byte entry of three 16-bit values
struct Entry_141572f50 {
    unsigned short a;
    unsigned short b;
    unsigned short c;
};

struct Table_141572f50 {
    Entry_141572f50* entries;  // 00
};

// src: reasoned; address of entry i. Name unknown.
Entry_141572f50* hkcdStaticTree_DynamicStorage_getNode_2(const Table_141572f50* table, int i)
{
    return &table->entries[i];
}
}   // namespace f4m_141572f50

// @f4 0x141572f50
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getNode   hkcddynamictree.h:264
namespace f4m_141572f60 {
struct Item_141572f60
{
    uint8_t unk00[0x40];
};

struct Object_141572f60
{
    Item_141572f60* hkcdDynamicTree_Tree_getNode(uint64_t index) const;

    Item_141572f60* items; // 0x00
};

// The address of the item at the index.
Item_141572f60* Object_141572f60::hkcdDynamicTree_Tree_getNode(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_141572f60

// @f4 0x141572f60
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getNode   hkcddynamictree.inl:1570
namespace f4m_141572f70 {
struct Item_141572f70
{
    uint8_t unk00[0x40];
};

struct Object_141572f70
{
    Item_141572f70* hkcdDynamicTree_Tree_getNode_2(uint64_t index) const;

    Item_141572f70* items; // 0x00
};

// The address of the item at the index.
Item_141572f70* Object_141572f70::hkcdDynamicTree_Tree_getNode_2(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_141572f70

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

// @f4 0x141573080
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::getNumHits   hknpcompoundshapeinternals.h:402
namespace f4m_141573090 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits: calls virtual function 5 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141573090 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_141573090 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141573090* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits();
};

void Object_141573090::hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits()
{
    inner->Unk05();
}
}   // namespace f4m_141573090

// @f4 0x141573090
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::getNumNodes   hkcdstatictreestorages.h:41
namespace f4m_1415730a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdStaticTree_DynamicStorage_getNumNodes(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730a0

// @f4 0x1415730a0
// hkcdDynamicTree::CodecRaw<unsigned __int64>::getParent   hkcddynamictreecodecs.h:52
namespace f4m_1415730b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* hkcdDynamicTree_CodecRaw_getParent(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1415730b0

// @f4 0x1415730b0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::getRoot   hkcdstatictree.h:97
namespace f4m_1415730c0 {
// src: reasoned; a stub that reports no value.
int hkcdStaticTree_Tree_getRoot()
{
    return 0;
}
}   // namespace f4m_1415730c0

// @f4 0x1415730c0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::getSize   hkcdtreequeriesstacks.inl:67
namespace f4m_1415730d0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdTreeQueriesStacks_Dynamic_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730d0

// @f4 0x1415730d0
// hkArrayBase<hknpShapeKeyMask *>::getSize   hkarray.inl:41
namespace f4m_1415730e0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730e0

// @f4 0x1415730e0
// hkArrayBase<hkcdStaticTree::Codec3Axis6>::getSize   hkarray.inl:41
namespace f4m_1415730f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1415730f0

// @f4 0x1415730f0
// hkArrayBase<hkcdDynamicTree::CodecRawUlong>::getSize   hkarray.inl:41
namespace f4m_141573100 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573100

// @f4 0x141573100
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>::getSize   hkarray.inl:41
namespace f4m_141573110 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_4(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573110

// @f4 0x141573110
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::getSize   hkarray.inl:41
namespace f4m_141573120 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_5(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573120

// @f4 0x141573120
// hkArrayBase<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::getSize   hkarray.inl:41
namespace f4m_141573130 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_6(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573130

// @f4 0x141573130
// hkArrayBase<unsigned __int64>::getSize   hkarray.inl:41
namespace f4m_141573140 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_7(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141573140

// @f4 0x141573140
// hknpStaticCompoundShapeInternals::getTree   hknpstaticcompoundshapeinternals.h:40
namespace f4m_141573150 {
// hknpStaticCompoundShapeInternals_getTree: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_141573150 {
    uint64_t unk00;  // 00
};

struct Inner_141573150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_141573150 part;  // 10
};

struct Object_141573150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_141573150* inner;  // C0

    Part_141573150* hknpStaticCompoundShapeInternals_getTree();
};

Part_141573150* Object_141573150::hknpStaticCompoundShapeInternals_getTree()
{
    return &inner->part;
}
}   // namespace f4m_141573150

// @f4 0x141573150
// hknpStaticCompoundShapeInternals::getTree   hknpstaticcompoundshapeinternals.h:47
namespace f4m_141573160 {
// hknpStaticCompoundShapeInternals_getTree_2: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_141573160 {
    uint64_t unk00;  // 00
};

struct Inner_141573160 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_141573160 part;  // 10
};

struct Object_141573160 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_141573160* inner;  // C0

    Part_141573160* hknpStaticCompoundShapeInternals_getTree_2();
};

Part_141573160* Object_141573160::hknpStaticCompoundShapeInternals_getTree_2()
{
    return &inner->part;
}
}   // namespace f4m_141573160

// @f4 0x141573160
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::hasHit   hknpcompoundshapeinternals.h:397
namespace f4m_141573170 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit: calls virtual function 4 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141573170 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_141573170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141573170* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit();
};

void Object_141573170::hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit()
{
    inner->Unk04();
}
}   // namespace f4m_141573170

// @f4 0x141573170
// hkcdDynamicTree::CodecRaw<unsigned __int64>::include   hkcddynamictreecodecs.h:57
namespace f4m_141573180 {
// src: reasoned; an axis-aligned box as two SSE vectors (min, max)
struct Box_141573180 {
    __m128 minimum;  // 00
    __m128 maximum;  // 10
};

// src: reasoned; grows the box to include the other box. Name unknown.
void hkcdDynamicTree_CodecRaw_include(Box_141573180* box, const Box_141573180* other)
{
    __m128 lo = box->minimum;
    __m128 hi = box->maximum;
    box->minimum = _mm_min_ps(lo, other->minimum);
    box->maximum = _mm_max_ps(hi, other->maximum);
}
}   // namespace f4m_141573180

// @f4 0x141573190
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask::init   hkcddynamictree.h:409
namespace f4m_1415731a0 {
struct SlotStore
{
    long long unk00;
    long long unk08;
    void*     payload;
    int       flags;
};

void Tree_SAHTask_init(SlotStore* self, void* payload, int flags)
{
    self->payload = payload;
    self->flags = flags;
}
}   // namespace f4m_1415731a0

// @f4 0x1415731a0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::init   hknpcompoundshapeinternals.h:378
namespace f4m_1415731b0 {
uint32_t hknpCompoundShapeInternals_ScaleAndTransformCollector_init(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg3));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg4));
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value3);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg5 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    return value7;
}
}   // namespace f4m_1415731b0

// @f4 0x1415731d0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hkArray<unsigned int,hkContainerHeapAllocator> >::initialize   hknpcompoundshapeinternals.h:560
namespace f4m_1415731e0 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_1415731e0

// @f4 0x141573210
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1,hknpCollisionQueryCollector>::initialize   hknpcompoundshapeinternals.h:560
namespace f4m_141573220 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_141573220

// @f4 0x141573250
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hkArray<unsigned int,hkContainerHeapAllocator> >::initialize   hknpcompoundshapeinternals.h:560
namespace f4m_141573260 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_3(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_3(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_141573260

// @f4 0x141573290
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0,hknpCollisionQueryCollector>::initialize   hknpcompoundshapeinternals.h:560
namespace f4m_1415732a0 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_4(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_4(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_1415732a0

// @f4 0x1415732d0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<1>::initialize   hknpcompoundshapeinternals.h:506
namespace f4m_1415732e0 {
struct Object_1415732e0
{
    void hknpCompoundShapeInternals_Accessor_initialize(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_1415732e0::hknpCompoundShapeInternals_Accessor_initialize(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_1415732e0

// @f4 0x1415732e0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::Accessor<0>::initialize   hknpcompoundshapeinternals.h:506
namespace f4m_1415732f0 {
struct Object_1415732f0
{
    void hknpCompoundShapeInternals_Accessor_initialize_2(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_1415732f0::hknpCompoundShapeInternals_Accessor_initialize_2(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_1415732f0

// @f4 0x1415732f0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1>::initialize   hknpcompoundshapeinternals.h:979
namespace f4m_141573300 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
};

class hknpBody;
class hknpShape;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpClosestPointsQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
class hknpStaticCompoundShape;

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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpStaticCompoundShapeInternals;

template <class INTERNALS>
struct hknpCompoundShapeInternals {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector);
    };
};

// src: PC_PDB_2019 0x141573300
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1>::initialize(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpStaticCompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    Accessor<1>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_queryToTarget = queryToTarget;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
}
}   // namespace f4m_141573300

// @f4 0x141573370
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0>::initialize   hknpcompoundshapeinternals.h:979
namespace f4m_141573380 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
};

class hknpBody;
class hknpShape;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpClosestPointsQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
class hknpStaticCompoundShape;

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
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpStaticCompoundShapeInternals;

template <class INTERNALS>
struct hknpCompoundShapeInternals {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector);
    };
};

// src: PC_PDB_2019 0x141573380
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0>::initialize(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpStaticCompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    Accessor<0>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_queryToTarget = queryToTarget;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
}
}   // namespace f4m_141573380

// @f4 0x1415733f0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1>::initialize   hknpcompoundshapeinternals.h:671
namespace f4m_141573400 {
void hknpCompoundShapeInternals_RayCast_initialize(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace f4m_141573400

// @f4 0x141573430
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>::initialize   hknpcompoundshapeinternals.h:671
namespace f4m_141573440 {
void hknpCompoundShapeInternals_RayCast_initialize_2(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace f4m_141573440

// @f4 0x141573470
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>::initialize   hknpcompoundshapeinternals.h:823
namespace f4m_141573480 {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void hknpCompoundShapeInternals_ShapeCast_initialize(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace f4m_141573480

// @f4 0x1415734d0
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>::initialize   hknpcompoundshapeinternals.h:823
namespace f4m_1415734e0 {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void hknpCompoundShapeInternals_ShapeCast_initialize_2(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace f4m_1415734e0

// @f4 0x141573530
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::initializeRootContext   hkcdstatictree.inl:254
namespace f4m_141573540 {
struct FUN_141573540_Out
{
    __m128   first;  // 0x00
    __m128   second; // 0x10
    uint32_t count;  // 0x20
    uint8_t  unk24[0xc];
    void*    owner;  // 0x30
};

// Reasoned: fills the output with the two vectors (0x10, 0x20) and the owner (0x00).
struct FUN_141573540_Object
{
    void hkcdStaticTree_Tree_initializeRootContext(FUN_141573540_Out* out) const;

    void*   owner;  // 0x00
    uint8_t unk08[8];
    __m128  first;  // 0x10
    __m128  second; // 0x20
};

void FUN_141573540_Object::hkcdStaticTree_Tree_initializeRootContext(FUN_141573540_Out* out) const
{
    out->first = first;
    out->second = second;
    void* o = owner;
    out->count = 0;
    out->owner = o;
}
}   // namespace f4m_141573540

// @f4 0x141573550
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::internalIndex   hkcddynamictree.inl:1629
namespace f4m_141573560 {
// src: reasoned; a 64-byte entry with a key at +0x30
struct Entry_141573560 {
    char unk00[0x30];
    void* key;          // 30
    char unk38[8];
};

struct Table_141573560 {
    Entry_141573560* entries;  // 00
};

// src: reasoned; true when entry i holds the key. Name unknown.
int hkcdDynamicTree_Tree_internalIndex(const Table_141573560* table, unsigned long long i, void* key)
{
    return table->entries[i].key == key;
}
}   // namespace f4m_141573560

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

// @f4 0x141573a20
// hknpCompoundShapeInternalsKeyMask::isInstanceEnabled   hknpcompoundshapeinternals.h:320
namespace f4m_141573a30 {
// src: PC_PDB_2019 0x141573a30

unsigned int hknpCompoundShapeInternalsKeyMask_isInstanceEnabled(void const* pThis, int aInstanceId)
{
    char const* pBytes = (char const*)pThis;
    void* pShape = *(void**)(pBytes + 8);
    unsigned int const* pMask = *(unsigned int const**)(pBytes + 0x20);
    char* pData = *(char**)((char*)pShape + 0x60);

    __int64 const iOffset = (__int64)(short)aInstanceId * 0x80;
    int iValue = *(int*)(pData + iOffset + 0x3c);
    iValue &= 0xC0FFFFFF;

    __int64 const iWord = (__int64)(iValue / 32);
    int const iBit = iValue % 32;
    return (pMask[iWord] >> iBit) & 1;
}
}   // namespace f4m_141573a30

// @f4 0x141573a70
// hkcdDynamicTree::CodecRaw<unsigned __int64>::isInternal   hkcddynamictreecodecs.h:55
namespace f4m_141573a80 {
// src: PC_PDB_2019 0x141573a80  unsigned int hkcdDynamicTree::CodecRaw<unsigned __int64>::isInternal() const
struct hkcdDynamicTree_CodecRaw_isInternal
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int hkcdDynamicTree_CodecRaw_isInternal::get() const
{
    return value;
}
}   // namespace f4m_141573a80

// @f4 0x141573a80
// hkcdStaticTree::Codec3Axis6::isInternal   hkcdstatictreecodecs.h:255
namespace f4m_141573a90 {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};


int hkcdStaticTree_Codec3Axis6_isInternal(Object* apArg1)
{
    return apArg1->m3 & 0x80;
}
}   // namespace f4m_141573a90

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

// @f4 0x141573c60
// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::popBack   hkarray.inl:266
namespace f4m_141573c70 {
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
    struct DynamicStoragePtr
    {
    };

    template <class Storage>
    class Tree
    {
    public:
        struct SAHTask
        {
            hkArray<void*, DynamicStoragePtr> m_children;
            char m_padding[16];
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

// src: PC_PDB_2019 0x141573c70
template <>
void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::popBack(int numToRemove)
{
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask SAHTask;
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove);
    m_size -= numToRemove;
}
}   // namespace f4m_141573c70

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

// @f4 0x1415752e0
// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::push   hkcdtreequeriesstacks.inl:64
namespace f4m_1415752f0 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkcdTreeQueriesStacks_Dynamic_push(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1415752f0

// @f4 0x141575330
// hkArray<unsigned __int64,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141575340 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141575340

// @f4 0x141577650
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::rebuildSAH   hkcddynamictree.inl:344
namespace f4m_141577660 {
// hkcdDynamicTree_Tree_rebuildSAH: runs the request against the target; reports success (1) when it produced a
// result, otherwise, when option bit 1 is set, resets the state, and reports failure (0).

struct RequestResult
{
    unsigned int value;
};

struct RequestRunner
{
    RequestResult hkcdDynamicTree_Tree_rebuildSAH(unsigned int a_options, unsigned int a_arg1, unsigned int a_arg2);
    void hkcdDynamicTree_Tree_rebuildBranchSAH(RequestResult* a_out, void* a_target, bool a_flag, unsigned int a_arg1,
                       unsigned int a_arg2);
    void hkcdDynamicTree_Tree_compactIndices();

    unsigned char pad00[0x20];
    void* target;
};

RequestResult RequestRunner::hkcdDynamicTree_Tree_rebuildSAH(unsigned int a_options, unsigned int a_arg1, unsigned int a_arg2)
{
    RequestResult inner;
    hkcdDynamicTree_Tree_rebuildBranchSAH(&inner, target, static_cast<unsigned char>(a_options) & 1, a_arg1, a_arg2);
    RequestResult result;
    if (inner.value != 0) {
        result.value = 1;
        return result;
    }
    if (a_options & 2) {
        hkcdDynamicTree_Tree_compactIndices();
    }
    result.value = 0;
    return result;
}
}   // namespace f4m_141577660

// @f4 0x1415776e0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::releaseAll   hkcddynamictreestorages.h:147
namespace f4m_1415776f0 {
class ScrapAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

struct ScrapArray {
    void hkcdDynamicTree_DynamicStorage_releaseAll();

    void* data;
    uint32_t size;
    int32_t capacity;
    void* unk10;
};

// Empties the array and returns its 64-byte elements to the scrap allocator.
void ScrapArray::hkcdDynamicTree_DynamicStorage_releaseAll() {
    size = 0;
    int32_t current = capacity;
    if (current >= 0) {
        uint32_t count = current & 0x3fffffff;
        reinterpret_cast<ScrapAllocator*>(&hkContainerHeapAllocator_s_alloc)->Deallocate(data, count * 64);
    }
    data = 0;
    capacity = 0x80000000;
    unk10 = 0;
}
}   // namespace f4m_1415776f0

// @f4 0x1415777b0
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1415777c0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415777c0

// @f4 0x141577810
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141577820 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_2(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141577820

// @f4 0x141577870
// hkArray<unsigned __int64,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141577880 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_3(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141577880

// @f4 0x1415778d0
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1415778e0 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserveExactly(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1415778e0

// @f4 0x141577920
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::reserveLeaves   hkcddynamictreestorages.h:150
namespace f4m_141577930 {
void hkcdDynamicTree_DynamicStorage_reserveNodes(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes(object, result, count * 2);
    return result;
}
}   // namespace f4m_141577930

// @f4 0x141577940
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::reserveNodes   hkcddynamictreestorages.h:152
namespace f4m_141577950 {
void hkString_memSet(void* destination, int value, int byteCount); // src: reasoned hkMemUtil::memSet

namespace hkcdDynamicTree
{
    struct AnisotropicMetric;

    struct __declspec(align(16)) CodecRawUlong
    {
        typedef hkUlong Index;
        union {
            Index m_nextFreeNode;
            float m_min[4];
        };
        float m_max[4];
        Index m_parent;
        Index m_children[2];
    };

    template <class Codec>
    class NodeArray : public hkArray<Codec, hkContainerHeapAllocator>
    {
    public:
        __forceinline void expandAndClear(int count)
        {
            const int oldSize = this->m_size;
            const int requestedSize = this->m_size + count;
            const int capacity = this->getCapacity();
            if (capacity < requestedSize) {
                const int doubledCapacity = capacity * 2;
                const int newCapacity = requestedSize < doubledCapacity ? doubledCapacity : requestedSize;
                hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, this, newCapacity, sizeof(Codec));
            }
            this->m_size += count;
            hkString_memSet(this->m_data + oldSize, 0, (this->m_size - oldSize) * sizeof(Codec));
        }
    };

    template <int Mode, class Metric, class Codec>
    class DynamicStorage
    {
    public:
        hkResult reserveNodes(int additionalNodes);

    private:
        NodeArray<Codec> m_nodes;
        typename Codec::Index m_firstFreeNode;
    };

    // src: PC_PDB_2019
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, CodecRawUlong>::reserveNodes(int additionalNodes)
    {
        if (additionalNodes) {
            const int firstNewNode = hkMath::max2(1, m_nodes.getSize());
            if (m_nodes.reserve(additionalNodes + 1 + m_nodes.getSize()) != HK_SUCCESS) {
                return HK_FAILURE;
            }

            m_nodes.expandAndClear(m_nodes.getCapacity() - m_nodes.getSize());

            const hkLong lastNewNode = static_cast<hkLong>(m_nodes.getSize() - 1);
            const hkLong firstNode = firstNewNode;
            hkLong node = firstNode;
            if (node <= lastNewNode) {
                int nextNode = firstNewNode + 1;
                do {
                    m_nodes.begin()[node].m_nextFreeNode =
                        node < lastNewNode ? static_cast<hkLong>(nextNode) : m_firstFreeNode;
                    ++node;
                    ++nextNode;
                } while (node <= lastNewNode);
            }
            m_firstFreeNode = firstNode;
        }
        return HK_SUCCESS;
    }
}
}   // namespace f4m_141577950

// @f4 0x141577a80
// hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>::reserveNodes   hkcdstatictreestorages.h:44
namespace f4m_141577a90 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141577a90 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141577a90 {
    uint8_t unk00[6];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141577a90
template <>
void hkArray<Elem_141577a90, Alloc_141577a90>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141577a90::get(), this, newCap, static_cast<int>(sizeof(Elem_141577a90)));
    }
    m_size = n;
}
}   // namespace f4m_141577a90

// @f4 0x141577b10
// hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ScaleAndTransformCollector::reset   hknpcompoundshapeinternals.h:392
namespace f4m_141577b20 {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_reset: calls virtual function 2 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_141577b20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_141577b20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_141577b20* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_reset();
};

void Object_141577b20::hknpCompoundShapeInternals_ScaleAndTransformCollector_reset()
{
    inner->Unk02();
}
}   // namespace f4m_141577b20

// @f4 0x141577b20
// hkcdStaticTree::Filtering<1>::set   hkcdstatictree.inl:325
namespace f4m_141577b30 {
void hkcdStaticTree_Filtering_set(uint32_t* bits, int index, uint32_t value)
{
    int wordIndex = index / 32;
    int bitIndex = index % 32;
    uint32_t mask = 1u << bitIndex;
    bits[wordIndex] = (bits[wordIndex] & ~mask) | (value << bitIndex);
}
}   // namespace f4m_141577b30

// @f4 0x141577b60
// hkcdDynamicTree::CodecRaw<unsigned __int64>::setAabb   hkcddynamictreecodecs.h:36
namespace f4m_141577b70 {
void hkcdDynamicTree_CodecRaw_setAabb(__m128 *destination, const __m128 *source) {
  __m128 first = source[0];
  destination[0] = first;
  __m128 second = source[1];
  destination[1] = second;
}
}   // namespace f4m_141577b70

// @f4 0x141577b70
// hkIntVector::setAnd   hksseintvector.inl:646
namespace f4m_141577b80 {
// src: reasoned; bitwise AND of two 128-bit values into *result. Name unknown.
void hkIntVector_setAnd(__m128i* result, const __m128i* a, const __m128i* b)
{
    *result = _mm_and_si128(*a, *b);
}
}   // namespace f4m_141577b80

// @f4 0x141577b80
// hkcdDynamicTree::CodecRaw<unsigned __int64>::setChild   hkcddynamictreecodecs.h:39
namespace f4m_141577b90 {
// src: reasoned - assigns an indexed 64-bit slot after five leading slots.
void SetIndexedSlot(unsigned __int64* values, int index, unsigned __int64 value)
{
    values[static_cast<__int64>(index) + 5] = value;
}
}   // namespace f4m_141577b90

// @f4 0x141577b90
// hkIntVector::setCombineHead8To16   hksseintvector.inl:1666
namespace f4m_141577ba0 {
// Reasoned: interleaves the low bytes of two 128-bit values.
struct FUN_141577ba0_Vector
{
    void hkIntVector_setCombineHead8To16(const FUN_141577ba0_Vector& a, const FUN_141577ba0_Vector& b);
    __m128i value;
};

void FUN_141577ba0_Vector::hkIntVector_setCombineHead8To16(const FUN_141577ba0_Vector& a, const FUN_141577ba0_Vector& b)
{
    value = _mm_unpacklo_epi8(b.value, a.value);
}
}   // namespace f4m_141577ba0

// @f4 0x141577ba0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::setContextFromSlot   hkcdstatictree.inl:274
namespace f4m_141577bb0 {
// The array descriptor holds a fixed 32-byte header, an element count and a
// pointer to the element storage.
struct ArrayView {
    __m128 header0;
    __m128 header1;
    int32_t count;
    uint32_t field24;
    uint64_t field28;
    unsigned char* elements;
};

struct ArrayOwner {
    unsigned char* storage;
};

// Copies a source descriptor into a destination and points the destination at
// the corresponding run of six-byte elements in the owner's storage.
void hkcdStaticTree_Tree_setContextFromSlot(ArrayOwner* owner, const ArrayView* src, ArrayView* dst)
{
    dst->count = src->count;
    int64_t offset = src->count;
    dst->elements = owner->storage + offset * 6;
    dst->header0 = src->header0;
    dst->header1 = src->header1;
}
}   // namespace f4m_141577bb0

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

// @f4 0x141577c00
// hkIntVector::setMergeHead8   hksseintvector.inl:899
namespace f4m_141577c10 {
struct hkIntVector
{
	__m128i m_quad;
	void setMergeHead8(const hkIntVector *a, const hkIntVector *b); // src: PDB 1.10.155
};

void hkIntVector::setMergeHead8(const hkIntVector *a, const hkIntVector *b)
{
	this->m_quad = _mm_unpacklo_epi8(a->m_quad, b->m_quad);
}
}   // namespace f4m_141577c10

// @f4 0x141577c10
// hkcdDynamicTree::CodecRaw<unsigned __int64>::setParent   hkcddynamictreecodecs.h:53
namespace f4m_141577c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void hkcdDynamicTree_CodecRaw_setParent(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_141577c20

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

// @f4 0x141577cc0
// hkArray<unsigned int,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141577cd0 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    // src: PC_PDB_2019 0x141577cd0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<unsigned int, hkContainerHeapAllocator>::setSize(int n, unsigned int const& fill);
}   // namespace f4m_141577cd0

// @f4 0x141577d60
// hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141577d70 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpShapeKeyMask;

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
    // src: PC_PDB_2019 0x141577d70
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator>::setSize(int n, hknpShapeKeyMask* const& fill);
}   // namespace f4m_141577d70

// @f4 0x141577e00
// hkArray<hkcdStaticTree::Codec3Axis6,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141577e10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141577e10 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141577e10 {
    uint8_t unk00[6];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141577e10
template <>
void hkArray<Elem_141577e10, Alloc_141577e10>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141577e10::get(), this, newCap, static_cast<int>(sizeof(Elem_141577e10)));
    }
    m_size = n;
}
}   // namespace f4m_141577e10

// @f4 0x141577e60
// hkArray<unsigned __int64,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141577e70 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void setSize(int size, const T& fill);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
typedef unsigned __int64 CState;

// src: PC_PDB_2019 0x141577e70
template <>
void hkArray<CState, hkContainerHeapAllocator>::setSize(int size, const CState& fill) {
    reserve(size);
    const int numToFill = size - m_size;
    CState* dst = m_data + m_size;
    for (int i = 0; i < numToFill; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace f4m_141577e70

// @f4 0x141577f40
// hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141577f50 {
// src: PC_PDB_2019 0x141577f50
// Base layout of the container: data pointer, size, capacity (16 bytes).
struct ArrBase
{
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
};

void hkArray_swap(ArrBase* this_, ArrBase* a)
{
    unsigned __int64 d = this_->unk00;
    this_->unk00 = a->unk00;
    a->unk00 = d;

    unsigned int c = this_->unk08;
    this_->unk08 = a->unk08;
    a->unk08 = c;

    unsigned int s = this_->unk0c;
    this_->unk0c = a->unk0c;
    a->unk0c = s;
}
}   // namespace f4m_141577f50

// @f4 0x141577f70
// hkArray<unsigned __int64,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141577f80 {
void hkArray_swap_2(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_141577f80

// @f4 0x141577fa0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>::tryAllocateNode   hkcddynamictreestorages.h:201
namespace f4m_141577fb0 {
extern uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes(uint64_t, uint64_t, uint64_t);

int64_t hkcdDynamicTree_DynamicStorage_tryAllocateNode(int64_t *argument1,int *argument2)
{
  int value1;
  int64_t value2;
  int *value3;
  uint8_t buffer8 [8];

  if (argument1[2] == 0) {
    value3 = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes((uint64_t)(argument1), (uint64_t)(buffer8), (uint64_t)(1));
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
  argument1[2] = *(int64_t *)((int64_t)(int)value2 * 0x40 + *argument1);
  return value2;
}
}   // namespace f4m_141577fb0

// @f4 0x141578010
// hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin,hkContainerHeapAllocator>::trySetSize   hkarray.h:350
namespace f4m_141578020 {
typedef uint16_t hkUint16;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }

    // hkContainerTempAllocator::s_alloc
    static Allocator hkContainerTempAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};



template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        destruct(m_data + n, m_size - n);
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    __forceinline hkArray(const hkArray& a) : hkArrayBase<T>()
    {
        int n = a.getSize();
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::copy(p, a.m_data, size);
    }

    __forceinline ~hkArray() { releaseMemory(); }

    __forceinline void releaseMemory()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get(this).bufFree(this->m_data, this->getCapacity() * int(sizeof(T)));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n unless the reserve fails; returns the reserve result.
    // src: PC_PDB_2019 0x141578020
    hkResult trySetSize(int n)
    {
        hkResult res = this->_reserve(Allocator::get(this), n);
        if (res.m_enum != HK_SUCCESS)
            return res;
        hkArrayBase<T>::destruct(this->m_data + n, this->m_size - n);
        hkArrayBase<T>::construct(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
        return res;
    }
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template<typename T, typename Allocator>
class hkArray;

class hkcdDynamicTree
{
public:
    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename STORAGE>
    struct Tree
    {
        // Stand-in layout: an index list followed by 48 bytes of plain data (not in the pack).
        struct SAHBin
        {
            hkArray<typename STORAGE::Index, hkContainerHeapAllocator> unk00;
            hkVector4f unk10;
            hkVector4f unk20;
            hkVector4f unk30;
        };
    };
};

template hkResult hkArray<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin, hkContainerHeapAllocator>::trySetSize(int n);
}   // namespace f4m_141578020

// @f4 0x141578150
// hkcdStaticTree::Codec3Axis::unpack   hkcdstatictreecodecs.h:74
namespace f4m_141578160 {
namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA,
	                   hkAabb& aabbOutB);
};
}

// src: PC_PDB_2019 0x141578160
void hkcdStaticTree::Codec3Axis::unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB,
                                        hkAabb& aabbOutA, hkAabb& aabbOutB)
{
	hkVector4f extent;
	extent.setSub(parent.m_max, parent.m_min);
	{
		hkVector4f scale;
		scale.m_quad = _mm_set1_ps(1.0f / 226.0f);
		extent.mul(scale);
	}

	hkIntVector bitsA;
	bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(childA.m_xyz));
	bitsA.setSplit8To32(bitsA);

	hkIntVector bitsB;
	bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(childB.m_xyz));
	bitsB.setSplit8To32(bitsB);

	hkIntVector mask;
	mask.m_quad = _mm_set_epi32(0, 0x0f, 0x0f, 0x0f);

	hkIntVector iminA_i;
	iminA_i.setShiftRight32<4>(bitsA);
	hkIntVector imaxA_i;
	imaxA_i.setAnd(bitsA, mask);

	hkVector4f iminA;
	iminA_i.convertS32ToF32(iminA);
	hkVector4f imaxA;
	imaxA_i.convertS32ToF32(imaxA);
	iminA.mul(iminA);
	imaxA.mul(imaxA);

	hkIntVector iminB_i;
	iminB_i.setShiftRight32<4>(bitsB);
	hkIntVector imaxB_i;
	imaxB_i.setAnd(bitsB, mask);

	hkVector4f iminB;
	iminB_i.convertS32ToF32(iminB);
	hkVector4f imaxB;
	imaxB_i.convertS32ToF32(imaxB);
	iminB.mul(iminB);
	imaxB.mul(imaxB);

	aabbOutA.m_min.setAddMul(parent.m_min, iminA, extent);
	aabbOutA.m_max.setSubMul(parent.m_max, imaxA, extent);
	aabbOutB.m_min.setAddMul(parent.m_min, iminB, extent);
	aabbOutB.m_max.setSubMul(parent.m_max, imaxB, extent);
}
}   // namespace f4m_141578160
