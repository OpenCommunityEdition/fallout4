#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/linker/hkbsymbollinker.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkCriticalSection;
class hkFinishLoadedObjectFlag;
class hkJobQueue;
class hkThreadPool;
class hkbAttachmentManager;
class hkbCharacter;
class hkbContext;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbPhysicsInterface;
class hkbSceneModifier;
class hkbSharedEventQueue;
class hkbUnloadedAnimationListener;
class hkbWorld;
class hkbWorldCinfo;
class hkbWorldListener;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct hkbWorldEnums {
    enum SimulationState {
        SIMULATION_STATE_PLAY,
        SIMULATION_STATE_PAUSE,
        SIMULATION_STATE_STEP,
        SIMULATION_STATE_STOP,
    };
    enum AccumulateMotionState {
        ACCUMULATE_MOTION,
        DO_NOT_ACCUMULATE_MOTION,
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbWorldEnums(hkFinishLoadedObjectFlag);
    hkbWorldEnums();
    static const hkInternalClassMember Members[0];
};

class hkbWorld : public hkReferencedObject {
public:
    enum MultithreadingStage {
        STAGE_NONE,
        STAGE_UPDATE,
        STAGE_GENERATE,
        STAGE_FINISH,
    };
    struct StepWorkingData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkbContext * m_contexts;  // 0x0
        hkbGeneratorOutput * m_generatorOutputs;  // 0x8
        hkbBehaviorGraph::GenerateWorkingData * m_generateWorkingData;  // 0x10
        int m_numCharacters;  // 0x18
        float m_deltaTime;  // 0x1c
    };
    virtual void step(float, hkJobQueue *, hkThreadPool *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbWorld(const hkbWorldCinfo &);
    virtual ~hkbWorld();
    const hkVector4f & getUp() const;
    void setUp(const hkVector4f &);
    void addCharacter(hkbCharacter *, bool);
    void removeCharacter(hkbCharacter *, bool, bool);
    const hkArray<hkbCharacter *, hkContainerHeapAllocator> & getCharacters() const;
    void activateAllCharacters() const;
    void deactivateAllCharacters() const;
    void addListener(hkbWorldListener *);
    void removeListener(hkbWorldListener *);
    const hkArray<hkbWorldListener *, hkContainerHeapAllocator> & getListeners() const;
    void stepSingleThreaded(float);
    void stepMultithreaded(float, hkJobQueue &, hkThreadPool &);
    void beginStepMultithreaded(float);
    bool getMoreJobsMultithreaded(hkJobQueue &);
    hkbPhysicsInterface * getPhysicsInterface() const;
    void setPhysicsInterface(hkbPhysicsInterface *);
    hkbAttachmentManager * getAttachmentManager() const;
    void link(hkbCharacter *);
    void link(hkbCharacter *, hkbBehaviorGraph *);
    void unlink(hkbCharacter *);
    int getEventId(const char *) const;
    const char * getEventName(int) const;
    int getVariableId(const char *) const;
    const char * getVariableName(int) const;
    const hkbSymbolLinker & getEventLinker() const;
    hkbSymbolLinker & accessEventLinker();
    hkbSymbolLinker & accessVariableLinker();
    hkbSymbolLinker & accessAttributeLinker();
    hkbSymbolLinker & accessCharacterPropertyLinker();
    unsigned int isMultithreading() const;
    hkbSharedEventQueue * getSharedEventQueue() const;
    int getScriptDebuggerPort() const;
    void setUnloadedAnimationListener(hkbUnloadedAnimationListener *);
    hkbUnloadedAnimationListener * getUnloadedAnimationListener() const;
    float getBaseTimestep() const;
    void setBaseTimestep(float);
    hkpWorld * getPhysicsWorld() const;
    void setPhysicsWorld(hkpWorld *);
protected:
    void allocateWorkingData(float);
    void deallocateWorkingData();
    void updateAllCharacters(float);
    static void updateCharacter(float, const hkbContext &, hkbCharacter &, hkbWorld *);
    void applySceneModifiers(hkbContext *, hkbGeneratorOutput *, float, int);
    void copyPoseToCharacters(hkbContext *, hkbGeneratorOutput *, float, int);
    void notifyListenersOfEvents(hkbCharacter &, hkbEventQueue &, bool);
    void transferSharedEvents();
public:
    void singleStepCharacter(hkbCharacter *, float);
    hkArray<hkRefPtr<hkbSceneModifier>, hkContainerHeapAllocator> m_sceneModifiers;  // 0x10
protected:
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_characters;  // 0x20
    hkArray<hkbWorldListener *, hkContainerHeapAllocator> m_listeners;  // 0x30
    hkbSymbolLinker m_eventLinker;  // 0x40
    hkbSymbolLinker m_variableLinker;  // 0x68
    hkbSymbolLinker m_attributeLinker;  // 0x90
    hkbSymbolLinker m_characterPropertyLinker;  // 0xb8
    hkVector4f m_up;  // 0xe0
    hkbAttachmentManager * m_attachmentManager;  // 0xf0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;  // 0xf8
    hkbWorld::StepWorkingData * m_workingData;  // 0x100
    hkCriticalSection * m_notifyListenersCriticalSection;  // 0x108
    hkbSharedEventQueue * m_sharedEventQueue;  // 0x110
    hkBool m_enableMultithreadedUpdate;  // 0x118
    hkEnum<hkbWorld::MultithreadingStage, signed char> m_multithreadingStage;  // 0x119
    hkBool m_isMultithreading;  // 0x11a
    int m_scriptDebuggerPort;  // 0x11c
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;  // 0x120
    float m_baseTimestep;  // 0x128
    float m_previousTimestep;  // 0x12c
public:
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;  // 0x130
    hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char> m_accumulateMotionState;  // 0x131
};
