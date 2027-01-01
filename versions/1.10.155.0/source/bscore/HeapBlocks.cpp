#include "bscore/heapblocks.h"
#include "bscore/heapblocks.local.h"

void HeapBlock::Init(unsigned __int64 aiSize) {
    uiMemSize = aiSize;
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
