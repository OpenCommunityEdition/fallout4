#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"

const hkaSkeleton *hkbCharacterSetup::getUnscaledSkeleton() const {
    if (!m_unscaledAnimationSkeleton)
        return m_animationSkeleton;
    return m_unscaledAnimationSkeleton;
}

const hkbSymbolIdMap *hkbCharacterSetup::getCharacterPropertyIdMap() const {
    return m_characterPropertyIdMap;
}
