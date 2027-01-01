#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "shared/misc/handlemanager.h"

void HandleManager::KillSDM() {
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::KillSDM();
}
