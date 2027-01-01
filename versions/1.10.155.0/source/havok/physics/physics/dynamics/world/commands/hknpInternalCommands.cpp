#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpAtomSolverForceClippedCommand::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "hknpAtomSolverForceClippedCommand factor=" << m_impulseFactor;
}

void hknpValidateTriggerEventCommand::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "hknpValidateTriggerEventCommand id[0]=" << m_bodyIds[0].value() << " id[1]=" << m_bodyIds[1].value();
}

void hknpAddContactConstraintRangeCommand::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "hknpAddContactConstraintRangeCommand idA=" << m_bodyId.value();
}
