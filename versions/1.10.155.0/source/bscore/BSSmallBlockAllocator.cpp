#include <windows.h>
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bssmallblockallocator.h"

namespace BSSmallBlockAllocatorUtil {

Pool::Pool() : pPageList(0), pCurrAlloc(0), TotalFreeBlocks(0), TotalAllocatedBlocks(0), TotalBytes(0), ElementSize(0) {}

Pool::~Pool() {}

void Pool::RemovePage(BlockPage *apPage) {
    BlockPage *pRight = apPage->pRight;
    if (pRight == apPage) {
        pPageList = 0;
    } else {
        if (apPage == pPageList)
            pPageList = pRight;
        pRight->pLeft = apPage->pLeft;
        apPage->pLeft->pRight = pRight;
    }
    if (apPage == pCurrAlloc)
        pCurrAlloc = 0;
    unsigned short usFreeElem = apPage->FreeElem;
    TotalFreeBlocks -= usFreeElem;
    unsigned short usTotalElem = apPage->TotalElem;
    TotalBytes -= 0x2000;
    TotalAllocatedBlocks += usFreeElem - usTotalElem;
    apPage->pRight = 0;
    apPage->pLeft = 0;
}

void Pool::UpdateTotalsFromPage(BlockPage *apPage) {
    unsigned short usFreeElem = apPage->FreeElem;
    TotalFreeBlocks += usFreeElem;
    unsigned short usTotalElem = apPage->TotalElem;
    TotalBytes += 0x2000;
    TotalAllocatedBlocks += usTotalElem - usFreeElem;
}

void Pool::InsertNonEmptyPage(BlockPage *apPage) {
    unsigned short usFreeElem = apPage->FreeElem;
    TotalFreeBlocks += usFreeElem;
    unsigned short usTotalElem = apPage->TotalElem;
    TotalBytes += 0x2000;
    TotalAllocatedBlocks += usTotalElem - usFreeElem;
    if (pPageList) {
        apPage->pRight = pPageList;
        apPage->pLeft = pPageList->pLeft;
        pPageList->pLeft->pRight = apPage;
        pPageList->pLeft = apPage;
    } else {
        apPage->pRight = apPage;
        apPage->pLeft = apPage;
    }
    pPageList = apPage;
    if (!pCurrAlloc)
        pCurrAlloc = apPage;
}

void Pool::InsertEmptyPage(BlockPage *apPage) {
    unsigned short usFreeElem = apPage->FreeElem;
    TotalFreeBlocks += usFreeElem;
    unsigned short usTotalElem = apPage->TotalElem;
    TotalBytes += 0x2000;
    TotalAllocatedBlocks += usTotalElem - usFreeElem;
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

}  // namespace BSSmallBlockAllocatorUtil

bool BSSmallBlockAllocator::GetPoolContextInfo(unsigned int *apInfoDest, unsigned int auiPoolIndex) const {
    return false;
}

bool BSSmallBlockAllocator::QBlockInStore(const void *apBlock) const {
    return apBlock >= pAllocBase && apBlock < pBlockPageCommit;
}

unsigned int BSSmallBlockAllocator::QTotalPools() const {
    return 64;
}

void BSSmallBlockAllocator::RequestDecommit() {
    BSAutoLock<BSCriticalSection> autoLock(Lock);
    PopUnusedBlockPages();
}

void *BSSmallBlockAllocator::AllocateAlignImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return BaseAllocate(auiSize, auiAlignment, true);
}

void *BSSmallBlockAllocator::TryAllocateImpl(unsigned __int64 auiSize, unsigned int auiAlignment) {
    return BaseAllocate(auiSize, auiAlignment, false);
}

bool BSSmallBlockAllocator::ContainsBlockImpl(const void *apBlock) const {
    return apBlock >= pAllocBase && apBlock < pBlockPageCommit;
}

namespace BSSmallBlockAllocatorUtil {

UserPoolBase::~UserPoolBase() {}

}  // namespace BSSmallBlockAllocatorUtil
