#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bssemaphore_win32.inl"
#include "bsresource/bsresourceasyncstream.h"
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourcecachedrive.local.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

namespace BSResource { extern BSTEventSource<CacheEvent> CacheEventSource; }

namespace BSResource {

BSFixedString AllocNameC("CacheBuffer");
BSTEventSource<BSResource::CacheEvent> CacheEventSource;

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

}  // namespace BSResource

BSResource::LooseFileLocation *BSResource::CacheDrive::ValidateContext::AllocatePartition(unsigned __int64 auiSize) {
    unsigned __int64 uibest = 0xffffffffffffffff;
    unsigned __int64 uibestSize = 0xffffffffffffffff;
    LooseFileLocation *pResult = 0;
    for (unsigned int i = 0; i < uiNumPartitions; ++i) {
        if (uiPartitionFreeSpace[i] >= auiSize && uiPartitionFreeSpace[i] < uibest) {
            uibest = uiPartitionFreeSpace[i];
            uibestSize = i;
        }
    }
    if (uibestSize != 0xffffffffffffffff) {
        uiPartitionFreeSpace[uibestSize] -= auiSize;
        pResult = pPartitionsA[uibestSize];
    }
    return pResult;
}

namespace BSResource {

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

void CacheDrive::Impl::WaitExit() { ExitSema.Wait(); }

CacheDrive::CacheDrive(bool abClearOnStartup) : uiMinimumAsyncPacketSize(0x10000), pPartitions(0), uiNumPartitions(0),
                       bAsyncSupported(false) {
    bAvailable = SetupDrive(abClearOnStartup);
}

CacheDrive::CacheDrive(unsigned int auiMinimumAsyncPacketSize, bool abAsyncSupported, bool abClearOnStartup) :
                       uiMinimumAsyncPacketSize(auiMinimumAsyncPacketSize), pPartitions(0), uiNumPartitions(0),
                       bAsyncSupported(abAsyncSupported) {
    bAvailable = SetupDrive(abClearOnStartup);
}

CacheDrive::~CacheDrive() {}

unsigned int CacheDrive::GetPartitionInfo(LooseFileLocation **apPartitionDestA, unsigned int auiMaxPartitions) {
    const unsigned int uiresult = BSMIN(auiMaxPartitions, uiNumPartitions);
    if (uiresult) {
        LooseFileLocation *psrc = pPartitions;
        LooseFileLocation **ppdest = apPartitionDestA;
        unsigned int uicount = uiresult;
        do {
            *ppdest++ = psrc++;
        } while (--uicount);
    }
    return uiresult;
}

unsigned int CacheDrive::QNumPartitions() const {
    return uiNumPartitions;
}

LooseFileLocation *CacheDrive::QPartition(unsigned int auiPartition) const {
    return auiPartition < uiNumPartitions ? pPartitions + auiPartition : nullptr;
}

}  // namespace BSResource

BSResource::ErrorCode BSResource::CacheDrive::DoTraversePrefix(const char *apPrefix, BSResource::LocationTraverser &arTraverser) {
    unsigned int uicount = uiNumPartitions;
    LooseFileLocation *ppart = pPartitions;
    if (uicount) {
        do {
            ppart->TraversePrefix(apPrefix, arTraverser);
            ppart += 1;
            --uicount;
        } while (uicount);
    }
    return EC_NONE;
}

BSResource::ErrorCode BSResource::CacheDrive::DoGetInfo(const char *apPath, BSResource::Info &arResult,
    BSResource::Location *&arpLocation) {
    ErrorCode eresult = EC_NOT_EXIST;
    unsigned int uicount = uiNumPartitions;
    LooseFileLocation *ppart = pPartitions;
    if (uicount) {
        do {
            --uicount;
            if (!eresult)
                break;
            eresult = ppart->GetInfo(apPath, arResult, 0);
            if (!eresult)
                arpLocation = ppart;
            ++ppart;
        } while (uicount);
    }
    return eresult;
}

namespace BSResource {

unsigned int CacheDrive::DoGetMinimumAsyncPacketSize() const {
    return uiMinimumAsyncPacketSize;
}

bool CacheDrive::GetIsLocationCacheDrivePartition(const Location *apLocation) const {
    unsigned int uicount = uiNumPartitions;
    const LooseFileLocation *ppart = pPartitions;
    bool bresult = false;
    while (uicount-- && !bresult)
        bresult = apLocation == ppart;
    return bresult;
}

void CacheDrive::Message(const char *apLogMessage) {}

}  // namespace BSResource

void BSResource::CacheDrive::VMessage(const char *apLogMessage, ...) {
}

namespace BSResource { namespace {

ErrorCode GetStreamInfo(const BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspAsync, const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &arspStream,
                        Info &arResult) {
    return arspAsync ? arspAsync->GetInfo(arResult) : arspStream ? arspStream->GetInfo(arResult) : EC_FILE_ERROR;
}

template <class T>
const T &FunctorBase<T>::QSource() const { return spSource; }

template <class T>
FunctorBase<T>::FunctorBase(const T &arspSource, unsigned __int64 auiStreamSize) : spSource(arspSource), uiStreamSize(auiStreamSize) {}

template <class T>
FunctorBase<T>::~FunctorBase() {}

StandardFunctor::StandardFunctor(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, unsigned __int64 auiSize) : FunctorBase(arspStream, auiSize) {}

StandardFunctor::~StandardFunctor() {}

ErrorCode StandardFunctor::Read(void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiRead) const { return QSource()->Read(apBuffer, auiBytes, auiRead); }

}}  // namespace BSResource

namespace BSResource {

AsyncFunctor::AsyncFunctor(const BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> &arspStream, unsigned __int64 auiSize) :
    FunctorBase(arspStream, auiSize),
    uiStreamPos(0) {
}

AsyncFunctor::~AsyncFunctor() {}

ErrorCode AsyncFunctor::StartRead(void *apBuffer, unsigned __int64 auiBytes) const {
    return QSource()->StartRead(apBuffer, auiBytes, uiStreamPos);
}

CacheDrive::Task::Task(const char *apCleanFilesList) : pCleanFilesList(apCleanFilesList), uiMaximumPacketAlign(0), uiMaximumBufferSize(0),
                       bCancel(false), bInitialCachingCompleted(false) {}

CleanFilesFunctor::CleanFilesFunctor(CacheDrive &arCacheDrive) : rCacheDrive(arCacheDrive) {}

CleanFilesFunctor::~CleanFilesFunctor() {}

int CacheDrive::Task::OpSortFunctor::operator()(const BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp0,
                                                const BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> &arspOp1) const {
    int iret = 0;
    const unsigned int uiprio0 = arspOp0->uiPriority;
    const unsigned int uiprio1 = arspOp1->uiPriority;
    if (uiprio0 > uiprio1)
        iret = 1;
    else if (uiprio1 > uiprio0)
        iret = -1;
    return iret;
}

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
