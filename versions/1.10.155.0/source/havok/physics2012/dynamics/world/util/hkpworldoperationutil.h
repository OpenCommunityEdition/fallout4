#pragma once
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"

class hkBool;
class hkpAction;
class hkpConstraintInstance;
class hkpEntity;
class hkpPhantom;
class hkpRigidBody;
class hkpSimulationIsland;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkpAgentNnTrack;
template <class T, class U> class hkArray;

class hkpWorldOperationUtil {
public:
    enum FireCallbacks {
        DO_NOT_FIRE_CALLBACKS_AND_SUPPRESS_EXECUTION_OF_PENDING_OPERATIONS,
        DO_FIRE_CALLBACKS,
    };
    static void addEntityBP(hkpWorld *, hkpEntity *);
    static void removeEntityBP(hkpWorld *, hkpEntity *);
    static void updateEntityBP(hkpWorld *, hkpEntity *);
    static void addPhantomBP(hkpWorld *, hkpPhantom *);
    static void removePhantomBP(hkpWorld *, hkpPhantom *);
    static void addEntitySI(hkpWorld *, hkpEntity *, hkpEntityActivation);
    static void removeEntitySI(hkpWorld *, hkpEntity *);
    static void addConstraintToCriticalLockedIsland(hkpWorld *, hkpConstraintInstance *);
    static void removeConstraintFromCriticalLockedIsland(hkpWorld *, hkpConstraintInstance *);
    static hkpConstraintInstance *addConstraintImmediately(hkpWorld *, hkpConstraintInstance *, FireCallbacks);
    static void removeConstraintImmediately(hkpWorld *, hkpConstraintInstance *, FireCallbacks);
    static void internalActivateIsland(hkpWorld *, hkpSimulationIsland *, hkBool);
    static void internalDeactivateIsland(hkpWorld *, hkpSimulationIsland *);
    static void mergeIslandsIfNeeded(hkpEntity *, hkpEntity *);
    static void mergeIslands(hkpWorld *, hkpEntity *, hkpEntity *);
    static void internalMergeTwoIslands(hkpWorld *, hkpSimulationIsland *, hkpSimulationIsland *);
    static void removeIsland(hkpWorld *, hkpSimulationIsland *);
    static void splitSimulationIsland(hkpWorld *, hkpSimulationIsland *);
    static void splitSimulationIsland(hkpSimulationIsland *, hkpWorld *, hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> &, hkArray<hkpEntity *, hkContainerHeapAllocator> *);
    static void splitSimulationIslands(hkpWorld *);
    static void validateIsland(hkpWorld *, hkpSimulationIsland *);
    static void validateWorld(hkpWorld *);
    static void removeAttachedActionsFromFixedIsland(hkpWorld *, hkpEntity *, hkArray<hkpAction *, hkContainerHeapAllocator> &);
    static void removeAttachedActionsFromDynamicIsland(hkpWorld *, hkpEntity *, hkArray<hkpAction *, hkContainerHeapAllocator> &);
    static void addActionsToEntitysIsland(hkpWorld *, hkpEntity *, hkArray<hkpAction *, hkContainerHeapAllocator> &);
    static void setRigidBodyMotionType(hkpRigidBody *, hkpMotion::MotionType, hkpEntityActivation, hkpUpdateCollisionFilterOnEntityMode);
private:
    static void replaceMotionObject(hkpRigidBody *, hkpMotion::MotionType, hkBool, hkBool, hkpWorld *);
    static void sortBigIslandToFront(hkpWorld *, hkpSimulationIsland *);
    static void removeAttachedAgentsConnectingTheEntityAndAFixedPartnerEntityPlus(hkpAgentNnTrack &, hkpEntity *, hkpAgentNnTrack &, hkpMotion::MotionType);
    static void removeAttachedConstraints(hkpEntity *, hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &);
public:
    static void cleanupDirtyIslands(hkpWorld *);
    static void markIslandInactive(hkpWorld *, hkpSimulationIsland *);
    static void markIslandInactiveMt(hkpWorld *, hkpSimulationIsland *);
    static void markIslandActive(hkpWorld *, hkpSimulationIsland *);
    static void removeIslandFromDirtyList(hkpWorld *, hkpSimulationIsland *);
    static int estimateIslandSize(int, int);
    static bool canIslandBeSparse(hkpWorld *, int);
    static void putIslandOnDirtyList(hkpWorld *, hkpSimulationIsland *);
};
