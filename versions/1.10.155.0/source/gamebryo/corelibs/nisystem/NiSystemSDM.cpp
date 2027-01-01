#include "gamebryo/corelibs/nisystem/nimemmanager.h"
#include "gamebryo/corelibs/nisystem/nisystemdesc.h"
#include "gamebryo/corelibs/nisystem/nisystemsdm.h"

void NiSystemSDM::Init() {
    if (!ms_bInitialized) {
        ms_bInitialized = true;
        NiMemManager::_SDMInit();
        NiSystemDesc::InitSystemDesc();
    }
}

void NiSystemSDM::Shutdown() {
    if (ms_bInitialized) {
        ms_bInitialized = false;
        NiSystemDesc::ShutdownSystemDesc();
        NiMemManager::_SDMShutdown();
    }
}
