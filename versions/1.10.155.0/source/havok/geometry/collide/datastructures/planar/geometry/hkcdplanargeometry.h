#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBitField;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4d;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkQTransform;
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator> {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~VertexStorage();
    };
    typedef hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> VertexId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdPlanarGeometry(hkFinishLoadedObjectFlag);
    hkcdPlanarGeometry(const hkcdPlanarGeometry &);
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection *, hkcdPlanarGeometryPolygonCollection *, hkcdPlanarEntityDebugger *);
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection *, int, hkcdPlanarEntityDebugger *);
    virtual ~hkcdPlanarGeometry();
    void getAllPolygons(hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &) const;
    void getAllPolygonsPlanes(const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> &, bool) const;
    hkcdPlanarGeometryPredicates::Orientation approxClassify(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) const;
    hkcdPlanarGeometryPredicates::Orientation classify(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) const;
    void split(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &);
    static bool check2dIntersection(const hkcdPlanarGeometry &, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &, const hkcdPlanarGeometry &, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &);
    bool check2dIntersection(const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &) const;
    unsigned int clipPolygon(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *&, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *&, int, const hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int);
    void removePolygons(const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    void keepPolygons(const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    void remapPolygonMaterialIds(hkArray<unsigned int, hkContainerHeapAllocator> &);
    virtual void extractGeometry(hkGeometry &) const;
    void extractPolygonGeometry(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkGeometry &) const;
    void extractPolygonsGeometry(const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkGeometry &) const;
    void weldPlanes(hkArray<int, hkContainerHeapAllocator> *);
    void weldPolygonVertices();
    void appendGeometryPolygons(const hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, bool, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, int);
    void appendGeometryPolygons(const hkcdPlanarGeometry &, int *, unsigned int, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, bool, int);
    void collectUsedPlaneIds(hkBitField &) const;
    void collectUsedMaterialIds(hkBitField &) const;
    bool containsPolygonsWithInvalidMaterial() const;
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection *, const int *);
    void shiftPlaneIds(int);
    bool checkPlanesConsistency() const;
    void computePolygonApproxVertices(const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &);
    void checkPolygonCachedValues(const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &);
    void checkPolygonConvexity(const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &);
    void recomputeVerticesCache(int);
    void transformVerticesCache(const hkQTransform &, bool);
    void copyVerticesCacheFrom(const hkcdPlanarGeometry &);
    const hkcdPlanarGeometryPlanesCollection * getPlanesCollection() const;
    hkcdPlanarGeometryPlanesCollection * accessPlanesCollection();
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> addPolygon(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, unsigned int, int);
    const hkcdPlanarGeometryPolygonCollection::Polygon & getPolygon(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
    hkcdPlanarGeometryPolygonCollection::Polygon & accessPolygon(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
    int getNumBoundaryPlanes(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
    const hkcdPlanarGeometryPolygonCollection & getPolygons() const;
    hkcdPlanarGeometryPolygonCollection & accessPolygons();
    void setPolygons(hkcdPlanarGeometryPolygonCollection *);
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;  // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;  // 0x28
};
