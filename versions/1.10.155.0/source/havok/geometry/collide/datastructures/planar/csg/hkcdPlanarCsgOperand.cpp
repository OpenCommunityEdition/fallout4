#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.local.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

namespace hkcdOperandImpl {

bool SrcPoly::less(const SrcPoly &arSrcPoly, const SrcPoly &arSrcPoly2) {
    return arSrcPoly.m_uid < arSrcPoly2.m_uid;
}

}  // namespace hkcdOperandImpl

hkcdPlanarCsgOperand::hkcdPlanarCsgOperand() {}

hkcdPlanarCsgOperand::GeomSource::GeomSource() {
    m_geometry = 0;
    m_materialOffset = 0;
    m_numMaterialIds = 0;
    m_flipPolygons = 0;
}

hkcdPlanarCsgOperand::GeomSource::GeomSource(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_geometry(aFinishLoadedObjectFlag) {}

hkcdPlanarCsgOperand::GeomSource::~GeomSource() {}

const hkcdPlanarGeometryPlanesCollection *hkcdPlanarCsgOperand::getPlanesCollection() const {
    if (m_solid)
        return m_solid->getPlanesCollection();
    if (!m_geometry) {
        if (m_regions)
            return m_regions->getGeometry()->getPlanesCollection();
        return 0;
    }
    return m_geometry->getPlanesCollection();
}

void hkcdPlanarCsgOperand::buildFinalGeometry(hkRefPtr<hkcdPlanarGeometry> &result) {
    if (!m_danglingGeometry.val()) {
        result = m_geometry;
        return;
    }
    result.setAndDontIncrementRefCount(new hkcdPlanarGeometry(const_cast<hkcdPlanarGeometryPlanesCollection *>(getPlanesCollection()),
        0, 0));
    hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> polygons;
    hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> added;
    m_geometry->getAllPolygons(polygons);
    result->appendGeometryPolygons(*m_geometry.val(), polygons, false, added, 0);
    polygons.setSize(0);
    m_danglingGeometry->getAllPolygons(polygons);
    result->appendGeometryPolygons(*m_danglingGeometry.val(), polygons, false, added, 0);
}

void hkcdPlanarCsgOperand::collectUsedPlaneIds(hkBitField &arBitField) const {
    if (m_geometry)
        m_geometry->collectUsedPlaneIds(arBitField);
    if (m_danglingGeometry)
        m_danglingGeometry->collectUsedPlaneIds(arBitField);
    if (m_solid)
        m_solid->collectUsedPlaneIds(arBitField);
    if (m_regions)
        m_regions->getGeometry()->collectUsedPlaneIds(arBitField);
}
