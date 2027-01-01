#include "havok/behavior/utilities/modifier/alignbone/hkbalignbonemodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbAlignBoneModifier::activate(const hkbContext &arHkbContext) {
    m_time = 0.0f;
    m_timeSinceLastModify = 0.0f;
}
