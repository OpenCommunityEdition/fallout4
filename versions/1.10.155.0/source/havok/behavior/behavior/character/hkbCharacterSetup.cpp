#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

hkbCharacterSetup::hkbCharacterSetup() : m_criticalSection(new hkCriticalSection(0)) {
}

hkbCharacterSetup::~hkbCharacterSetup() {
    delete m_criticalSection;
}

void hkbCharacterSetup::setData(hkbCharacterData *apHkbCharacterData) {
    m_data = apHkbCharacterData;
}

void hkbCharacterSetup::setUnscaledSkeleton(const hkaSkeleton *apHkaSkeleton) {
    m_unscaledAnimationSkeleton = apHkaSkeleton;
}

const hkaSkeleton *hkbCharacterSetup::getUnscaledSkeleton() const {
    if (!m_unscaledAnimationSkeleton)
        return m_animationSkeleton;
    return m_unscaledAnimationSkeleton;
}

void hkbCharacterSetup::setMirroredSkeleton(hkaMirroredSkeleton *apHkaMirroredSkeleton) {
    m_mirroredSkeleton = apHkaMirroredSkeleton;
}

const hkbSymbolIdMap *hkbCharacterSetup::getCharacterPropertyIdMap() const {
    return m_characterPropertyIdMap;
}

void hkbCharacterSetup::setCharacterPropertyIdMap(hkbSymbolIdMap *apHkbSymbolIdMap) {
    m_characterPropertyIdMap = apHkbSymbolIdMap;
}
