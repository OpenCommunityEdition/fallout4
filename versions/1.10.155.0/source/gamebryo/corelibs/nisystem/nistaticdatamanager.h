#pragma once

class NiInitOptions;

class NiStaticDataManager {
public:
    typedef void (*InitFunction)();
    typedef void (*ShutdownFunction)();
    static void Init(const NiInitOptions *pkOptions);
    static void Shutdown();
    static void SetRootLibrary(void (*pfnInit)(), void (*pfnShutdown)());
    static void AddLibrary(void (*pfnInit)(), void (*pfnShutdown)());
    static void RemoveLibrary(void (*pfnInit)(), void (*pfnShutdown)());
    static const NiInitOptions *GetInitOptions();
private:
    static void (*ms_pfnRootInitFunction)();
    static void (*ms_pfnRootShutdownFunction)();
    static void (*ms_apfnInitFunctions[16])();
    static void (*ms_apfnShutdownFunctions[16])();
    static unsigned int ms_uiNumLibraries;
    static bool ms_bAutoCreatedInitOptions;
    static bool ms_bInitialized;
public:
    static const NiInitOptions *ms_pkInitOptions;
};

#include "gamebryo/corelibs/nisystem/nistaticdatamanager.inl"
