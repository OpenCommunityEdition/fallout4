#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpCollidable;
class hkpPhantom;

enum hkpCollidableAccept {
    HK_COLLIDABLE_ACCEPT,
    HK_COLLIDABLE_REJECT,
};

struct hkpCollidableAddedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollidableAddedEvent);
    const hkpPhantom *m_phantom;
    const hkpCollidable *m_collidable;
    hkpCollidableAccept m_collidableAccept;
};

struct hkpCollidableRemovedEvent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollidableRemovedEvent);
    const hkpPhantom *m_phantom;
    const hkpCollidable *m_collidable;
    hkBool m_collidableWasAdded;
};

class hkpPhantomOverlapListener {
public:
    virtual void collidableAddedCallback(const hkpCollidableAddedEvent &) = 0;
    virtual void collidableRemovedCallback(const hkpCollidableRemovedEvent &) = 0;
    virtual ~hkpPhantomOverlapListener() {}
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPhantomOverlapListener);
};
