#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/bodyid/hknpbodyidviewer.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpBodyIdViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Body IDs", create);
}

hknpBodyIdViewer::hknpBodyIdViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) : hknpViewer(arArray) {}
