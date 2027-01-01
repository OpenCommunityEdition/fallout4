#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\los\\BGSLOSGenParallelTaskManager.inl"

template <class T>
void BGSLOSGenParallelTaskManager::RunParallelTask(T *apClass, void (T::*apMemberFunction)()) const {
    BGSLOSGenParallelTaskDelegate<T> *ptask = new BGSLOSGenParallelTaskDelegate<T>(apClass, apMemberFunction);

    for (unsigned int i = 0; i < ThreadArray.QSize(); ++i)
        ThreadArray[i]->StartTask(ptask);

    for (unsigned int i = 0; i < ThreadArray.QSize(); ++i)
        ThreadArray[i]->WaitForTask();

    delete ptask;
}

template <class T>
BGSLOSGenParallelTaskDispatcher<T>::BGSLOSGenParallelTaskDispatcher(const BGSLOSGenParallelTaskManager *apParallelTaskManager)
    : pParallelTaskManager(apParallelTaskManager), iTaskIndex(-1) {
}

template <class T>
void BGSLOSGenParallelTaskDispatcher<T>::RunParallelTask(void (T::*apMemberFunction)()) {
    BSASSERT(46, iTaskIndex == -1, "BGSLOSGenParallelTaskDispatcher::RunParallelTask is already running a parallel task");

    iTaskIndex = 0;
    pParallelTaskManager->RunParallelTask(static_cast<T *>(this), apMemberFunction);
    iTaskIndex = -1;
}
