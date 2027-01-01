#include <windows.h>
#include "bsresource/bsresourcecachedrive.h"
#include "bsresource/bsresourcecachedrive.local.h"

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

bool CacheDrive::Impl::QExited() const {
    return uiState == 4;
}

unsigned int CacheDrive::QNumPartitions() const {
    return uiNumPartitions;
}

CleanFilesFunctor::CleanFilesFunctor(CacheDrive &arCacheDrive) : rCacheDrive(arCacheDrive) {}

CleanFilesFunctor::~CleanFilesFunctor() {}

void CacheDrive::Task::BeginCaching() {
    if (!bInitialCachingCompleted)
        OnBeginCaching();
}

void CacheDrive::Task::UpdateTotalProcessed(unsigned __int64 auiAmountCached) {
    if (!bInitialCachingCompleted)
        OnUpdateTotalProcessed(auiAmountCached);
}

}  // namespace BSResource
