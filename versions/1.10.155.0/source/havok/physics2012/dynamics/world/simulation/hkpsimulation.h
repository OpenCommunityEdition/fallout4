#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkJobQueue;
class hkStepInfo;
class hkThreadPool;
class hkpConstraintQueryIn;
class hkpEntity;
class hkpSimulationIsland;
class hkpWorld;
struct hkInternalClassMember;
struct hkpAgentNnEntry;
struct hkpMultithreadConfig;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpWorldDynamicsStepInfo;

class hkpSimulation : public hkReferencedObject {
public:
    enum FindContacts {
        FIND_CONTACTS_DEFAULT,
        FIND_CONTACTS_EXTRA,
    };
    enum ResetCollisionInformation {
        RESET_TOI = 1,
        RESET_TIM,
        RESET_AABB = 4,
        RESET_ALL = 7,
    };
    enum LastProcessingStep {
        INTEGRATE,
        COLLIDE,
    };
    typedef hkpSimulation *(*CreateSimulationFunction)(hkpWorld *);
    typedef void (hkpSimulation::*AgentEntryProcessFunction)(hkpAgentNnEntry *, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    virtual hkpStepResult stepDeltaTime(float);
    virtual hkpStepResult integrate(float);
    virtual hkpStepResult collide();
    virtual hkpStepResult advanceTime();
    virtual hkpStepResult stepBeginSt(hkJobQueue *, float) { return HK_STEP_RESULT_SUCCESS; }
    virtual hkpStepResult finishMtStep(hkJobQueue *, hkThreadPool *) { return HK_STEP_RESULT_SUCCESS; }
    virtual void getMultithreadConfig(hkpMultithreadConfig &) {}
    virtual void setMultithreadConfig(const hkpMultithreadConfig &, hkJobQueue *) {}
    virtual void collideEntitiesDiscrete(hkpEntity **, int, hkpWorld *, const hkStepInfo &, FindContacts);
    virtual void resetCollisionInformationForEntities(hkpEntity **, int, hkpWorld *, ResetCollisionInformation);
    virtual void assertThereIsNoCollisionInformationForEntities(hkpEntity **, int, hkpWorld *) {}
    virtual void removeCollisionInformationForAgent(hkpAgentNnEntry *) {}
    virtual void assertThereIsNoCollisionInformationForAgent(hkpAgentNnEntry *) {}
protected:
    virtual void reintegrateAndRecollideEntities(hkpEntity **, int, hkpWorld *, int);
    virtual void collideInternal(const hkStepInfo &);
public:
    virtual void warpTime(float) {}
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimulation);
    static const hkClass &staticClass();
    hkpSimulation(hkFinishLoadedObjectFlag);
    hkpSimulation(hkpWorld *);
    virtual ~hkpSimulation();
    static hkpSimulation *create(hkpWorld *);
    void setFrameTimeMarker(float);
    bool isSimulationAtMarker();
    bool isSimulationAtPsi() const;
    float getCurrentTime() { return m_currentTime; }
    float getCurrentPsiTime() { return m_currentPsiTime; }
    float getSimulateUntilTime() { return m_simulateUntilTime; }
    float getPhysicsDeltaTime() { return m_physicsDeltaTime; }
    float getFrameMarkerPsiSnap();
    static void collideEntitiesBroadPhaseDiscrete(hkpEntity **, int, hkpWorld *);
    void collideEntitiesNarrowPhaseDiscrete(hkpEntity **, int, const hkpProcessCollisionInput &, FindContacts);
protected:
    void checkDeltaTimeIsOk(float);
    hkpStepResult reCollideAfterStepFailure();
    hkpStepResult integrateInternal(const hkStepInfo &);
    void applyActions();
    static void integrateIsland(hkpSimulationIsland *, const hkpWorldDynamicsStepInfo &, hkpConstraintQueryIn &);
    static void collideIslandNarrowPhaseDiscrete(hkpSimulationIsland *, const hkpProcessCollisionInput &);
    float snapSimulateTimeAndGetTimeToAdvanceTo();
    void processAgentsOfEntities(hkpEntity **, int, const hkpProcessCollisionInput &, void (hkpSimulation::*)(hkpAgentNnEntry *, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &), FindContacts);
    void processAgentCollideDiscrete(hkpAgentNnEntry *, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
    void processAgentResetCollisionInformation(hkpAgentNnEntry *, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &);
public:
    void setCurrentTime(float);
    void setCurrentPsiTime(float);
    void setSimulateUntilTime(float);
    hkpWorld *getWorld();
    static const hkInternalClassMember Members[];
    static hkpSimulation *(*createDiscrete)(hkpWorld *);
    static hkpSimulation *(*createContinuous)(hkpWorld *);
    static hkpSimulation *(*createMultithreaded)(hkpWorld *);
    unsigned int m_determinismCheckFrameCounter;
protected:
    hkpWorld *m_world;
    hkEnum<LastProcessingStep, unsigned char> m_lastProcessingStep;
    float m_currentTime;
    float m_currentPsiTime;
    float m_physicsDeltaTime;
    float m_simulateUntilTime;
    float m_frameMarkerPsiSnap;
    unsigned int m_previousStepResult;
};
