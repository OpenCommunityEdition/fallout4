#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsmeshcombinerutility.h"

extern SettingT<INISettingCollection> bDisableComputeShaderOnCombinations;

#ifdef BETAVERSION
extern SettingT<INISettingCollection> bDataAvailableForPicking;
#endif

SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);

#ifdef BETAVERSION
SettingT<INISettingCollection> bDataAvailableForPicking("bCombinedObjectsAvailableForPicking:Display", false);

bool BSMeshCombinerUtility::NeedsDataCopiedBack() {
    return bDataAvailableForPicking.Bool();
}
#endif

void *BSMeshCombinerUtility::TryScrapAlloc(unsigned int auiSize) {
    if (auiSize < 0x100000)
        return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiSize, 16);
    return MemoryManager::Instance().AllocateAligned(auiSize, 16);
}

void BSMeshCombinerUtility::TryScrapFree(void *apMem) {
    if (MemoryManager::Instance().GetThreadScrapHeap()->IsHeapOf(apMem))
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apMem);
    else
        MemoryManager::Instance().DeallocateAligned(apMem);
}

bool BSMeshCombinerUtility::QComputeShaderEnabledS() {
    return ComputeShaderEnabledS && !bDisableComputeShaderOnCombinations.Bool();
}
