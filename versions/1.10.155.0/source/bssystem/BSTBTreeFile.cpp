#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstbtreefile.h"

#undef BS_FILE
#define BS_FILE "BSTBTreeFile.cpp"

BSSystemFile::ErrorCode BSBTreeFile::PageFile::Read(void *apDest, unsigned __int64 auiPageIndex) {
    unsigned __int64 uioffset = 0;
    unsigned __int64 ult = auiPageIndex << uiPageShift;
    if (ult && ult < uiPhysicalSize)
        return File.ReadAt(apDest, uiPageSize, ult, uioffset);
    return BSSystemFile::EC_FAILED;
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
