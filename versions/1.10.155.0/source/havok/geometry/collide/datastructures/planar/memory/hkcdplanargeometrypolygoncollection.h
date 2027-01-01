#pragma once
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdPlanarGeometryPolygonCollection;
struct hkInternalClassMember;
template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct PolygonIdDiscriminant {
    };
    struct VertexIdDiscriminant {
    };
    struct Polygon {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int getMaterialId() const;
        void setMaterialId(int);
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getSupportPlaneId() const;
        void setSupportPlaneId(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getBoundaryPlaneId(int) const;
        void setBoundaryPlaneId(int, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
        hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> getVertexId(int) const;
        void setVertexId(int, hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>);
        unsigned int getNegCellId() const;
        void setNegCellId(unsigned int);
        unsigned int getPosCellId() const;
        void setPosCellId(unsigned int);
    protected:
        unsigned int m_materialId;  // 0x0
        unsigned int m_posCellId;  // 0x4
        unsigned int m_negCellId;  // 0x8
        unsigned int m_supportId;  // 0xc
    };
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> VertexId;
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdPlanarGeometryPolygonCollection(hkFinishLoadedObjectFlag);
    hkcdPlanarGeometryPolygonCollection(const hkcdPlanarGeometryPolygonCollection &);
    hkcdPlanarGeometryPolygonCollection();
    void compactStorage();
    const hkcdPlanarGeometryPolygonCollection::Polygon & getPolygon(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
    hkcdPlanarGeometryPolygonCollection::Polygon & accessPolygon(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
    int getNumBoundaryPlanes(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
    void flipWinding(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> alloc(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, unsigned int, int);
    void freePolygon(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getFirstPolygonId() const;
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getLastPolygonId() const;
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getNextPolygonId(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getPrevPolygonId(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
    int getNumPolygons() const;
    static const hkInternalClassMember Members[0];
};
