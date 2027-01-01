#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/deactivation/hknpdeactivationviewer.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpDeactivationViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Deactivation", create);
}

hknpDeactivationViewer::hknpDeactivationViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) :
                                               hknpViewer(arArray) {}
