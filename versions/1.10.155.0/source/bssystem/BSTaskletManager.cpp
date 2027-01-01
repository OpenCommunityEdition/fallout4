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

void BSTaskletGroupData::SetMaxConcurrent(unsigned int __formal) {
}

void BSTaskletManager::SetTaskletThreadPriority(unsigned int __formal, int __formal_) {
}

void BSTaskletManager::InstanceAvailable() {
}

bool BSTaskletManager::CreateTaskGroup(BSTaskletGroup &aResult) {
    if (bAvailable) {
        BSTaskletGroupData * pData;
        bool bResult = CreateTaskGroupData(pData);
        aResult.SetGroupData(pData);
        return bResult;
    }
    aResult.SetGroupData(0);
    return false;
}

BSTaskletManagerCallback::~BSTaskletManagerCallback() {}
