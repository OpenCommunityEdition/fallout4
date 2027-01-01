#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bssystem/bsfile.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadchangesmap.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadinitialdata.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/bgssaveloadstructs.local.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern BGSSaveLoadGame *pSaveLoadGame;
extern BGSSaveLoadManager *pSaveLoadManager;

namespace BGSSaveLoadUtilities {

ZLibAllocator::ZLibAllocator(unsigned int auiSize) {
    void *pAllocate = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 8);
    uiSize = auiSize;
    pBuffer = static_cast<char *>(pAllocate);
    uiPosition = 0;
}

ZLibAllocator::~ZLibAllocator() {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}

}  // namespace BGSSaveLoadUtilities

void *BGSSaveLoadUtilities::ZLibAllocator::Allocate(void *apAllocator, unsigned int auiNumItems, unsigned int aSize) {
    char *presult = &static_cast<ZLibAllocator *>(apAllocator)->pBuffer[static_cast<ZLibAllocator *>(apAllocator)->uiPosition];
    static_cast<ZLibAllocator *>(apAllocator)->uiPosition += auiNumItems * aSize;
    return presult;
}

namespace BGSSaveLoadUtilities {

void ZLibAllocator::Free(void *apBuffer, void *apBuffer2) {}

}  // namespace BGSSaveLoadUtilities

SizeTracker::SizeTracker() : iCount(0), iTotalDataSize(0), iTotalCompressedSize(0), iTotalOverhead(0), iTotalDebugOverhead(0),
                         iMinSize(0xFFFFFFFF), iMaxSize(0) {}

unsigned int SizeTracker::GetTotalSize() {
    return iTotalDebugOverhead + iTotalOverhead + iTotalDataSize;
}

float SizeTracker::GetAverageSize() {
    return static_cast<float>(iTotalDebugOverhead + iTotalOverhead + iTotalDataSize) / static_cast<float>(iCount);
}

unsigned int SizeTracker::GetTotalCompressedSize() {
    return iTotalDebugOverhead + iTotalOverhead + iTotalCompressedSize;
}

void BGSSaveLoadStatsMap::CloseFile() {
    delete pFile;
    pFile = 0;
}

namespace BGSSaveLoadGameUtil {

BuildStatsFunctor::BuildStatsFunctor(BGSSaveLoadStatsMap *apMap, BGSSaveFormBuffer *apBuffer) : pMap(apMap), pBuffer(apBuffer) {}

BuildStatsFunctor::~BuildStatsFunctor() {}

}  // namespace BGSSaveLoadGameUtil

BGSChangeFlagStats::BGSChangeFlagStats(unsigned int auiFlag) : uiFlag(auiFlag), uiCount(0), uiSize(0) {}

bool BGSChangeFlagStats::operator>(const BGSChangeFlagStats &arStats) const {
    return arStats.uiSize > uiSize;
}

BGSSaveLoadBaseObjectStats::BGSSaveLoadBaseObjectStats(TESForm *apBaseObject) : pBaseObject(apBaseObject), uiCount(0), uiSize(0) {}

bool BGSSaveLoadBaseObjectStats::operator>(const BGSSaveLoadBaseObjectStats &arStats) const {
    return arStats.uiSize > uiSize;
}

int SavedFormDataCompare(SavedFormData *apCompare1, SavedFormData *apCompare2) {
    unsigned int uiValue = apCompare1->iDebugOverhead + apCompare1->iOverhead + apCompare1->iSize;
    unsigned int uiValue2 = apCompare2->iDebugOverhead + apCompare2->iOverhead + apCompare2->iSize;
    if (uiValue > uiValue2)
        return -1;
    return uiValue < uiValue2;
}

void BGSSaveLoadStatsMap::AddUnloadedForm(TESForm *apForm, const BGSFormChanges &arChanges) {
    TESObjectREFR *pref = apForm->IsReference();
    if (pref) {
        pref->SetPersistentFlag(true);
        pref->QExtra().SetPersistentCell(static_cast<TESWorldSpace *>(TESDataHandler::QInstance().GetFormOfTypeAtIndex(74,
            0))->GetPersistentCell());
    }
    pSaveLoadGame->LoadForm(apForm);
    pSaveLoadGame->InitForms(false);
    BGSSaveFormBuffer saveFormBuffer;
    BGSChangeFlags changeFlags = arChanges.iChangeFlags;
    saveFormBuffer.ClearPosition();
    saveFormBuffer.SetHeader(apForm->GetFormID(), changeFlags, apForm->GetFormType(), pSaveLoadManager->GetMinorVersion());
    saveFormBuffer.SetForm(apForm);
    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changeFlags);
    apForm->SaveGame(&saveFormBuffer);
    unsigned int uicompressedSize = GetCompressedSize(saveFormBuffer);
    AddForm(apForm->GetFormID(), apForm, apForm->GetFormType(), arChanges.iChangeFlags, saveFormBuffer.GetDataSize(), uicompressedSize,
        saveFormBuffer.GetOverhead(), 0, saveFormBuffer.GetVersion(), true);
    if (pref) {
        pref->IncRefCount();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pref->GetHandle());
    }
}

void BGSSaveLoadStatsMap::SaveForm(TESForm *apForm, BGSChangeFlags aiChangeFlags, BGSSaveFormBuffer *apSaveFormBuffer) {
    apSaveFormBuffer->ClearPosition();
    apSaveFormBuffer->SetHeader(apForm->GetFormID(), aiChangeFlags, apForm->GetFormType(), pSaveLoadManager->GetMinorVersion());
    apSaveFormBuffer->SetForm(apForm);
    BGSSaveLoadInitialData::SaveInitialData(apSaveFormBuffer, apForm, aiChangeFlags);
    apForm->SaveGame(apSaveFormBuffer);
}

int MiscSaveStatCompare(MiscSaveStat *apCompare1, MiscSaveStat *apCompare2) {
    unsigned int uiValue = apCompare1->iDebugOverhead + apCompare1->iSize;
    unsigned int uiValue2 = apCompare2->iDebugOverhead + apCompare2->iSize;
    if (uiValue > uiValue2)
        return -1;
    return uiValue < uiValue2;
}
