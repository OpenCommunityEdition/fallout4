#pragma once
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpCollisionQueryCollector;
class hknpCompressedMeshShapeCinfo;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpCompressedMeshShapeData;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompressedMeshShape);
    static const hkClass &staticClass();
    hknpCompressedMeshShape(hkFinishLoadedObjectFlag);
    hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo &);
    virtual ~hknpCompressedMeshShape();
    int getNumTriangles() const;
    int getNumConvexShapes() const;
    void optimizeForSpeed(bool enable);
    bool isOptimizedForSpeed() const;
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::COMPRESSED_MESH; }
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int calcSize() const;
    virtual hknpShapeKeyMask *createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int *shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig &config) const;
    virtual int getLeafShapes(const unsigned int *keys, int numKeys, hknpShapeCollector *collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *hits, hkAabb *nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> *hits, hkAabb *nmpInOut) const;
    virtual void castRayImpl(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &config, hkGeometry *geometryOut) const;
    static void castShapeImpl(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
    unsigned int getPrimitiveKey(unsigned int shapeKey) const;
    int getNumPrimitiveKeys() const;
    unsigned int isTriangleInterior(unsigned int primitiveKey) const;
    unsigned int isTrianglePartOfQuad(unsigned int primitiveKey) const;
protected:
    void buildInternalData(const hknpCompressedMeshShapeCinfo &cInfo);
    void mergeCoplanarTriangles(float tolerance);
    void flagInteriorTriangles(float);
    const hkAabb &getAabb() const;
    void computeRuntimeInfo();
public:
    static const hkInternalClassMember Members[];
protected:
    hknpCompressedMeshShapeData *m_data;
    hkBitField m_quadIsFlat;
    hkBitField m_triangleIsInterior;
    int m_numTriangles;
    int m_numConvexShapes;
};

#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.inl"
