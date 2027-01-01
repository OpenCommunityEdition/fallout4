#include "bscore/bscoremessage.h"
#include "game/interface/menus/messageboxmenu.h"

void MessageMenuManager::EnableMessageContext(WARNING_TYPES aWarningContext) {
    if (aWarningContext != MAX_WARNING_TYPES)
        DisabledWarningsA[aWarningContext] = false;
}

void MessageMenuManager::DisableMessageContext(WARNING_TYPES aWarningContext) {
    if (aWarningContext != MAX_WARNING_TYPES)
        DisabledWarningsA[aWarningContext] = true;
}
