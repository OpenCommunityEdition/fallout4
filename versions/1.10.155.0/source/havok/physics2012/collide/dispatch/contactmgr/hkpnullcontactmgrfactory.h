#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpcontactmgrfactory.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpnullcontactmgr.h"

class hkpCollidable;
class hkpContactMgr;
struct hkpCollisionInput;

class hkpNullContactMgrFactory : public hkpContactMgrFactory {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpNullContactMgrFactory);
    hkpNullContactMgrFactory();
    virtual hkpContactMgr *createContactMgr(const hkpCollidable &, const hkpCollidable &, const hkpCollisionInput &) {
        return &m_contactMgr;
    }
    hkpNullContactMgr m_contactMgr;
};
