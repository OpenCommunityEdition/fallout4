#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/ipackagedata.h"

BGSPackageDataList::BGSPackageDataList() {
    pDataA = 0;
    pUIDsA = 0;
    uiDataSize = 0;
    ucNextUID = 0;
}

BGSPackageDataList::~BGSPackageDataList() {
    DeleteData();
}

unsigned char BGSPackageDataList::GetNextUID() {
    unsigned char ucresult = ucNextUID;
    bool bkeepLooking = true;
    unsigned int uiattempts = 0;
    while (bkeepLooking && uiattempts < 255) {
        ucresult = ucNextUID;
        unsigned int i = uiDataSize;
        ++uiattempts;
        unsigned char ucNext = ucresult + 1;
        ucNextUID = ucNext;
        if (ucNextUID >= 255)
            ucNextUID = 0;
        bkeepLooking = false;
        for (unsigned int i2 = 0; i2 < i; ++i2) {
            if (pUIDsA[i2] == ucresult) {
                bkeepLooking = true;
                i2 = i;
            }
        }
    }
    if (bkeepLooking)
        ucresult = 255;
    return ucresult;
}

IPackageData *BGSPackageDataList::GetByUID(unsigned char aiUid) const {
    IPackageData *presult = 0;
    unsigned short count = uiDataSize;
    for (unsigned int i = 0; i < count; ++i) {
        if (pUIDsA[i] == aiUid) {
            presult = pDataA[i];
            i = count;
        }
    }
    return presult;
}

void BGSPackageDataList::RemoveByUID(unsigned char aiUid) {
    unsigned int i = 0;
    while (i < uiDataSize) {
        if (pUIDsA[i] == aiUid) {
            IPackageData *pdata = pDataA[i];
            for (unsigned int j = i + 1; j < uiDataSize; ++j) {
                pDataA[j - 1] = pDataA[j];
                pUIDsA[j - 1] = pUIDsA[j];
            }
            if (pdata)
                delete pdata;
            --uiDataSize;
            return;
        }
        ++i;
    }
}

bool BGSPackageDataList::MoveTowardFront(const IPackageData *apData) {
    unsigned int iresult = uiDataSize;
    unsigned int i = 0xFFFFFFFF;
    unsigned int i2 = 0;
    if (iresult) {
        do {
            if (pDataA[i2] == apData) {
                i = i2;
                i2 = iresult;
            }
            ++i2;
        } while (i2 < iresult);
        if (!i)
            goto notFound;
    }
    if (i >= iresult) {
    notFound:
        return false;
    }
    unsigned int prev = i - 1;
    if (prev >= iresult)
        return true;
    IPackageData *ptemp = pDataA[prev];
    pDataA[prev] = pDataA[i];
    pDataA[i] = ptemp;
    unsigned char *uids = pUIDsA;
    unsigned char *a = &uids[i];
    unsigned char *b = &uids[prev];
    unsigned char temp = *a;
    *a = *b;
    *b = temp;
    return true;
}

bool BGSPackageDataList::QUsesCurrLoc() const {
    unsigned int i = 0;
    bool bresult = false;
    while (i < uiDataSize) {
        IPackageData *entry = pDataA[i];
        if (entry && entry->QIsCurrLoc()) {
            i = uiDataSize;
            bresult = true;
        }
        ++i;
    }
    return bresult;
}

void BGSPackageDataList::DeleteData() {
    if (uiDataSize) {
        for (unsigned int i = 0; i < uiDataSize; ++i) {
            IPackageData *pIPackageData = pDataA[i];
            if (pIPackageData)
                delete pIPackageData;
        }
        IPackageData **data = pDataA;
        delete[] data;
        unsigned char *pData = pUIDsA;
        delete[] pData;
    }
    pDataA = 0;
    pUIDsA = 0;
    uiDataSize = 0;
    ucNextUID = 0;
}

void BGSPackageDataList::InitLoadGame(BGSLoadFormBuffer *apLoadFormBuffer) {}
