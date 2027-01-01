#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/convexagent/boxbox/hkpboxboxagent.h"
#include "havok/physics2012/collide/agent/convexagent/capsulecapsule/hkpcapsulecapsuleagent.h"
#include "havok/physics2012/collide/agent/convexagent/capsuletriangle/hkpcapsuletriangleagent.h"
#include "havok/physics2012/collide/agent/convexagent/gjk/hkppredgskfagent.h"
#include "havok/physics2012/collide/agent/convexagent/spherebox/hkpsphereboxagent.h"
#include "havok/physics2012/collide/agent/convexagent/spherecapsule/hkpspherecapsuleagent.h"
#include "havok/physics2012/collide/agent/convexagent/spheresphere/hkpspheresphereagent.h"
#include "havok/physics2012/collide/agent/convexagent/spheretriangle/hkpspheretriangleagent.h"
#include "havok/physics2012/collide/agent/deprecated/multispheretriangle/hkpmultispheretriangleagent.h"
#include "havok/physics2012/collide/dispatch/hkpagentregisterutil.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"

namespace hkPredGskAgent3 { void registerAgent3(hkpCollisionDispatcher *, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum); }
namespace hkPredGskCylinderAgent3 { void registerAgent3(hkpCollisionDispatcher *); }
namespace hkBoxBoxAgent3 { void registerAgent3(hkpCollisionDispatcher *); }
namespace hkCapsuleTriangleAgent3 { void registerAgent3(hkpCollisionDispatcher *); }

void hkpAgentRegisterUtil::_registerTerminalAgents(hkpCollisionDispatcher *apCollisionDispatcher) {
    hkpPredGskfAgent::registerAgent(apCollisionDispatcher);
    hkPredGskAgent3::registerAgent3(apCollisionDispatcher, hkcdShapeType::CONVEX, hkcdShapeType::CONVEX);
    hkPredGskCylinderAgent3::registerAgent3(apCollisionDispatcher);
    hkpBoxBoxAgent::registerAgent(apCollisionDispatcher);
    hkBoxBoxAgent3::registerAgent3(apCollisionDispatcher);
    hkpSphereSphereAgent::registerAgent(apCollisionDispatcher);
    hkpSphereCapsuleAgent::registerAgent(apCollisionDispatcher);
    hkpSphereTriangleAgent::registerAgent2(apCollisionDispatcher);
    hkpSphereBoxAgent::registerAgent(apCollisionDispatcher);
    hkpCapsuleCapsuleAgent::registerAgent(apCollisionDispatcher);
    hkpCapsuleTriangleAgent::registerAgent(apCollisionDispatcher);
    hkCapsuleTriangleAgent3::registerAgent3(apCollisionDispatcher);
    hkpMultiSphereTriangleAgent::registerAgent(apCollisionDispatcher);
}
