#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/driver/charactercontroller/hkbcharactercontrollerdriver.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/driver/handik/hkbhandikdriver.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkVector4f;
class hkaBoneAttachment;
class hkaRagdollInstance;
class hkbAiControlDriver;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbBehaviorGraphInternalState;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbContext;
class hkbDockingDriver;
class hkbEvent;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbCharacter : public hkReferencedObject {
public:
    enum CapabilityTypes {
        FULL_POSE = 1,
        MIRRORING,
        DOCKING = 4,
        HAND_IK = 8,
        CHARACTER_CONTROL = 16,
        RAGDOLL = 32,
        FOOT_IK = 64,
        AI_CONTROL = 128,
        BASIC_CAPABILITIES = 7,
        PHYSICS_CAPABILITIES = 120,
        STANDARD_CAPABILITIES = 127,
    };
    typedef int Capabilities;
    virtual void getNearbyRigidBodies(const hkVector4f &, float, hkbPhysicsInterface *, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &, unsigned int, bool, bool);
    virtual void getNearbyCharacters(float, hkArray<hkbCharacter *, hkContainerHeapAllocator> &);
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacter);

    hkbCharacter(hkFinishLoadedObjectFlag flag);

    hkbCharacter(int);
    hkbCharacter();
    virtual ~hkbCharacter();
    hkStringPtr getName() const;
    void setName(const char *);
    void setSpatialQueryInterface(hkbSpatialQueryInterface *value);
    hkbSpatialQueryInterface * getSpatialQueryInterface() const;
    void setWorld(hkbWorld *value);
    hkbWorld * getWorld() const { return m_world; }
    void getNearbyRigidBodies(const hkVector4f &, float, hkpWorld *, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &, unsigned int, bool, bool);
    void setBehavior(hkbBehaviorGraph *);
    hkbBehaviorGraph * getBehavior() const { return m_behaviorGraph; }
    void activate();
    void activateWithInternalState(const hkbBehaviorGraphInternalState &);
    void deactivate(bool);
    bool isActive() const;
    void handleEvent(const hkbEvent);
    hkbEventQueue * getEventQueue() const { return m_eventQueue; }
    void setSetup(hkbCharacterSetup * setup) {
        m_setup = setup;
        refreshOutput();
    }
    const hkbCharacterSetup * getSetup() const { return m_setup; }
    hkbCharacterSetup * accessSetup() const { return m_setup; }
    void getOutputSetup(hkbGeneratorOutput::OutputSetup & setup) const { getOutputSetupInternal(setup); }
    void allocateOutput();
    hkbGeneratorOutput * getGeneratorOutput() const { return m_generatorOutput; }
    void setWorldFromModel(const hkQsTransformf &);
    const hkQsTransformf & getWorldFromModel() const { return m_generatorOutput->getWorldFromModel(); }
    hkQsTransformf & accessWorldFromModel() const { return m_generatorOutput->accessWorldFromModel(); }
    const hkQsTransformf * getPoseLocal() const { return m_generatorOutput->getPoseLocal(); }
    hkQsTransformf * accessPoseLocal() const { return m_generatorOutput->accessPoseLocal(); }
    int getNumPoseLocal() const {
        if (m_generatorOutput->getTracks()->m_masterHeader.m_numTracks > 2 && (m_generatorOutput->getTracks()[1].m_trackHeaders[0].m_flags.get() & 0x10) == 0)
            return m_generatorOutput->getTracks()[1].m_trackHeaders[0].m_numData;
        return 0;
    }
    hkbRagdollDriver * getRagdollDriver() const { return m_ragdollDriver; }
    hkbCharacterControllerDriver * getCharacterControllerDriver() const { return m_characterControllerDriver; }
    hkbFootIkDriver * getFootIkDriver() const { return m_footIkDriver; }
    hkbHandIkDriver * getHandIkDriver() const { return m_handIkDriver; }
    hkbDockingDriver * getDockingDriver() const { return m_dockingDriver; }
    hkbAiControlDriver * getAiControlDriver() const;
    void setAiControlDriver(hkbAiControlDriver *);
    float getWorldFromModelFeedback() const {
        if (m_footIkDriver)
            return m_footIkDriver->getWorldFromModelFeedback();
        return 0.0f;
    }
    int getCapabilities() const {
        int iM_effectiveCapabilities = m_effectiveCapabilities;
        clearUnsupportedBits(iM_effectiveCapabilities, false);
        return iM_effectiveCapabilities;
    }
    void setCapabilities(int);
    void optimizeCapabilities();
    bool isCapableOf(int aiValue) const {
        int iEffectiveCapabilities = m_effectiveCapabilities;
        clearUnsupportedBits(iEffectiveCapabilities, false);
        return (iEffectiveCapabilities & aiValue) == aiValue;
    }
    void setLod(short, short);
    void setAssetManager(hkbProjectAssetManager *);
    hkbProjectAssetManager * getAssetManager() const { return m_assetManager; }
    void setProjectData(hkbProjectData * projectData) { m_projectData = projectData; }
    const hkbProjectData * getProjectData() const { return m_projectData; }
    const hkbAnimationBindingSet * getAnimationBindingSet() const {
        if (!m_animationBindingSet) {
            if (m_setup)
                return m_setup->m_animationBindingSet;
            return 0;
        }
        return m_animationBindingSet;
    }
    hkbAnimationBindingSet * accessAnimationBindingSet();
    void setAnimationBindingSet(hkbAnimationBindingSet *);
    void setRagdollInterface(hkbRagdollInterface *);
    hkbRagdollInterface * getRagdollInterface() const { return m_ragdollInterface; }
    const hkArray<hkaBoneAttachment *, hkContainerHeapAllocator> & getBoneAttachments() const { return m_boneAttachments; }
    void * getLuaState() const;
    void setLuaState(void *);
    void clearLuaState();
    void initializeLua();
    void rebuildLuaScripts();
    bool connectLuaDebugger();
    void disconnectLuaDebugger();
    bool isLuaDebuggerConnected() const;
    hkStringPtr getFilenameFromFunction(const hkStringPtr &) const;
    int getLineNumberFromFunction(const hkStringPtr &) const;
    void setRagdoll(hkaRagdollInstance *);
    hkaRagdollInstance * getRagdoll() const;
private:
    void initScriptFiles();
    void clearUnsupportedBits(int &, bool) const;
    void ensureDriversSupportCapabilities(int) const;
    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup &) const;
    void refreshOutput();
    void filterRigidBodyResults(hkbPhysicsInterface *, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &, bool, bool);
    void computeOutputTracks(hkbGeneratorOutput::OutputSetup &) const;
    void allocateOutputInternal(hkbGeneratorOutput::OutputSetup &);
    void activateInternal(const hkbContext *);
    void deactivateInternal(const hkbContext *);
public:
    static const hkInternalClassMember Members[0];
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_nearbyCharacters;  // 0x10
    unsigned __int64 m_userData;  // 0x20
private:
    short m_currentLod;  // 0x28
    short m_numTracksInLod;  // 0x2a
    hkbGeneratorOutput * m_generatorOutput;  // 0x30
    hkStringPtr m_name;  // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;  // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;  // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;  // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;  // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;  // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;  // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;  // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;  // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;  // 0x80
    hkRefPtr<hkbProjectData> m_projectData;  // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;  // 0x90
    hkbSpatialQueryInterface * m_spatialQueryInterface;  // 0x98
    hkbWorld * m_world;  // 0xa0
    hkArray<hkaBoneAttachment *, hkContainerHeapAllocator> m_boneAttachments;  // 0xa8
    hkbEventQueue * m_eventQueue;  // 0xb8
    void * m_characterLuaState;  // 0xc0
    hkbProjectAssetManager * m_assetManager;  // 0xc8
    int m_capabilities;  // 0xd0
    int m_effectiveCapabilities;  // 0xd4
};
