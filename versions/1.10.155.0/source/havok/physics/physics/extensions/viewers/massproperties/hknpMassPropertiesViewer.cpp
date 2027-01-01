#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/massproperties/hknpmasspropertiesviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hknpMassPropertiesViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Mass Properties", create);
}

hknpMassPropertiesViewer::hknpMassPropertiesViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) :
                                                   hknpViewer(arArray), m_bufferSize(0x8000) {}

void hknpMassPropertiesViewer::setBufferSize(int aiValue) {
    m_bufferSize = aiValue;
}
