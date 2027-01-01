#include "shared/los/bgslosgenparalleltaskmanager.h"

void BGSLOSGenParallelTaskThread::RunLinearTasks() {
    pTask->RunTask();
}
