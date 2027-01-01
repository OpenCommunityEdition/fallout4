#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

namespace hkPredGskAgent3 { void *create(const hkpAgent3Input &, hkpAgentEntry *, void *); }
namespace hkPredGskAgent3 { void *process(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &); }
namespace hkPredGskAgent3 { void sepNormal(const hkpAgent3Input &, hkpAgentEntry *, void *, hkVector4f &); }
namespace hkPredGskAgent3 { void *cleanup(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &); }
namespace hkPredGskAgent3 { void removePoint(hkpAgentEntry *, void *, unsigned short); }
namespace hkPredGskAgent3 { void commitPotential(hkpAgentEntry *, void *, unsigned short); }
namespace hkPredGskAgent3 { void createZombie(hkpAgentEntry *, void *, unsigned short); }
namespace hkPredGskAgent3 { void destroy(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *); }

namespace hkPredGskAgent3 {

void initAgentFunc(hkpCollisionDispatcher::Agent3Funcs &arAgent3Funcs) {
    arAgent3Funcs.m_createFunc = create;
    arAgent3Funcs.m_processFunc = process;
    arAgent3Funcs.m_sepNormalFunc = sepNormal;
    arAgent3Funcs.m_cleanupFunc = cleanup;
    arAgent3Funcs.m_removePointFunc = removePoint;
    arAgent3Funcs.m_commitPotentialFunc = commitPotential;
    arAgent3Funcs.m_createZombieFunc = createZombie;
    arAgent3Funcs.m_destroyFunc = destroy;
    arAgent3Funcs.m_isPredictive = true;
}

void destroy(hkpAgentEntry *apAgentEntry, void *apBuffer, hkpContactMgr *apContactMgr, hkpConstraintOwner &arConstraintOwner,
             hkpCollisionDispatcher *apCollisionDispatcher) {
    cleanup(apAgentEntry, apBuffer, apContactMgr, arConstraintOwner);
}

}  // namespace hkPredGskAgent3
