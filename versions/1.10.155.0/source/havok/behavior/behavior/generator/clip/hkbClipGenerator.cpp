#include <stdlib.h>
#include "havok/behavior/behavior/event/hkbeventqueue.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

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

void hkbClipGenerator::processCyclicTriggers(float beginLocalTime, float endLocalTime, int loops, hkbEventQueue &eventQueue,
    const hkbContext &context) {
    if (m_triggers.val() && m_triggers->m_triggers.getSize() > 0) {
        hkBool pingPongBackward = m_pingPongBackward;
        int absLoops = abs(loops);
        if (!absLoops) {
            processCyclicTriggersNoLoop(beginLocalTime, endLocalTime, m_atEnd, eventQueue, context);
        } else {
            float startTime = m_animationControl->getCropStartAmountLocalTime();
            float endTime = getDurationLocalTime() + startTime;
            if (computeSpeed() > 0.0f)
                processCyclicTriggersNoLoop(beginLocalTime, endTime, true, eventQueue, context);
            else
                processCyclicTriggersNoLoop(beginLocalTime, startTime, true, eventQueue, context);
            if (m_mode.val() == 3)
                m_pingPongBackward = !m_pingPongBackward;
            for (int i = 1; i < absLoops; ++i) {
                if (computeSpeed() > 0.0f)
                    processCyclicTriggersNoLoop(m_animationControl->getCropStartAmountLocalTime(), endTime, true, eventQueue, context);
                else
                    processCyclicTriggersNoLoop(endTime, m_animationControl->getCropStartAmountLocalTime(), true, eventQueue, context);
                if (m_mode.val() == 3)
                    m_pingPongBackward = !m_pingPongBackward;
            }
            if (computeSpeed() > 0.0f)
                processCyclicTriggersNoLoop(m_animationControl->getCropStartAmountLocalTime(), endLocalTime, m_atEnd, eventQueue, context);
            else
                processCyclicTriggersNoLoop(endTime, endLocalTime, m_atEnd, eventQueue, context);
        }
        m_pingPongBackward = pingPongBackward;
    }
}

float hkbClipGenerator::computeSpeed() const {
    float ratio = const_cast<hkbClipGenerator *>(this)->getDurationLocalTime();
    if (ratio > 0.0f && m_enforcedDuration > 0.0f)
        ratio /= m_enforcedDuration;
    else
        ratio = 1.0f;
    float fValue = ratio * m_playbackSpeed;
    if (m_mode.val() == 3 && m_pingPongBackward)
        fValue = -fValue;
    return fValue;
}

float hkbClipGenerator::computeStartTime() const {
    float duration = getDurationLocalTime();
    float startTime;
    if (m_enforcedDuration > 0.0f)
        startTime = m_startTime / m_enforcedDuration * duration;
    else
        startTime = m_startTime;
    if (startTime > duration)
        startTime = duration;
    return startTime;
}

void hkbClipGenerator::setAnimationControl(hkaDefaultAnimationControl *apHkaDefaultAnimationControl) {
    m_animationControl = apHkaDefaultAnimationControl;
    m_animationBindingIndex = -1;
}

hkbClipTrigger::hkbClipTrigger(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_event(aFinishLoadedObjectFlag) {}
