#include "gamebryo/corelibs/nianimation/nianimationsdm.h"
#include "gamebryo/corelibs/nisystem/nistaticdatamanager.h"

extern int siCounter;

NiAnimationSDM::NiAnimationSDM() {
    if (siCounter++ == 0)
        NiStaticDataManager::AddLibrary(Init, Shutdown);
}
