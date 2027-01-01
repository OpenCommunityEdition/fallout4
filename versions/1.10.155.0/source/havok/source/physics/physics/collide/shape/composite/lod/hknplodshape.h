#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpCollisionQueryCollector;
class hknpLodCompressedMeshShapeCinfo;
class hknpLodShape;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T, class U> class hkArray;

class hknpLodCompressedMeshShapeCinfo {
public:
    struct LevelOfDetailConfig {
        LevelOfDetailConfig();
        float m_maxDistance;  // 0x0
        float m_maxShrink;  // 0x4
        float m_minTriangleEdgeRatio;  // 0x8
        hkBool m_protectOpenEdges;  // 0xc
        hkBool m_protectMaterialBoundaries;  // 0xd
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpLodCompressedMeshShapeCinfo(const hkGeometry &);
    hknpLodCompressedMeshShapeCinfo::LevelOfDetailConfig & getLevel0Config();
    hknpLodCompressedMeshShapeCinfo::LevelOfDetailConfig & addLevelOfDetail();
    const hkGeometry * m_geometry;  // 0x0
    hkArray<hknpLodCompressedMeshShapeCinfo::LevelOfDetailConfig, hkContainerHeapAllocator> m_levelOfDetailConfigs;  // 0x8
};

class hknpLodShape : public hknpCompositeShape {
public:
    struct LevelOfDetailInfo {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        float m_maxDistance;  // 0x0
        float m_maxShrink;  // 0x4
    };
    static hknpLodShape * createLodShapeFromGeometry(const hknpLodCompressedMeshShapeCinfo &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpLodShape(hkFinishLoadedObjectFlag);
    hknpLodShape(const hkArray<hknpShape *, hkContainerHeapAllocator> &, const hkArray<hknpLodShape::LevelOfDetailInfo, hkContainerHeapAllocator> &);
    virtual ~hknpLodShape();
    const hknpShape * resolveLod(int levelOfDetail, hknpShapeQueryInfo * queryInfo) const;
    virtual hknpShapeType::Enum getType() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int calcSize() const;
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
protected:
    const hknpShape * getLodSubShape(int levelOfDetail) const;
public:
    static const hkInternalClassMember Members[0];
    int m_numLevelsOfDetail;  // 0x60
    hknpLodShape::LevelOfDetailInfo m_infos[8];  // 0x64
    const hknpShape * m_shapes[8];  // 0xa8
    unsigned int m_shapesMemorySizes[8];  // 0xe8
    int m_indexCurrentShapeOnSpu;  // 0x108
    const hknpShape * m_currentShapePpuAddress;  // 0x110
    hkAabb m_maximumAabb;  // 0x120
};
