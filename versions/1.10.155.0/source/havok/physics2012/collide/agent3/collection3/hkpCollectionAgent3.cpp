#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"

namespace hkListAgent3 { void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs &); }
namespace hkpCollectionAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }

namespace hkpCollectionAgent3 {

void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs &arAgent3Funcs) {
    hkListAgent3::initAgentFunc(arAgent3Funcs);
    arAgent3Funcs.m_processFunc = process;
}

}  // namespace hkpCollectionAgent3
