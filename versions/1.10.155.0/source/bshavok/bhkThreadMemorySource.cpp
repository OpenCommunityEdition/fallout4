#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscriticalsection.h"
#include "bscore/heapblocks.h"
#include "bscore/imemoryheap.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bshavok/bhkthreadmemorysource.h"
#include "bssystem/bsfixedstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#ifdef BETAVERSION
#include "bshavok/bhkthreadmemorysource.local.h"
#endif

#undef BS_FILE
#define BS_FILE "bhkThreadMemorySource.cpp"
extern const char *pname;
const unsigned __int64 LARGE_BLOCK_UNIT = 1024;

namespace {

BSFixedString AllocNameC("bhkThreadMemorySource");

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

void bhkThreadMemorySource::Row::RemovePage(bhkThreadMemorySource::BlockPage *apPage) {
    bhkThreadMemorySource::BlockPage *pRight = apPage->pRight;
    if (pRight == apPage) {
        BSASSERT(146, !pCurrAlloc || pRight == pCurrAlloc, "Not only page");
        BSASSERT(147, pRight == pPageList, "Not only page");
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
}

void bhkThreadMemorySource::Row::RemoveFullPage(bhkThreadMemorySource::BlockPage *apPage) {
    RemovePage(apPage);
    iTotalFreeBlocks -= apPage->usTotalElem;
    iTotalBytes -= 0x2000;
}

void bhkThreadMemorySource::Row::InsertEmptyPage(bhkThreadMemorySource::BlockPage *apPage) {
    BSASSERT(180, apPage->usFreeElem == 0, "Page is not empty.");
    BSASSERT(181, apPage != pCurrAlloc, "Page should not be current allocation page.");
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
    BSASSERT(200, apPage->usFreeElem != 0, "Page should not be empty.");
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

int bhkThreadMemorySource::QLargeFreeTreeForSize(unsigned __int64 aiSize) {
    // One tree for each power of two.
    unsigned int uiresult = 0;
    _BitScanReverse(reinterpret_cast<unsigned long *>(&uiresult), static_cast<unsigned long>((aiSize + LARGE_BLOCK_UNIT - 1) / LARGE_BLOCK_UNIT));
    BSASSERT(382, uiresult <= 32, "invalid index");
    return uiresult;
}

bool bhkThreadMemorySource::QPtrInSource(const void *apPtr) const {
    return apPtr >= pAllocBase && apPtr < pAddressSpaceEnd;
}

bool bhkThreadMemorySource::QPtrInRows(const void *apPtr) const {
    return apPtr >= pBlockPageCommit && apPtr < pAddressSpaceEnd;
}

bhkThreadMemorySource::MegaBlockPage *bhkThreadMemorySource::AddrToMegaBlockPage(const void *apPtr) const {
    BSASSERT(501, QPtrInRows(apPtr), "Address not valid for mega page blocks.");
    return reinterpret_cast<MegaBlockPage *>(pAllocBase + ((static_cast<const char *>(apPtr) - pAllocBase) & ~static_cast<__int64>(0x1FFFFF)));
}

void bhkThreadMemorySource::AddFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes) {
    apBlock->SetNextFree(0);
    apBlock->SetPrevFree(0);
    int units = ainBytes + 15 >> 4;
    if (units < 41) {
        HeapBlock *pprev = pListA[units];
        if (pprev) {
            apBlock->SetNextFree(pprev);
            apBlock->SetPrevFree(pprev->PrevFree());
            if (apBlock->PrevFree())
                apBlock->PrevFree()->SetNextFree(apBlock);
            pprev->SetPrevFree(apBlock);
        }
        pListA[units] = apBlock;
    } else {
        unsigned long index = 0;
        _BitScanReverse(&index, static_cast<unsigned long>(ainBytes + 1023 >> 10));
        HeapBlockFreeHead::TreeInsert(pLargeFreeTreeA[static_cast<int>(index)], apBlock);
    }
    ++iTotalFreeBlocks;
}

void *bhkThreadMemorySource::PrepareBlockForUse(HeapBlock *apBlock, int &arOutBytes) {
    BSASSERT(977, apBlock, "Preparing a null block.");
    apBlock->SetAsAllocated();
    BSASSERT(979, apBlock == pLastBlock || apBlock->Next()->Prev() == apBlock, "Pointer has been trashed");
    BSASSERT(980, apBlock == pFirstBlock || apBlock->Prev()->Next() == apBlock, "Pointer has been trashed");
    arOutBytes = static_cast<int>(apBlock->GetSize());
    iTotalAllocated += arOutBytes;
    return apBlock->GetMem(0);
}

void *bhkThreadMemorySource::BaseAllocate(unsigned __int64 ainBytes, int &arOutBytes) {
    BSAutoLock<BSCriticalSection> autoLock(Lock);
    return BaseBlockAllocate(ainBytes + 15 & ~0xF, arOutBytes);
}

void bhkThreadMemorySource::FreeBlockPage(bhkThreadMemorySource::BlockPage *apPage, bhkThreadMemorySource::MegaBlockPage *apOwner) {
    apPage->pRight = apOwner->pFreeBlockPages;
    ++apOwner->uiFreeBlockPages;
    apOwner->pFreeBlockPages = apPage;
    ++iTotalFreeBlockPages;
    if (apOwner->uiFreeBlockPages == 1) {
        MegaBlockPage *pright = apOwner->pRight;
        if (pright != apOwner && apOwner != pMegaBlockPageList) {
            pright->pLeft = apOwner->pLeft;
            apOwner->pLeft->pRight = pright;
            apOwner->pRight = pMegaBlockPageList;
            apOwner->pLeft = pMegaBlockPageList->pLeft;
            pMegaBlockPageList->pLeft->pRight = apOwner;
            pMegaBlockPageList->pLeft = apOwner;
            pMegaBlockPageList = apOwner;
        }
        if (!pCurrMegaBlockPageAlloc)
            pCurrMegaBlockPageAlloc = apOwner;
    } else if (apOwner->uiFreeBlockPages == 255 && bAllowDecommits) {
        MegaBlockPage *next = apOwner->pRight;
        if (next != apOwner && iTotalFreeBlockPages - 255 > 0 && apOwner == reinterpret_cast<MegaBlockPage *>(pBlockPageCommit)) {
            if (apOwner == pCurrMegaBlockPageAlloc)
                pCurrMegaBlockPageAlloc = 0;
            if (apOwner == pMegaBlockPageList)
                pMegaBlockPageList = next;
            next->pLeft = apOwner->pLeft;
            apOwner->pLeft->pRight = next;
            pBlockPageCommit = &pBlockPageCommit[0x200000];
            VirtualFree(apOwner, 0x200000, 16384);
            iTotalFreeBlockPages -= 255;
            iTotalAllocated -= 0x200000;
        }
    }
}

void bhkThreadMemorySource::FreeBlockPage(BlockPage *apPage) { FreeBlockPage(apPage, AddrToMegaBlockPage(apPage)); }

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

void *bhkThreadMemorySource::blockAlloc(int ainBytes) {
    return bhkThreadMemorySource::bufAlloc(ainBytes);
}

void bhkThreadMemorySource::blockFree(void *apPtr, int ainBytes) {
    if (apPtr >= pAllocBase && apPtr < pAddressSpaceEnd) {
        BaseFree(apPtr, ainBytes);
        return;
    }
    MemoryManager::Instance().DeallocateAligned(apPtr);
}

void bhkThreadMemorySource::bufFree(void *apPtr, int aiNumBytes) {
    if (apPtr >= pAllocBase && apPtr < pAddressSpaceEnd) {
        BaseFree(apPtr, aiNumBytes);
        return;
    }
    MemoryManager::Instance().DeallocateAligned(apPtr);
}

void *bhkThreadMemorySource::bufRealloc(void *pold, int oldNumBytes, int &reqNumBytesInOut) {
    void *presult = bufAlloc(reqNumBytesInOut);
    int incopy = reqNumBytesInOut;
    if (oldNumBytes < incopy)
        incopy = oldNumBytes;
    BSmemcpy(presult, incopy, pold, incopy);
    if (pold >= pAllocBase && pold < pAddressSpaceEnd)
        BaseFree(pold, oldNumBytes);
    else
        MemoryManager::Instance().DeallocateAligned(pold);
    return presult;
}

void bhkThreadMemorySource::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &arMemoryStatistics) const {}

int bhkThreadMemorySource::getAllocatedSize(const void *apPtr, int ainBytes) const {
    if (apPtr >= pAllocBase && apPtr < pAddressSpaceEnd)
        return ainBytes + 15 & ~0xF;
    return MemoryManager::Instance().Size(apPtr);
}

unsigned __int64 bhkThreadMemorySource::Size(const void *apPointer) const {
    return static_cast<const HeapBlock *>(apPointer)[-1].GetSize();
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

namespace {

#ifdef BETAVERSION
BlockInfo::BlockInfo() : StackTrace(0), eContext(MC_HAVOK_SYSTEM), Allocated(true) {}

BlockInfo::BlockInfo(unsigned int aStackTrace, MEM_CONTEXT aeContext, bool aAllocated) : StackTrace(aStackTrace), eContext(aeContext),
                     Allocated(aAllocated) {}
#endif

}  // namespace

#ifdef BETAVERSION
void bhkThreadMemorySource::CheckHeapIntegrity() {}
#endif
