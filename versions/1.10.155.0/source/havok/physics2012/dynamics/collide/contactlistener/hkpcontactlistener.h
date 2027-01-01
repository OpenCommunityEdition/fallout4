#pragma once

class hkpCollisionEvent;
class hkpContactPointEvent;
struct hkpContactPointAddedEvent;
struct hkpContactPointRemovedEvent;
struct hkpContactProcessEvent;

class hkpContactListener {
public:
    virtual void contactPointCallback(const hkpContactPointEvent &event) {}
    virtual void collisionAddedCallback(const hkpCollisionEvent &event) {}
    virtual void collisionRemovedCallback(const hkpCollisionEvent &event) {}
    virtual ~hkpContactListener() {}
    virtual void contactPointAddedCallback(hkpContactPointAddedEvent &event) {}
    virtual void contactPointRemovedCallback(hkpContactPointRemovedEvent &event) {}
    virtual void contactProcessCallback(hkpContactProcessEvent &event) {}
    void registerForEndOfStepContactPointCallbacks(const hkpCollisionEvent &);
    void unregisterForEndOfStepContactPointCallbacks(const hkpCollisionEvent &);
};
