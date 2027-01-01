#include "gamebryo/corelibs/nicollision/nicollisionsdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiCollisionSDM::NiCollisionSDM() {
    if (siCounter++ == 0)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}
