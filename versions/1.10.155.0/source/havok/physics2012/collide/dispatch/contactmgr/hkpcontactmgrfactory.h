#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkpCollidable;
class hkpContactMgr;
struct hkpCollisionInput;

class hkpContactMgrFactory : public hkReferencedObject {
public:
    virtual hkpContactMgr *createContactMgr(const hkpCollidable &, const hkpCollidable &, const hkpCollisionInput &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpContactMgrFactory);
};
