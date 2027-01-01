#include <intrin.h>
#include <windows.h>
#include "bscore/bssemaphore.h"
#include "bssystem/bstasklet.h"
#include "bssystem/bstaskletdata.h"
#include "bssystem/bstaskletgroup.h"
#include "bssystem/bstaskletgroupdata.h"
#include "bssystem/bstaskletmanager.h"

BSTasklet::~BSTasklet() {
}

BSTaskletData::~BSTaskletData() {
}

bool BSTaskletData::OnStartup() {
    return true;
}

void BSTaskletData::Process() {
}

void BSTaskletData::OnComplete() {
}

BSTaskletGroupData::~BSTaskletGroupData() {
}

void BSTaskletGroupData::SetMaxConcurrent(unsigned int) {
}

BSTaskletManager::~BSTaskletManager() {
}

void BSTaskletManager::SetTaskletThreadPriority(unsigned int, int) {
}

void BSTaskletManager::InstanceAvailable() {
}

bool BSTaskletManager::CreateTaskGroup(BSTaskletGroup &aResult) {
    if (bAvailable) {
        BSTaskletGroupData *pData;
        bool bResult = CreateTaskGroupData(pData);
        aResult.SetGroupData(pData);
        return bResult;
    }
    aResult.SetGroupData(0);
    return false;
}

bool BSTaskletManager::RegisterOnStartupCallback(BSTaskletManagerCallback *apCallback) {
    if (!QInstance().InstanceSema.QCount() && siNumStartup < 16) {
        spOnStartup[siNumStartup++] = apCallback;
        return true;
    }
    return false;
}

bool BSTaskletManager::RegisterOnExitCallback(BSTaskletManagerCallback *apCallback) {
    if (!QInstance().InstanceSema.QCount() && siNumExit < 16) {
        spOnExit[siNumExit++] = apCallback;
        return true;
    }
    return false;
}

void BSTaskletManager::SignalInstanceAvailable() {
    InstanceSema.Signal();
    bSignaled = true;
    InstanceAvailable();
}

BSTaskletManagerCallback::~BSTaskletManagerCallback() {}
