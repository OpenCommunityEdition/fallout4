#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

extern const char *text[2];

const char *hknpManifoldStatusEvent::getStatusAsString() const {
    return text[m_status];
}

void hknpManifoldStatusEvent::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    unsigned int uiValue = m_bodyIds[1].value();
    unsigned int uiValue2 = m_bodyIds[0].value();
    const char *pStatusAsString = getStatusAsString();
    arOstream << "hknpManifoldStatusEvent " << pStatusAsString << " bodyIds=" << uiValue2 << "," << uiValue;
}

void hknpReserved0Event::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "Reserved";
}

void hknpReserved1Event::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "Reserved";
}

void hknpReserved2Event::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "Reserved";
}

void hknpReserved3Event::printCommand(hknpWorld *apHknpWorld, hkOstream &arOstream) const {
    arOstream << "Reserved";
}
