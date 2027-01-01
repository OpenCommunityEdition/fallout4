#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkQsTransformf;
class hkVector4f;
class hkaRagdollInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterSetup;
class hkbContext;
class hkbEvent;
class hkbEventQueue;
class hkbGeneratorOutputListener;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbProjectData;
class hkbRagdollInterface;
class hkbSharedEventQueue;
class hkbSymbolIdMap;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbSyncVariableSetup;
template <class T, class U, class V> class hkPointerMap;

struct hkbContextConstants {
    static const char cEventTriggeredTransitionFlagC;
    static const char cEventChangedNodeStateFlagC;
    static const char cEventCausedStateMachineEchoFlagC;
};

class hkbContext {
public:
    static const hkClass & staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbContext);
    hkbContext(hkbCharacter *, hkpWorld *, hkbAttachmentManager *);
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
    hkbContext(const hkbContext &);

    hkbContext()
        : m_character(0), m_rootBehavior(0), m_behavior(0), m_nodeToIndexMap(0), m_eventQueue(0), m_sharedEventQueue(0),
          m_generatorOutputListener(0), m_syncVariableSetup(0), m_eventTriggeredTransition(false), m_nodeIdToInternalState(0),
          m_attachmentManager(0) {}

    ~hkbContext();
    hkbCharacter * getCharacter() const { return m_character; }
    hkbPhysicsInterface * getPhysicsInterface() const;
    const hkVector4f & getWorldUpWS() const;
    hkbAttachmentManager * getAttachmentManager() const;
    const hkbProjectData * getProjectData() const;
    hkbBehaviorGraph * getRootBehavior() const;
    hkbBehaviorGraph * getBehavior() const { return m_behavior; }
    hkbRagdollInterface * getRagdollInterface() const;
    hkbEventQueue * getEventQueue() const;
    const hkQsTransformf & getWorldFromModel() const;
    const hkQsTransformf * getPoseLocal() const;
    hkQsTransformf * accessPoseLocal() const;
    const hkbCharacterSetup * getCharacterSetup() const;
    hkbGeneratorOutputListener * getOutputListener() const;
    void * getLuaState() const;
    void setPhysicsInterface(hkbPhysicsInterface *);
    bool isActive(hkbNode *) const;
    void setAttachmentManager(hkbAttachmentManager *);
    void setOutputListener(hkbGeneratorOutputListener *);
    void sendEventToCharacter(hkbEvent, hkbCharacter *, hkbSymbolIdMap *) const;
    void markPhysicsForWrite() const;
    void unmarkPhysicsForWrite() const;
    void assertNotMultithreading() const;
    hkpWorld * getWorld() const;
    hkaRagdollInstance * getRagdoll() const;
    void setWorld(hkpWorld *);
    static const hkInternalClassMember Members[0];
    hkbCharacter * m_character;  // 0x0
    hkbBehaviorGraph * m_rootBehavior;  // 0x8
    hkbBehaviorGraph * m_behavior;  // 0x10
    const hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator> * m_nodeToIndexMap;  // 0x18
    hkbEventQueue * m_eventQueue;  // 0x20
    hkbSharedEventQueue * m_sharedEventQueue;  // 0x28
    hkbGeneratorOutputListener * m_generatorOutputListener;  // 0x30
    hkbSyncVariableSetup * m_syncVariableSetup;  // 0x38
    hkBool m_eventTriggeredTransition;  // 0x40
    hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> * m_nodeIdToInternalState;  // 0x48
private:
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;  // 0x50
    hkbAttachmentManager * m_attachmentManager;  // 0x58
};
