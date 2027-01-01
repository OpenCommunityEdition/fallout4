#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpBodyExitedBroadPhaseEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "BodyExitedBroadPhaseEvent id=" << m_bodyId.value();
}

void hknpBodyBreachedExpandedAabbEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "BodyBreachedExpandedAabbEvent id=" << m_bodyId.value();
}

void hknpBinaryBodyDebugEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "BinaryBodyDebugEvent id[0]=" << m_bodyIds[0].value() << ", id[1]=" << m_bodyIds[1].value() << ": ";
    arOstream << m_debugText;
}

void hknpUnaryBodyDebugEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "UnaryBodyDebugEvent id=" << m_bodyId.value() << ": ";
    arOstream << m_debugText;
}
