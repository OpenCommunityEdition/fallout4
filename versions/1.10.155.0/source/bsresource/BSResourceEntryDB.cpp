#include <intrin.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestream.h"
#ifdef BETAVERSION
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.local.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bstsmartpointer.h"
#endif

#undef BS_FILE
#define BS_FILE "BSResourceEntryDB.cpp"
namespace IEntryDBThreadData { extern __declspec(thread) bool (*pOnWaitHandleCB)(); }

namespace IEntryDBThreadData {

bool DefaultWaitHandleCB() {
    return false;
}

}  // namespace IEntryDBThreadData

namespace BSResource {

EntryBase::EntryBase() : Ctrl(1) {}

EntryBase::EntryBase(const ID &arID, unsigned int auiInitialCtrl) : NameID(arID), Ctrl(auiInitialCtrl + 1) {}

EntryBase::~EntryBase() {
    BSASSERT(50, (Ctrl.Get() & 0x7FFFFFF) == 0, "Still referenced!");
}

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

ErrorCode IEntryDB::GetStream(const ID &arID, BSTSmartPointer<Stream> &arspStream) const { return BSResource::GetStream(arID, arspStream); }

void IEntryDB::MergePrioritiesFromTo(unsigned int auiFrom, unsigned int auiTo) {
    DoMergeLoadsFromTo(auiFrom, auiTo);
    PostFlushNotifyQueue.MergeBucketsFromToAbsolute(auiFrom, auiTo);
}

IEntryDB::PostFlushNotify::PostFlushNotify() : State(0), pNext(0) {}

IEntryDB::PostFlushNotify::~PostFlushNotify() {}

}  // namespace BSResource

bool BSResource::IEntryDB::PostFlushNotify::TryAbort() {
    return !BSAtomicCompareExchange(reinterpret_cast<int *>(&State), 0, 1);
}

void BSResource::IEntryDB::PostFlushNotify::Aborted() {
    _mm_mfence();
    State = 2;
}

namespace {

#ifdef BETAVERSION
void TestTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer, const char *apString,
                        unsigned int auiValue, unsigned int &arValue) {
    arValue = auiValue;
}

void TestTraits::Destroy(unsigned int &arValue) {}

bool TestTraits::IsReleasable(const BSResource::ID &arID, unsigned int auiValue) {
    return true;
}

DevNull::NullStream::NullStream() {}

DevNull::NullStream::~NullStream() {}

BSResource::ErrorCode DevNull::NullStream::DoOpen() {
    return BSResource::EC_NONE;
}

BSResource::ErrorCode DevNull::NullStream::DoRead(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return BSResource::EC_NONE;
}

BSResource::ErrorCode DevNull::NullStream::DoSeek(__int64 aiValue, BSResource::SeekMode aeSeekMode, unsigned __int64 &arValue) const {
    arValue = 0;
    return BSResource::EC_NONE;
}

BSResource::ErrorCode DevNull::NullStream::DoWrite(const void *apBuffer, unsigned __int64 aiValue, unsigned __int64 &arValue) const {
    arValue = 0;
    return BSResource::EC_NONE;
}

void DevNull::NullStream::DoClose() {}

BSResource::ErrorCode DevNull::DoMount() {
    return BSResource::EC_NONE;
}

void DevNull::DoUnmount() {}

BSResource::ErrorCode DevNull::DoTraversePrefix(const char *apString, BSResource::LocationTraverser &arLocationTraverser) {
    return BSResource::EC_NOT_EXIST;
}

TestThread::TestThread(BSResource::IEntryDB &arDB) : rDB(arDB), bExit(false), bDone(false) {}

TestThread::~TestThread() {}

void TestThread::Kill() {
    bExit = true;
    while (!bDone)
        Sleep(20);
}
#endif

}  // namespace

void UnitTestBSResourceEntryDB() {}
