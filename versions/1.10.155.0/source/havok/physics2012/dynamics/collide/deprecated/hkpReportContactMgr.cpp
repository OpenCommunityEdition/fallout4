#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpcontactmgrfactory.h"
#include "havok/physics2012/dynamics/collide/deprecated/hkpreportcontactmgr.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"

hkpReportContactMgr::~hkpReportContactMgr() {
}

hkpReportContactMgr::Factory::Factory(hkpWorld *apWorld) : m_world(apWorld) {}
