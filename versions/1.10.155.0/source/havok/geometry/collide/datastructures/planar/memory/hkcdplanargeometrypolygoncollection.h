#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Polygon);
        unsigned int getMaterialId() const { return m_materialId & 0x1FFFFFFF; }
        void setMaterialId(int value) {
            m_materialId &= ~0x1FFFFFFF;
            m_materialId |= value & 0x1FFFFFFF;
        }
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getSupportPlaneId() const;
        void setSupportPlaneId(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
        hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getBoundaryPlaneId(int) const;
        void setBoundaryPlaneId(int, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
        hkHandle<unsigned int, 536870911, VertexIdDiscriminant> getVertexId(int) const;
        void setVertexId(int, hkHandle<unsigned int, 536870911, VertexIdDiscriminant>);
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
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int, 536870911, VertexIdDiscriminant> VertexId;
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarGeometryPolygonCollection);
    static const hkClass &staticClass();
    hkcdPlanarGeometryPolygonCollection(hkFinishLoadedObjectFlag);
    hkcdPlanarGeometryPolygonCollection(const hkcdPlanarGeometryPolygonCollection &);
    hkcdPlanarGeometryPolygonCollection();
    void compactStorage();
    const Polygon &getPolygon(hkHandle<unsigned int, 0, PolygonIdDiscriminant>) const;
    Polygon &accessPolygon(hkHandle<unsigned int, 0, PolygonIdDiscriminant>);
    int getNumBoundaryPlanes(hkHandle<unsigned int, 0, PolygonIdDiscriminant>) const;
    void flipWinding(hkHandle<unsigned int, 0, PolygonIdDiscriminant>);
    hkHandle<unsigned int, 0, PolygonIdDiscriminant> alloc(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, unsigned int, int);
    void freePolygon(hkHandle<unsigned int, 0, PolygonIdDiscriminant>);
    hkHandle<unsigned int, 0, PolygonIdDiscriminant> getFirstPolygonId() const;
    hkHandle<unsigned int, 0, PolygonIdDiscriminant> getLastPolygonId() const;
    hkHandle<unsigned int, 0, PolygonIdDiscriminant> getNextPolygonId(hkHandle<unsigned int, 0, PolygonIdDiscriminant>) const;
    hkHandle<unsigned int, 0, PolygonIdDiscriminant> getPrevPolygonId(hkHandle<unsigned int, 0, PolygonIdDiscriminant>) const;
    int getNumPolygons() const;
    static const hkInternalClassMember Members[];
};
