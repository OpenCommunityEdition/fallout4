#include "gamebryo/corelibs/nianimation/nianimationsdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiAnimationSDM::NiAnimationSDM() {
    if (!siCounter++)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}
