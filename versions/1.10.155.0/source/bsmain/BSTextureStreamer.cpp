#include "bscore/bseventflags.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bstexturestreamer.local.h"

namespace BSTextureStreamer {

StreamDetailI::StreamDetailI(bool software) : isSoftware(software) {}

StreamDetailI::~StreamDetailI() {}

bool StreamDetailI::IsSoftwareStream() const {
    return isSoftware;
}

Stream::Stream(BSEventFlag *apEventFlag) : pStreamDetail(0), pChunkA(0), puiUncompressedSizesA(0), pPreload(0), pRead(0), pEventFlag(apEventFlag), pShadowBuffer(0), uiShadowBufferSize(0), uiShadowAvail(0), uiChunkCount(0), uiCurrentChunk(0), uiCurrentMip(0), uiFirstAvailChunk(0), uiLastAvailChunk(0) {}

bool Stream::IsSoftware() {
    return pStreamDetail->IsSoftwareStream();
}

bool Stream::Inflate() {
    return pStreamDetail->Inflate();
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

void Stream::SetAvailableIn(unsigned int aSize) {
    pStreamDetail->SetAvailableIn(aSize);
}

Pager::~Pager() {}

LocalHeap::FreeBlock *LocalHeap::FreeBlockAccess::QParent(const LocalHeap::FreeBlock *apBlock) {
    return reinterpret_cast<LocalHeap::FreeBlock *>(apBlock->uiParentAndBlack & ~0x1);
}

LocalHeap::FreeBlock *LocalHeap::FreeBlockAccess::QLeftChild(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->pLeft;
}

LocalHeap::FreeBlock *LocalHeap::FreeBlockAccess::QRightChild(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->pRight;
}

LocalHeap::FreeBlock **LocalHeap::FreeBlockAccess::QRootPtr(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->ppRoot;
}

unsigned __int64 LocalHeap::FreeBlockAccess::QMaxKeyValue() {
    return 0xFFFFFFFFFFFFFFFF;
}

const unsigned __int64 LocalHeap::FreeBlockAccess::QKey(const LocalHeap::FreeBlock *apBlock) {
    return apBlock->uiSizeFlags & 0x3FFFFFFFFFFFFFFF;
}

LocalHeap::Block *LocalHeap::GetPredecessor(const LocalHeap::Block *apBlock) {
    return apBlock->pPrev;
}

unsigned int LocalHeap::QLargestSupportedBlockSize() {
    return 0x1FFFFC0;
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

TextureRequest **TextureRequestAccess::QRootPtr(const TextureRequest *apReq) {
    return apReq->ppRoot;
}

bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader> &arDesc, unsigned int auiMinLOD, unsigned int auiPriority) {
    return Manager::QInstance().RequestPrefetch(arDesc, auiMinLOD, auiPriority);
}

bool ReadMipsToTexture(Stream &arStream, void *apDest) {
    if (arStream.pPreload)
        return arStream.pPreload->ReadMipsToTexture(arStream, static_cast<char *>(apDest));
    if (arStream.pRead)
        return arStream.pRead->ReadMipsToTexture(arStream, static_cast<char *>(apDest));
    return arStream.pRead != 0;
}

bool SkipBytes(Stream &arStream, unsigned __int64 aSkipCount) {
    if (arStream.pPreload)
        return arStream.pPreload->SkipBytes(arStream, aSkipCount);
    if (arStream.pRead)
        return arStream.pRead->SkipBytes(arStream, aSkipCount);
    return arStream.pRead != 0;
}

}  // namespace BSTextureStreamer
