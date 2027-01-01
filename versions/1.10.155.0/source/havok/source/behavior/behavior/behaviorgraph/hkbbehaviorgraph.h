#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkPseudoRandomGenerator;
class hkStringPtr;
class hkTypeInfoRegistry;
class hkVector4f;
class hkVtableClassRegistry;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphInternalState;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbEventQueue;
class hkbGenerateNodesJob;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbNodeInternalStateInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableValueSet;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
template <class T, class U> class hkStringMap;

class hkbBehaviorGraph : public hkbGenerator {
public:
    enum VariableMode {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE,
    };
    class GenerateWorkingData {
    public:
        typedef hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator> NodeToOutputMap;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GenerateWorkingData);

        GenerateWorkingData(hkbBehaviorGraph &behaviorGraph, const hkbContext &context, hkbGeneratorOutput &output, float timeOffset)
            : m_behaviorGraph(behaviorGraph), m_context(context), m_output(output), m_outputTracksBuffer(0),
              m_outputTracksBufferOffset(0), m_timeOffsets(0), m_nextData(0), m_timeOffset(timeOffset), m_nodeIndex(0),
              m_currentSpuPartitionIndex(-1), m_setCharacterPose(true), m_initAtStartUp(true) {}

        hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator> m_nodeToOutputMap;  // 0x0
        hkbBehaviorGraph & m_behaviorGraph;  // 0x10
        const hkbContext & m_context;  // 0x18
        hkbGeneratorOutput & m_output;  // 0x20
        hkVector4f * m_outputTracksBuffer;  // 0x28
        unsigned int * m_outputTracksBufferOffset;  // 0x30
        float * m_timeOffsets;  // 0x38
        hkbBehaviorGraph::GenerateWorkingData * m_nextData;  // 0x40
        float m_timeOffset;  // 0x48
        int m_nodeIndex;  // 0x4c
        short m_currentSpuPartitionIndex;  // 0x50
        bool m_setCharacterPose;  // 0x52
        bool m_initAtStartUp;  // 0x53
    };
    struct StateMachineInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(StateMachineInfo);
        hkbStateMachine * m_stateMachineTemplate;  // 0x0
        hkbBehaviorGraph * m_behaviorTemplate;  // 0x8
        hkArray<short, hkContainerHeapAllocator> * m_eventlessGlobalTransitions;  // 0x10
        hkPointerMap<int, short, hkContainerHeapAllocator> * m_eventToGlobalTransitionMap;  // 0x18
        hkArray<int, hkContainerHeapAllocator> * m_childStateMachineInfoIndices;  // 0x20
        int m_parentStateMachineInfoIndex;  // 0x28
        int m_stateIndexInParent;  // 0x2c
    };
    class GlobalTransitionData : public hkReferencedObject {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(GlobalTransitionData);
        GlobalTransitionData() {}
        virtual ~GlobalTransitionData();
        hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator> m_stateMachineInfos;  // 0x10
        hkArray<int, hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;  // 0x20
        hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;  // 0x30
        hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;  // 0x40
        hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator> m_idToStateMachineTemplateMap;  // 0x50
    };
    typedef hkArray<hkbNodeInfo *, hkContainerHeapAllocator> NodeList;
    typedef hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator> NodeToIndexMap;
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorGraph);
    static const hkClass & staticClass();

    hkbBehaviorGraph(hkFinishLoadedObjectFlag flag);

private:
    hkbBehaviorGraph(hkbGenerator *, hkbBehaviorGraphData *, bool);
public:
    hkbBehaviorGraph(const hkbBehaviorGraph &);
    hkbBehaviorGraph(hkbGenerator *, hkbBehaviorGraphData *);
    hkbBehaviorGraph();
    virtual ~hkbBehaviorGraph();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    void generate(const hkbContext &, hkbGeneratorOutput &, bool, float, bool);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    hkReferencedObject * getVariableValueObject(int);
    void setVariableValueObject(int, hkReferencedObject *);
    bool hasVariable(int) const;
    void setToCloneStateDefault();
    hkbBehaviorGraph * cloneShallow(hkbGenerator *);
    hkbBehaviorGraph * cloneDeep(bool, bool, bool, hkVtableClassRegistry *, hkTypeInfoRegistry *, hkbGenerator *, hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator> *);
    hkbGenerator * getRootGenerator() const { return m_rootGenerator; }
    template <class T> void setVariableValueWord(int externalVariableId, T value, bool enforceBounds);
    template <class T> void setVariableValueQuad(int externalVariableId, const T & value);
    bool isActive(const hkbNode * nodeTemplate) const;
    bool isActive() const { return m_isActive; }
    void setRootGenerator(hkbGenerator *);
    void handleEvents(const hkbContext &, hkbEventQueue &);
    hkbBehaviorGraphData * getData() const { return m_data; }
    void setData(hkbBehaviorGraphData *);
    void initVariablesBeforeActivate();
    hkbVariableValueSet * accessVariableValues() { return m_variableValueSet; }
    int getNumAttributes() const;
    int getNumVariables() const;
    int getNumCharacterProperties() const;
    hkbSymbolIdMap * getEventIdMap() const { return m_eventIdMap; }
    void setEventIdMap(hkbSymbolIdMap *);
    hkbSymbolIdMap * getAttributeIdMap() const { return m_attributeIdMap; }
    void setAttributeIdMap(hkbSymbolIdMap *);
    hkbSymbolIdMap * getVariableIdMap() const { return m_variableIdMap; }
    void setVariableIdMap(hkbSymbolIdMap *);
    hkbSymbolIdMap * getCharacterPropertyIdMap() const { return m_characterPropertyIdMap; }
    void setCharacterPropertyIdMap(hkbSymbolIdMap *);
    int getInternalEventId(int) const;
    int getExternalEventId(int internalEventId) const;
    int getMirroredExternalEventId(int) const;
    bool isLinked() const { return m_isLinked; }
    void setIsLinked(bool linked) {
        m_isLinked = linked;
        if (!linked) {
            m_id = 0;
            m_nextUniqueId = 0;
        }
    }
    hkArray<hkbNodeInfo *, hkContainerHeapAllocator> & getActiveNodes() { return *m_activeNodes; }
    const hkArray<hkbNodeInfo *, hkContainerHeapAllocator> & getActiveNodes() const { return *m_activeNodes; }
    void preGenerate(hkbBehaviorGraph::GenerateWorkingData &, bool, bool);
    void postGenerate(hkbBehaviorGraph::GenerateWorkingData &);
    void setActiveGeneratorLocalTime(const hkbContext &, hkbGenerator *, float);
    void startEchoOnSubgraph(float, hkbGenerator *);
    // IS_CLONE: the node is the clone itself, not its template
    template <bool IS_CLONE> hkbNodeInfo & accessNodeInfo(const hkbNode * node);
    template <bool IS_CLONE> const hkbNodeInfo & getNodeInfo(const hkbNode * node) const;
    template <bool IS_CLONE> hkbGeneratorSyncInfo & accessSyncInfo(const hkbGenerator * generator);
    template <bool IS_CLONE> const hkbGeneratorSyncInfo & getSyncInfo(const hkbGenerator * generator) const;
    template <bool IS_FROM_CLONE, bool IS_TO_CLONE> void copySyncInfo(const hkbGenerator * from, const hkbGenerator * to);
    const hkbNodeInfo & getNodeInfoIsCloneIffIsTransitionEffect(const hkbNode *) const;
    const hkbGeneratorSyncInfo & getSyncInfoIsCloneIffIsTransitionEffect(const hkbGenerator *) const;
    hkbNode * getNodeClone(hkbNode *) const;
    hkbNode * getOrCreateNodeClone(const hkbContext &, hkbNode *, bool);
    hkbStateListener * getOrCreateStateListenerClone(hkbStateListener *);
    void deleteNodeClone(hkbNode *) const;
    hkbNode * getNodeTemplate(const hkbNode *) const;
    bool isShallowClone() const { return m_nodeTemplateToCloneMap != 0; }
    void setStateOfStateMachine(hkbBehaviorGraph *, hkbStateMachine *, int, const hkbContext &, bool, bool, bool);
    void initializeGlobalTransitionData();
    void setGlobalTransitionData(hkbBehaviorGraph::GlobalTransitionData *);
    const hkbBehaviorGraph::GlobalTransitionData * getGlobalTransitionData() const;
    const hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator> & getBehaviorJobs() const { return m_jobs; }
    hkPseudoRandomGenerator * getPseudoRandomGenerator() const { return m_pseudoRandomGenerator; }
    void computeUniqueNodeIds(int &);
    hkbStateMachine * getStateMachineTemplateFromId(unsigned short) const;
    hkbBehaviorGraph * getBehaviorTemplateFromStateMachineTemplate(hkbStateMachine *) const;
    unsigned short getUniqueIdForTransitionEffect();
    void relinquishUniqueIdForTransitionEffect(unsigned short);
    unsigned short getDynamicChildNodeId(const hkbNode *);
    void getInternalStateOfGraph(hkbBehaviorGraphInternalState &);
    void activateWithInternalState(const hkbContext &, const hkbBehaviorGraphInternalState &);
    void requestUpdateActiveNodes(const hkbContext &, hkbNode *, bool);
    void requestUpdateActiveNodesForEnable(bool);
    int computeCheckSumOfActiveNodeIds() const;
    const int * getInternalToRootVariableIdMap() const { return m_internalToRootVariableIdMap.begin(); }
    const int * getInternalToCharacterCharacterPropertyIdMap() const { return m_internalToCharacterCharacterPropertyIdMap.begin(); }
    const int * getInternalToRootAttributeIdMap() const { return m_internalToRootAttributeIdMap.begin(); }
    hkbBehaviorGraph * getTemplate();
    void initializeMirroredEventMapping(const hkStringMap<int, hkContainerHeapAllocator> &, const hkArray<hkStringPtr, hkContainerHeapAllocator> &, const hkArray<hkStringPtr, hkContainerHeapAllocator> &);
    void generateInternal(hkbBehaviorGraph::GenerateWorkingData &);
    void clearAllJobs();
private:
    void handleEventInternal(const hkbContext &, const hkbEvent);
    void updateActiveNodes(const hkbContext &, hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> *);
    void processGlobalTransitions(const hkbContext &, const hkbEvent);
    void processEventlessGlobalTransitions(const hkbContext &);
    bool processGlobalTransition(const hkbContext &, hkbBehaviorGraph::StateMachineInfo *, int);
    int collectStateMachinesRootFirstInternal(hkbGenerator *, hkbBehaviorGraph *, int, int, hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator> &, bool &, hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator> &, bool);
    void copyVariablesToMembersRoot(const hkbContext &, bool, bool);
    void computeTimestepForActiveNodes(const float, float *);
    void discardUnusedStateListenerClones();
    void cleanupOrphanedNodes();
    void deleteOnDeactivate();
    void updateSyncOnActiveNodes(const hkbContext &);
    void setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> &);
    void initCachedIdMaps(hkbCharacter &, hkbBehaviorGraph &);
    void setActiveGeneratorLocalTimeInternal(const hkbContext &, hkbNodeInfo &, float);
    bool startEchoOnSubgraphInternal(float, hkbNode *, hkArray<hkbNodeInfo *, hkContainerHeapAllocator> &, bool);
    void addRootNodeReference(const hkbContext &, hkbNode *);
    void removeRootNodeReference(const hkbContext &, hkbNode *);
    void computeUniqueNodeIdsInternal(int &, hkArray<hkbBehaviorGraph::GlobalTransitionData *, hkContainerHeapAllocator> &);
    hkbNode * addNodeReference(const hkbContext &, hkbNode *, bool);
    void removeNodeReference(const hkbContext &, hkbNode *);
    void setNodeTouchedInternal(hkbNode *, hkArray<hkbNodeInfo *, hkContainerHeapAllocator> &);
    void requestUpdateActiveNodesInternal(const hkbContext &, hkbNode *, bool);
public:
    bool startEchoOnSubStateMachines(float, hkbGenerator *, hkbGenerator *);
    static void traverseActiveStates(const hkbContext &, hkbNode *, bool);
    void initializeGlobalTransitionDataFromGenerator(hkbGenerator &, hkbBehaviorGraph &, int, int, bool);
    unsigned short QNumUniqueNodes() const { return m_nextUniqueId; }
    void publicUpdateActiveNodes(const hkbContext & context) {
        if (m_updateActiveNodes)
            updateActiveNodes(context, 0);
        updateSyncOnActiveNodes(context);
    }
    void publicClearAllJobs() { clearAllJobs(); }
    hkbBehaviorGraph::GlobalTransitionData * publicGetGlobalTransitionData() const { return m_globalTransitionData; }
    void publicDoGlobalTransition(const hkbContext & context, hkbBehaviorGraph::StateMachineInfo * stateMachineInfo, int stateId) {
        processGlobalTransition(context, stateMachineInfo, stateId);
    }
    void setupUniqueNodeInfo(short numUniqueNodes) {
        m_nextUniqueId = numUniqueNodes;
        m_uniqueIdPool.clear();
    }
    static const hkInternalClassMember Members[0];
    hkEnum<hkbBehaviorGraph::VariableMode, signed char> m_variableMode;  // 0x88
private:
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;  // 0x90
    hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator> * m_idToStateMachineTemplateMap;  // 0xa0
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;  // 0xa8
    hkPseudoRandomGenerator * m_pseudoRandomGenerator;  // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;  // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;  // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;  // 0xd0
    hkbGenerator * m_rootGeneratorClone;  // 0xd8
    hkArray<hkbNodeInfo *, hkContainerHeapAllocator> * m_activeNodes;  // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;  // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;  // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;  // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;  // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;  // 0x108
    hkbVariableValueSet * m_variableValueSet;  // 0x110
    hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator> * m_nodeTemplateToCloneMap;  // 0x118
    hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator> * m_stateListenerTemplateToCloneMap;  // 0x120
    hkArray<hkbNode *, hkContainerHeapAllocator> m_recentlyCreatedClones;  // 0x128
    hkbNodePartitionInfo * m_nodePartitionInfo;  // 0x138
    int m_numIntermediateOutputs;  // 0x140
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;  // 0x148
    hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator> m_jobs;  // 0x158
    hkArray<void *, hkContainerHeapAllocator> m_allPartitionMemory;  // 0x168
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;  // 0x178
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;  // 0x188
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;  // 0x198
    unsigned short m_nextUniqueId;  // 0x1a8
    hkBool m_isActive;  // 0x1aa
    hkBool m_isLinked;  // 0x1ab
    hkBool m_updateActiveNodes;  // 0x1ac
    hkBool m_updateActiveNodesForEnable;  // 0x1ad
public:
    hkBool m_checkNodeValidity;  // 0x1ae
    hkBool m_stateOrTransitionChanged;  // 0x1af
};

#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.inl"
