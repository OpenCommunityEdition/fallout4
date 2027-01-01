#include "bsmenu/idebugtext.h"
#include "game/interface/uiutils.local.h"

namespace UIUtils {

void DisplayMouseScreenPos(IDebugText *apDebugText) {}

}  // namespace UIUtils

UpdateHPGainFunctor::UpdateHPGainFunctor() : fHPGain(0.0f) {}

float UpdateHPGainFunctor::QHPGain() const {
    return fHPGain;
}
