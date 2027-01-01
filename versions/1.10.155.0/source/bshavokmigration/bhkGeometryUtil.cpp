#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace { void CreateConvexGeometry(const NiPoint3 *, unsigned int, hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool, float, bool); }

namespace bhkGeometryUtil {

void CreateConvexHull(const NiPoint3 *apVerts, unsigned int aiNumVerts, hkArray<hkVector4f, hkContainerHeapAllocator> &arPlaneEquations,
                      hkArray<hkVector4f, hkContainerHeapAllocator> &arOutVerts, bool abScale) {
    CreateConvexGeometry(apVerts, aiNumVerts, arPlaneEquations, arOutVerts, true, 1.1754944e-38f, abScale);
}

}  // namespace bhkGeometryUtil
