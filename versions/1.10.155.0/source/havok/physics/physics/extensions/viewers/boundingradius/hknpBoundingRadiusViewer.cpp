#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/boundingradius/hknpboundingradiusviewer.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpBoundingRadiusViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Bounding Radii", create);
}

hknpBoundingRadiusViewer::hknpBoundingRadiusViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) :
                                                   hknpViewer(arArray) {}
