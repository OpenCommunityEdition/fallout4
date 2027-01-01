#include "scaleform/kernel/heappt/heappt_alloclite.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform { namespace HeapPT {

void AllocLite::pullNode(DualTNode *apDualTNode) {
    FreeBlocks -= apDualTNode->Size;
    SizeTree.Remove(apDualTNode);
    AddrTree.Remove(apDualTNode);
}

void AllocLite::InitSegment(TreeSeg *apTreeSeg) {
    pushNode(reinterpret_cast<DualTNode *>(apTreeSeg->Buffer), apTreeSeg, apTreeSeg->Size >> MinShift);
}

void AllocLite::VisitUnused(Heap::SegVisitor *apSegVisitor, unsigned int auiValue) const {
    visitUnusedInTree(SizeTree.Tree.Root, apSegVisitor, auiValue);
}

}}  // namespace Scaleform::HeapPT
