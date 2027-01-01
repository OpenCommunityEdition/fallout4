#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkmemorysnapshotprocess.h"
#include "havok/source/common/base/object/hksingleton.h"

void hkMemorySnapshotProcess::registerProcess() {
    m_tag = hkSingleton<hkProcessFactory>::s_instance->registerProcess("* Grab Memory Snapshot", create);
}
