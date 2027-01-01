#include "bscore/memoryreportingstructs.h"
#include "bscore/scrapheap.h"
#include "bscore/scrapheap.local.h"

namespace {

bool FreeTreeNodeAccess::IsBlack(const ScrapHeap::FreeTreeNode *apBlock) {
    return (apBlock->ParentAndBlack & 1) != 0;
}

bool FreeTreeNodeAccess::IsRed(const ScrapHeap::FreeTreeNode *apBlock) {
    return (~static_cast<unsigned int>(apBlock->ParentAndBlack) & 1) != 0;
}

void FreeTreeNodeAccess::SetBlack(ScrapHeap::FreeTreeNode *apBlock, bool abBlack) {
    if (abBlack)
        apBlock->ParentAndBlack |= 1;
    else
        apBlock->ParentAndBlack &= ~0x1;
}

void FreeTreeNodeAccess::SetRed(ScrapHeap::FreeTreeNode *apBlock, bool abRed) {
    if (abRed)
        apBlock->ParentAndBlack &= ~0x1;
    else
        apBlock->ParentAndBlack |= 1;
}

ScrapHeap::FreeTreeNode *FreeTreeNodeAccess::QParent(const ScrapHeap::FreeTreeNode *apBlock) {
    return reinterpret_cast<ScrapHeap::FreeTreeNode *>(apBlock->ParentAndBlack & ~0x1);
}

ScrapHeap::FreeTreeNode *FreeTreeNodeAccess::QLeftChild(const ScrapHeap::FreeTreeNode *apBlock) {
    return apBlock->pLeftNode;
}

ScrapHeap::FreeTreeNode *FreeTreeNodeAccess::QRightChild(const ScrapHeap::FreeTreeNode *apBlock) {
    return apBlock->pRightNode;
}

void FreeTreeNodeAccess::SetLeftChild(ScrapHeap::FreeTreeNode *apBlock, ScrapHeap::FreeTreeNode *apChild) {
    apBlock->pLeftNode = apChild;
}

void FreeTreeNodeAccess::SetRightChild(ScrapHeap::FreeTreeNode *apBlock, ScrapHeap::FreeTreeNode *apChild) {
    apBlock->pRightNode = apChild;
}

ScrapHeap::FreeTreeNode **FreeTreeNodeAccess::QRootPtr(const ScrapHeap::FreeTreeNode *apBlock) {
    return apBlock->ppRoot;
}

void FreeTreeNodeAccess::SetRootPtr(ScrapHeap::FreeTreeNode *apBlock, ScrapHeap::FreeTreeNode **appRoot) {
    apBlock->ppRoot = appRoot;
}

unsigned __int64 FreeTreeNodeAccess::QMaxKeyValue() {
    return 0xFFFFFFFFFFFFFFFF;
}

const unsigned __int64 FreeTreeNodeAccess::QKey(const ScrapHeap::FreeTreeNode *apBlock) {
    return apBlock->SizeFlags & 0x3FFFFFFFFFFFFFFF;
}

ScrapHeap::Block *GetPredecessor(const ScrapHeap::Block *apBlock) {
    return apBlock->pPrev;
}

}  // namespace

bool ScrapHeap::IsHeapOf(const void *apMem) const {
    return apMem >= pBaseAddress && apMem <= pEndAddress;
}

unsigned int ScrapHeap::GetSmallBlockIndex(unsigned __int64 aSize) {
    return (aSize + 7 >> 3) - 1;
}

void ScrapHeap::SetKeepPages() {
    ++KeepPagesRequest;
}

void ScrapHeap::ClearKeepPages() {
    --KeepPagesRequest;
    Clean();
}

void *ScrapHeap::Allocate(unsigned __int64 aiValue, const char *apString, int aiValue2, unsigned __int64 aiValue3) {
    return Allocate(aiValue, aiValue3);
}

bool ScrapHeap::ContainsBlockImpl(const void *apBlock) const {
    return apBlock >= pBaseAddress && apBlock <= pEndAddress;
}

void *ScrapHeap::AllocateAlignImpl(unsigned __int64 aSize, unsigned int aAlignment) {
    return Allocate(aSize, aAlignment);
}

void ScrapHeap::DeallocateAlignImpl(void *&apBlock) {
    Deallocate(apBlock);
    apBlock = 0;
}

void ScrapHeap::SetMaxMemory(unsigned int auiMaxMemory) {}

void ScrapHeap::GetMemoryStats(MemoryStats *apMemoryStats) {}
