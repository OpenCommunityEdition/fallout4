#include <windows.h>
#include "bscore/bssemaphore.h"
#include "bscore/memorymanager.h"
#include "bssystem/bstaskletgroupdata.h"
#include "bssystem/bstaskletmanager.h"
#include "bssystem/win32/bswin32taskletgroupdata.h"
#include "bssystem/win32/bswin32taskletmanager.h"

BSWin32TaskletManager::~BSWin32TaskletManager() {}

void BSWin32TaskletManager::ShutdownAllTasks() {
    bTerminated = true;
    if (bSignaled) {
        for (unsigned int i = 0; i < uiNumThreadsCreated; ++i)
            StartSemaphore.Signal(1);
        WaitForMultipleObjects(uiNumThreadsCreated, hThreadHandles, 1, 0xFFFFFFFF);
    }
    for (unsigned int j = 0; j < uiNumThreadsCreated; ++j)
        CloseHandle(hThreadHandles[j]);
    CloseHandle(hInitThreadHandle);
}

bool BSWin32TaskletManager::CreateTaskGroupData(BSTaskletGroupData *&apResult) {
    BSWin32TaskletGroupData *pWin32TaskletGroupData = new BSWin32TaskletGroupData;
    apResult = pWin32TaskletGroupData;
    return pWin32TaskletGroupData != 0;
}

void BSWin32TaskletManager::DestroyTaskGroupData(BSTaskletGroupData *apData) {
    delete apData;
}

unsigned int BSWin32TaskletManager::ThreadProc(BSWin32TaskletManager *apThis) {
    apThis->OnStartup();
    apThis->ProcessQueue();
    apThis->OnExit();
    ExitThread(0);
}

void BSWin32TaskletManager::ResumeTaskletThreads() {
    for (unsigned int i = 0; i < uiNumThreadsCreated; ++i)
        ResumeThread(hThreadHandles[i]);
}

bool BSWin32TaskletManager::IsTaskletThread(unsigned int auiThreadID) {
    for (unsigned int i = 0; i < 6; ++i) {
        if (dwThreadIDs[i] == auiThreadID)
            return true;
    }
    return false;
}

BSWin32TaskletManager &BSWin32TaskletManager::QWin32Instance() {
    return *reinterpret_cast<BSWin32TaskletManager *>(&QInstance());
}
