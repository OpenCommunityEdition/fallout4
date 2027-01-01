#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"

const hkaSkeleton *hkbCharacterSetup::getUnscaledSkeleton() const {
    if (!m_unscaledAnimationSkeleton)
        return m_animationSkeleton;
    return m_unscaledAnimationSkeleton;
}
