#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/imemorystore.h"
#include "bscore/memoryreportingstructs.h"
#include "bscore/scrapheap.h"
#include "bscore/scrapheap.local.h"
#ifdef BETAVERSION
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#endif

#undef BS_FILE
#define BS_FILE "ScrapHeap.cpp"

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

ScrapHeap::~ScrapHeap() {
    VirtualFree(pBaseAddress, 0, 32768);
}

unsigned int ScrapHeap::GetSmallBlockIndex(unsigned __int64 aSize) {
    return (aSize + 7 >> 3) - 1;
}

void ScrapHeap::SetKeepPages() {
    ++KeepPagesRequest;
}

void ScrapHeap::InsertFreeBlock(ScrapHeap::FreeBlock *apBlock) {
    unsigned int bin = static_cast<unsigned int>(apBlock->SizeFlags + 7 >> 3) - 1;
    if (bin < 6) {
        FreeBlock **head = &pSmallBlockA[bin];
        if (*head) {
            apBlock->pRight = *head;
            apBlock->pLeft = (*head)->pLeft;
            (*head)->pLeft->pRight = apBlock;
            (*head)->pLeft = apBlock;
        } else {
            apBlock->pRight = apBlock;
            apBlock->pLeft = apBlock;
        }
        *head = apBlock;
        ++FreeSmallBlocks;
    } else {
        FreeTreeNode *pcurrent = 0;
        BSTIntrusiveRBTree<FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>::Insert(pFreeList, static_cast<FreeTreeNode *>(apBlock),
            pcurrent);
        if (pcurrent == apBlock) {
            apBlock->pRight = apBlock;
            apBlock->pLeft = apBlock;
            apBlock->SizeFlags |= 0x4000000000000000;
        } else {
            apBlock->pRight = pcurrent;
            apBlock->pLeft = pcurrent->pLeft;
            pcurrent->pLeft->pRight = apBlock;
            pcurrent->pLeft = apBlock;
        }
    }
    ++TotalFreeBlocks;
}

void ScrapHeap::ClearKeepPages() {
    BSASSERT(397, KeepPagesRequest != 0, "SetKeepPages/ClearKeepPages out of sync.");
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

#ifdef BETAVERSION
ScrapHeapLeakChecker::ScrapHeapLeakChecker() {
    ScrapHeap *pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pStartingHeap = pThreadScrapHeap;
    StartingBytes = pThreadScrapHeap->QTotalAllocated();
    StartingAllocations = pThreadScrapHeap->QTotalAllocations();
}

ScrapHeapLeakChecker::~ScrapHeapLeakChecker() {
    ScrapHeap *pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    BSASSERT(726, pThreadScrapHeap == pStartingHeap, "Scrap heap mismatch; did we switch threads?");
    BSASSERT(729, StartingBytes == pThreadScrapHeap->QTotalAllocated() && StartingAllocations == pThreadScrapHeap->QTotalAllocations(),
        "Scrap heap levels mismatch.");
}
#endif

void ScrapHeap::GetMemoryStats(MemoryStats *apMemoryStats) {}

#ifdef BETAVERSION
bool ScrapHeap::GetBlockAllocContext(const void *apBuffer, MEM_CONTEXT &arMEM_CONTEXT) const {
    arMEM_CONTEXT = MC_CORE_UNKNOWN;
    return true;
}

void ScrapHeap::Validate() {}
#endif
