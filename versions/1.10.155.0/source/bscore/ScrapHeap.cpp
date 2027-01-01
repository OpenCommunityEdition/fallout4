#include "bscore/scrapheap.h"
#include "bscore/scrapheap.local.h"

namespace {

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

void *ScrapHeap::Allocate(unsigned __int64 aiValue, const char *apString, int aiValue2, unsigned __int64 aiValue3) {
    return Allocate(aiValue, aiValue3);
}
