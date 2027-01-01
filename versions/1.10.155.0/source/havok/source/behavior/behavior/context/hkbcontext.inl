#pragma once
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

inline hkbBehaviorGraph *hkbContext::getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->getBehavior();
}
