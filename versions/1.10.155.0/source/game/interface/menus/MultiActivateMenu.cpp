#include "game/interface/menus/multiactivatemenu.h"

bool MultiActivateManager::ButtonInfo::IsPopulated() const {
    return spCallbackObj != 0;
}
