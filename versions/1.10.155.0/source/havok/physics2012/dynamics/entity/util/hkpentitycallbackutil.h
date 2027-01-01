#pragma once

class hkpCollisionEvent;
class hkpContactPointEvent;
class hkpEntity;
struct hkpContactPointAddedEvent;
struct hkpContactPointRemovedEvent;
struct hkpContactProcessEvent;

class hkpEntityCallbackUtil {
public:
    static void fireEntityAdded(hkpEntity *);
    static void fireEntityRemoved(hkpEntity *);
    static void fireEntityShapeSet(hkpEntity *);
    static void fireEntityDeleted(hkpEntity *);
    static void fireEntitySetMotionType(hkpEntity *);
    static void fireContactPointCallback(hkpEntity *, hkpContactPointEvent &);
    static void fireContactConstraintAddedCallback(hkpEntity *, hkpCollisionEvent &);
    static void fireContactConstraintRemovedCallback(hkpEntity *, hkpCollisionEvent &);
protected:
    static void fireContactPointCallbackInternal(hkpEntity *, hkpContactPointEvent &);
public:
    static void fireContactPointAdded(hkpEntity *, hkpContactPointAddedEvent &);
    static void fireContactPointRemoved(hkpEntity *, hkpContactPointRemovedEvent &);
    static void fireContactProcess(hkpEntity *, hkpContactProcessEvent &);
protected:
    static void fireContactPointAddedInternal(hkpEntity *, hkpContactPointAddedEvent &);
    static void fireContactPointRemovedInternal(hkpEntity *, hkpContactPointRemovedEvent &);
    static void fireContactProcessInternal(hkpEntity *, hkpContactProcessEvent &);
};
