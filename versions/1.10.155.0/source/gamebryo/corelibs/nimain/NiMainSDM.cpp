#include "gamebryo/corelibs/nimain/nimainsdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiMainSDM::NiMainSDM() {
    if (siCounter++ == 0)
        NiStaticDataManager::SetRootLibrary(Init, Shutdown);
}
