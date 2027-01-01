#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpShapeSignals;
struct hkContainerHeapAllocator;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T, class U> class hkArray;
namespace hkcdGsk { struct Cache; }

class hknpDecoratorShape : public hknpShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDecoratorShape(hkFinishLoadedObjectFlag);
    hknpDecoratorShape(const hknpShape *);
    const hknpShape * getCoreShape() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex * getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(const unsigned char *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const hknpShape::SdfQuery &, hknpShape::SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &) const;
    virtual hknpShapeKeyMask * createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
    static const hkInternalClassMember Members[0];
    const hknpShape * m_coreShape;  // 0x30
    int m_coreShapeSize;  // 0x38
};
