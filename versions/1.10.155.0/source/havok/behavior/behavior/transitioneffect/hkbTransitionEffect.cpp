#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int hkbTransitionEffect::getEventMode() {
    if (!m_eventMode.val())
        return m_defaultEventMode.val();
    return m_eventMode.val();
}
