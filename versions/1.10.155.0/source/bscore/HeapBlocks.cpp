#include "bscore/heapblocks.h"
#include "bscore/heapblocks.local.h"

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
