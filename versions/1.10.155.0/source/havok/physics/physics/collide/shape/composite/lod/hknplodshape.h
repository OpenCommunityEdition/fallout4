#pragma once
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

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
        float m_maxDistance;
        float m_maxShrink;
        float m_minTriangleEdgeRatio;
        hkBool m_protectOpenEdges;
        hkBool m_protectMaterialBoundaries;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpLodCompressedMeshShapeCinfo);
    hknpLodCompressedMeshShapeCinfo(const hkGeometry &);
    LevelOfDetailConfig &getLevel0Config();
    LevelOfDetailConfig &addLevelOfDetail();
    const hkGeometry *m_geometry;
    hkArray<LevelOfDetailConfig, hkContainerHeapAllocator> m_levelOfDetailConfigs;
};

class hknpLodShape : public hknpCompositeShape {
public:
    struct LevelOfDetailInfo {
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        float m_maxDistance;
        float m_maxShrink;
    };
    static hknpLodShape *createLodShapeFromGeometry(const hknpLodCompressedMeshShapeCinfo &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpLodShape);
    static const hkClass &staticClass();
    hknpLodShape(hkFinishLoadedObjectFlag);
    hknpLodShape(const hkArray<hknpShape *, hkContainerHeapAllocator> &, const hkArray<LevelOfDetailInfo, hkContainerHeapAllocator> &);
    virtual ~hknpLodShape();
    const hknpShape *resolveLod(int levelOfDetail, hknpShapeQueryInfo *queryInfo) const {
        const int level = hkMath::min2(levelOfDetail, m_numLevelsOfDetail - 1);
        queryInfo->m_shapeKeyPath.appendSubKey(level, m_numShapeKeyBits);
        return getLodSubShape(level);
    }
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
    const hknpShape *getLodSubShape(int levelOfDetail) const { return m_shapes[levelOfDetail]; }
public:
    static const hkInternalClassMember Members[];
    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    const hknpShape *m_shapes[8];
    unsigned int m_shapesMemorySizes[8];
    int m_indexCurrentShapeOnSpu;
    const hknpShape *m_currentShapePpuAddress;
    hkAabb m_maximumAabb;
};
