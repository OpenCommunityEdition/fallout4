#include "bscore/memoryheap.h"
#include "scaleform/kernel/sf_allocaddr.h"
#include "scaleform/kernel/sf_radixtree.h"

namespace Scaleform {

AllocAddr::AllocAddr(MemoryHeap *apMemoryHeap) : pNodeHeap(apMemoryHeap) {
    SizeTree.Tree.Root = 0;
    AddrTree.Root = 0;
}

AllocAddr::~AllocAddr() {
    destroyAll();
}

void AllocAddr::pullNode(AllocAddrNode *apAllocAddrNode) {
    SizeTree.Remove(apAllocAddrNode);
    AddrTree.Remove(apAllocAddrNode);
}

void AllocAddr::AddSegment(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    Free(aiValue, aiValue2);
}

void AllocAddr::RemoveSegment(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    const AllocAddrNode *pLeEq = AddrTree.FindLeEq(aiValue);
    SizeTree.Remove(const_cast<AllocAddrNode *>(pLeEq));
    AddrTree.Remove(const_cast<AllocAddrNode *>(pLeEq));
    splitNode(const_cast<AllocAddrNode *>(pLeEq), aiValue, aiValue2);
}

}  // namespace Scaleform
