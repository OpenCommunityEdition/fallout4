#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bseventflags.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturedb.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/bstexturestreamer.local.h"
#include "bsmain/bstexturestreamertypes.h"
#include "bsresource/bsresourcearchive2.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstbtreefile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "sdk/zlib/zlib127/zlib.h"

#undef BS_FILE
#define BS_FILE "BSTextureStreamer.cpp"
const unsigned int LOCAL_HEAP_SIZE = 0x2000000;
const unsigned __int64 BLOCK_SIZE_MASK = 0x3FFFFFFFFFFFFFFF;

namespace BSTextureStreamer {

bool CanUseHardwareDecompression(unsigned int aTextureSize) {
    return false;
}

ChunkDesc::ChunkDesc() : uiDataFileOffset(0), uiSize(0), uiUncompressedSize(0), usMipFirst(0), usMipLast(0) {}

ChunkDesc::ChunkDesc(const ChunkDesc &arRhs) : uiDataFileOffset(arRhs.uiDataFileOffset), uiSize(arRhs.uiSize),
                     uiUncompressedSize(arRhs.uiUncompressedSize), usMipFirst(arRhs.usMipFirst), usMipLast(arRhs.usMipLast) {}

ChunkDesc::~ChunkDesc() {}

const ChunkDesc &ChunkDesc::operator=(const ChunkDesc &arRhs) {
    uiDataFileOffset = arRhs.uiDataFileOffset;
    uiSize = arRhs.uiSize;
    uiUncompressedSize = arRhs.uiUncompressedSize;
    usMipFirst = arRhs.usMipFirst;
    usMipLast = arRhs.usMipLast;
    return *this;
}

TextureDescHeader::TextureDescHeader(unsigned short ausChunkOffset) : ucDataFileIndex(0), ucChunkCount(0), usChunkOffset(ausChunkOffset) {}

TextureDescHeader::~TextureDescHeader() {}

StreamDetailI::StreamDetailI(bool software) : isSoftware(software) {}

StreamDetailI::~StreamDetailI() {}

bool StreamDetailI::IsSoftwareStream() const {
    return isSoftware;
}

zlibStreamDetail::zlibStreamDetail() : StreamDetailI(true) {}

void zlibStreamDetail::SetAllocators(void *(*alloc)(void *, unsigned int, unsigned int), void (*dealloc)(void *, void *)) {
    zlibStream.zalloc = alloc;
    zlibStream.zfree = dealloc;
    zlibStream.opaque = 0;
}

void zlibStreamDetail::SetTotalOut(unsigned int aSize) {
    zlibStream.total_out = aSize;
}

void zlibStreamDetail::SetAvailableIn(unsigned int aSize) {
    zlibStream.avail_in = aSize;
}

void zlibStreamDetail::SetAvailableOut(unsigned int aSize) {
    zlibStream.avail_out = aSize;
}

bool zlibStreamDetail::InputAvailable() const {
    return zlibStream.avail_in != 0;
}

void zlibStreamDetail::SetInputBuffer(void *apBuffer) {
    zlibStream.next_in = static_cast<unsigned char *>(apBuffer);
}

unsigned __int64 zlibStreamDetail::GetTotalOut() const {
    return zlibStream.total_out;
}

void zlibStreamDetail::SetOutputBuffer(void *apBuffer) {
    zlibStream.next_out = static_cast<unsigned char *>(apBuffer);
}

Stream::Stream(BSEventFlag *apEventFlag) : pStreamDetail(0), pChunkA(0), puiUncompressedSizesA(0), pPreload(0), pRead(0),
               pEventFlag(apEventFlag), pShadowBuffer(0), uiShadowBufferSize(0), uiShadowAvail(0), uiChunkCount(0), uiCurrentChunk(0),
               uiCurrentMip(0), uiFirstAvailChunk(0), uiLastAvailChunk(0) {}

bool Stream::IsSoftware() {
    return pStreamDetail->IsSoftwareStream();
}

bool Stream::Inflate() {
    return pStreamDetail->Inflate();
}

void Stream::SetStreamDetail(StreamDetailI *apDetail) {
    pStreamDetail = apDetail;
}

void Stream::Uninitialize() {
    pStreamDetail->Uninitialize();
}

bool Stream::Reset() {
    return pStreamDetail->Reset();
}

void Stream::SetAllocators(void *(*alloc)(void *, unsigned int, unsigned int), void (*dealloc)(void *, void *)) {
    pStreamDetail->SetAllocators(alloc, dealloc);
}

bool Stream::InitStream() {
    return pStreamDetail->InitStream();
}

bool Stream::InputAvailable() const {
    return pStreamDetail->InputAvailable();
}

unsigned __int64 Stream::GetTotalOut() const {
    return pStreamDetail->GetTotalOut();
}

void Stream::SetInputBuffer(void *apBuffer) {
    pStreamDetail->SetInputBuffer(apBuffer);
}

void Stream::SetOutputBuffer(void *apBuffer) {
    pStreamDetail->SetOutputBuffer(apBuffer);
}

void Stream::SetTotalOut(unsigned int aSize) {
    pStreamDetail->SetTotalOut(aSize);
}

void Stream::SetAvailableIn(unsigned int aSize) {
    pStreamDetail->SetAvailableIn(aSize);
}

void Stream::SetAvailableOut(unsigned int aSize) {
    pStreamDetail->SetAvailableOut(aSize);
}

Pager::Pager(unsigned int auiPageCount) : BSBTreeFile::MemoryPager(auiPageCount, 0x1000) {}

Pager::~Pager() {}

bool LocalHeap::FreeBlockAccess::IsBlack(const LocalHeap::FreeBlock *apBlock) {
    return (apBlock->uiParentAndBlack & 1) != 0;
}

bool LocalHeap::FreeBlockAccess::IsRed(const LocalHeap::FreeBlock *apBlock) {
    return (~static_cast<unsigned int>(apBlock->uiParentAndBlack) & 1) != 0;
}

void LocalHeap::FreeBlockAccess::SetBlack(LocalHeap::FreeBlock *apBlock, bool abBlack) {
    if (abBlack)
        apBlock->uiParentAndBlack |= 1;
    else
        apBlock->uiParentAndBlack &= ~0x1;
}

void LocalHeap::FreeBlockAccess::SetRed(LocalHeap::FreeBlock *apBlock, bool abRed) {
    if (abRed)
        apBlock->uiParentAndBlack &= ~0x1;
    else
        apBlock->uiParentAndBlack |= 1;
}

LocalHeap::FreeBlock *LocalHeap::FreeBlockAccess::QParent(const LocalHeap::FreeBlock *apBlock) {
    return reinterpret_cast<LocalHeap::FreeBlock *>(apBlock->uiParentAndBlack & ~0x1);
}

LocalHeap::FreeBlock *LocalHeap::FreeBlockAccess::QLeftChild(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->pLeft;
}

LocalHeap::FreeBlock *LocalHeap::FreeBlockAccess::QRightChild(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->pRight;
}

void LocalHeap::FreeBlockAccess::SetLeftChild(LocalHeap::FreeBlock *apBlock, LocalHeap::FreeBlock *apChild) {
    apBlock->pLeft = apChild;
}

void LocalHeap::FreeBlockAccess::SetRightChild(LocalHeap::FreeBlock *apBlock, LocalHeap::FreeBlock *apChild) {
    apBlock->pRight = apChild;
}

LocalHeap::FreeBlock **LocalHeap::FreeBlockAccess::QRootPtr(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->ppRoot;
}

void LocalHeap::FreeBlockAccess::SetRootPtr(LocalHeap::FreeBlock *apBlock, LocalHeap::FreeBlock **appRoot) {
    apBlock->ppRoot = appRoot;
}

unsigned __int64 LocalHeap::FreeBlockAccess::QMaxKeyValue() {
    return 0xFFFFFFFFFFFFFFFF;
}

const unsigned __int64 LocalHeap::FreeBlockAccess::QKey(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->uiSizeFlags & 0x3FFFFFFFFFFFFFFF;
}

void LocalHeap::InsertFreeBlock(LocalHeap::FreeBlock *apFreeBlock) {
    LocalHeap::FreeBlock *pFreeBlock = 0;
    BSTIntrusiveRBTree<LocalHeap::FreeBlock, unsigned __int64, LocalHeap::FreeBlockAccess>::Insert(pFreeList, apFreeBlock, pFreeBlock);
    LocalHeap::FreeBlock *pFreeBlock2 = pFreeBlock;
    if (pFreeBlock2 == apFreeBlock) {
        apFreeBlock->pRightSibling = apFreeBlock;
        apFreeBlock->pLeftSibling = apFreeBlock;
        apFreeBlock->uiSizeFlags |= 0x4000000000000000;
    } else {
        BSASSERT(768, (pFreeBlock2->uiSizeFlags & 0x4000000000000000) != 0, "Should be marked as node.");
        apFreeBlock->pRightSibling = pFreeBlock2;
        apFreeBlock->pLeftSibling = pFreeBlock2->pLeftSibling;
        pFreeBlock2->pLeftSibling->pRightSibling = apFreeBlock;
        pFreeBlock2->pLeftSibling = apFreeBlock;
    }
    ++uiFreeBlocks;
}

LocalHeap::Block *LocalHeap::GetSuccessor(Block *apBlock) const {
    char *pend = pMemoryBase + LOCAL_HEAP_SIZE;
    char *pblockEnd = reinterpret_cast<char *>(apBlock + 1) + (apBlock->uiSizeFlags & BLOCK_SIZE_MASK);
    return pblockEnd < pend ? reinterpret_cast<Block *>(pblockEnd) : nullptr;
}

LocalHeap::Block *LocalHeap::GetPredecessor(const LocalHeap::Block *apBlock) {
    return apBlock->pPrev;
}

LocalHeap::~LocalHeap() {
    if (pMemoryBase)
        VirtualFree(pMemoryBase, 0, MEM_RELEASE);
}

unsigned int LocalHeap::QLargestSupportedBlockSize() {
    return 0x1FFFFC0;
}

bool TextureRequestAccess::IsBlack(const TextureRequest *apReq) {
    return (apReq->uiParentAndBlack & 1) != 0;
}

bool TextureRequestAccess::IsRed(const TextureRequest *apReq) {
    return (~static_cast<unsigned int>(apReq->uiParentAndBlack) & 1) != 0;
}

void TextureRequestAccess::SetBlack(TextureRequest *apReq, bool abBlack) {
    if (abBlack)
        apReq->uiParentAndBlack |= 1;
    else
        apReq->uiParentAndBlack &= ~0x1;
}

void TextureRequestAccess::SetRed(TextureRequest *apReq, bool abRed) {
    if (abRed)
        apReq->uiParentAndBlack &= ~0x1;
    else
        apReq->uiParentAndBlack |= 1;
}

TextureRequest *TextureRequestAccess::QParent(const TextureRequest *apReq) {
    return reinterpret_cast<TextureRequest *>(apReq->uiParentAndBlack & ~0x1);
}

TextureRequest *TextureRequestAccess::QLeftChild(const TextureRequest *apReq) {
    return apReq->pLeft;
}

TextureRequest *TextureRequestAccess::QRightChild(const TextureRequest *apReq) {
    return apReq->pRight;
}

void TextureRequestAccess::SetLeftChild(TextureRequest *apReq, TextureRequest *apChild) {
    apReq->pLeft = apChild;
}

void TextureRequestAccess::SetRightChild(TextureRequest *apReq, TextureRequest *apChild) {
    apReq->pRight = apChild;
}

TextureRequest **TextureRequestAccess::QRootPtr(const TextureRequest *apReq) {
    return apReq->ppRoot;
}

void TextureRequestAccess::SetRootPtr(TextureRequest *apReq, TextureRequest **appRoot) {
    apReq->ppRoot = appRoot;
}

unsigned __int64 TextureRequestAccess::QKey(const TextureRequest *apReq) {
    return (((static_cast<unsigned __int64>(apReq->eType) << 28) | apReq->uiPriority) << 32) | apReq->uiReqID;
}

BSResource::ID TDXEXT(".tdx");
BSResource::ID DDSEXT(".dds");
BSResource::ID DDXEXT(".ddx");
BSResource::ID GNFEXT(".gnf");

Manager::UpdateContext::~UpdateContext() {}

void *Manager::zscrapAllocate(void *apHeap, unsigned int auiNumItems, unsigned int auiSize) {
    return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiNumItems * auiSize, 8);
}

void Manager::zscrapDeallocate(void *apHeap, void *apPtr) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apPtr);
}

}  // namespace BSTextureStreamer

void BSTextureStreamer::Manager::Schedule(BSTextureStreamer::TextureRequest *apReq) {
    TextureRequest *pcurr = pLowestRequest;
    if (pcurr) {
        if (static_cast<unsigned __int64>((static_cast<__int64>(apReq->eType) << 28 | apReq->uiPriority) << 32 | apReq->uiReqID) < ((static_cast<__int64>(pcurr->eType) << 28 | pcurr->uiPriority) << 32 | pcurr->uiReqID))
            pLowestRequest = apReq;
    } else {
        pLowestRequest = apReq;
    }
    TextureRequest *key;
    BSTIntrusiveRBTree<TextureRequest, unsigned __int64, TextureRequestAccess>::Insert(pRootRequest, apReq, key);
}

namespace BSTextureStreamer {

void Manager::PushBatch(TextureModifyBatch &arBatch, TextureRequest *apReq) {
    *arBatch.ppTail = apReq;
    arBatch.ppTail = &apReq->pNext;
    apReq->pNext = nullptr;
}

void Manager::ResetBatch(TextureModifyBatch &arBatch) {
    arBatch.ppTail = &arBatch.pHead;
    arBatch.pHead = nullptr;
}

BSEventNotifyControl Manager::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent &arClearRegistryEvent,
                                           BSTEventSource<BSResource::Archive2::ClearRegistryEvent> *apTEventSource) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(StreamArrayLock);
    Tr.OnClearRegistry();
    return Continue;
}

BSResource::ErrorCode Manager::LoadChunks(TextureRequest *apReq) {
    return LoadChunks(apReq->spTexture, *reinterpret_cast<const NativeDesc<BSGraphics::TextureHeader> *>(apReq),
        apReq->uiUncompressedSizesA, apReq->Desc.ucChunkCount, apReq->Desc.ucDataFileIndex, apReq->usFirstDesiredChunk,
        apReq->usLastDesiredChunk, apReq->eType == TRT_ARRAY_LOAD, apReq->uiMinLODOrSlice);
}

}  // namespace BSTextureStreamer

bool BSTextureStreamer::Manager::RequestPrefetch(const BSResource::ID &arID, unsigned int auiMinLOD, unsigned int auiPriority) {
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;
    bool bresult = GetDesc(arID, desc);
    if (bresult)
        bresult = RequestPrefetch(desc, auiMinLOD, auiPriority);
    return bresult;
}

namespace BSTextureStreamer {

void Manager::SignalWork() {
    HasWork.Signal();
}

TextureRequest *Manager::RequestQueueAlloc() { return RequestQueue.AllocObject(); }

TextureModifyBatch::TextureModifyBatch() : pHead(0), ppTail(&pHead) {}

TextureModifyBatch::~TextureModifyBatch() {}

void KillSDM() {
    Manager::KillSDM();
}

void RefreshFromSources() {
    Manager::QInstance().Refresh();
}

bool GetDesc(const BSResource::ID &arID, NativeDesc<BSGraphics::TextureHeader> &arDesc) {
    return Manager::QInstance().GetDesc(arID, arDesc);
}

bool ExistsIn(const BSResource::ID &arID) {
    return Manager::QInstance().ExistsIn(arID);
}

bool RequestLoadForHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                          BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                          BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, const char *apName,
                          const NativeDesc<BSGraphics::TextureHeader> &arDesc, bool abForceSRGB, unsigned int auiMinLOD,
                          unsigned int auiPriority, bool aAllowDegrade) {
    return Manager::QInstance().Request(arHandle, apName, arDesc, abForceSRGB, auiMinLOD, auiPriority, aAllowDegrade);
}

bool DemandLoadForHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                         BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                         BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle, const char *apName,
                         const NativeDesc<BSGraphics::TextureHeader> &arDesc, bool abForceSRGB, unsigned int auiMinLOD,
                         bool aAllowDegrade) {
    return Manager::QInstance().Demand(arHandle, apName, arDesc, abForceSRGB, auiMinLOD, aAllowDegrade);
}

void EscalateHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                    BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                    BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle) {
    Manager::QInstance().EscalateHandle(arHandle);
}

BSResource::ErrorCode WaitForStreamedHandle(const BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,
                                            BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> > &arHandle) {
    return Manager::QInstance().WaitForStreamedHandle(arHandle);
}

bool TryAddToBatch(TextureModifyBatch &arBatch, NiTexture *apTexture, volatile unsigned int *apTag, unsigned int &aruiTagValue,
                   unsigned int aPriorityOffset) {
    bool bTryAddToBatch = Manager::QInstance().TryAddToBatch(arBatch, apTexture, apTag, aPriorityOffset);
    aruiTagValue += bTryAddToBatch;
    return bTryAddToBatch;
}

void ReleaseBatch(TextureModifyBatch &arBatch) {
    Manager::QInstance().ReleaseBatch(arBatch);
}

bool RequestLoadForArraySlice(NiTexture *apTexture, const NativeDesc<BSGraphics::TextureHeader> &arDesc, unsigned int auiSlice,
                              unsigned int auiPriority, volatile unsigned int *apTag) {
    return Manager::QInstance().RequestLoadForArraySlice(apTexture, arDesc, auiSlice, auiPriority, apTag);
}

bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader> &arDesc, unsigned int auiMinLOD, unsigned int auiPriority) {
    return Manager::QInstance().RequestPrefetch(arDesc, auiMinLOD, auiPriority);
}

bool RequestPrefetch(const BSResource::ID &arDesc, unsigned int auiMinLOD, unsigned int auiPriority) {
    return Manager::QInstance().RequestPrefetch(arDesc, auiMinLOD, auiPriority);
}

void ReadState::Wait(Stream &arStream) { spStream->WaitTags(&uiTags[uiWhichWait], uiTagVals[uiWhichWait], arStream.pEventFlag); }

void GetChunkUncompressedSizesFromStream(const Stream &arStream, const unsigned int *&apOutSizes, unsigned int &auiOutChunkCount) {
    auiOutChunkCount = arStream.uiChunkCount;
    apOutSizes = arStream.puiUncompressedSizesA;
}

void GetAvailableMipsFromStream(const Stream &arStream, unsigned int &auiOutFirstMip, unsigned int &auiOutLastMip) {
    auiOutFirstMip = arStream.pChunkA[arStream.uiFirstAvailChunk].usMipFirst;
    auiOutLastMip = arStream.pChunkA[arStream.uiLastAvailChunk].usMipLast;
}

bool ReadMipsToTexture(Stream &arStream, void *apDest) {
    if (arStream.pPreload)
        return arStream.pPreload->ReadMipsToTexture(arStream, static_cast<char *>(apDest));
    if (arStream.pRead)
        return arStream.pRead->ReadMipsToTexture(arStream, static_cast<char *>(apDest));
    return arStream.pRead != 0;
}

bool BeginMipIteration(Stream &arStream, unsigned int &auiStartMip, unsigned int &auiEndMip) {
    const ChunkDesc *entries = arStream.pChunkA;
    bool bresult = false;
    unsigned short current = entries[arStream.uiFirstAvailChunk].usMipFirst;
    arStream.uiCurrentChunk = 0;
    arStream.uiCurrentMip = current;
    auiEndMip = entries[arStream.uiLastAvailChunk].usMipLast;
    if (arStream.pPreload) {
        bresult = arStream.pPreload->BeginMipIteration(arStream);
    } else if (arStream.pRead)
        bresult = arStream.pRead->BeginMipIteration(arStream);
    auiStartMip = arStream.uiCurrentMip;
    return bresult;
}

bool ReadNextMip(Stream &arStream, void *apDest, unsigned __int64 auiDestSize) {
    if (arStream.uiCurrentMip <= arStream.pChunkA[arStream.uiLastAvailChunk].usMipLast) {
        if (arStream.pPreload)
            return arStream.pPreload->ReadNextMip(arStream, apDest, auiDestSize);
        if (arStream.pRead)
            return arStream.pRead->ReadNextMip(arStream, apDest, auiDestSize);
        return false;
    }
    return false;
}

bool SkipBytes(Stream &arStream, unsigned __int64 aSkipCount) {
    if (arStream.pPreload)
        return arStream.pPreload->SkipBytes(arStream, aSkipCount);
    if (arStream.pRead)
        return arStream.pRead->SkipBytes(arStream, aSkipCount);
    return arStream.pRead != 0;
}

void SetThreadAffinityEnabled(bool aEnabled) {}

TextureModifyBatchNoLimit::TextureModifyBatchNoLimit() : pAvailRequests(nullptr), pPendingDegradeRequests(nullptr), bCleanupPassPending(false) {}

}  // namespace BSTextureStreamer
