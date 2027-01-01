#include "gamebryo/corelibs/nisystem/nimemmanager.h"

bool NiMemManager::IsInitialized() {
    return ms_pkMemManager != 0;
}

void NiMemManager::_SDMShutdown() {
}
