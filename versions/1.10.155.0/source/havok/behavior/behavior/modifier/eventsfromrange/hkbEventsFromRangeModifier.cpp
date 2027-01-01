#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkbEventsFromRangeModifier::hkbEventsFromRangeModifier() : hkbModifier(HKB_NODE_TYPE_EVENTS_FROM_RANGE_MODIFIER), m_inputValue(0.0f),
                                                       m_lowerBound(0.0f) {}

void hkbEventsFromRangeModifier::activate(const hkbContext &context) {
    if (m_eventRanges.val()) {
        int numRanges = m_eventRanges->m_eventData.getSize();
        hkBool notActive('\0');
        m_wasActiveInPreviousFrame.setSize(0);
        m_wasActiveInPreviousFrame.reserveExactly(numRanges);
        m_wasActiveInPreviousFrame.setSize(numRanges, notActive);
    }
}

hkbNode *hkbEventsFromRangeModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbEventsFromRangeModifier(*this);
}
