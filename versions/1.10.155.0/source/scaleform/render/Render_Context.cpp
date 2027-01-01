#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_context.local.h"

namespace Scaleform { namespace Render { namespace ContextImpl {

LinearHeap &Snapshot::GetChangeHeap() {
    return Heaps.GetFirst()->ChangeHeap;
}

EntryData::~EntryData() {}

void SnapshotPage::Free() {
    if (pNewerSnapshotPage)
        pNewerSnapshotPage->pOlderSnapshotPage = pOlderSnapshotPage;
    if (pOlderSnapshotPage)
        pOlderSnapshotPage->pNewerSnapshotPage = pNewerSnapshotPage;
    Memory::pGlobalHeap->Free(this);
}

void Snapshot::FreeChangeItem(EntryChange *apEntryChange) {
    apEntryChange->pNode = 0;
    apEntryChange->pNextFreeNode = pFreeChangeNodes;
    pFreeChangeNodes = apEntryChange;
}

RTHandle::~RTHandle() {}

Entry *RTHandle::GetRenderEntry() const {
    if (pData && pData->State == State_Valid)
        return pData->pEntry;
    return 0;
}

RenderNotify::~RenderNotify() {
    ReleaseAllContextData();
}

ContextCaptureNotify::~ContextCaptureNotify() {
    if (pOwnedContext)
        pOwnedContext->RemoveCaptureNotify(this);
}

bool Context::NextCapture(RenderNotify *apRenderNotify, Context::CaptureMode aeCaptureMode) {
    Snapshot *pSnapshot = 0;
    bool bNextCapture_LockScope = nextCapture_LockScope(&pSnapshot, apRenderNotify, aeCaptureMode);
    if (pSnapshot)
        nextCapture_NotifyChanges(pSnapshot, apRenderNotify);
    return bNextCapture_LockScope;
}

void Context::ForceUpdateImages() {
    if (pSnapshots[0])
        pSnapshots[0]->ForceUpdateImagesFlag = true;
}

void Context::SetCaptureThreadId(void *apBuffer) {}

}}}  // namespace Scaleform::Render::ContextImpl
