#include "gamebryo/corelibs/nisystem/niallocator.h"
#include "gamebryo/corelibs/nisystem/niinitoptions.h"
#include "gamebryo/corelibs/nisystem/nimemmanager.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

bool NiMemManager::IsInitialized() {
    return ms_pkMemManager != 0;
}

void NiMemManager::_SDMInit() {
    ms_pkMemManager = new NiMemManager;
    ms_pkMemManager->m_pkAllocator = const_cast<NiInitOptions *>(NiStaticDataManager::ms_pkInitOptions)->GetAllocator();
    ms_pkMemManager->m_pkAllocator->Initialize();
}

void NiMemManager::_SDMShutdown() {
}

bool NiMemManager::VerifyAddress(const void *pvMemory) {
    return ms_pkMemManager->m_pkAllocator->VerifyAddress(pvMemory);
}
