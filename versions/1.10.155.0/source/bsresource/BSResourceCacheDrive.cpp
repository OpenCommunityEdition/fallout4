#include <windows.h>
#include "bscore/bstevent.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourcecachedrive.local.h"
#include "bsresource/bsresourcelocation.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource { extern BSTEventSource<CacheEvent> CacheEventSource; }

namespace BSResource {

BSTEventSource<CacheEvent> *QCacheEventSource() {
    return &CacheEventSource;
}

ICacheDriveOp::~ICacheDriveOp() {}

CacheDrive::ValidateContext::ValidateContext(CacheDrive &arCacheDrive,
                                             const BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> &arspTask,
                                             unsigned int auiInitialTargetPriority) : rCacheDrive(arCacheDrive), uiTotalSize(0),
                                             uiInitialTargetPriority(auiInitialTargetPriority), bFullyCached(false), uiNumPartitions(0) {
    arspTask->AccumulateTotals(uiTotalSize);
}

bool CacheDrive::ValidateContext::GetShouldValidate() const {
    return rCacheDrive.GetShouldValidate(uiTotalSize);
}

void CacheDrive::ValidateContext::PostValidate() {
    rCacheDrive.PostValidate(uiTotalSize);
}

CachePauseEvent::~CachePauseEvent() {
    --uiCount;
    CloseHandle(MyEvent);
}

void CachePauseEvent::Signal() const {
    SetEvent(MyEvent);
}

void CachePauseEvent::Wait() const {
    WaitForSingleObject(MyEvent, 0xFFFFFFFF);
}

PauseBlockMutex::~PauseBlockMutex() {
    --uiCount;
    CloseHandle(MyMutex);
}

void PauseBlockMutex::Release() {
    ReleaseMutex(MyMutex);
}

void PauseBlockMutex::Wait() {
    WaitForSingleObject(MyMutex, 0xFFFFFFFF);
}

void CacheDrive::CacheContext::SetCurrentPriority(unsigned int auiPriority) {
    ruiCurrentPriority = auiPriority;
}

CacheDrive::Impl::~Impl() {}

bool CacheDrive::Impl::QExited() const {
    return uiState == 4;
}

CacheDrive::CacheDrive(bool abClearOnStartup) {
    spImpl = 0;
    uiMinimumAsyncPacketSize = 0x10000;
    pPartitions = 0;
    uiNumPartitions = 0;
    bAsyncSupported = false;
    bAvailable = SetupDrive(abClearOnStartup);
}

CacheDrive::CacheDrive(unsigned int auiMinimumAsyncPacketSize, bool abAsyncSupported, bool abClearOnStartup) {
    spImpl = 0;
    uiMinimumAsyncPacketSize = auiMinimumAsyncPacketSize;
    pPartitions = 0;
    uiNumPartitions = 0;
    bAsyncSupported = abAsyncSupported;
    bAvailable = SetupDrive(abClearOnStartup);
}

CacheDrive::~CacheDrive() {}

unsigned int CacheDrive::QNumPartitions() const {
    return uiNumPartitions;
}

unsigned int CacheDrive::DoGetMinimumAsyncPacketSize() const {
    return uiMinimumAsyncPacketSize;
}

void CacheDrive::Message(const char *apLogMessage) {}

CacheDrive::Task::Task(const char *apCleanFilesList) : pCleanFilesList(apCleanFilesList), uiMaximumPacketAlign(0), uiMaximumBufferSize(0),
                       bCancel(false), bInitialCachingCompleted(false) {}

CleanFilesFunctor::CleanFilesFunctor(CacheDrive &arCacheDrive) : rCacheDrive(arCacheDrive) {}

CleanFilesFunctor::~CleanFilesFunctor() {}

void CacheDrive::Task::OnAccumulateTotalsComplete() {}

void CacheDrive::Task::OnValidateFilesComplete(unsigned __int64 aiValue) {}

void CacheDrive::Task::OnValidateSpaceComplete() {}

void CacheDrive::Task::OnUpdateTotalProcessed(unsigned __int64 aiValue) {}

void CacheDrive::Task::OnBeginCaching() {}

void CacheDrive::Task::OnInitialCachingComplete() {}

void CacheDrive::Task::InitialCachingComplete() {
    if (!bInitialCachingCompleted) {
        OnInitialCachingComplete();
        bInitialCachingCompleted = true;
    }
}

void CacheDrive::Task::BeginCaching() {
    if (!bInitialCachingCompleted)
        OnBeginCaching();
}

void CacheDrive::Task::UpdateTotalProcessed(unsigned __int64 auiAmountCached) {
    if (!bInitialCachingCompleted)
        OnUpdateTotalProcessed(auiAmountCached);
}

}  // namespace BSResource
