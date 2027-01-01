#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbClipGenerator::getNumTracksNumFloatTracksAndAnimation(const hkbContext &arHkbContext, int aiValue, int &arValue, int &arValue2,
                                                              hkaAnimation *&arValue3) {}

void hkbClipGenerator::computeAnimationData(const hkbContext &arHkbContext, int aiValue) {}

void hkbClipGenerator::setLocalLocalTime(float afValue) {
    m_localTime = afValue;
}

float hkbClipGenerator::getLocalLocalTime() const {
    return m_localTime;
}

void hkbClipGenerator::deactivateInternal() {
    m_ignoreStartTime = false;
}

hkbNode *hkbClipGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbClipGenerator(*this);
}

void hkbClipGenerator::setAnimationControl(hkaDefaultAnimationControl *apHkaDefaultAnimationControl) {
    m_animationControl = apHkaDefaultAnimationControl;
    m_animationBindingIndex = -1;
}

hkbClipTrigger::hkbClipTrigger(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_event(aFinishLoadedObjectFlag) {}
