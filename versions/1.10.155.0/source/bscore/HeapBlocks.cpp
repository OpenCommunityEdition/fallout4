#include "bscore/bsassert.h"
#include "bscore/heapblocks.h"
#include "bscore/heapblocks.local.h"

#undef BS_FILE
#define BS_FILE "HeapBlocks.cpp"

void HeapBlock::Init(unsigned __int64 aiSize) {
    uiMemSize = aiSize;
    FreeOrUsed.Free.pPrevFree = 0;
    pNextFree = 0;
    pPrevious = 0;
}

void HeapBlock::InitAsFree(unsigned __int64 aiSize) {
    uiMemSize = aiSize | 0x4000000000000000;
    BSASSERT(45, (uiMemSize & 0x1FFFFFFFFFFFFFFF) == aiSize, "Heap block size set failure.");
    FreeOrUsed.Free.pPrevFree = 0;
    pNextFree = 0;
    pPrevious = 0;
}

unsigned int HeapBlock::VerifyMemoryCommitted(const HeapBlock *apBlock, unsigned __int64 auiExpectedSize, unsigned int auiPageSize) {
    return 0;
}

namespace {

HeapBlockFreeHead *LeftRight::QThisSide(HeapBlockFreeHead *apNode) {
    return apNode->QLeftChild();
}

HeapBlockFreeHead *LeftRight::QOtherSide(HeapBlockFreeHead *apNode) {
    return apNode->QRightChild();
}

HeapBlockFreeHead *RightLeft::QThisSide(HeapBlockFreeHead *apNode) {
    return apNode->QRightChild();
}

HeapBlockFreeHead *RightLeft::QOtherSide(HeapBlockFreeHead *apNode) {
    return apNode->QLeftChild();
}

}  // namespace

HeapBlockFreeHead *HeapBlockFreeHead::TreeSearch(HeapBlockFreeHead *apTreeRoot, unsigned __int64 auiMinimumSize) {
    HeapBlockFreeHead *pbestNode = 0;
    unsigned __int64 uibestSize = 0xffffffffffffffff;
    while (apTreeRoot) {
        if (uibestSize == auiMinimumSize)
            break;
        unsigned __int64 uinodeSize = apTreeRoot->GetSize();
        if (auiMinimumSize <= uinodeSize && uinodeSize < uibestSize) {
            pbestNode = apTreeRoot;
            uibestSize = uinodeSize;
        }
        if (auiMinimumSize < uinodeSize) {
            apTreeRoot = apTreeRoot->QLeftChild();
        } else if (auiMinimumSize > uinodeSize)
            apTreeRoot = apTreeRoot->QRightChild();
    }
    return pbestNode;
}
