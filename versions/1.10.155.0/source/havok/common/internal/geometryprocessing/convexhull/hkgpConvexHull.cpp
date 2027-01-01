#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.local.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhullinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig() : m_method(SKM_PLANES), m_minComDistance(1e-05f),
                                                         m_featurePreservationFactor(0.0f) {}

void hkgpConvexHull::deleteUserObject() {
    delete m_userObject;
    m_userObject = 0;
}

unsigned int hkgpConvexHull::uid() const {
    return m_data->m_uid;
}

void hkgpConvexHull::changeUid(unsigned int auiValue) {
    m_data->m_uid = auiValue;
}

void hkgpConvexHull::resetUidGenerator() {
    hkgpConvexHullImpl::g_uidGenerator = 0;
}

namespace {

EdgeCollapseData::EdgeCollapseData() {}

}  // namespace

hkBool hkgpConvexHull::hasIndices() const {
    return hkBool(m_data->m_hasIndexing);
}

const hkgpConvexHull::BuildConfig &hkgpConvexHull::getConfiguration() const {
    return *reinterpret_cast<const hkgpConvexHull::BuildConfig *>(m_data);
}

hkgpConvexHull::BuildConfig &hkgpConvexHull::getConfiguration() {
    return *reinterpret_cast<hkgpConvexHull::BuildConfig *>(m_data);
}

hkVector4f hkgpConvexHull::getProjectionAxis() const {
    return m_data->m_projectionAxis;
}

void hkgpConvexHull::generateVertexAdjacencyGraph(hkArray<int, hkContainerHeapAllocator> &arArray,
                                                  hkArray<int, hkContainerHeapAllocator> &arArray2) const {
    m_data->generateVertexAdjacencyGraph(arArray, arArray2);
}

void hkgpConvexHull::generatePlanesPerVertex(hkArray<int, hkContainerHeapAllocator> &arArray,
                                             hkArray<int, hkContainerHeapAllocator> &arArray2) const {
    m_data->generatePlanesPerVertex(arArray, arArray2);
}
