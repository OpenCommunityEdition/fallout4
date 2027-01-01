#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpcollisioninput.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

namespace hkListAgent3 { void *create(const hkpAgent3Input &, hkpAgentEntry *, void *); }
namespace hkListAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkListAgent3 { void updateFilter(hkpAgentEntry *, void *, const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *, hkpConstraintOwner &); }
namespace hkListAgent3 { void invalidateTim(hkpAgentEntry *, void *, const hkpCollisionInput &); }
namespace hkListAgent3 { void warpTime(hkpAgentEntry *, void *, float, float, const hkpCollisionInput &); }
namespace hkListAgent3 { void destroy(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *); }

namespace hkListAgent3 {

void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs &arAgent3Funcs) {
    arAgent3Funcs.m_createFunc = create;
    arAgent3Funcs.m_processFunc = process;
    arAgent3Funcs.m_sepNormalFunc = 0;
    arAgent3Funcs.m_cleanupFunc = 0;
    arAgent3Funcs.m_removePointFunc = 0;
    arAgent3Funcs.m_commitPotentialFunc = 0;
    arAgent3Funcs.m_createZombieFunc = 0;
    arAgent3Funcs.m_updateFilterFunc = updateFilter;
    arAgent3Funcs.m_invalidateTimFunc = invalidateTim;
    arAgent3Funcs.m_warpTimeFunc = warpTime;
    arAgent3Funcs.m_destroyFunc = destroy;
    arAgent3Funcs.m_isPredictive = true;
}

}  // namespace hkListAgent3
