#include "bsanimation/bsbehaviorgraphswaputils.local.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"

namespace BSBehaviorGraphSwapUtils {

hkbStateMachine &GetTemplateStateMachine() {
    return StateMachineDefaultConstruction::QInstance().QSwapStateMachineTemplate();
}

}  // namespace BSBehaviorGraphSwapUtils
