#pragma once
#include "havok/common/base/types/hkhandle.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdPlanarGeometryPolygonCollection;
struct hkInternalClassMember;
template <class T, T U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; }

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct PolygonIdDiscriminant {
    };
    struct VertexIdDiscriminant {
    };
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int, 536870911, VertexIdDiscriminant> VertexId;
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    struct Polygon {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Polygon);
        unsigned int getMaterialId() const { return m_materialId & 0x1FFFFFFF; }
        void setMaterialId(int value) {
            m_materialId &= ~0x1FFFFFFF;
            m_materialId |= value & 0x1FFFFFFF;
        }
        PlaneId getSupportPlaneId() const;
        void setSupportPlaneId(PlaneId);
        PlaneId getBoundaryPlaneId(int) const;
        void setBoundaryPlaneId(int, PlaneId);
        VertexId getVertexId(int) const;
        void setVertexId(int, VertexId);
        unsigned int getNegCellId() const { return m_negCellId & 0x1FFFFFFF; }
        void setNegCellId(unsigned int value) {
            m_negCellId &= ~0x1FFFFFFF;
            m_negCellId |= value & 0x1FFFFFFF;
        }
        unsigned int getPosCellId() const { return m_posCellId & 0x1FFFFFFF; }
        void setPosCellId(unsigned int value) {
            m_posCellId &= ~0x1FFFFFFF;
            m_posCellId |= value & 0x1FFFFFFF;
        }
    protected:
        unsigned int m_materialId;
        unsigned int m_posCellId;
        unsigned int m_negCellId;
        unsigned int m_supportId;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarGeometryPolygonCollection);
    static const hkClass &staticClass();
    hkcdPlanarGeometryPolygonCollection(hkFinishLoadedObjectFlag);
    hkcdPlanarGeometryPolygonCollection(const hkcdPlanarGeometryPolygonCollection &);
    hkcdPlanarGeometryPolygonCollection();
    void compactStorage();
    const Polygon &getPolygon(PolygonId polygonId) const;
    Polygon &accessPolygon(PolygonId polygonId);
    int getNumBoundaryPlanes(PolygonId polygonId) const;
    void flipWinding(PolygonId);
    PolygonId alloc(PlaneId supportPlaneId, unsigned int materialId, int numBounds);
    void freePolygon(PolygonId polygonId);
    PolygonId getFirstPolygonId() const;
    PolygonId getLastPolygonId() const;
    PolygonId getNextPolygonId(PolygonId polygonId) const;
    PolygonId getPrevPolygonId(PolygonId polygonId) const;
    int getNumPolygons() const;
    static const hkInternalClassMember Members[];
};

#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.inl"
