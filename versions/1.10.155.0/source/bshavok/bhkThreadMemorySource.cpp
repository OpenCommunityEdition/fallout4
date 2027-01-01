#include <windows.h>
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/imemoryheap.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhkthreadmemorysource.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

extern const char *pname;

namespace {

unsigned int bhkThreadMemorySourceRunPMP(IMemoryHeap *apHeap, unsigned int auiMemoryPass, unsigned __int64 aDesiredSize) {
    bool bResult = false;
    return MemoryManager::Instance().ProcessMemoryProblem(apHeap, auiMemoryPass, &bResult, aDesiredSize);
}

bool IsLargeRowBlockSize(int aSize) {
    return aSize == 1024 || aSize == 2048 || aSize == 0x1000 || aSize == 0x2000;
}

}  // namespace

bhkThreadMemorySource::FreeBlock *bhkThreadMemorySource::BlockPage::PopBlock() {
    bhkThreadMemorySource::FreeBlock *pBlocks2 = pBlocks;
    pBlocks = pBlocks2->pNext;
    --usFreeElem;
    return pBlocks2;
}

void bhkThreadMemorySource::BlockPage::PushBlock(bhkThreadMemorySource::FreeBlock *apBlock) {
    apBlock->pNext = pBlocks;
    ++usFreeElem;
    pBlocks = apBlock;
}

void bhkThreadMemorySource::Row::RemoveFullPage(bhkThreadMemorySource::BlockPage *apPage) {
    bhkThreadMemorySource::BlockPage *pRight = apPage->pRight;
    if (pRight == apPage) {
        pPageList = 0;
        pCurrAlloc = 0;
    } else {
        if (apPage == pCurrAlloc)
            pCurrAlloc = 0;
        if (apPage == pPageList)
            pPageList = pRight;
        pRight->pLeft = apPage->pLeft;
        apPage->pLeft->pRight = pRight;
    }
    apPage->pRight = 0;
    apPage->pLeft = 0;
    iTotalFreeBlocks -= apPage->usTotalElem;
    iTotalBytes -= 0x2000;
}

void bhkThreadMemorySource::Row::InsertEmptyPage(bhkThreadMemorySource::BlockPage *apPage) {
    if (pPageList) {
        apPage->pRight = pPageList;
        apPage->pLeft = pPageList->pLeft;
        pPageList->pLeft->pRight = apPage;
        pPageList->pLeft = apPage;
    } else {
        apPage->pRight = apPage;
        apPage->pLeft = apPage;
        pPageList = apPage;
    }
}

void bhkThreadMemorySource::Row::InsertNonEmptyPage(bhkThreadMemorySource::BlockPage *apPage) {
    if (pPageList) {
        apPage->pRight = pPageList;
        apPage->pLeft = pPageList->pLeft;
        pPageList->pLeft->pRight = apPage;
        pPageList->pLeft = apPage;
    } else {
        apPage->pLeft = apPage;
        apPage->pRight = apPage;
    }
    pPageList = apPage;
    if (!pCurrAlloc)
        pCurrAlloc = apPage;
}

int bhkThreadMemorySource::QSmallRowIndexForSize(unsigned __int64 aiSize) {
    return aiSize + 15 >> 4;
}

int bhkThreadMemorySource::QLargeRowIndexForSize(unsigned __int64 aiSize) {
    return aiSize - 1 >> 10;
}

bool bhkThreadMemorySource::QPtrInSource(const void *apPtr) const {
    return apPtr >= pAllocBase && apPtr < pAddressSpaceEnd;
}

bool bhkThreadMemorySource::QPtrInRows(const void *apPtr) const {
    return apPtr >= pBlockPageCommit && apPtr < pAddressSpaceEnd;
}

void *bhkThreadMemorySource::BaseAllocate(unsigned __int64 ainBytes, int &arOutBytes) {
    BSAutoLock<BSCriticalSection> autoLock(Lock);
    return BaseBlockAllocate(ainBytes + 15 & ~0xF, arOutBytes);
}

void bhkThreadMemorySource::BaseBlockFree(void *apPtr, unsigned __int64 ainBytes) {
    if (apPtr >= pBlockPageCommit && apPtr < pAddressSpaceEnd) {
        if (static_cast<int>(ainBytes + 15 >> 4) < 41)
            BaseRowBlockFree(pRowA[pSmallRowIndexA[static_cast<int>(ainBytes + 15 >> 4)]], apPtr);
        else
            BaseRowBlockFree(pRowA[pLargeRowIndexA[static_cast<int>(ainBytes - 1 >> 10)]], apPtr);
    } else {
        BaseNonRowBlockFree(apPtr);
    }
}

void bhkThreadMemorySource::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {}

int bhkThreadMemorySource::getAllocatedSize(const void *apPtr, int ainBytes) const {
    if (apPtr >= pAllocBase && apPtr < pAddressSpaceEnd)
        return ainBytes + 15 & ~0xF;
    return MemoryManager::Instance().Size(apPtr);
}

void bhkThreadMemorySource::Deallocate(void *apBuffer, unsigned int auiValue) {
    BSAutoLock<BSCriticalSection> autoLock(Lock);
    BaseNonRowBlockFree(apBuffer);
}

bool bhkThreadMemorySource::PointerInHeap(const void *apPointer) const {
    return apPointer >= pAllocBase && apPointer < pAddressSpaceEnd;
}

bool bhkThreadMemorySource::ShouldTrySmallBlockPools(unsigned __int64 aiValue, MEM_CONTEXT aeMEM_CONTEXT) {
    return aiValue <= 512;
}

const char *bhkThreadMemorySource::GetName() const {
    return pname;
}

unsigned int bhkThreadMemorySource::GetPageSize() const {
    return 0x40000;
}
