#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdplanargeometryweldutil.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkcdPlanarGeometryPlanesCollection::computeMappingBetweenPlaneSets(const hkcdPlanarGeometryPlanesCollection *apHkcdPlanarGeometryPlanesCollection, const hkcdPlanarGeometryPlanesCollection *apHkcdPlanarGeometryPlanesCollection2, hkArray<int, hkContainerHeapAllocator> &arArray) {
    hkcdPlanarGeometryWeldUtil::computeMappingBetweenPlaneSets(apHkcdPlanarGeometryPlanesCollection->m_planes,
        apHkcdPlanarGeometryPlanesCollection2->m_planes, arArray, 0xFFFFFFF);
}
