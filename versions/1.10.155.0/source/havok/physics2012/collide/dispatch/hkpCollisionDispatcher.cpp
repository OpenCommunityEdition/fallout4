#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpcontactmgrfactory.h"
#include "havok/physics2012/collide/dispatch/hkpcollisiondispatcher.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

namespace hkNullAgent3 {

void *create(const hkpAgent3Input &arAgent3Input, hkpAgentEntry *apAgentEntry, void *apBuffer) {
    apAgentEntry->m_streamCommand = 0;
    return apBuffer;
}

void destroy(hkpAgentEntry *apAgentEntry, void *apBuffer, hkpContactMgr *apContactMgr, hkpConstraintOwner &arConstraintOwner,
             hkpCollisionDispatcher *apCollisionDispatcher) {}

void *process(const hkpAgent3ProcessInput &arAgent3ProcessInput, hkpAgentEntry *apAgentEntry, void *apBuffer, hkVector4f *apVector4f,
              hkpProcessCollisionOutput &arProcessCollisionOutput) {
    return apBuffer;
}

}  // namespace hkNullAgent3

void hkpCollisionDispatcher::registerContactMgrFactory(hkpContactMgrFactory *apContactMgrFactory, int aiValue, int aiValue2) {
    apContactMgrFactory->addReference();
    m_contactMgrFactory[aiValue2][aiValue]->removeReference();
    m_contactMgrFactory[aiValue2][aiValue] = apContactMgrFactory;
    apContactMgrFactory->addReference();
    m_contactMgrFactory[aiValue][aiValue2]->removeReference();
    m_contactMgrFactory[aiValue][aiValue2] = apContactMgrFactory;
}

void hkpCollisionDispatcher::registerContactMgrFactoryWithAll(hkpContactMgrFactory *apContactMgrFactory, int aiValue) {
    for (unsigned int i = 0; i < 8; ++i) {
        apContactMgrFactory->addReference();
        m_contactMgrFactory[i][aiValue]->removeReference();
        m_contactMgrFactory[i][aiValue] = apContactMgrFactory;
        apContactMgrFactory->addReference();
        m_contactMgrFactory[aiValue][i]->removeReference();
        m_contactMgrFactory[aiValue][i] = apContactMgrFactory;
    }
}
