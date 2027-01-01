#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/worldsnapshot/hknpworldsnapshotviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

void hknpWorldSnapshotViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    int iRegisterProcess = hkSingleton<hkProcessFactory>::s_instance->registerProcess("* Grab NP World Snapshot (Binary Tagfile)",
        createBinaryTagfile);
    hkProcessFactory *pS_instance = hkSingleton<hkProcessFactory>::s_instance;
    s_tags[1] = iRegisterProcess;
    s_tags[0] = pS_instance->registerProcess("* Grab NP World Snapshot (Xml Tagfile)", createXmlTagfile);
}

hknpWorldSnapshotViewer::hknpWorldSnapshotViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray,
                                                 hknpWorldSnapshotViewer::Type aeType) : hknpViewer(arArray), m_type(aeType) {}
