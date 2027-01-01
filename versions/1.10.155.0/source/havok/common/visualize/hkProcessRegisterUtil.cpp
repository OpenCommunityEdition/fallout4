#include "havok/common/visualize/hkprocessregisterutil.h"
#include "havok/common/visualize/process/hkdebugdisplayprocess.h"
#include "havok/common/visualize/process/hkinspectprocess.h"
#include "havok/common/visualize/process/hkmemorysnapshotprocess.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/common/visualize/process/hkstatisticsprocess.h"

void hkProcessRegisterUtil::registerAllCommonProcesses() {
    hkDebugDisplayProcess::registerProcess();
    hkStatisticsProcess::registerProcess();
    hkInspectProcess::registerProcess();
    hkRemoteObjectProcess::registerProcess();
    hkMemorySnapshotProcess::registerProcess();
}
