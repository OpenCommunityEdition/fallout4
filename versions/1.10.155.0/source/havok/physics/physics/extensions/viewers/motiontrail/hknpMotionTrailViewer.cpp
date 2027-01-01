#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/motiontrail/hknpmotiontrailviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpMotionTrailViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Motion Trails", create);
}

hknpMotionTrailViewer::hknpMotionTrailViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) : hknpViewer(arArray),
                                             m_skip(0) {}
