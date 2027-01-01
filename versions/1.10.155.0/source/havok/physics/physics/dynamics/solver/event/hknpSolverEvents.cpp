#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpConstraintForceEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "ConstraintForceEvent";
}

void hknpConstraintForceExceededEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "ConstraintForceExceededEvent";
}

void hknpLinearIntegrationClippedEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "LinearIntegrationClippedCommand Id=" << m_bodyId.value() << " StolenVel =" << m_stolenVelocity;
}
