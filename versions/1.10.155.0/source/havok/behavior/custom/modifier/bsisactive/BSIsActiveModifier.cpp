#include "havok/behavior/custom/modifier/bsisactive/bsisactivemodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

void BSIsActiveModifier::activate(const hkbContext &arHkbContext) {
    if (m_enable) {
        m_bIsActive0 = !m_bInvertActive0;
        m_bIsActive1 = !m_bInvertActive1;
        m_bIsActive2 = !m_bInvertActive2;
        m_bIsActive3 = !m_bInvertActive3;
        m_bIsActive4 = !m_bInvertActive4;
    }
}

void BSIsActiveModifier::update(const hkbContext &arHkbContext, float afValue) {
    if (m_enable) {
        m_bIsActive0 = !m_bInvertActive0;
        m_bIsActive1 = !m_bInvertActive1;
        m_bIsActive2 = !m_bInvertActive2;
        m_bIsActive3 = !m_bInvertActive3;
        m_bIsActive4 = !m_bInvertActive4;
    }
}

void BSIsActiveModifier::deactivate(const hkbContext &arHkbContext) {
    if (m_enable) {
        m_bIsActive0 = m_bInvertActive0;
        m_bIsActive1 = m_bInvertActive1;
        m_bIsActive2 = m_bInvertActive2;
        m_bIsActive3 = m_bInvertActive3;
        m_bIsActive4 = m_bInvertActive4;
    }
}

bool BSIsActiveModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
