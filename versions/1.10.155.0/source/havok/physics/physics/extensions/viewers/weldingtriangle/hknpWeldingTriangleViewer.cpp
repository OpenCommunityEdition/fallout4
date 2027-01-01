#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/weldingtriangle/hknpweldingtriangleviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpWeldingTriangleViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Welded Triangles", create);
}

hknpWeldingTriangleViewer::hknpWeldingTriangleViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) :
                                                     hknpViewer(arArray) {}
