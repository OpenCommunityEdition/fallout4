#include <windows.h>
#include "bscore/abstractheap.h"
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/heapblocks.h"
#include "bscore/imemoryheap.h"
#include "bscore/memoryheap.h"
#include "bscore/memoryreportingstructs.h"
#ifdef BETAVERSION
#include "bscore/imemorymanagerfile.h"
#endif

MemoryHeap::MemoryHeap(unsigned __int64 aiSize, unsigned __int64 aiInitialSize, const char *apName, bool abSupportsSwapping,
                       bool abAllowDecommits) : AbstractHeap(aiSize, aiInitialSize, apName, 0x10000, abSupportsSwapping, abAllowDecommits),
                       bDeletingHeap(false) {
    InitHeap();
}

MemoryHeap::MemoryHeap(unsigned __int64 aiSize, unsigned __int64 aiInitialSize, const char *apName, unsigned int aJunk) :
                       AbstractHeap(aiSize, aiInitialSize, apName, 0x10000, false, true), bDeletingHeap(false) {}

MemoryHeap::~MemoryHeap() {
    DeleteHeap();
    bDeletingHeap = true;
}

void *MemoryHeap::DoHeapAllocation(unsigned __int64 aiSize, unsigned __int64 aiInitialSize) {
    void *paddr = VirtualAlloc(0, aiSize, 8192, 4);
    if (paddr && aiInitialSize) {
        GetName();
        if (!VirtualAlloc(paddr, aiInitialSize, 4096, 4)) {
            VirtualFree(paddr, 0, 32768);
            return 0;
        }
        return paddr;
    }
    return paddr;
}

void MemoryHeap::DoHeapFree(void *apPtr) {
    VirtualFree(apPtr, 0, 32768);
}

void *MemoryHeap::Allocate(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return BaseAllocate(auiSize, auiAlignment, true);
}

void MemoryHeap::Deallocate(void *apBuffer, unsigned int auiValue) {
    if (apBuffer)
        BaseFree(apBuffer);
}

unsigned __int64 MemoryHeap::TotalSize(const void *apPointer) const {
    return static_cast<const HeapBlock *>(apPointer)[-1].GetTotalSize();
}

int MemoryHeap::GetCalculatedMemoryUsed() {
    return 0;
}

int MemoryHeap::GetReportedMemoryUsed() {
    return 0;
}

void MemoryHeap::GetHeapStats(HeapStats *apStats, bool abFullBlockInfo) {
    AbstractHeap::GetHeapStats(apStats, abFullBlockInfo);
}

#ifdef BETAVERSION
int MemoryHeap::OutputBucketInfo(IMemoryManagerFile *apFile) {
    return AbstractHeap::OutputBucketInfo(apFile);
}

int MemoryHeap::OutputBlockInfo(IMemoryManagerFile *apFile, bool abOutputWalk) {
    int iValue;
    if (!bSupportsSwapping) {
        iValue = AbstractHeap::OutputBlockInfo(apFile, abOutputWalk);
    } else {
        int iValue2 = 0;
        iValue = apFile->Write(&iValue2, 4);
    }
    return iValue;
}
#endif

UnitTestMemoryHeap::~UnitTestMemoryHeap() {}

void UnitTestMemoryHeap::DeallocateWithoutDefragment(void *apPointer) {
    if (apPointer) {
        BSAutoLock<BSCriticalSection> lock(CriticalSectionO);
        iBlockMemAllocated += 0xffffffffffffffe0 - (static_cast<HeapBlock *>(apPointer)[-1].GetSize() + 15 & 0xFFFFFFFFFFFFFFF0);
        AddBlockToFreeList(HeapBlock::MemToBlock(apPointer));
    }
}

const unsigned int UnitTestMemoryHeap::QLargeBlockSize() {
    return 528;
}

const HeapBlockFreeHead *UnitTestMemoryHeap::QLargeBlockTree(unsigned int auiSize) {
    return LargeFreeTreeA[AbstractHeap::GetLargeFreeTreeForSize(auiSize)];
}

const unsigned int UnitTestMemoryHeap::QAlignSize() {
    return 16;
}
