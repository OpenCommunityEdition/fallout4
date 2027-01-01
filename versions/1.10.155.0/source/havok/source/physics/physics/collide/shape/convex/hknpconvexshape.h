#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        BuildConfig();
        float m_simplificationTolerance;  // 0x0
        hkBool m_shrinkByRadius;  // 0x4
        float m_featurePreservationFactor;  // 0x8
        hkBool m_buildFaces;  // 0xc
        hkBool m_buildMassProperties;  // 0xd
        hknpShape::MassConfig m_massConfig;  // 0x10
        hkTransformf * m_extraTransform;  // 0x20
        unsigned int m_sizeOfBaseClass;  // 0x28
        unsigned int m_maxNumVertices;  // 0x2c
        hkBool m_checkForDegenerateFaces;  // 0x30
        hkBool m_verbose;  // 0x31
    };
    typedef unsigned char VertexIndex;
    static hknpConvexShape * createFromVertices(const hkStridedVertices &, float, const hknpConvexShape::BuildConfig &);
    static hknpConvexShape * createFromIndexedVertices(const hkVector4f *, const unsigned short *, int, float, const hknpConvexShape::BuildConfig &);
    static hknpConvexShape * createFromHalfExtents(const hkVector4f &, float, const hknpConvexShape::BuildConfig &);
    static hknpConvexShape * createFromAabb(const hkAabb &, float, const hknpConvexShape::BuildConfig &);
    static hknpConvexShape * createFromCylinder(const hkVector4f &, int, float, const hknpConvexShape::BuildConfig &);
    static hknpConvexShape * createInPlace(int numVertices, float radius, unsigned char * buffer, int bufferSize, int sizeOfBaseClass);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    hknpConvexShape(const hknpConvexShape &);
protected:
    hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass);
public:
    hknpConvexShape(hkFinishLoadedObjectFlag);
    const hkRelArray<hkcdVertex> & getVertices() const;
    hkRelArray<hkcdVertex> & accessVertices();
    void calcAabbNoRadius(const hkTransformf & transform, hkAabb & aabbOut) const;
    void calcAabbNoRadius(hkAabb &) const;
    void getSupportingVertexRef(const hkVector4f &, hkcdVertex &) const;
    virtual hknpShapeType::Enum getType() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual int calcSize() const;
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex * getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(const hkVector4f & direction, hkcdVertex * svOut) const;
    virtual void convertVertexIdsToVertices(const unsigned char * ids, int numIds, hkcdVertex * verticesOut) const;
    virtual int getNumberOfFaces() const;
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
    static int calcConvexShapeSize(int, int);
    static void * allocateConvexShape(int, int, int &);
private:
    void operator=(const hknpConvexShape &);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkRelArray<hkcdVertex> m_vertices;  // 0x30
};
