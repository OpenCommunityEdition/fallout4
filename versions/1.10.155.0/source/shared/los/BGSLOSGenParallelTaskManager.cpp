#include "bscore/bsstring.h"
#include "bscore/bstarrayalg.h"
#include "shared/los/bgslosgenparalleltaskmanager.h"

void BGSLOSGenParallelTaskThread::RunLinearTasks() { pTask->RunTask(); }

BGSLOSGenParallelTaskManager::~BGSLOSGenParallelTaskManager() {
    ClearArray(ThreadArray, true);
}
