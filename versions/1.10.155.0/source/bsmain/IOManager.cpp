#include "bscore/bstevent.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanager.local.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"

unsigned __int64 IOManagerScheduleAccess::QMaxKeyValue() {
    return 0x7FFFFFFFFFFFFFF;
}

unsigned __int64 IOManagerScheduleAccess::QKey(const IOTask *apTask) {
    return apTask->GetKey();
}

void IOManager::ProcessQueue::PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex) {
    if (IndexQueueA[auiQueueIndex][1] == 0xFFFFFFFF)
        IndexQueueA[auiQueueIndex][0] = auiIndex;
    else
        LinkA[IndexQueueA[auiQueueIndex][1]] = auiIndex;
    IndexQueueA[auiQueueIndex][1] = auiIndex;
    LinkA[auiIndex] = 0xFFFFFFFF;
}

SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);

SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad",
    20);

SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);

namespace {

SettingT<INISettingCollection> fBSTaskTime("fBSTaskTime:General", 2.0f);

}  // namespace

unsigned __int64 IOManager::GetMaxKeyValue() const {
    return 0x7FFFFFFFFFFFFFF;
}

void IOManager::Notify(const BSTaskManagerTaskCycleComleteEvent &aeAction) {
    BSTEventSource<BSTaskManagerTaskCycleComleteEvent>::Notify(aeAction);
}

IOManager::DBEntry::DBEntry() : pDB(0), BatchMax(0x7FFFFFFF), FileGroup(5), BatchCurr(0x7FFFFFFF), bTriggerOnEmpty(false) {}

IOManager::DBEntry::DBEntry(BSResource::IEntryDB *apDB, unsigned int aBatchMax, unsigned int aFileGroup) : pDB(apDB), BatchMax(aBatchMax), FileGroup(aFileGroup), BatchCurr(aBatchMax), bTriggerOnEmpty(false) {}

IOManager::DBEntry::DBEntry(const IOManager::DBEntry &aRhs) : pDB(aRhs.pDB), BatchMax(aRhs.BatchMax), FileGroup(aRhs.FileGroup), BatchCurr(aRhs.BatchMax), bTriggerOnEmpty(false) {}

IOManager::DBEntry::~DBEntry() {}
