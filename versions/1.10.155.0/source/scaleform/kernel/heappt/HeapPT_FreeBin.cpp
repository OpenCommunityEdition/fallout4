#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/heappt/heappt_freebin.h"

namespace Scaleform { namespace HeapPT {

ListBin::ListBin() : Mask(0) {
    memset(Roots, 0, 512);
}

void ListBin::Reset() {
    Mask = 0;
    memset(&Roots, 0, 512);
}

TreeBin::TreeBin() : Mask(0) {
    memset(Roots, 0, 512);
}

void TreeBin::Reset() {
    Mask = 0;
    memset(&Roots, 0, 512);
}

unsigned __int64 TreeBin::ShiftForTreeIndex(unsigned __int64 aiValue) {
    if (aiValue >= 63)
        return 0;
    return 59 - (aiValue >> 1);
}

void FreeBin::Reset() {
    ListBin1.Mask = 0;
    memset(ListBin1.Roots, 0, 512);
    ListBin2.Mask = 0;
    memset(ListBin2.Roots, 0, 512);
    TreeBin1.Mask = 0;
    memset(TreeBin1.Roots, 0, 512);
    FreeBlocks = 0;
}

void FreeBin::compilerAsserts() {}

void FreeBin::checkBlockIntegrity(const BinLNode *apBinLNode, unsigned __int64 aiValue) const {}

void FreeBin::checkTreeIntegrity(const BinTNode *apBinTNode, unsigned __int64 aiValue) const {}

void FreeBin::CheckIntegrity(unsigned __int64 aiValue) const {}

}}  // namespace Scaleform::HeapPT
