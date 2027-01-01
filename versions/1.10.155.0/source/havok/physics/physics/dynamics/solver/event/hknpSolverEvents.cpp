#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/geometry/internal/types/hkcdmanifold4.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpContactImpulseClippedEvent::printCommand(hknpWorld *world, hkOstream &out) const {
    hkcdManifold4 manifold;
    calculateContactPointPositions(world, &manifold);
    out << "hknpContactImpulseClippedEvent bodyIds=" << m_bodyIds[0].value() << "," << m_bodyIds[1].value() << " normal=" << manifold.m_normal << " pos0=" << manifold.m_positions[0] << " pos1=" << manifold.m_positions[1] << " pos2=" << manifold.m_positions[2] << " pos3=" << manifold.m_positions[3];
}

void hknpConstraintForceEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "ConstraintForceEvent";
}

void hknpConstraintForceExceededEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "ConstraintForceExceededEvent";
}

void hknpLinearIntegrationClippedEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "LinearIntegrationClippedCommand Id=" << m_bodyId.value() << " StolenVel =" << m_stolenVelocity;
}
