#include "bscore/bstglobalevent.h"

static bool bCoreInitialized = false;

namespace BSCore {

void KillSDM() {
    if (bCoreInitialized) {
        BSTGlobalEvent::KillSDM();
        bCoreInitialized = false;
    }
}

}  // namespace BSCore
