#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/collide/contactlistener/hkpcontactlistener.h"

class hkpContactPointEvent;
struct hkpContactPointAddedEvent;
struct hkpContactPointConfirmedEvent;
struct hkpContactPointRemovedEvent;
struct hkpContactProcessEvent;

class hkpCollisionListener : public hkpContactListener {
public:
    virtual void contactPointConfirmedCallback(hkpContactPointConfirmedEvent &);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionListener);
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent &);
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent &);
    virtual void contactProcessCallback(hkpContactProcessEvent &);
    virtual void contactPointCallback(const hkpContactPointEvent &);
    virtual ~hkpCollisionListener();
};
