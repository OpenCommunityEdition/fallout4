#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpcontactpointproperties.h"

class hkpDynamicsContactMgr;
class hkpEntity;

struct hkpToiEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpToiEvent);
    HK_DECLARE_POD_TYPE();
    float m_time;
    float m_seperatingVelocity;
    hkBool m_useSimpleHandling;
    hkpEntity *m_entities[2];
    hkpDynamicsContactMgr *m_contactMgr;
    hkpContactPointProperties m_properties;
    unsigned int m_extendedUserDatas[7];
    hkContactPoint m_contactPoint;
};
