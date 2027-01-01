#include <intrin.h>
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskscheduler.h"
#include "havok/source/common/base/types/hkhandle.h"

unsigned int hkTaskScheduler::getNextTask() {
    if (m_numAvailableTasks) {
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> taskId = m_availableTasks[m_nextTask];
        m_nextTask = (m_nextTask + 1) % m_availableTasks.getSize();
        --m_numAvailableTasks;
        return m_taskInfos[taskId.value()].m_reaminingMultiplicity << 16 | taskId.value();
    }
    return 65535;
}

unsigned int hkTaskScheduler::finishTask(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> taskId) {
    TaskInfo &taskInfo = m_taskInfos[taskId.value()];
    int firstChild = taskInfo.m_firstChildIndex;
    if (taskInfo.m_reaminingMultiplicity > 1) {
        --taskInfo.m_reaminingMultiplicity;
        return 0;
    }
    if (!--m_numUnfinishedTasks)
        return 1;
    for (int i = 0; i < taskInfo.m_numChildren; ++i) {
        hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> childId = m_children[firstChild + i];
        TaskInfo &childInfo = m_taskInfos[childId.value()];
        if (!--childInfo.m_numUnfinishedParents) {
            if (m_numAvailableTasks < m_availableTasks.getSize()) {
                m_availableTasks[(m_nextTask + m_numAvailableTasks) % m_availableTasks.getSize()] = childId;
                ++m_numAvailableTasks;
            } else {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, 512);
                ostr << "Too many available tasks for the buffer size";
                if (hkError::messageError(810459472, assertBuf, "Thread\\Task\\hkTaskScheduler.cpp", 152))
                    __debugbreak();
            }
        }
    }
    return 0;
}
