#include <windows.h>
#include "bscore/bscoremath.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"

namespace IEntryDBThreadData { extern __declspec(thread) bool (*pOnWaitHandleCB)(); }

namespace IEntryDBThreadData {

bool DefaultWaitHandleCB() {
    return false;
}

}  // namespace IEntryDBThreadData

namespace BSResource {

EntryBase::EntryBase(const ID &arID, unsigned int auiInitialCtrl) : NameID(arID), Ctrl(auiInitialCtrl + 1) {
    pStream = 0;
}

EntryBase::~EntryBase() {}

bool IEntryDB::QIsPrimaryLoadingThread() {
    return GetCurrentThreadId() == PrimaryLoadingThreadID;
}

void IEntryDB::SetPrimaryLoadingThreadID(unsigned int aThreadID) {
    PrimaryLoadingThreadID = aThreadID;
}

bool IEntryDB::QCanRequestWait() {
    return bPrimaryLoadingThreadActive && GetCurrentThreadId() != PrimaryLoadingThreadID;
}

bool IEntryDB::OnWaitHandle() {
    return IEntryDBThreadData::pOnWaitHandleCB();
}

IEntryDB::~IEntryDB() {}

void IEntryDB::MergePrioritiesFromTo(unsigned int auiFrom, unsigned int auiTo) {
    DoMergeLoadsFromTo(auiFrom, auiTo);
    PostFlushNotifyQueue.MergeBucketsFromToAbsolute(auiFrom, auiTo);
}

IEntryDB::PostFlushNotify::PostFlushNotify() : State(0), pNext(0) {}

IEntryDB::PostFlushNotify::~PostFlushNotify() {}

}  // namespace BSResource

void UnitTestBSResourceEntryDB() {}
