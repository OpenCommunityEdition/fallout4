#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

namespace hkCapsuleTriangleAgent3 { void *cleanup(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &); }

namespace hkCapsuleTriangleAgent3 {

void createZombie(hkpAgentEntry *apAgentEntry, void *apBuffer, unsigned short ausValue) {}

void destroy(hkpAgentEntry *apAgentEntry, void *apBuffer, hkpContactMgr *apContactMgr, hkpConstraintOwner &arConstraintOwner,
             hkpCollisionDispatcher *apCollisionDispatcher) {
    cleanup(apAgentEntry, apBuffer, apContactMgr, arConstraintOwner);
}

}  // namespace hkCapsuleTriangleAgent3
