#include "bsgraphics/bsgraphicsstate.h"
#include "bsmenu/idebugtext.h"
#include "game/ai/combat/combatdebugtext.h"

namespace BSGraphics { extern State gState; }

unsigned int CombatDebugText::GetMaxLines() const {
    return BSGraphics::gState.uiScreenHeight / pDebugText->GetLineHeight();
}
