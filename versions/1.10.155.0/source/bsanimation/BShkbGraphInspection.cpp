#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14172a9a0
// BShkbUtils::GraphInspectionFunctor::operator()   bshkbgraphinspection.cpp:464
namespace f4m_14172a9b0 {
// Always false (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_op_call()
{
    return false;
}
}   // namespace f4m_14172a9b0

// @f4 0x14172a9b0
// BShkbUtils::GraphInspectionFunctor::operator()   bshkbgraphinspection.cpp:475
namespace f4m_14172a9c0 {
// Always true (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_op_call_2()
{
    return true;
}
}   // namespace f4m_14172a9c0

// @f4 0x14172a9c0
// BShkbUtils::GraphInspectionFunctor::operator()   bshkbgraphinspection.cpp:484
namespace f4m_14172a9d0 {
// Always true (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_op_call_3()
{
    return true;
}
}   // namespace f4m_14172a9d0

// @f4 0x14172a9d0
// BShkbUtils::GraphInspectionFunctor::operator()   bshkbgraphinspection.cpp:492
namespace f4m_14172a9e0 {
// Does nothing (an empty override or callback).
void BShkbUtils_GraphInspectionFunctor_op_call_4()
{
}
}   // namespace f4m_14172a9e0

// @f4 0x14172a9e0
// BShkbUtils::GraphInspectionFunctor::ActivateBlenderGeneratorChild   bshkbgraphinspection.cpp:501
namespace f4m_14172a9f0 {
// Does nothing (an empty override or callback).
void BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild()
{
}
}   // namespace f4m_14172a9f0

// @f4 0x14172a9f0
// BShkbUtils::SearchAllStateMachineChildrenFunctor::operator()   bshkbgraphinspection.cpp:511
namespace f4m_14172aa00 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14172aa00Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown14172aa00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }

    void Reserve(uint32_t count)
    {
        Unknown14172aa00Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(this, functor, this->capacity, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown14172aa00Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class hkbVariableBindingSet;
class hkbBindable;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbAttachmentManager;
class hkbStateListener;
class hkbNode;

// src: PC_PDB_2019 hkReferencedObject (layout)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

// src: PC_PDB_2019 hkbBindable (layout)
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
    hkbBindable** m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacity;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

// src: PC_PDB_2019 hkbNode (layout)
class hkbNode : public hkbBindable {
public:
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    int8_t m_cloneState;
    uint8_t m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PC_PDB_2019 hkbGeneratorPartitionInfo (layout)
struct hkbGeneratorPartitionInfo {
    uint32_t m_boneMask[8];
    uint32_t m_partitionMask[1];
    int16_t m_numBones;
    int16_t m_numMaxPartitions;
};

// src: PC_PDB_2019 hkbGenerator (layout)
class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];  // declared so in the game's class
};

// src: PC_PDB_2019 hkbEvent (layout)
struct hkbEvent {
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

// src: PC_PDB_2019 hkbStateMachine (layout, up to the states)
class hkbStateMachine : public hkbGenerator {
public:
    // src: PC_PDB_2019 hkbStateMachine::StateInfo (layout)
    class StateInfo : public hkbBindable {
    public:
        hkbStateListener** m_listenersData;
        int m_listenersSize;
        int m_listenersCapacity;
        void* m_enterNotifyEvents;
        void* m_exitNotifyEvents;
        void* m_transitions;
        hkbGenerator* m_generator;
        const char* m_name;
        int m_stateId;
        float m_probability;
        bool m_enable;
        bool m_hasEventlessTransitions;
    };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbCustomIdSelector* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    int8_t m_startStateMode;
    int8_t m_selfTransitionMode;
    bool m_isActive;
    StateInfo** m_statesData;
    int m_statesSize;
    int m_statesCapacity;
};

// src: PC_PDB_2019 hkbContext (layout, up to the behavior)
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

namespace BShkbUtils {

// src: PC_PDB_2019 BShkbUtils::RecursionParameters (layout)
struct RecursionParameters {
    float fBlendWeight;
    float fMotionWeight;
    uint16_t usUserData;
    uint8_t InactiveAndDepth;
    bool bUseNodeMap;
};

// src: PC_PDB_2019 BShkbUtils::StateRecursionData (layout)
struct StateRecursionData {
    StateRecursionData() {}
    StateRecursionData(const StateRecursionData& other)
        : pStateGenerator(other.pStateGenerator), pLocalBehavior(other.pLocalBehavior), iStateIDToActivate(other.iStateIDToActivate), usUserData(other.usUserData)
    {
    }

    hkbGenerator* pStateGenerator;
    hkbBehaviorGraph* pLocalBehavior;
    int iStateIDToActivate;
    uint16_t usUserData;
};

// Visits the nodes of a behavior graph.  src: PC_PDB_2019 (vtable at 0x142d447b0)
class GraphInspectionFunctor {
public:
    virtual ~GraphInspectionFunctor();
    virtual void BShkbUtils_GraphInspectionFunctor_op_call_4();
    virtual void BShkbUtils_GraphInspectionFunctor_op_call_3();
    virtual void BShkbUtils_GraphInspectionFunctor_op_call_2();
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);
    virtual void BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild();

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// src: PC_PDB_2019 BShkbUtils::SearchAllStateMachineChildrenFunctor
class SearchAllStateMachineChildrenFunctor : public GraphInspectionFunctor {
public:
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// Queues every state of the state machine whose generator CheckStateInfo accepts.
// src: PC_PDB_2019 0x14172aa00
bool SearchAllStateMachineChildrenFunctor::operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse)
{
    int numStates = arStateMachine.m_statesSize;
    hkbBehaviorGraph* behavior = arContext.m_behavior;
    if (arNodesToRecurse.size + numStates > arNodesToRecurse.capacity) {
        arNodesToRecurse.Reserve(arNodesToRecurse.size + numStates);
    }
    for (int i = 0; i < numStates; ++i) {
        hkbStateMachine::StateInfo* state = arStateMachine.m_statesData[i];
        hkbGenerator* generator = CheckStateInfo(arStateMachine, i);
        if (generator) {
            StateRecursionData data;
            data.pStateGenerator = generator;
            data.pLocalBehavior = behavior;
            data.iStateIDToActivate = state->m_stateId;
            data.usUserData = arRecursionParams.usUserData;
            arNodesToRecurse.Add(data);
        }
    }
    return true;
}

}
}   // namespace f4m_14172aa00

// @f4 0x14172ab50
// BShkbUtils::SearchAllStateMachineChildrenFunctor::CheckStateInfo   bshkbgraphinspection.cpp:530
namespace f4m_14172ab60 {
uint64_t BShkbUtils_SearchAllStateMachineChildrenFunctor_CheckStateInfo(uint64_t argument1,int64_t argument2,int argument3)
{
  uint64_t result = 0;
  if ((argument3 >= 0) && (argument3 < *(int *)(argument2 + 0xd8))) {
    result = *(uint64_t *)(*(int64_t *)(*(int64_t *)(argument2 + 0xd0) + (int64_t)argument3 * 8) + 0x58);
  }
  return result;
}
}   // namespace f4m_14172ab60

// @f4 0x14172ab80
// BShkbUtils::CopyVariablesToMembersToNode   bshkbgraphinspection.cpp:538
namespace f4m_14172ab90 {
template <typename T> static __forceinline T *allocateStack(int n) throw() {
  return hkAllocateStack<T>(n);
}
template <typename T>
static __forceinline void deallocateStack(T *p, int n) throw() {
  hkDeallocateStack<T>(p, n);
}

template <typename T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) throw()
      : m_initialCapacity(capacity) {
    this->m_data = capacity ? allocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data)
      this->clear();
    deallocateStack(m_localMemory, m_initialCapacity);
  }
  __forceinline void pushBack(const T &e) throw() { hkArray<T>::pushBack(e); }

  __forceinline hkResult reserve(int n) throw() {
    return hkArray<T>::reserve(n);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class hkbSymbolIdMap {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual int internalToExternal(int) const;
  virtual int externalToInternal(int) const;
  static __forceinline int translate(const hkbSymbolIdMap *from,
                                     const hkbSymbolIdMap *to,
                                     int index) throw() {
    if (from == to)
      return index;
    int external = !from ? index : from->internalToExternal(index);
    return !to ? external : to->externalToInternal(external);
  }
};
class hkbVariableInfo;
class hkbBehaviorGraphData {
public:
  char m_header[0x20];
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
};
class hkbBehaviorGraph {
public:
  char m_nodeAndState[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_graphState[0x30];
  hkbSymbolIdMap *m_variableIdMap, *m_characterPropertyIdMap;
};
class hkbCharacterSetup;
class hkbCharacter {
public:
  char m_configuration[0x30];
  void *m_generatorOutput;
  char m_runtime[0x40];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbSyncVariableSetup {
public:
  __declspec(align(16)) class hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const int *m_variableIdMap, *m_characterPropertyIdMap;
  class hkbVariableInfo *m_variableInfos, *m_characterPropertyInfos;
  class hkbVariableBounds *m_variableBounds;
  int m_numVariableInfos, m_numCharacterPropertyInfos,
      m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
  void setRootBehavior(hkbBehaviorGraph &);
  void setCurrentBehavior(hkbBehaviorGraph &);
  void setCharacterSetup(const hkbCharacterSetup &);
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &,
                                     bool);
  __forceinline void sync(hkbSyncVariableSetup &s,
                          hkbBehaviorGraph &g) throw() {
    copyVariablesToMembers(s, g, false);
  }
};
namespace BShkbUtils {
void CopyVariablesToMembersToNode(hkbNode &, const hkbContext &) throw();
}
// src: PC_PDB_2019 0x14172ab90
void BShkbUtils::CopyVariablesToMembersToNode(
    hkbNode &arNode, const hkbContext &arContextC) throw() {
  if (!arContextC.root() || !arContextC.m_character->m_setup ||
      !arContextC.m_behavior)
    return;
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*arContextC.root());
  syncVariableSetup.setCharacterSetup(*arContextC.m_character->m_setup);
  syncVariableSetup.setCurrentBehavior(*arContextC.m_behavior);
  hkLocalArray<int> variableBindingA(0), characterBindingA(0);
  if (!syncVariableSetup.m_variableIdMap &&
      !syncVariableSetup.m_characterPropertyIdMap &&
      arContextC.m_behavior->m_data &&
      arContextC.m_behavior->m_data->m_variableInfos.getSize() &&
      arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize()) {
    variableBindingA.reserve(
        arContextC.m_behavior->m_data->m_variableInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_variableInfos.getSize(); ++i) {
      int mapped =
          hkbSymbolIdMap::translate(arContextC.m_behavior->m_variableIdMap,
                                    arContextC.root()->m_variableIdMap, i);
      variableBindingA.pushBack(mapped);
    }
    characterBindingA.reserve(
        arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize();
         ++i) {
      int mapped = hkbSymbolIdMap::translate(
          arContextC.m_behavior->m_characterPropertyIdMap,
          arContextC.root()->m_characterPropertyIdMap, i);
      characterBindingA.pushBack(mapped);
    }
    syncVariableSetup.m_variableIdMap = variableBindingA.begin();
    syncVariableSetup.m_characterPropertyIdMap = characterBindingA.begin();
  }
  arNode.sync(syncVariableSetup, *arContextC.root());
}
}   // namespace f4m_14172ab90

// @f4 0x14172afe0
// BShkbUtils::GraphInspection   bshkbgraphinspection.cpp:580
namespace f4m_14172aff0 {
struct CollisionWorld;
struct CollisionConfig;
struct CollisionFilter;
struct Query;
struct QueryResult;

struct WorldObject
{
    std::aligned_storage<0x80, 8>::type objectState;
    CollisionWorld* world;
};

struct QueryContext
{
    WorldObject* object;
    CollisionWorld* world;
    std::aligned_storage<0x40, 8>::type queryState;
    CollisionFilter* filter;
    CollisionConfig* config;
};

QueryContext* hkbContext_ctor(QueryContext* context, WorldObject* object, CollisionFilter* filter, CollisionConfig* config);
void hkbContext_dtor(QueryContext* context);
bool BShkbUtils_GraphInspectionFromNode(const Query* query, QueryResult* result, QueryContext* context, CollisionWorld* world);

bool BShkbUtils_GraphInspection(const Query* query, WorldObject* object, QueryResult* result)
{
    QueryContext context;
    hkbContext_ctor(&context, object, 0, 0);
    CollisionWorld* world = object->world;
    const bool hit = world && BShkbUtils_GraphInspectionFromNode(query, result, &context, world);
    hkbContext_dtor(&context);
    return hit;
}
}   // namespace f4m_14172aff0

// @f4 0x14172b200
// `anonymous namespace'::FindClipInStateMachine   bshkbgraphinspection.cpp:67
namespace f4m_14172b210 {
struct hkbGenerator
{
    char data[8];
};

class hkbNode
{
public:
    char data[8];
};

struct hkbBehaviorGraph;

struct hkbCharacter
{
    char data[0x80];
    hkbBehaviorGraph* behavior;
};

struct hkbBehaviorGraph
{
    char data[0x110];
    void* wildcardFlags;
    char data2[0x178 - 0x118];
    void* field178;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    char rest[96 - 24];
};

struct hkArray
{
    void* data;
    int size;
    int capacity;
};

struct StateInfo
{
    char data[0x58];
    hkbGenerator* clip;
};

class hkbStateMachine
{
public:
    char data[0xa8];
    int m_startStateId;
    char data2[0xc6 - 0xac];
    char m_startStateMode;
    char data3[0xd0 - 0xc7];
    hkArray m_states;
    char rest[328 - 0xe0];

public:
    int getStateIndex(int stateId) const;

private:
    int getStartStateId(const hkbContext& context);
    friend hkbGenerator* FindClipInStateMachine_f(hkbStateMachine&, const hkbContext&, bool, int);
};

namespace BShkbUtils
{
    void CopyVariablesToMembersToNode(hkbNode& node, const hkbContext& context);
}

// src: PC_PDB_2019 0x14172b210
hkbGenerator* FindClipInStateMachine_f(hkbStateMachine& arStateMachine, const hkbContext& arContext,
                            bool abInitiallyInactive, int aiStartStateID)
{
    hkbStateMachine* machine = &arStateMachine;
    const hkbContext* context = &arContext;
    int stateId = aiStartStateID;

    if (aiStartStateID == -1 && arStateMachine.m_states.size > 0)
    {
        stateId = arStateMachine.m_startStateId;
        if (!abInitiallyInactive)
            BShkbUtils::CopyVariablesToMembersToNode((hkbNode&)arStateMachine, arContext);

        if (arStateMachine.m_startStateMode == 1)
        {
            hkbBehaviorGraph* root = arContext.m_rootBehavior;
            hkbBehaviorGraph* graph = root ? root : arContext.m_character->behavior;
            if (!graph)
                goto foundState;
            if (!root)
                root = arContext.m_character->behavior;
            if (!root->wildcardFlags)
                goto foundState;
            hkbBehaviorGraph* behavior = arContext.m_behavior;
            if (!behavior)
                goto foundState;
            if (!behavior->field178)
                goto foundState;
        }
        stateId = arStateMachine.getStartStateId(arContext);
    }

foundState:
    int index = arStateMachine.getStateIndex(stateId);
    if (index < 0 || index >= arStateMachine.m_states.size)
        return nullptr;

    index = arStateMachine.getStateIndex(stateId);
    StateInfo* info = ((StateInfo**)arStateMachine.m_states.data)[index];
    hkbGenerator* clip = info->clip;
    return clip ? clip : nullptr;
}
}   // namespace f4m_14172b210

// @f4 0x14172c820
// <lambda_56a6ebab5bc325cac3b1a496b055b523>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14172c830 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_56a6ebab_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14172c830

// @f4 0x14172c8b0
// <lambda_ccf6d39877a889adac42980316eb3f27>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14172c8c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ccf6d398_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14172c8c0

// @f4 0x14172c900
// <lambda_ccf6d39877a889adac42980316eb3f27>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14172c910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ccf6d398(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14172c910

// @f4 0x14172c960
// AllocateSufficient<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>   bstarrayalg.h:162
namespace f4m_14172c970 {
// One stored element: three 64-bit words.
struct ScrapArrayItem
{
    uint64_t value[3];
};

// Where a scrap array gets its block from: a heap, the block itself and how many elements fit.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;         // 0x00
    ScrapArrayItem* buffer;  // 0x08
    uint32_t capacity;       // 0x10
};

// The array itself: the allocator state followed by the live element count.
struct ScrapArray : BSScrapArrayAllocator
{
    uint32_t count;          // 0x18
};

void BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* allocator,
                   uint32_t capacity, uint32_t required, uint32_t itemSize);

// Makes room for `extraCount` more elements, growing the block when the count would pass the capacity.
void AllocateSufficient_f(ScrapArray* array, uint32_t extraCount)
{
    const uint32_t required = array->count + extraCount;
    const uint32_t capacity = array->capacity;
    if (required > capacity)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->count, &allocator, capacity, required, sizeof(ScrapArrayItem));
    }
}
}   // namespace f4m_14172c970

// @f4 0x14172c9a0
// BSScrapArray<BShkbUtils::StateRecursionData>::BSScrapArray<BShkbUtils::StateRecursionData>   bsscraparray.inl:35
namespace f4m_14172c9b0 {
extern const void* const DAT_142c49db8[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor18ByteEntries_14172c9b0(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x18);
    return fields;
}
}   // namespace f4m_14172c9b0

// @f4 0x14172ca10
// BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>::BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_14172ca20 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
class BShkbUtils_StateRecursionDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_StateRecursionDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_StateRecursionDataScrapBSTArray* BShkbUtils_StateRecursionDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
    return this;
}
}   // namespace f4m_14172ca20

// @f4 0x14172ca80
// BSTBTree<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:1214
namespace f4m_14172ca90 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14172ca90

// @f4 0x14172cad0
// BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>   bstbtree.h:227
namespace f4m_14172cae0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14172cae0

// @f4 0x14172cb20
// BSTHashMapBase<BSTHashMapTraits<hkbNode *,hkbNode *,BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits<hkbNode *,hkbN   bsthashmap.h:153
namespace f4m_14172cb30 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14172cb30

// @f4 0x14172cb70
// BSTScrapSet<hkbNode *>::BSTScrapSet<hkbNode *>   bstscrapset.h:49
namespace f4m_14172cb80 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_14172cb80

// @f4 0x14172cbf0
// BSScrapArray<BShkbUtils::StateRecursionData>::~BSScrapArray<BShkbUtils::StateRecursionData>
namespace f4m_14172cc00 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14172cc00

// @f4 0x14172cc20
// BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>::~BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14172cc30 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14172cc30

// @f4 0x14172cce0
// BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14172ccf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14172ccf0

// @f4 0x14172cd20
// BSTArray<BShkbUtils::StateRecursionData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14172cd30 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_14172cd30

// @f4 0x14172cdc0
// hkbUtils::convertInternalIdToInternalId   hkbutils.h:168
namespace f4m_14172cdd0 {
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual uint32_t Slot20(uint32_t value);
  virtual uint32_t Slot28(uint32_t value);
};

uint32_t hkbUtils_convertInternalIdToInternalId(VirtualObject *first, VirtualObject *second,
                       uint32_t value) {
  if (first == second) {
    return value;
  }
  if (first) {
    value = first->Slot20(value);
  }
  if (second) {
    value = second->Slot28(value);
  }
  return value;
}
}   // namespace f4m_14172cdd0

// @f4 0x14172cf70
// hkArray<int,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14172cf80 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14172cf80

// @f4 0x142ae1390
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae13a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae13a0
