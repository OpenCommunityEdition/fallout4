#include <xmmintrin.h>
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bstweener/bstweenermodifier.h"

BSTweenerModifier::BSTweenerModifier(const BSTweenerModifier &arTweenerModifier) : hkbModifier(arTweenerModifier),
                                     m_tweenPosition(arTweenerModifier.m_tweenPosition),
                                     m_tweenRotation(arTweenerModifier.m_tweenRotation),
                                     m_useTweenDuration(arTweenerModifier.m_useTweenDuration),
                                     m_tweenDuration(arTweenerModifier.m_tweenDuration),
                                     m_targetPosition(arTweenerModifier.m_targetPosition),
                                     m_targetRotation(arTweenerModifier.m_targetRotation), m_duration(arTweenerModifier.m_duration),
                                     m_startTransform(arTweenerModifier.m_startTransform), m_time(arTweenerModifier.m_time) {}

hkbNode *BSTweenerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSTweenerModifier(*this);
}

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
