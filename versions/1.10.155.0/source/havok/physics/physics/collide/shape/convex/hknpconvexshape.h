#pragma once
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpConvexShape;
struct hkContainerHeapAllocator;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hkStridedVertices;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;
namespace hkcdGsk { struct Cache; }

class hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BuildConfig);
        BuildConfig();
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces;
        hkBool m_buildMassProperties;
        hknpShape::MassConfig m_massConfig;
        hkTransformf *m_extraTransform;
        unsigned int m_sizeOfBaseClass;
        unsigned int m_maxNumVertices;
        hkBool m_checkForDegenerateFaces;
        hkBool m_verbose;
    };
    typedef unsigned char VertexIndex;
    static hknpConvexShape *createFromVertices(const hkStridedVertices &, float, const BuildConfig &);
    static hknpConvexShape *createFromIndexedVertices(const hkVector4f *, const unsigned short *, int, float, const BuildConfig &);
    static hknpConvexShape *createFromHalfExtents(const hkVector4f &, float, const BuildConfig &);
    static hknpConvexShape *createFromAabb(const hkAabb &, float, const BuildConfig &);
    static hknpConvexShape *createFromCylinder(const hkVector4f &, int, float, const BuildConfig &);
    static hknpConvexShape *createInPlace(int numVertices, float radius, unsigned char *buffer, int bufferSize, int sizeOfBaseClass);
    HK_DECLARE_CLASS_ALLOCATOR(hknpConvexShape);
    static const hkClass &staticClass();
private:
    hknpConvexShape(const hknpConvexShape &);
protected:
    hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass);
public:
    hknpConvexShape(hkFinishLoadedObjectFlag);
    const hkRelArray<hkcdVertex> &getVertices() const { return m_vertices; }
    hkRelArray<hkcdVertex> &accessVertices() { return m_vertices; }
    void calcAabbNoRadius(const hkTransformf &transform, hkAabb &aabbOut) const;
    void calcAabbNoRadius(hkAabb &aabbOut) const;
    void getSupportingVertexRef(const hkVector4f &, hkcdVertex &) const;
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::CONVEX; }
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int calcSize() const;
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f &direction, hkcdVertex *svOut) const;
    virtual void convertVertexIdsToVertices(const unsigned char *ids, int numIds, hkcdVertex *verticesOut) const;
    virtual int getNumberOfFaces() const { return 0; }
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getSupportingFace(const hkVector4f &, const hkVector4f &, const hkcdGsk::Cache *, bool, unsigned int, hkVector4f &, int &) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, const hknpShape::GetShapeKeysConfig &) const;
    virtual int getLeafShapes(const unsigned int *, int, hknpShapeCollector *) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    virtual void buildMassProperties(const hknpShape::MassConfig &, hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &, hkGeometry *) const;
protected:
    void init(int numVertices, float radius, int sizeOfBaseClass);
public:
    static int calcConvexShapeSize(int numVertices, int sizeOfBaseClass);
protected:
    static void *allocateConvexShape(int numVertices, int sizeOfBaseClass, int &shapeSizeOut);
private:
    void operator=(const hknpConvexShape &);
public:
    static const hkInternalClassMember Members[];
protected:
    hkRelArray<hkcdVertex> m_vertices;
};

#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.inl"
