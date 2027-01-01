#include "gamebryo/corelibs/nimain/nimainsdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiMainSDM::NiMainSDM() {
    if (!siCounter++)
        NiStaticDataManager::SetRootLibrary(Init, Shutdown);
}
