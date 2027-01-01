#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbDetectCloseToGroundModifier::activate(const hkbContext &arHkbContext) {
    m_isCloseToGround = false;
}
