#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nisystem/niinitoptions.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"
#include "gamebryo/corelibs/nisystem/nisystemsdm.h"

#undef BS_FILE
#define BS_FILE "NiStaticDataManager.cpp"

void NiStaticDataManager::Init(const NiInitOptions *pkOptions) {
    {
        AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 38);
        if (!pkOptions && !ms_pkInitOptions) {
            pkOptions = new NiInitOptions;
            ms_bAutoCreatedInitOptions = true;
        } else {
            if (ms_pkInitOptions)
                pkOptions = ms_pkInitOptions;
            ms_bAutoCreatedInitOptions = false;
        }
        ms_pkInitOptions = pkOptions;
        NiSystemSDM::Init();
        if (ms_pfnRootInitFunction)
            ms_pfnRootInitFunction();
        for (unsigned int ui = 0; ui < ms_uiNumLibraries; ++ui)
            ms_apfnInitFunctions[ui]();
    }
    ms_bInitialized = true;
}

void NiStaticDataManager::Shutdown() {
    for (unsigned int i = 0; i < ms_uiNumLibraries; ++i)
        ms_apfnShutdownFunctions[i]();
    if (ms_pfnRootShutdownFunction)
        ms_pfnRootShutdownFunction();
    NiSystemSDM::Shutdown();
    if (ms_bAutoCreatedInitOptions) {
        const NiInitOptions *pMs_pkInitOptions = ms_pkInitOptions;
        delete pMs_pkInitOptions;
    }
    ms_bInitialized = false;
}

void NiStaticDataManager::SetRootLibrary(void (*pfnInit)(), void (*pfnShutdown)()) {
    ms_pfnRootInitFunction = pfnInit;
    ms_pfnRootShutdownFunction = pfnShutdown;
}

void NiStaticDataManager::AddLibrary(void (*pfnInit)(), void (*pfnShutdown)()) {
    ms_apfnInitFunctions[ms_uiNumLibraries] = pfnInit;
    ms_apfnShutdownFunctions[ms_uiNumLibraries] = pfnShutdown;
    ++ms_uiNumLibraries;
    if (ms_bInitialized)
        pfnInit();
}

void NiStaticDataManager::RemoveLibrary(void (*pfnInit)(), void (*pfnShutdown)()) {
    unsigned int uiRemove;
    for (uiRemove = 0; uiRemove < ms_uiNumLibraries; ++uiRemove) {
        if (ms_apfnInitFunctions[uiRemove] == pfnInit && ms_apfnShutdownFunctions[uiRemove] == pfnShutdown)
            break;
    }
    if (ms_bInitialized)
        pfnShutdown();
    for (; uiRemove < ms_uiNumLibraries - 1; ++uiRemove) {
        ms_apfnInitFunctions[uiRemove] = ms_apfnInitFunctions[uiRemove + 1];
        ms_apfnShutdownFunctions[uiRemove] = ms_apfnShutdownFunctions[uiRemove + 1];
    }
    ms_uiNumLibraries--;
}
