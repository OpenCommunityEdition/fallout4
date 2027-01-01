#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstalignedscraparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/scrapheap.h"

#undef BS_FILE
#define BS_FILE "BSTArray.cpp"

BSTArrayHeapAllocator::BSTArrayHeapAllocator() : pBuffer(0), iAllocSize(0) {}

BSTArrayHeapAllocator::~BSTArrayHeapAllocator() {}

bool BSTArrayHeapAllocator::Allocate(unsigned int aiMinNewSize, unsigned int aiElemSize) {
    unsigned int inewSize = 4;
    if (aiMinNewSize > inewSize)
        inewSize = aiMinNewSize;
    void *ptr = ourMalloc(inewSize * aiElemSize);
    pBuffer = ptr;
    if (ptr)
        iAllocSize = inewSize;
    return ptr != 0;
}

void BSTArrayHeapAllocator::Deallocate() {
    void *data = pBuffer;
    ourFree(data);
    pBuffer = 0;
    iAllocSize = 0;
}

namespace BSTArrayInternal {

void SwapElements(void *apBuffer1, void *apBuffer2, void *apBufferTemp, unsigned int aiElemSize) {
    memmove_s(apBufferTemp, aiElemSize, apBuffer1, aiElemSize);
    memmove_s(apBuffer1, aiElemSize, apBuffer2, aiElemSize);
    memmove_s(apBuffer2, aiElemSize, apBufferTemp, aiElemSize);
}

}  // namespace BSTArrayInternal

bool BSScrapArrayAllocator::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize) {
    BSASSERT(173, !pScrapHeap, "Should only be here when allocating for the first time");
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
        BSASSERT(255, pScrapHeap == MemoryManager::Instance().GetThreadScrapHeap(), "Scrap array used inconsistently across threads.");
        pScrapHeap->Deallocate(pBuffer);
        pBuffer = 0;
        pScrapHeap = 0;
    }
    uiAllocSize = 0;
}

BSTAlignedHeapArrayAllocatorBase::BSTAlignedHeapArrayAllocatorBase() : pBuffer(0), iAllocSize(0) {}

BSTAlignedHeapArrayAllocatorBase::~BSTAlignedHeapArrayAllocatorBase() {}

bool BSTAlignedHeapArrayAllocatorBase::Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize) {
    unsigned int inewSize = 4;
    if (aiMinNewSize > 4)
        inewSize = aiMinNewSize;
    void *pData = ourMemalign(aucAlignment, inewSize * aiElemSize);
    pBuffer = pData;
    if (pData)
        iAllocSize = inewSize;
    return pData != 0;
}

void BSTAlignedHeapArrayAllocatorBase::Deallocate() {
    void *pData = pBuffer;
    if (pData) {
        MemoryManager::Instance().DeallocateAligned(pData);
        pBuffer = 0;
        iAllocSize = 0;
        return;
    }
    pBuffer = 0;
    iAllocSize = 0;
}

BSTAlignedScrapArrayAllocatorBase::BSTAlignedScrapArrayAllocatorBase() {
    pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pBuffer = 0;
    iAllocSize = 0;
}

BSTAlignedScrapArrayAllocatorBase::~BSTAlignedScrapArrayAllocatorBase() {}

bool BSTAlignedScrapArrayAllocatorBase::Allocate(unsigned char aucAlignment, unsigned int aiMinNewSize, unsigned int aiElemSize) {
    BSASSERT(397, !pBuffer, "Allocate called with non-nullptr buffer");
    BSASSERT(398, iAllocSize == 0, "Allocate called with non-0 buffer allocation size");
    unsigned int uiValue = aiMinNewSize > 4 ? aiMinNewSize : 4;
    void *pAllocate = pScrapHeap->Allocate(uiValue * aiElemSize, aucAlignment);
    pBuffer = pAllocate;
    if (pAllocate)
        iAllocSize = uiValue;
    return pAllocate != 0;
}

void BSTAlignedScrapArrayAllocatorBase::Deallocate() {
    BSASSERT(477, pBuffer != 0, "Array buffer nullptr in Deallocate!");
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

bool BSTArrayBase::SetAllocSize(const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned int auiAllocSize,
    unsigned int auiNewAllocSize, unsigned int auiElemSize) {
    bool bres = true;
    unsigned int uiSize = iSize;
    if (auiNewAllocSize < uiSize)
        auiNewAllocSize = uiSize;
    if (auiNewAllocSize != auiAllocSize) {
        if (!auiNewAllocSize) {
            arFunctor.Deallocate();
        } else if (auiNewAllocSize > auiAllocSize) {
            if (!auiAllocSize)
                bres = arFunctor.Allocate(auiNewAllocSize, auiElemSize);
            else
                bres = arFunctor.Reallocate(auiNewAllocSize, uiSize, 0, 0, auiElemSize);
        }
    }
    return bres;
}
