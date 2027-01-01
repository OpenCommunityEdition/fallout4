#include "bscore/bstimer.h"
#include "game/ai/camera/playercameratransitionstate.h"
#include "game/ai/playercharacter.h"

void PlayerCameraTransitionState::Begin() {
    uiStartTime = appTimer.QTimeMS();
}
