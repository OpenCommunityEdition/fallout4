#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/convexhull/hkplaneequationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/hkstridedvertices.h"
#include "havok/source/common/internal/convexhull/hkgeometryutility.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

void hkGeometryUtility::createConvexGeometry(const hkStridedVertices &arStridedVertices, hkGeometry &arGeometry) {
    hkgpConvexHull kHkgpConvexHull;
    hkgpConvexHull::BuildConfig kBuildConfig;
    kBuildConfig.m_allowLowerDimensions = true;
    int iBuild = kHkgpConvexHull.build(arStridedVertices, kBuildConfig);
    if (iBuild != -1)
        kHkgpConvexHull.generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, arGeometry, -1, true);
}

void hkGeometryUtility::createVerticesFromPlaneEquations(const hkArray<hkVector4f, hkContainerHeapAllocator> &arArray,
                                                         hkArray<hkVector4f, hkContainerHeapAllocator> &arArray2) {
    hkPlaneEquationUtil::getConvexVerticesFromPlaneEquations(arArray, arArray2);
}

hkSphere hkGeometryUtility::createMinBoundingSphere(const hkStridedVertices &arStridedVertices, float afValue) {
    return createMinBoundingSphere(arStridedVertices);
}
