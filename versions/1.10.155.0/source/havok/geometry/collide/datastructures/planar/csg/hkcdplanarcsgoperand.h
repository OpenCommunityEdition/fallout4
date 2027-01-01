#pragma once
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
template <class T, int U, class V> struct hkHandle;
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
    hkcdPlanarGeometryPlanesCollection *accessPlanesCollection();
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
    const hkcdPlanarGeometry *getGeometry() const;
    hkcdPlanarGeometry *accessGeometry();
    void setGeometry(hkcdPlanarGeometry *);
    const hkcdPlanarGeometry *getDanglingGeometry() const;
    hkcdPlanarGeometry *accessDanglingGeometry();
    void setDanglingGeometry(hkcdPlanarGeometry *);
    const hkcdPlanarSolid *getSolid() const;
    hkcdPlanarSolid *accessSolid();
    void setSolid(hkcdPlanarSolid *);
    const hkcdConvexCellsTree3D *getRegions() const;
    hkcdConvexCellsTree3D *accessRegions();
    void setRegions(hkcdConvexCellsTree3D *);
    GeomSource *addGeometrySource(const GeomSource &);
    void appendGeometrySources(const hkArray<GeomSource, hkContainerHeapAllocator> &, bool);
    const hkArray<GeomSource, hkContainerHeapAllocator> &getGeometrySources() const { return m_geomSources; }
    hkArray<GeomSource, hkContainerHeapAllocator> &accessGeometrySources() { return m_geomSources; }
    void removeGeometrySources();
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, hkContainerHeapAllocator> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};
