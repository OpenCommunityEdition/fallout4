#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bssystem/bsfile.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/bgssaveloadstructs.local.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"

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

int MiscSaveStatCompare(MiscSaveStat *apCompare1, MiscSaveStat *apCompare2) {
    unsigned int uiValue = apCompare1->iDebugOverhead + apCompare1->iSize;
    unsigned int uiValue2 = apCompare2->iDebugOverhead + apCompare2->iSize;
    if (uiValue > uiValue2)
        return -1;
    return uiValue < uiValue2;
}
