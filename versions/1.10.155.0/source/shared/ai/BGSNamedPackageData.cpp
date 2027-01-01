#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/ipackagedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmenu/idebugtext.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#endif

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

void BGSPackageDataList::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, const BGSPackageDataList *apBaselineData) {
    unsigned int ialteredData = 0;
    unsigned int icountPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (unsigned int i = 0; i < uiDataSize; ++i) {
        IPackageData *pdata = pDataA[i];
        unsigned char uID = pUIDsA[i];
        const BSFixedString &typeID = pdata->QType();
        IPackageData *presult = 0;
        for (unsigned int newSize = 0; newSize < apBaselineData->uiDataSize; ++newSize) {
            if (apBaselineData->pUIDsA[newSize] == uID) {
                presult = apBaselineData->pDataA[newSize];
                newSize = apBaselineData->uiDataSize;
            }
        }
        IPackageData *pBaseline = presult;
        if (pBaseline->QType() != typeID || pdata->Compare(pBaseline)) {
            ++ialteredData;
            if (1 > 8)
                apSaveGameBuffer->SaveDataEndian(&uID, 1, 1, 0);
            else
                apSaveGameBuffer->SaveData(&uID, 1, 0);
            apSaveGameBuffer->SaveString(typeID.QString(), 0);
            pdata->SaveGame(apSaveGameBuffer);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(ialteredData, icountPosition);
}

void BGSPackageDataList::SaveGameAllData(BGSSaveFormBuffer *apSaveGameBuffer) {
    unsigned int icountPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (unsigned int i = 0; i < uiDataSize; ++i) {
        IPackageData *pdata = pDataA[i];
        unsigned char uID = pUIDsA[i];
        const BSFixedString &typeID = pdata->QType();
        if (1 == 1)
            apSaveGameBuffer->SaveData(&uID, 1, 0);
        else
            apSaveGameBuffer->SaveDataEndian(&uID, 1, 1, 0);
        apSaveGameBuffer->SaveString(typeID.QString(), 0);
        pdata->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiDataSize, icountPosition);
}

void BGSPackageDataList::InitLoadGame(BGSLoadFormBuffer *apLoadFormBuffer) {}

#ifdef BETAVERSION
void BGSPackageDataList::RenderDebugInfo(IDebugText *apDebugText, Actor *apActor, TESForm *apParentForm,
                                         const BSTSmartPointer<BGSPackageDataNameMap,
                                         BSTSmartPointerIntrusiveRefCount> &arspNameMap) const {
    for (unsigned int i = 0; i < uiDataSize; ++i) {
        if (pDataA[i] && pUIDsA[i] != 255)
            pDataA[i]->RenderDebugInfo(apDebugText, apActor, apParentForm, arspNameMap ? arspNameMap->GetName(pUIDsA[i]) : "<unknown>");
    }
}
#endif
