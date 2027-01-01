#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/ipackagedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSPackageDataList::BGSPackageDataList() {
    pDataA = 0;
    pUIDsA = 0;
    uiDataSize = 0;
    ucNextUID = 0;
}

BGSPackageDataList::~BGSPackageDataList() {
    DeleteData();
}

void BGSPackageDataList::InitItems(TESForm *apOwner) {
    for (unsigned int i = 0; i < uiDataSize; ++i)
        pDataA[i]->InitItem(apOwner);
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

void BGSPackageDataList::RemapInterruptData(PACK_INTERRUPT_TARGET aeTargetData, PACK_INTERRUPT_LOCATION aeLocationData,
                                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    for (unsigned int i = 0; i < uiDataSize; ++i) {
        if (pDataA[i])
            pDataA[i]->RemapInterruptData(aeTargetData, aeLocationData, ahRef);
    }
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
