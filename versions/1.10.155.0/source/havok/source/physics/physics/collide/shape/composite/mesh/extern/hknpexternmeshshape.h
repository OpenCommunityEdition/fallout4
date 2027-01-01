#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
    virtual bool isMutable() const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpExternMeshShapeGeometry(hkFinishLoadedObjectFlag);
    hknpExternMeshShapeGeometry();
    virtual ~hknpExternMeshShapeGeometry();
    static const hkInternalClassMember Members[0];
};

class hknpExternMeshShape : public hknpCompositeShape {
public:
    enum RebuildFlagsEnum {
        REBUILD_USE_DOUBLE_BUFFERING = 1,
        REBUILD_REFIT_ONLY,
    };
    typedef hkFlags<hknpExternMeshShape::RebuildFlagsEnum, unsigned int> RebuildFlags;
    static hknpExternMeshShapeData * buildBoundingVolume(const hknpExternMeshShapeGeometry * geometry, bool optimizeForSpeed, float triangleDegeneracyTolerance, hkArray<int, hkContainerHeapAllocator> * degenerateTrianglesOut);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpExternMeshShape(hkFinishLoadedObjectFlag);
    hknpExternMeshShape(const hknpExternMeshShapeGeometry *, const hknpExternMeshShapeData *);
    hknpExternMeshShape(const hknpExternMeshShapeGeometry *, bool, float);
    virtual ~hknpExternMeshShape();
    int getTriangleIndex(unsigned int) const;
    const hknpExternMeshShapeGeometry * getGeometry() const;
    const hknpExternMeshShapeData * getBoundingVolumeData() const;
    bool isEmpty() const;
    hkResult rebuild(hkFlags<hknpExternMeshShape::RebuildFlagsEnum, unsigned int> flags, float degenerateTriangleTolerance);
    void swapRebuildBuffers();
    virtual hknpShapeType::Enum getType() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int calcSize() const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig & config) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * hits, hkAabb * nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
    virtual void castRayImpl(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    static void castShapeImpl(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
protected:
    void init(const hknpExternMeshShapeGeometry *, const hknpExternMeshShapeData *);
    void getAabb(hkAabb * aabb) const;
public:
    static const hkInternalClassMember Members[0];
protected:
    const hknpExternMeshShapeGeometry * m_geometry;  // 0x60
    const hknpExternMeshShapeData * m_boundingVolumeData;  // 0x68
};
