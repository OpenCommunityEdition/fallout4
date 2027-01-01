#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstbtreefile.h"

namespace { extern unsigned int uiPageCacheTombstone; }
#undef BS_FILE
#define BS_FILE "BSTBTreeFile.cpp"

BSSystemFile::ErrorCode BSBTreeFile::PageFile::Read(void *apDest, unsigned __int64 auiPageIndex) {
    unsigned __int64 uioffset = 0;
    unsigned __int64 ult = auiPageIndex << uiPageShift;
    if (ult && ult < uiPhysicalSize)
        return File.ReadAt(apDest, uiPageSize, ult, uioffset);
    return BSSystemFile::EC_FAILED;
}

BSSystemFile::ErrorCode BSBTreeFile::PageFile::Write(const void *apSrc, unsigned __int64 auiPageIndex) {
    unsigned __int64 ult = 0;
    BSSystemFile::ErrorCode eresult = BSSystemFile::EC_FAILED;
    unsigned __int64 uioffset = auiPageIndex << uiPageShift;
    if (uioffset && uioffset < uiLogicalSize) {
        eresult = File.Seek(uioffset, BSSystemFile::SM_SET, ult);
        if (!eresult && ult == uioffset) {
            eresult = File.Write(apSrc, uiPageSize, ult);
            if (uioffset + uiPageSize > uiPhysicalSize)
                uiPhysicalSize = uioffset + uiPageSize;
        }
    }
    return eresult;
}

unsigned int BSBTreeFile::PageInfoTable::QRequiredTableSize(unsigned int auiPageCount) {
    unsigned int uitabSize = auiPageCount * 3 >> 1;
    unsigned int ui = 1;
    unsigned int uiactualPageCount = 31;
    while (ui < uitabSize && uiactualPageCount--)
        ui += ui;
    return ui;
}

BSBTreeFile::PageInfoTable::~PageInfoTable() {
}

void BSBTreeFile::PageInfoTable::RemoveFromTable(const BSBTreeFile::PageInfo *apPage) {
    unsigned int uiindex = uiTableSize - 1;
    unsigned int uimask = apPage->uiData & uiindex;
    bool bdone = false;
    do {
        if (ppTable[uimask] == apPage) {
            ppTable[uimask] = reinterpret_cast<PageInfo *>(&uiPageCacheTombstone);
            --uiActiveCount;
            bdone = true;
        }
        uimask = uimask * 5 + 1 & uiindex;
    } while (!bdone);
}

namespace BSBTreeFile {

void PageInfoTable::RemoveFromLRU(PageInfo *apPage) {
    BSASSERT(324, (apPage->uiFlags & 0x40000000) != 0, "Page on release queue that isn't marked for release");
    PageInfo *pRight = apPage->pRight;
    if (pRight == apPage) {
        pLRU = 0;
    } else {
        if (pLRU == apPage)
            pLRU = pRight;
        pRight->pLeft = apPage->pLeft;
        apPage->pLeft->pRight = pRight;
    }
    apPage->uiFlags &= ~0x40000000;
    apPage->pRight = 0;
    apPage->pLeft = 0;
    uiDirtyOnLRU -= apPage->uiFlags >> 31;
}

}  // namespace BSBTreeFile

BSBTreeFile::PageInfo *BSBTreeFile::PageInfoTable::PopLRU() {
    PageInfo *presult = pLRU;
    if (presult) {
        unsigned int mask = uiTableSize - 1;
        unsigned int index = presult->uiData & mask;
        bool removed = false;
        do {
            if (ppTable[index] == presult) {
                ppTable[index] = reinterpret_cast<PageInfo *>(&uiPageCacheTombstone);
                --uiActiveCount;
                removed = true;
            }
            index = index * 5 + 1 & mask;
        } while (!removed);
        PageInfo *next = presult->pRight;
        if (next == presult) {
            pLRU = 0;
        } else {
            if (pLRU == presult)
                pLRU = next;
            next->pLeft = presult->pLeft;
            presult->pLeft->pRight = next;
        }
        presult->uiFlags &= ~0x40000000;
        presult->pRight = 0;
        presult->pLeft = 0;
        uiDirtyOnLRU -= presult->uiFlags >> 31;
    }
    return presult;
}

BSBTreeFile::PageInfo *BSBTreeFile::PageInfoTable::AllocatePage(unsigned __int64 &aruiDirtyIndex) {
    BSBTreeFile::PageInfo *presult = pAvail;
    if (presult) {
        pAvail = presult->pLeft;
        presult->pLeft = 0;
        aruiDirtyIndex = 0;
    } else {
        presult = PopLRU();
        if (presult)
            aruiDirtyIndex = presult->uiFlags & 0x80000000 ? presult->uiData : 0;
    }
    return presult;
}

bool BSBTreeFile::PageInfoTable::AcquireInfo(BSBTreeFile::PageInfo *&arpPage, unsigned __int64 auiPageIndex,
    unsigned __int64 &aruiDirtyIndex, unsigned __int64 &aruiCached, unsigned __int64 auiToAcquireIfCached) {
    PageInfo *presult = 0;
    unsigned int uiindex = 0xFFFFFFFF;
    unsigned int uiinsertPoint = uiindex;
    unsigned int uicount = uiTableSize;
    unsigned int uimask = uiTableSize - 1;
    unsigned int index = static_cast<unsigned int>(auiPageIndex) & uimask;
    bool bdone = false;
    bool bresult = false;
    do {
        if (!ppTable[index]) {
            if (uiinsertPoint == uiindex)
                uiinsertPoint = index;
            bdone = true;
        } else if (ppTable[index] == reinterpret_cast<PageInfo *>(&uiPageCacheTombstone)) {
            if (uiinsertPoint == uiindex)
                uiinsertPoint = index;
        } else if (ppTable[index]->uiData == auiPageIndex) {
            presult = ppTable[index];
            if (presult->uiFlags & 0x40000000) {
                RemoveFromLRU(presult);
                presult->uiFlags |= 1;
            } else {
                presult->uiFlags += static_cast<unsigned int>(auiToAcquireIfCached);
            }
            bresult = true;
            aruiCached = 1;
            aruiDirtyIndex = 0;
            bdone = bresult;
        }
        index = index * 5 + 1 & uimask;
    } while (--uicount && !bdone);
    if (!presult) {
        PageInfo *pNew = pAvail;
        if (pNew) {
            pAvail = pNew->pLeft;
            pNew->pLeft = 0;
            aruiDirtyIndex = 0;
        } else {
            pNew = PopLRU();
            if (pNew)
                aruiDirtyIndex = pNew->uiFlags & 0x80000000 ? pNew->uiData : 0;
        }
        presult = pNew;
        if (presult) {
            presult->uiFlags = 0x20000001;
            presult->uiData = auiPageIndex;
            ppTable[uiinsertPoint] = presult;
            ++uiActiveCount;
            aruiCached = 0;
            bresult = true;
        }
    }
    arpPage = presult;
    return bresult;
}

bool BSBTreeFile::PageInfoTable::AcquireInfo(BSBTreeFile::PageInfo *&arpPage, unsigned __int64 auiPageIndex,
    unsigned __int64 &aruiDirtyIndex) {
    PageInfo *presult = pAvail;
    if (presult) {
        pAvail = presult->pLeft;
        presult->pLeft = 0;
        aruiDirtyIndex = 0;
    } else {
        presult = PopLRU();
        if (presult) {
            unsigned int uiindex = presult->uiFlags & 0x80000000 ? presult->uiData : 0;
            aruiDirtyIndex = uiindex;
        }
    }
    bool bresult = false;
    if (presult) {
        unsigned int uicount = uiTableSize;
        unsigned int uimask = uicount - 1;
        unsigned int uiIndex = static_cast<unsigned int>(auiPageIndex) & uimask;
        do {
            PageInfo *pExisting = ppTable[uiIndex];
            if (!pExisting || pExisting == reinterpret_cast<PageInfo *>(&uiPageCacheTombstone)) {
                presult->uiFlags = 0x20000001;
                presult->uiData = auiPageIndex;
                ppTable[uiIndex] = presult;
                ++uiActiveCount;
                bresult = true;
            } else {
                uiIndex = uiIndex * 5 + 1 & uimask;
            }
            --uicount;
        } while (uicount && !bresult);
    }
    arpPage = presult;
    return bresult;
}

void BSBTreeFile::PageInfoTable::ReleaseInfo(BSBTreeFile::PageInfo *&arpPage) {
    unsigned int uiflags = arpPage->uiFlags - 1;
    if (!(uiflags & 0xFFFFFFF)) {
        if (uiflags & 0x10000000) {
            arpPage->uiFlags = 0;
            arpPage->pLeft = pAvail;
            pAvail = arpPage;
        } else {
            if (pLRU) {
                arpPage->pRight = pLRU;
                arpPage->pLeft = pLRU->pLeft;
                pLRU->pLeft->pRight = arpPage;
                pLRU->pLeft = arpPage;
            } else {
                arpPage->pLeft = arpPage->pRight = arpPage;
                pLRU = arpPage;
            }
            uiDirtyOnLRU += uiflags >> 31;
            arpPage->uiFlags = uiflags | 0x40000000;
        }
        arpPage = 0;
    } else {
        arpPage->uiFlags = uiflags;
    }
}

BSBTreeFile::MemoryPager::MemoryPager(unsigned int auiPageCount, unsigned int auiPageSize) {
    uiPageSize = auiPageSize;
}

BSBTreeFile::MemoryPager::~MemoryPager() {
}

bool BSBTreeFile::MemoryPager::AcquireRoot(void *&arpPage, unsigned __int64 &aruiRootPageIndex, unsigned int &aruiFresh) {
    aruiFresh = 1;
    return AllocatePage(arpPage, aruiRootPageIndex);
}

bool BSBTreeFile::MemoryPager::AllocatePage(void *&arpPage, unsigned __int64 &aruiPageIndex) {
    AutoMemContext tempMemContext5(MC_FILE_SYSTEM, false, __FILE__, __LINE__);
    MemoryManager *pManager = &MemoryManager::Instance();
    void *ppage = pManager->AllocateAligned(uiPageSize, 128);
    arpPage = ppage;
    aruiPageIndex = reinterpret_cast<unsigned __int64>(ppage);
    return ppage != 0;
}

void BSBTreeFile::MemoryPager::DeallocatePage(void *apPage) {
    AutoMemContext tempMemContext6(MC_FILE_SYSTEM, false, __FILE__, __LINE__);
    MemoryManager::Instance().DeallocateAligned(apPage);
}
