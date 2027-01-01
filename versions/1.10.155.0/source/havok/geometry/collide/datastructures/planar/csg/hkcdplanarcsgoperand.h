#pragma once
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

class hkBitField;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree3D;
class hkcdPlanarCsgOperand;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, T U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { template <class COLLECTION> class CollectionManager; }

class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    struct GeomSource {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GeomSource);
        static const hkClass &staticClass();
        GeomSource(hkFinishLoadedObjectFlag);
        GeomSource(const hkcdPlanarCsgOperand &, const int);
        GeomSource();
        ~GeomSource();
        static const hkInternalClassMember Members[];
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> PolyCollManager;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection> CellCollManager;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarSolid::ArrayMgr> ArrayCollManager;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdPlanarCsgOperand);
    static const hkClass &staticClass();
    hkcdPlanarCsgOperand(hkFinishLoadedObjectFlag);
    hkcdPlanarCsgOperand();
    virtual ~hkcdPlanarCsgOperand();
    hkcdConvexCellsTree3D *getOrCreateConvexCellTree(bool, bool);
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection() { return const_cast<hkcdPlanarGeometryPlanesCollection *>(getPlanesCollection()); }
    const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection *, const int *);
    void shiftPlaneIds(int);
    void simplifyFromBoundaries();
    void buildGeometryFromGeomSources(bool, bool);
    void buildGeometryFrom2GeomSources(hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> *, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarSolid::ArrayMgr> *, hkcdPlanarSolid *, int);
    void buildDanglingGeometry(bool, bool, hkcdPlanarSolid *);
    void buildFinalGeometry(hkRefPtr<hkcdPlanarGeometry> &);
    void createGeometryFromGeometrySource(int, hkcdPlanarGeometry *, unsigned int, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    void removeUnusedPlanes();
    void copyData(const hkcdPlanarCsgOperand &, hkcdPlanarGeometryPlanesCollection *, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> *, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection> *, bool, bool, bool);
    void copyData(const hkcdPlanarCsgOperand &, bool, bool, bool, bool);
    static void createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand *, hkRefPtr<hkcdPlanarCsgOperand> &);
protected:
    void collectUsedPlaneIds(hkBitField &) const;
public:
    const hkcdPlanarGeometry *getGeometry() const { return m_geometry; }
    hkcdPlanarGeometry *accessGeometry() { return m_geometry; }
    void setGeometry(hkcdPlanarGeometry *p) { m_geometry = p; }
    const hkcdPlanarGeometry *getDanglingGeometry() const { return m_danglingGeometry; }
    hkcdPlanarGeometry *accessDanglingGeometry() { return m_danglingGeometry; }
    void setDanglingGeometry(hkcdPlanarGeometry *p) { m_danglingGeometry = p; }
    const hkcdPlanarSolid *getSolid() const { return m_solid; }
    hkcdPlanarSolid *accessSolid() { return m_solid; }
    void setSolid(hkcdPlanarSolid *p) { m_solid = p; }
    const hkcdConvexCellsTree3D *getRegions() const { return m_regions; }
    hkcdConvexCellsTree3D *accessRegions() { return m_regions; }
    void setRegions(hkcdConvexCellsTree3D *p) { m_regions = p; }
    GeomSource *addGeometrySource(const GeomSource &);
    void appendGeometrySources(const hkArray<GeomSource, hkContainerHeapAllocator> &, bool);
    const hkArray<GeomSource, hkContainerHeapAllocator> &getGeometrySources() const { return m_geomSources; }
    hkArray<GeomSource, hkContainerHeapAllocator> &accessGeometrySources() { return m_geomSources; }
    void removeGeometrySources() { m_geomSources.clearAndDeallocate(); }
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, hkContainerHeapAllocator> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};
