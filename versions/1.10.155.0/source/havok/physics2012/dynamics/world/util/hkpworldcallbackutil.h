#pragma once

class hkStepInfo;
class hkpAction;
class hkpCollisionEvent;
class hkpConstraintInstance;
class hkpContactImpulseLimitBreachedListenerInfo;
class hkpContactPointEvent;
class hkpEntity;
class hkpPhantom;
class hkpSimulationIsland;
class hkpWorld;
struct hkpConstraintBrokenEvent;
struct hkpConstraintRepairedEvent;
struct hkpContactPointAddedEvent;
struct hkpContactPointRemovedEvent;
struct hkpContactProcessEvent;

class hkpWorldCallbackUtil {
public:
    static void fireActionAdded(hkpWorld *, hkpAction *);
    static void fireActionRemoved(hkpWorld *, hkpAction *);
    static void fireEntityAdded(hkpWorld *, hkpEntity *);
    static void fireEntityRemoved(hkpWorld *, hkpEntity *);
    static void fireEntityShapeSet(hkpWorld *, hkpEntity *);
    static void fireEntitySetMotionType(hkpWorld *, hkpEntity *);
    static void firePhantomAdded(hkpWorld *, hkpPhantom *);
    static void firePhantomRemoved(hkpWorld *, hkpPhantom *);
    static void firePhantomShapeSet(hkpWorld *, hkpPhantom *);
    static void fireConstraintAdded(hkpWorld *, hkpConstraintInstance *);
    static void fireConstraintRemoved(hkpWorld *, hkpConstraintInstance *);
    static void fireConstraintViolated(hkpWorld *, hkpConstraintInstance *);
    static void fireConstraintBroken(hkpWorld *, const hkpConstraintBrokenEvent &);
    static void fireConstraintRepaired(hkpWorld *, const hkpConstraintRepairedEvent &);
    static void fireContactPointCallback(hkpWorld *, hkpContactPointEvent &);
    static void fireContactConstraintAddedCallback(hkpWorld *, hkpCollisionEvent &);
    static void fireContactConstraintRemovedCallback(hkpWorld *, hkpCollisionEvent &);
    static void firePostSimulationCallback(hkpWorld *);
    static void firePostIntegrateCallback(hkpWorld *, const hkStepInfo &);
    static void firePostCollideCallback(hkpWorld *, const hkStepInfo &);
    static void fireIslandActivated(hkpWorld *, hkpSimulationIsland *);
    static void fireIslandDeactivated(hkpWorld *, hkpSimulationIsland *);
    static void fireIslandPostIntegrateCallback(hkpWorld *, hkpSimulationIsland *, const hkStepInfo &);
    static void fireIslandPostCollideCallback(hkpWorld *, hkpSimulationIsland *, const hkStepInfo &);
    static void fireWorldDeleted(hkpWorld *);
    static void fireWorldRemoveAll(hkpWorld *);
    static void fireInactiveEntityMoved(hkpWorld *, hkpEntity *);
    static void fireContactImpulseLimitBreached(hkpWorld *, const hkpContactImpulseLimitBreachedListenerInfo *, int);
    static void fireContactPointAdded(hkpWorld *, hkpContactPointAddedEvent &);
    static void fireContactPointRemoved(hkpWorld *, hkpContactPointRemovedEvent &);
    static void fireContactProcess(hkpWorld *, hkpContactProcessEvent &);
};
