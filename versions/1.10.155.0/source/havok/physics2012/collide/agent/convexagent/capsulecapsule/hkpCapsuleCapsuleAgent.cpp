#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/convexagent/capsulecapsule/hkpcapsulecapsuleagent.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/source/physics2012/collide/agent/query/hkpcdbodypaircollector.h"

void hkpCapsuleCapsuleAgent::getPenetrations(const hkpCdBody &arCdBody, const hkpCdBody &arCdBody2,
                                             const hkpCollisionInput &arCollisionInput, hkpCdBodyPairCollector &arCdBodyPairCollector) {
    staticGetPenetrations(arCdBody, arCdBody2, arCollisionInput, arCdBodyPairCollector);
}
