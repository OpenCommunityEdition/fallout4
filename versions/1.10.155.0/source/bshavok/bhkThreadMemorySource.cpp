#include "bshavok/bhkthreadmemorysource.h"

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
