#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstalignedscraparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"

BSTArrayHeapAllocator::BSTArrayHeapAllocator() : pBuffer(0), iAllocSize(0) {}

BSTArrayHeapAllocator::~BSTArrayHeapAllocator() {}

bool BSScrapArrayAllocator::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize) {
    ScrapHeap *pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pScrapHeap = pThreadScrapHeap;
    void *pAllocate = pThreadScrapHeap->Allocate(auiMinNewSize * auiElemSize, 8);
    pBuffer = pAllocate;
    if (pAllocate) {
        uiAllocSize = auiMinNewSize;
        return true;
    }
    return false;
}

void BSScrapArrayAllocator::Deallocate() {
    if (pBuffer) {
        pScrapHeap->Deallocate(pBuffer);
        pBuffer = 0;
        pScrapHeap = 0;
    }
    uiAllocSize = 0;
}

BSTAlignedHeapArrayAllocatorBase::BSTAlignedHeapArrayAllocatorBase() : pBuffer(0), iAllocSize(0) {}

BSTAlignedHeapArrayAllocatorBase::~BSTAlignedHeapArrayAllocatorBase() {}

BSTAlignedScrapArrayAllocatorBase::BSTAlignedScrapArrayAllocatorBase() {
    pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pBuffer = 0;
    iAllocSize = 0;
}

BSTAlignedScrapArrayAllocatorBase::~BSTAlignedScrapArrayAllocatorBase() {}

bool BSTAlignedScrapArrayAllocatorBase::Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize) {
    unsigned int uiValue = aiMinNewSize > 4 ? aiMinNewSize : 4;
    void *pAllocate = pScrapHeap->Allocate(uiValue * aiElemSize, aucAlignment);
    pBuffer = pAllocate;
    if (pAllocate)
        iAllocSize = uiValue;
    return pAllocate != 0;
}

void BSTAlignedScrapArrayAllocatorBase::Deallocate() {
    pScrapHeap->Deallocate(pBuffer);
    pBuffer = 0;
    iAllocSize = 0;
}

BSTArrayBase::BSTArrayBase() : iSize(0) {}

BSTArrayBase::~BSTArrayBase() {}

bool BSTArrayBase::InitialReserve(const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) {
    if (auiReserveSize != 0)
        return arFunctor.Allocate(auiReserveSize, auiElemSize);
    return true;
}

unsigned int BSTArrayBase::AddUninitialized(const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiAllocSize,
                                            unsigned int auiElemSize) {
    unsigned int uiSize = iSize;
    if (uiSize < auiAllocSize) {
        iSize = uiSize + 1;
        return uiSize;
    }
    if (auiAllocSize == 0) {
        if (arFunctor.Allocate(1, auiElemSize)) {
            iSize = 1;
            return 0;
        }
        return 0xFFFFFFFF;
    }
    if (arFunctor.Reallocate(uiSize + 1, uiSize, 0, 0, auiElemSize)) {
        ++iSize;
        return iSize - 1;
    }
    return 0xFFFFFFFF;
}
