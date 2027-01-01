#include "bscore/memorydefs.h"
#include "bscore/zerooverheadheap.h"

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

UnitTestZeroOverheadHeap::UnitTestZeroOverheadHeap(unsigned int auiSize, const char *apName, unsigned int auiPageSizeFlag) :
                                                   ZeroOverheadHeap(auiSize, apName, auiPageSizeFlag) {}

const void *UnitTestZeroOverheadHeap::QHeap() {
    return pHeap;
}
