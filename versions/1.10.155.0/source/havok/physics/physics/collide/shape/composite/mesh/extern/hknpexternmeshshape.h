#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hknpCollisionQueryCollector;
class hknpExternMeshShapeGeometry;
class hknpShapeSignals;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpExternMeshShapeData;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;
template <class T, class U> class hkFlags;

class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int, hkVector4f *) const = 0;
    virtual unsigned short getTriangleShapeTag(int) const = 0;
    virtual bool isMutable() const { return false; }
    HK_DECLARE_CLASS_ALLOCATOR(hknpExternMeshShapeGeometry);
    static const hkClass &staticClass();
    hknpExternMeshShapeGeometry(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpExternMeshShapeGeometry();
    virtual ~hknpExternMeshShapeGeometry() {}
    static const hkInternalClassMember Members[];
};

class hknpExternMeshShape : public hknpCompositeShape {
public:
    enum RebuildFlagsEnum {
        REBUILD_USE_DOUBLE_BUFFERING = 1,
        REBUILD_REFIT_ONLY,
    };
    typedef hkFlags<RebuildFlagsEnum, unsigned int> RebuildFlags;
    static hknpExternMeshShapeData *buildBoundingVolume(const hknpExternMeshShapeGeometry *geometry, bool optimizeForSpeed, float triangleDegeneracyTolerance, hkArray<int, hkContainerHeapAllocator> *degenerateTrianglesOut);
    HK_DECLARE_CLASS_ALLOCATOR(hknpExternMeshShape);
    static const hkClass &staticClass();
    hknpExternMeshShape(hkFinishLoadedObjectFlag);
    hknpExternMeshShape(const hknpExternMeshShapeGeometry *, const hknpExternMeshShapeData *);
    hknpExternMeshShape(const hknpExternMeshShapeGeometry *, bool, float);
    virtual ~hknpExternMeshShape();
    int getTriangleIndex(unsigned int) const;
    const hknpExternMeshShapeGeometry *getGeometry() const { return m_geometry; }
    const hknpExternMeshShapeData *getBoundingVolumeData() const { return m_boundingVolumeData; }
    bool isEmpty() const;
    hkResult rebuild(hkFlags<RebuildFlagsEnum, unsigned int> flags, float degenerateTriangleTolerance);
    void swapRebuildBuffers();
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::EXTERN_MESH; }
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int calcSize() const;
    virtual hknpShapeSignals *getMutationSignals();
    virtual int getShapeKeys(unsigned int *shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig &config) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *hits, hkAabb *nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> *hits, hkAabb *nmpInOut) const;
    virtual void castRayImpl(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    static void castShapeImpl(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
protected:
    void init(const hknpExternMeshShapeGeometry *, const hknpExternMeshShapeData *);
    void getAabb(hkAabb *aabb) const;
public:
    static const hkInternalClassMember Members[];
protected:
    const hknpExternMeshShapeGeometry *m_geometry;
    const hknpExternMeshShapeData *m_boundingVolumeData;
};
