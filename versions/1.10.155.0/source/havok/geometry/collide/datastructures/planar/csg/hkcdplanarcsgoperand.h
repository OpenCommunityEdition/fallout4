#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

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
namespace hkcdPlanarGeometryPrimitives { template <class T> class CollectionManager; }

class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    struct GeomSource {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        GeomSource(hkFinishLoadedObjectFlag);
        GeomSource(const hkcdPlanarCsgOperand &, const int);
        GeomSource();
        ~GeomSource();
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkcdPlanarGeometry> m_geometry;  // 0x0
        int m_materialOffset;  // 0x8
        int m_numMaterialIds;  // 0xc
        unsigned int m_flipPolygons;  // 0x10
    };
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> PolyCollManager;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection> CellCollManager;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarSolid::ArrayMgr> ArrayCollManager;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkcdPlanarCsgOperand(hkFinishLoadedObjectFlag);
    hkcdPlanarCsgOperand();
    virtual ~hkcdPlanarCsgOperand();
    hkcdConvexCellsTree3D * getOrCreateConvexCellTree(bool, bool);
    hkcdPlanarGeometryPlanesCollection * accessPlanesCollection();
    const hkcdPlanarGeometryPlanesCollection * getPlanesCollection() const;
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
    const hkcdPlanarGeometry * getGeometry() const;
    hkcdPlanarGeometry * accessGeometry();
    void setGeometry(hkcdPlanarGeometry *);
    const hkcdPlanarGeometry * getDanglingGeometry() const;
    hkcdPlanarGeometry * accessDanglingGeometry();
    void setDanglingGeometry(hkcdPlanarGeometry *);
    const hkcdPlanarSolid * getSolid() const;
    hkcdPlanarSolid * accessSolid();
    void setSolid(hkcdPlanarSolid *);
    const hkcdConvexCellsTree3D * getRegions() const;
    hkcdConvexCellsTree3D * accessRegions();
    void setRegions(hkcdConvexCellsTree3D *);
    hkcdPlanarCsgOperand::GeomSource * addGeometrySource(const hkcdPlanarCsgOperand::GeomSource &);
    void appendGeometrySources(const hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> &, bool);
    const hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> & getGeometrySources() const;
    hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> & accessGeometrySources();
    void removeGeometrySources();
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;  // 0x10
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;  // 0x18
    hkRefPtr<hkcdPlanarSolid> m_solid;  // 0x20
    hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> m_geomSources;  // 0x28
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;  // 0x38
};
