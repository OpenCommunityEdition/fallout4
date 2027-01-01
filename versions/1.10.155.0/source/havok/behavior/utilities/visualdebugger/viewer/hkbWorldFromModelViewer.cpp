#include "havok/behavior/utilities/visualdebugger/viewer/hkbworldfrommodelviewer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

void hkbWorldFromModelViewer::registerViewer() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("Behavior World From Model", create);
}

hkbWorldFromModelViewer::hkbWorldFromModelViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) :
                                                 hkbWorldViewerBase(arArray) {}
