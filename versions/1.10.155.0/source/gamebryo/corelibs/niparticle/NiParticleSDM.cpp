#include "gamebryo/corelibs/niparticle/niparticlesdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiParticleSDM::NiParticleSDM() {
    if (!siCounter++)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}
