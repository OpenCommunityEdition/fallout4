#include "havok/behavior/custom/modifier/bsisactive/bsisactivemodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

BSIsActiveModifier::BSIsActiveModifier(const BSIsActiveModifier &arIsActiveModifier) : hkbModifier(arIsActiveModifier),
                                       m_bIsActive0(arIsActiveModifier.m_bIsActive0),
                                       m_bInvertActive0(arIsActiveModifier.m_bInvertActive0),
                                       m_bIsActive1(arIsActiveModifier.m_bIsActive1),
                                       m_bInvertActive1(arIsActiveModifier.m_bInvertActive1),
                                       m_bIsActive2(arIsActiveModifier.m_bIsActive2),
                                       m_bInvertActive2(arIsActiveModifier.m_bInvertActive2),
                                       m_bIsActive3(arIsActiveModifier.m_bIsActive3),
                                       m_bInvertActive3(arIsActiveModifier.m_bInvertActive3),
                                       m_bIsActive4(arIsActiveModifier.m_bIsActive4) {
    hkBool kInvertActive4 = arIsActiveModifier.m_bInvertActive4;
    m_userData |= 2;
    m_bInvertActive4 = kInvertActive4;
}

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

hkbNode *BSIsActiveModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSIsActiveModifier(*this);
}

bool BSIsActiveModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
