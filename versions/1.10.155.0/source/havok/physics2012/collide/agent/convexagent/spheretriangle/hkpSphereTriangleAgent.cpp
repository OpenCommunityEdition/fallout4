#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/convexagent/spheretriangle/hkpspheretriangleagent.h"
#include "havok/physics2012/collide/agent/hkpcollisionagent.h"
#include "havok/physics2012/collide/agent/util/linearcast/hkpiterativelinearcastagent.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintowner.h"

void hkpSphereTriangleAgent::cleanup(hkpConstraintOwner &arConstraintOwner) {
    if (m_contactPointId != 0xFFFF)
        m_contactMgr->removeContactPointImpl(m_contactPointId, arConstraintOwner);
    delete this;
}
