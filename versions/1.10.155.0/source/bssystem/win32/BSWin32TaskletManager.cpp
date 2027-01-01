#include <windows.h>
#include "bscore/memorymanager.h"
#include "bssystem/bstaskletgroupdata.h"
#include "bssystem/bstaskletmanager.h"
#include "bssystem/win32/bswin32taskletgroupdata.h"
#include "bssystem/win32/bswin32taskletmanager.h"

BSWin32TaskletManager::~BSWin32TaskletManager() {}

bool BSWin32TaskletManager::CreateTaskGroupData(BSTaskletGroupData *&apResult) {
    BSWin32TaskletGroupData *pWin32TaskletGroupData = new BSWin32TaskletGroupData;
    apResult = pWin32TaskletGroupData;
    return pWin32TaskletGroupData != 0;
}

void BSWin32TaskletManager::DestroyTaskGroupData(BSTaskletGroupData *apData) {
    delete apData;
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
