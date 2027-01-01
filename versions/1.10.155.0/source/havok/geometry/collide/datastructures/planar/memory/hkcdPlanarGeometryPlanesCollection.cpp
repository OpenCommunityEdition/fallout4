#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdplanargeometryweldutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection &arHkcdPlanarGeometryPlanesCollection) : m_offsetAndScale(arHkcdPlanarGeometryPlanesCollection.m_offsetAndScale), m_cache(0) {
    m_criticalAccess = new hkCriticalSection(0);
    m_planes._append(hkContainerHeapAllocator::s_alloc, &arHkcdPlanarGeometryPlanesCollection.m_planes[0],
        arHkcdPlanarGeometryPlanesCollection.m_planes.getSize());
}

void hkcdPlanarGeometryPlanesCollection::computeMappingBetweenPlaneSets(const hkcdPlanarGeometryPlanesCollection *apHkcdPlanarGeometryPlanesCollection, const hkcdPlanarGeometryPlanesCollection *apHkcdPlanarGeometryPlanesCollection2, hkArray<int, hkContainerHeapAllocator> &arArray) {
    hkcdPlanarGeometryWeldUtil::computeMappingBetweenPlaneSets(apHkcdPlanarGeometryPlanesCollection->m_planes,
        apHkcdPlanarGeometryPlanesCollection2->m_planes, arArray, 0xFFFFFFF);
}
