#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/convexagent/gjk/hkpgskbaseagent.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisioninput.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

void hkpGskBaseAgent::processCollision(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                       const hkpProcessCollisionInput &arProcessCollisionInput,
                                       hkpProcessCollisionOutput &arProcessCollisionOutput) {}

void hkpGskBaseAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    delete this;
}
