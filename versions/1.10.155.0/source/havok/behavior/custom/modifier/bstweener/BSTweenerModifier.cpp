#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/custom/modifier/bstweener/bstweenermodifier.h"

void BSTweenerModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_time = afValue + m_time;
}

void BSTweenerModifier::modifySyncInfo(const hkbContext &arHkbContext, hkbGeneratorSyncInfo &arHkbGeneratorSyncInfo) {
    if (m_useTweenDuration)
        m_duration = m_tweenDuration;
    else if (arHkbGeneratorSyncInfo.m_duration != 0.0f)
        m_duration = arHkbGeneratorSyncInfo.m_duration;
}

bool BSTweenerModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return true;
}
