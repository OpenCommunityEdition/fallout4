#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/cell/hknpcellviewer.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpCellViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Cells", create);
}

hknpCellViewer::hknpCellViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) : hknpViewer(arArray) {}
