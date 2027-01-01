#include "gamebryo/corelibs/nicollision/nicollisionsdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiCollisionSDM::NiCollisionSDM() {
    if (!siCounter++)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}
