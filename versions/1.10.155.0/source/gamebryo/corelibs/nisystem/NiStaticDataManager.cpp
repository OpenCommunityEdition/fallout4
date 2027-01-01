#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nisystem/niinitoptions.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"
#include "gamebryo/corelibs/nisystem/nisystemsdm.h"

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
