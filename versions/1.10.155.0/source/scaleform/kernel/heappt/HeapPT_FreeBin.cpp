#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/heappt/heappt_freebin.h"

namespace Scaleform { namespace HeapPT {

void ListBin::Reset() {
    Mask = 0;
    memset(&Roots, 0, 512);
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

void FreeBin::compilerAsserts() {}

void FreeBin::checkBlockIntegrity(const BinLNode *apBinLNode, unsigned __int64 aiValue) const {}

void FreeBin::checkTreeIntegrity(const BinTNode *apBinTNode, unsigned __int64 aiValue) const {}

}}  // namespace Scaleform::HeapPT
