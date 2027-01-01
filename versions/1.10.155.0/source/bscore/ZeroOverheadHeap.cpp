#include <windows.h>
#include "bscore/memorydefs.h"
#include "bscore/zerooverheadheap.h"
#ifdef BETAVERSION
#include "bscore/bsassert.h"
#include "bscore/imemorymanagerfile.h"

#undef BS_FILE
#define BS_FILE "ZeroOverheadHeap.cpp"
#endif

ZeroOverheadHeap::~ZeroOverheadHeap() {
    if (pHeap)
        VirtualFree(pHeap, 0, 0x8000);
}

const char *ZeroOverheadHeap::GetName() const {
    return pName;
}

void *ZeroOverheadHeap::Allocate(unsigned __int64 aiValue, unsigned int auiValue) {
    return AllocateAlignImpl(aiValue, 8);
}

void ZeroOverheadHeap::Deallocate(void *apBuffer, unsigned int auiValue) {}

unsigned __int64 ZeroOverheadHeap::TotalSize(const void *apMem) const {
    return Size(apMem) + 4;
}

unsigned int ZeroOverheadHeap::GetPageSize() const {
    return 0;
}

bool ZeroOverheadHeap::ShouldTrySmallBlockPools(unsigned __int64 auiSize, MEM_CONTEXT aeContext) {
    return false;
}

#ifdef BETAVERSION
void ZeroOverheadHeap::CheckHeapIntegrity() {}

int ZeroOverheadHeap::OutputBucketInfo(IMemoryManagerFile *apFile) {
    if (!apFile) {
        BSASSERT(183, false, "apFile");
        return 0;
    }
    int iValue = 0;
    return apFile->Write(&iValue, 4);
}

int ZeroOverheadHeap::OutputBlockInfo(IMemoryManagerFile *apIMemoryManagerFile, bool abValue) {
    if (!apIMemoryManagerFile) {
        BSASSERT(199, false, "apFile");
        return 0;
    }
    int iValue = 0;
    return apIMemoryManagerFile->Write(&iValue, 4);
}

bool ZeroOverheadHeap::GetBlockAllocContext(const void *apBuffer, MEM_CONTEXT &arMEM_CONTEXT) const {
    arMEM_CONTEXT = MC_HEAP_ZERO;
    return true;
}
#endif

UnitTestZeroOverheadHeap::UnitTestZeroOverheadHeap(unsigned int auiSize, const char *apName, unsigned int auiPageSizeFlag) :
                                                   ZeroOverheadHeap(auiSize, apName, auiPageSizeFlag) {}

const void *UnitTestZeroOverheadHeap::QHeap() {
    return pHeap;
}
