#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bssmallblockallocator.h"
#ifdef BETAVERSION
#include "bscore/memorydefs.h"
#endif

#undef BS_FILE
#define BS_FILE "BSSmallBlockAllocator.cpp"

namespace BSSmallBlockAllocatorUtil {

Pool::Pool() : pPageList(0), pCurrAlloc(0), TotalFreeBlocks(0), TotalAllocatedBlocks(0), TotalBytes(0), ElementSize(0) {}

Pool::~Pool() {}

void Pool::RemovePage(BlockPage *apPage) {
    BlockPage *pRight = apPage->pRight;
    if (pRight == apPage) {
        BSASSERT(141, pRight == pPageList, "Not only page");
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
    TotalAllocatedBlocks += usFreeElem - apPage->TotalElem;
    TotalBytes -= 0x2000;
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
    BSASSERT(181, apPage->FreeElem != 0, "Page empty");
    BSASSERT(182, !apPage->pLeft && !apPage->pRight, "Page still linked");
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
    BSASSERT(272, apPage->FreeElem == 0, "Page not empty");
    BSASSERT(273, !apPage->pLeft && !apPage->pRight, "Page still linked");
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

void *BSSmallBlockAllocatorUtil::Pool::AllocateFromPage(BSSmallBlockAllocatorUtil::BlockPage *apPage) {
    FreeBlock *pblock = apPage->pBlocks;
    apPage->pBlocks = pblock->pNext;
    --apPage->FreeElem;
    --TotalFreeBlocks;
    ++TotalAllocatedBlocks;
    if (!apPage->FreeElem) {
        BlockPage *next = apPage->pRight;
        if (next == apPage) {
            pPageList = 0;
        } else {
            if (apPage == pPageList)
                pPageList = next;
            next->pLeft = apPage->pLeft;
            apPage->pLeft->pRight = next;
        }
        if (apPage == pCurrAlloc)
            pCurrAlloc = 0;
        unsigned int free = apPage->FreeElem;
        TotalFreeBlocks -= free;
        TotalAllocatedBlocks -= apPage->TotalElem - free;
        TotalBytes -= 8192;
        apPage->pRight = 0;
        apPage->pLeft = 0;
        unsigned int uiValue = apPage->FreeElem;
        TotalFreeBlocks += uiValue;
        TotalAllocatedBlocks += apPage->TotalElem - uiValue;
        TotalBytes += 8192;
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
    } else {
        pCurrAlloc = apPage;
    }
    return pblock;
}

bool BSSmallBlockAllocatorUtil::Pool::DeallocateToPage(BSSmallBlockAllocatorUtil::BlockPage *apPage, void *apPtr) {
    static_cast<Pool *>(apPtr)->pPageList = reinterpret_cast<BlockPage *>(apPage->pBlocks);
    ++apPage->FreeElem;
    apPage->pBlocks = static_cast<FreeBlock *>(apPtr);
    --TotalAllocatedBlocks;
    ++TotalFreeBlocks;
    bool bresult = false;
    if (apPage->FreeElem != 1 || apPage == pPageList) {
        bresult = apPage->FreeElem == apPage->TotalElem;
    } else {
        BlockPage *prev = apPage->pRight;
        BlockPage *null = 0;
        if (prev == apPage) {
            pPageList = null;
        } else {
            prev->pLeft = apPage->pLeft;
            apPage->pLeft->pRight = prev;
        }
        if (apPage == pCurrAlloc)
            pCurrAlloc = null;
        int n = apPage->FreeElem;
        TotalFreeBlocks -= n;
        TotalAllocatedBlocks += n - apPage->TotalElem;
        TotalBytes -= 8192;
        apPage->pRight = null;
        apPage->pLeft = null;
        n = apPage->FreeElem;
        TotalFreeBlocks += n;
        TotalAllocatedBlocks += apPage->TotalElem - n;
        TotalBytes += 8192;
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
        if (pCurrAlloc == null)
            pCurrAlloc = apPage;
    }
    return bresult;
}

#ifdef BETAVERSION
void BSSmallBlockAllocator::SetBlockAllocContext(const void *apBlock, MEM_CONTEXT aeContext) {}

bool BSSmallBlockAllocator::GetBlockAllocContext(const void *apBuffer, MEM_CONTEXT &arMEM_CONTEXT) const {
    arMEM_CONTEXT = MC_CORE_SMALL_BLOCK;
    return true;
}

unsigned int BSSmallBlockAllocator::GetBlockAllocCheckPoint(const void *apBlock) const {
    return 0;
}

void BSSmallBlockAllocator::SetBlockAllocStackTrace(const void *apBlock, unsigned int auiCallStackRecord) {}
#endif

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
