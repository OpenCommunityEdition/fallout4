#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "havok_base.h"
#include <new>

// @f4 0x1416f3880
// BSBehaviorGraphSwapSingleton::InitializeSubGraph   bsbehaviorgraphswapsingleton.cpp:330
namespace f4m_1416f3890 {
enum IO_TASK_PRIORITY;
class BSFixedString;
struct SubgraphHandle { void* ulHandle; };
struct BSTObjectArenaScrapAlloc;

template <class T, class A, unsigned int N> class BSTObjectArena;

class BSSubBehaviorGraphSingleton
{
public:
    bool LoadSubGraph(BSFixedString const& filename,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& path,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& additional,
                      IO_TASK_PRIORITY const& priority, SubgraphHandle& handle);
    void RemoveSubGraph(SubgraphHandle const& handle);
};

struct BehaviorGraphSwapData
{
    void* object;
    uint8_t pad08[0x38];
    uint8_t useCount;
    uint8_t removeFlag;
    uint8_t pad42[6];
};

struct BehaviorGraphSwapDataArray
{
    BehaviorGraphSwapData* entries;
    BehaviorGraphSwapData& At(uint32_t i) { return entries[i]; }
    uint8_t pad08[8];
    uint32_t count;
    uint8_t pad14[4];
    uint8_t listData[0x10];
    BSSpinLock* lock;
};

class BShkbAnimationGraph
{
public:
    uint8_t pad00[0x3a0];
    BehaviorGraphSwapDataArray* swapData;
};

extern BSSubBehaviorGraphSingleton* DAT_145b03590;

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle);
};

bool BehaviorGraphSwapDataIdentifierComparisonFunctor(BehaviorGraphSwapData* entry, SubgraphHandle const* handle);
int BSTArray_Add(BehaviorGraphSwapDataArray* array, void* object);
void RelinkGlobalTransitions_f(BShkbAnimationGraph* animation, BehaviorGraphSwapDataArray* array, void* field);

static inline uint32_t FindEntry(BehaviorGraphSwapDataArray* array, uint32_t count, SubgraphHandle const& arHandle)
{
    uint32_t index = 0xffffffffu;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffffu)
            break;
        BehaviorGraphSwapData* base = array->entries;
        if (BehaviorGraphSwapDataIdentifierComparisonFunctor(base + i, &arHandle))
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x1416f3890
bool BSBehaviorGraphSwapSingleton::InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle)
{
    BehaviorGraphSwapDataArray* array = arAnimationGraphC.swapData;
    bool result = false;
    bool relink = false;

    if (array)
    {
        if (DAT_145b03590->LoadSubGraph(arGraphFilenameC, arAnimationPathAC, arAddtionalFileToRequestAC, arePriorityC, arHandle))
        {
            {
                BSAutoLock<BSSpinLock> guard(*array->lock);

                uint32_t count = array->count;
                uint32_t index = FindEntry(array, count, arHandle);

                if (index == 0xffffffffu)
                {
                    uint32_t j = 0;
                    if (count)
                    {
                        do
                        {
                            if (index != 0xffffffffu)
                                break;
                            BehaviorGraphSwapData* entry = &array->entries[j];
                            if (!(entry->useCount > 0) && entry->removeFlag == 0)
                            {
                                entry->object = arHandle.ulHandle;
                                index = j;
                            }
                            ++j;
                        } while (j < array->count);
                    }
                    if (index == 0xffffffffu)
                        index = BSTArray_Add(array, arHandle.ulHandle);
                }

                if (index < array->count)
                {
                    ++array->entries[index].useCount;
                    if (array->entries[index].removeFlag != 0)
                    {
                        DAT_145b03590->RemoveSubGraph(arHandle);
                        array->entries[index].removeFlag = 0;
                        relink = true;
                    }
                    result = true;
                }
            }

            if (relink)
            {
                BSAutoLock<BSSpinLock> guard(*array->lock);
                RelinkGlobalTransitions_f(&arAnimationGraphC, array, &array->listData);
            }
        }
    }
    return result;
}
}   // namespace f4m_1416f3890

// @f4 0x1416f4320
// BSBehaviorGraphSwapSingleton::OnActivateImpl   bsbehaviorgraphswapsingleton.cpp:584
namespace f4m_1416f4330 {
// src: PC_PDB_2019 0x1416f4330
// The behavior-graph swap singleton's activate pass: clone the default generator into the animation graph's
// swap data, remember the graph being activated, and re-register every swapped generator with the state machine
// (or drop the swap when the entry is a swap target that no longer applies).

class hkbBehaviorGraph;
class hkbNode;
class hkbGenerator;
class hkbStateMachine;
class hkbCharacter;
class BShkbAnimationGraph;

class hkbContext
{
public:
    hkbCharacter* m_character;            // 00
    hkbBehaviorGraph* m_rootBehavior;     // 08
    hkbBehaviorGraph* m_behavior;         // 10
    void* m_nodeToIndexMap;               // 18
    void* m_eventQueue;                   // 20
    void* m_sharedEventQueue;             // 28
    void* m_generatorOutputListener;      // 30
    void* m_syncVariableSetup;            // 38
    bool m_eventTriggeredTransition;      // 40
    void* m_nodeIdToInternalState;        // 48
    void* m_physicsInterface;             // 50
    void* m_attachmentManager;            // 58
};

class hkbCharacter
{
public:
    char m_pad00[0x80];                   // 00
    hkbBehaviorGraph* m_pBehaviorGraph;   // 80
};

class hkbNodeInfo
{
public:
    char m_pad00[0x38];                   // 00
    unsigned __int64 m_name;              // 38
};

class hkbGenerator;

class hkbNode : public hkReferencedObject
{
public:
    char m_pad10[0x28];                   // 10
    unsigned __int64 m_name;              // 38
};

class hkbGenerator : public hkbNode
{
};

class BehaviorGraphSwapInstance
{
public:
    char m_pad00[0xc0];                   // 00
    hkbGenerator* m_pReplacement;         // c0
};

class hkbStateMachine : public hkbGenerator
{
public:
    void addState(int iStateId, hkbGenerator* pGenerator, const char* pName);   // 0x14189b350
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    hkbNode* getOrCreateNodeClone(hkbContext const& arContext, hkbNode* pNode, bool bRecursive);   // 0x14173d8a0
};

struct BShkbAnimationGraphSwapData
{
    struct Entry
    {
        char m_pad00[8];                  // 00
        BehaviorGraphSwapInstance* m_pInstance;   // 08
        char m_pad10[0x31];               // 10
        bool m_bSwapTarget;               // 41
        char m_pad42[6];                  // 42
    };

    Entry* m_pEntries;                            // 00
    void* m_pUnk08;                               // 08
    unsigned int m_uiCount;                       // 10
    char m_pad14[4];                              // 14
    hkRefPtr<hkbStateMachine> m_pStateMachine;    // 18
    hkRefPtr<hkbBehaviorGraph> m_pBehavior;       // 20
    BSSpinLock* m_pLock;                          // 28
    char m_pad30[0x18];                           // 30
};

class BShkbAnimationGraph
{
public:
    char m_pad00[0x3a0];                          // 00
    BShkbAnimationGraphSwapData* m_pSwapData;     // 3a0
    char m_pad3a8[0x22];                          // 3a8
    bool m_bSwapDataChanged;                      // 3ca
};

class BSBehaviorGraphSwapGenerator
{
public:
    char m_pad00[0x90];                   // 00
    hkbNode* m_pDefaultGenerator;         // 90
};

namespace BShkbAnimationGraphHelpers
{
    BShkbAnimationGraph* GetGraphFromContext(hkbContext const& arContext);   // 0x141627da0
}

unsigned int TryRemoveBehaviorGraphSwap(BShkbAnimationGraph const& arGraph, BShkbAnimationGraphSwapData& arSwapData,
                           unsigned int uiIndex);   // 0x1416f5450

class IBehaviorGraphSwapSingleton
{
public:
    virtual ~IBehaviorGraphSwapSingleton();
    virtual void OnActivateImpl(hkbContext const& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator) = 0;
};

class IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~BSBehaviorGraphSwapSingleton();

private:
    virtual void OnActivateImpl(hkbContext const& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator);
};

__forceinline hkbBehaviorGraph* GetRootBehavior(hkbContext const& arContext)
{
    if (arContext.m_rootBehavior)
        return arContext.m_rootBehavior;
    return arContext.m_character->m_pBehaviorGraph;
}

void BSBehaviorGraphSwapSingleton::OnActivateImpl(hkbContext const& arContext,
                                                  BSBehaviorGraphSwapGenerator& arSwapGenerator)
{
    hkbBehaviorGraph* pRoot = GetRootBehavior(arContext);
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    if (!pRoot || !pGraph)
        return;

    BShkbAnimationGraphSwapData* pSwapData = pGraph->m_pSwapData;
    if (!pSwapData)
        return;

    BSAutoLock<BSSpinLock> kLock(*pSwapData->m_pLock);

    pSwapData->m_pStateMachine = static_cast<hkbStateMachine*>(
        GetRootBehavior(arContext)->getOrCreateNodeClone(arContext, arSwapGenerator.m_pDefaultGenerator, false));
    pSwapData->m_pBehavior = arContext.m_behavior;

    if (pSwapData->m_pStateMachine)
    {
        for (unsigned int i = 0; i < pSwapData->m_uiCount; ++i)
        {
            if (!pSwapData->m_pEntries[i].m_pInstance)
                continue;
            if (!pSwapData->m_pEntries[i].m_pInstance->m_pReplacement)
                continue;

            if (pSwapData->m_pEntries[i].m_bSwapTarget && TryRemoveBehaviorGraphSwap(*pGraph, *pSwapData, i))
            {
                pGraph->m_bSwapDataChanged = true;
                continue;
            }

            hkbGenerator* pGen = pSwapData->m_pEntries[i].m_pInstance->m_pReplacement;
            pSwapData->m_pStateMachine->addState(i + 1, pGen, (const char*)(pGen->m_name & ~(unsigned __int64)1));
        }
    }
}
}   // namespace f4m_1416f4330

// @f4 0x1416f46f0
// BSBehaviorGraphSwapSingleton::OnCloneImpl   bsbehaviorgraphswapsingleton.cpp:661
namespace f4m_1416f4700 {
class hkbSymbolIdMap;

class hkbBehaviorGraph {
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);

    char pad00[0x30];
    unsigned __int64 m_userData;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    unsigned int capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * N];
    };
    unsigned int size;

    const T* GetData() const { return (capacity & 0x80000000) ? reinterpret_cast<const T*>(local) : heap; }
    const T& operator[](unsigned i) const { return GetData()[i]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

struct BehaviorGraphSymbolMaps {
    const hkbBehaviorGraph* pSubBehaviorTemplate;
    hkbSymbolIdMap* pEventIdMap;
    hkbSymbolIdMap* pVariableIdMap;
    hkbSymbolIdMap* pCharacterPropertyIdMap;

    bool operator==(const hkbBehaviorGraph* const& apTemplate) const { return apTemplate == pSubBehaviorTemplate; }
};

struct SubgraphHandle {
    unsigned __int64 ulHandle;
};

struct BehaviorGraphSwapData {
    SubgraphHandle handle;
    const void* pSharedData;
    BSTSmallArray<BehaviorGraphSymbolMaps, 1> SymbolMapsA;
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    char flags[6];
};

struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    void* spSwapStateMachineClone;
    void* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

class BShkbAnimationGraph {
public:
    char animationState[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior);
}

extern bool CompareBehaviorGraphSwapDataToSubBehaviorRoot(const BehaviorGraphSwapData& arGraphSwapData, const hkbBehaviorGraph* apSubBehaviorRoot);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

template <class T, unsigned N, class Value>
unsigned Find(const BSTSmallArray<T, N>& arArray, const Value& arValue, unsigned aiStartIndex) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arArray[i] == arValue)
            found = i;
    }
    return found;
}

class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};
class IBehaviorGraphSymbolSwapSingleton {
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
    virtual void OnCloneImpl(const hkbBehaviorGraph& arRootBehavior, const hkbBehaviorGraph& arSubBehaviorTemplate, hkbBehaviorGraph& arSubBehaviorClone);
    char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f4700
void BSBehaviorGraphSwapSingleton::OnCloneImpl(const hkbBehaviorGraph& arRootBehavior, const hkbBehaviorGraph& arSubBehaviorTemplate, hkbBehaviorGraph& arSubBehaviorClone)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
    if (pGraph) {
        BShkbAnimationGraphSwapData* pSwapData = pGraph->pSwapData;
        if (pSwapData) {
            BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
            const hkbBehaviorGraph* pSubBehaviorRoot = reinterpret_cast<const hkbBehaviorGraph*>(arSubBehaviorTemplate.m_userData);
            unsigned uiIndex = Find(pSwapData->SubBehaviorA, pSubBehaviorRoot, 0, CompareBehaviorGraphSwapDataToSubBehaviorRoot);
            if (uiIndex != ~0u) {
                const hkbBehaviorGraph* pTemplate = &arSubBehaviorTemplate;
                unsigned uiMapIndex = Find(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA, pTemplate, 0);
                if (uiMapIndex != ~0u) {
                    arSubBehaviorClone.setEventIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pEventIdMap);
                    arSubBehaviorClone.setVariableIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pVariableIdMap);
                    arSubBehaviorClone.setCharacterPropertyIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pCharacterPropertyIdMap);
                }
            }
        }
    }
}
}   // namespace f4m_1416f4700

// @f4 0x1416f48d0
// BSBehaviorGraphSwapSingleton::OnSubBehaviorActivateImpl   bsbehaviorgraphswapsingleton.cpp:693
namespace f4m_1416f48e0 {
class hkbNode {
public:
  char pad00[0x30];
  unsigned __int64 m_userData;
};
class hkbBehaviorGraph : public hkbNode {
public:
  hkbNode *getNodeTemplate(const hkbNode *nodeClone) const;
};
class hkbCharacter {
public:
  char pad00[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior != 0 ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
};

struct SubgraphHandle {
  unsigned __int64 ulHandle;
};
struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
};
struct BSSubGraphActivationUpdate {
  SubgraphIdentifier IdentifierC;
  bool bActivatedC;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};

struct BehaviorGraphSwapData {
  SubgraphHandle handle;
  const void *pSharedData;
  char symbolMapStorage[0x30];
  unsigned char ucUseCount;
  bool bWaitingForRemove;
  char flags[6];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BShkbAnimationGraphSwapData {
  BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
  void *spSwapStateMachineClone;
  void *spLocalBehavior;
  BSSpinLock *rInstanceDataLock;
};

class BShkbAnimationGraph {
public:
  char animationState[0x118];
  BSTEventSource<BSSubGraphActivationUpdate> SubGraphActivationSource;   // 0x118
  char pad[0x3a0 - 0x118 - 1];
  BShkbAnimationGraphSwapData *pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph *GetGraphFromContext(const hkbContext &arContext);
}
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &arulHandle, SubgraphIdentifier &arIdentifier);
}
extern bool CompareBehaviorGraphSwapDataToSubBehaviorRoot(const BehaviorGraphSwapData &arGraphSwapData, const hkbBehaviorGraph *apSubBehaviorRoot);
extern void SubgraphIdentifier_ctor(SubgraphIdentifier *self);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator> &arArray, const Value &arValue, unsigned aiStartIndex,
              Predicate &arFunctor) {
  unsigned found = ~0u;
  const unsigned size = arArray.size;
  for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
    const T *entries = static_cast<const T *>(arArray.data);
    if (arFunctor(entries[i], arValue))
      found = i;
  }
  return found;
}

class IBehaviorGraphSwapSingleton {
public:
  virtual ~IBehaviorGraphSwapSingleton();
};
class IBehaviorGraphSymbolSwapSingleton {
public:
  virtual ~IBehaviorGraphSymbolSwapSingleton();
};
class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
public:
  virtual void OnSubBehaviorActivateImpl(const hkbContext &arContext, hkbBehaviorGraph &arSubBehavior);
  char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f48e0
void BSBehaviorGraphSwapSingleton::OnSubBehaviorActivateImpl(const hkbContext &arContext,
                                                             hkbBehaviorGraph &arSubBehavior) {
  BShkbAnimationGraph *pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
  hkbBehaviorGraph *pRoot = arContext.getRootBehavior();
  const hkbBehaviorGraph *pTemplate =
      static_cast<const hkbBehaviorGraph *>(pRoot ? pRoot->getNodeTemplate(&arSubBehavior) : 0);
  BShkbAnimationGraphSwapData *pSwapData = pGraph ? pGraph->pSwapData : 0;
  if (pTemplate && pTemplate == reinterpret_cast<const hkbBehaviorGraph *>(arSubBehavior.m_userData) && pSwapData) {
    BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
    unsigned uiIndex = Find(pSwapData->SubBehaviorA, pTemplate, 0, CompareBehaviorGraphSwapDataToSubBehaviorRoot);
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor(&identifier);
    if (uiIndex != ~0u) {
      const BehaviorGraphSwapData *entries = static_cast<const BehaviorGraphSwapData *>(pSwapData->SubBehaviorA.data);
      if (BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(entries[uiIndex].handle, identifier) && pGraph) {
        BSSubGraphActivationUpdate event;
        event.IdentifierC = identifier;
        event.bActivatedC = true;
        pGraph->SubGraphActivationSource.Notify(event);
      }
    }
  }
}
}   // namespace f4m_1416f48e0

// @f4 0x1416f4a40
// BSBehaviorGraphSwapSingleton::OnSubBehaviorDeactivateImpl   bsbehaviorgraphswapsingleton.cpp:716
namespace f4m_1416f4a50 {
class hkbNode {
public:
    char pad00[0x30];
    unsigned __int64 m_userData;
};

class hkbBehaviorGraph : public hkbNode {
public:
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
};

class hkbCharacter {
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    unsigned int capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * N];
    };
    unsigned int size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

struct SubgraphHandle {
    unsigned __int64 ulHandle;
};

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};
extern void SubgraphIdentifier_ctor(SubgraphIdentifier* self);

struct BSSubGraphActivationUpdate {
    SubgraphIdentifier identifier;
    bool bActivated;
};

struct BehaviorGraphSwapData {
    SubgraphHandle handle;
    const void* pSharedData;
    BSTSmallArray<void*, 4> SymbolMapsA;
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    char flags[6];
};

struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    void* spSwapStateMachineClone;
    void* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

template <class E>
class BSTEventSource {
    char eventSourceState[0x58];
public:
    void Notify(const E& arEvent);
};

class BShkbAnimationGraph {
public:
    char animationState[0x118];
    BSTEventSource<BSSubGraphActivationUpdate> SubGraphActivationUpdateEvent;
    char animationState2[0x3a0 - 0x118 - 0x58];
    BShkbAnimationGraphSwapData* pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}

namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle& arulHandle, SubgraphIdentifier& arIdentifier);
}

extern bool CompareBehaviorGraphSwapDataToSubBehaviorRoot(const BehaviorGraphSwapData& arGraphSwapData, const hkbBehaviorGraph* apSubBehaviorRoot);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};
class IBehaviorGraphSymbolSwapSingleton {
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext& arContext, hkbBehaviorGraph& arSubBehavior);
    char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f4a50
void BSBehaviorGraphSwapSingleton::OnSubBehaviorDeactivateImpl(const hkbContext& arContext, hkbBehaviorGraph& arSubBehavior)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    hkbBehaviorGraph* pRootBehavior = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph;
    const hkbBehaviorGraph* pTemplate = pRootBehavior ? static_cast<const hkbBehaviorGraph*>(pRootBehavior->getNodeTemplate(&arSubBehavior)) : 0;
    BShkbAnimationGraphSwapData* pSwapData = pGraph ? pGraph->pSwapData : 0;
    if (pTemplate && pTemplate == reinterpret_cast<const hkbBehaviorGraph*>(arSubBehavior.m_userData) && pSwapData) {
        BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
        unsigned uiIndex = Find(pSwapData->SubBehaviorA, pTemplate, 0, CompareBehaviorGraphSwapDataToSubBehaviorRoot);
        SubgraphIdentifier identifier;
        SubgraphIdentifier_ctor(&identifier);
        if (uiIndex != ~0u) {
            BehaviorGraphSwapData* pEntries = static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data);
            if (BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(pEntries[uiIndex].handle, identifier) && pGraph) {
                BSSubGraphActivationUpdate event = { identifier, false };
                pGraph->SubGraphActivationUpdateEvent.Notify(event);
            }
        }
    }
}
}   // namespace f4m_1416f4a50

// @f4 0x1416f4d90
// `anonymous namespace'::SubGraphEventSymbolMap::getExternal   bsbehaviorgraphswapsingleton.cpp:794
namespace f4m_1416f4da0 {
// (anonymous)::SubGraphEventSymbolMap::getExternal (0x1416f4da0): maps a sub graph's internal event id to the project's
// event id through the event's name; -1 when the project does not know it.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    __forceinline bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

// A key string built through the engine's BSFixedString constructor and destructor.
class KeyString : public BSFixedString
{
public:
    explicit KeyString(const char* apString) { BSFixedString_ctor(apString); }
    ~KeyString() { BSFixedString_dtor(); }

    void BSFixedString_ctor(const char* apString);   // BSFixedString::BSFixedString(const char*)
    void BSFixedString_dtor();                       // BSFixedString::~BSFixedString()
};

extern const char DAT_142c4bb83[];   // ""

class hkbBehaviorGraphStringData
{
public:
    // the event names: an hkArray of hkStringPtr, each a char pointer whose low bit is an ownership flag
    const char* GetEventName(int i) const { return reinterpret_cast<const char*>(reinterpret_cast<unsigned __int64>(m_eventNames[i]) & ~1ull); }

    char cPad00[0x10];
    const char** m_eventNames;              // 10
    int m_eventNamesSize;                   // 18
    int m_eventNamesCapacityAndFlags;       // 1c
};

class hkbBehaviorGraphData
{
public:
    char cPad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;   // 68
};

class hkbBehaviorGraph
{
public:
    char cPad000[0xc8];
    hkbBehaviorGraphData* m_data;               // c8
};

class hkbSymbolIdMap;

class hkbSymbolMap
{
public:
    virtual ~hkbSymbolMap();
    virtual void Vfunc08();
    virtual void Vfunc10();
    virtual void Vfunc18();
    virtual int getExternal(int aiInternalID) const;     // 20
};

class hkbProjectData
{
public:
    char cPad000[0xf0];
    hkbSymbolMap* m_eventIdMap;                 // f0
};

namespace BShkbHkxDB
{
    struct ProjectDBData
    {
        char cPad000[0xa8];
        BSTHashMap<BSFixedString, int> kEventNameToID;     // a8
    };
}

class BShkbAnimationGraph
{
public:
    BShkbHkxDB::ProjectDBData* GetProjectDBData() const { return pProjectDBData; }
    BSTHashMap<BSFixedString, int>* GetEventNameMap() const { return pProjectDBData ? &pProjectDBData->kEventNameToID : 0; }

    char cPad000[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 370
};

namespace
{
    class SubGraphEventSymbolMap : public hkbSymbolMap
    {
    public:
        virtual int getExternal(int aiInternalID) const;

        const BSTHashMap<BSFixedString, int>* GetEventMap() const
        {
            BShkbHkxDB::ProjectDBData* pData = pGraph->pProjectDBData;
            return pData ? &pData->kEventNameToID : 0;
        }

        char cPad08[0x28];
        BShkbAnimationGraph* pGraph;            // 30
        hkbBehaviorGraph* pBehaviorGraph;       // 38
        char cPad40[0x8];
        hkbProjectData* pProjectData;           // 48
    };
}

// src: PC_PDB_2019 0x1416f4da0
int SubGraphEventSymbolMap::getExternal(int aiInternalID) const
{
    const int* const& rpID = &aiInternalID;
    int iID = *rpID;
    if (pProjectData->m_eventIdMap)
        iID = pProjectData->m_eventIdMap->getExternal(*rpID);
    const char* pName;
    hkbBehaviorGraphData* pData = pBehaviorGraph->m_data;
    hkbBehaviorGraphStringData* pStrings;
    if (pData && (pStrings = pData->m_stringData) != 0 && iID < pStrings->m_eventNamesSize)
        pName = pStrings->GetEventName(iID);
    else
        pName = DAT_142c4bb83;
    KeyString eventName(pName);
    int iResult = -1;
    if (pGraph->GetEventNameMap())
        pGraph->GetEventNameMap()->GetValue(eventName, iResult);
    return iResult;
}
}   // namespace f4m_1416f4da0

// @f4 0x1416f5000
// `anonymous namespace'::SubGraphVariableSymbolMap::getExternal   bsbehaviorgraphswapsingleton.cpp:831
namespace f4m_1416f5010 {
// src: PC_PDB_2019 0x1416f5010
// `anonymous namespace'::SubGraphVariableSymbolMap::getExternal

extern const char DAT_142c4bb83[];

struct BSFixedString {
    BSFixedString(const char* s);
    ~BSFixedString();
    const char* data;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

struct IProvider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int getIndex() = 0;
};

struct ProviderHolder {
    char pad0[0x100];
    IProvider* provider;
};

struct NameArray {
    char pad0[0x30];
    const char* const* data;
    int count;
};

struct StringArrayHolder {
    char pad0[0x68];
    NameArray* array;
};

struct StringHolder {
    char pad0[0xc8];
    StringArrayHolder* names;
};

struct Node {
    const char* key;
    int value;
    char padC[4];
    Node* next;
};

struct Map {
    char pad0[0xc];
    uint32_t bucketCount;
    char pad10[0x8];
    Node* sentinel;
    char pad20[0x8];
    Node* buckets;
};

struct Table {
    char pad0[0x78];
    Map map;
};

struct SymbolTableHolder {
    char pad0[0x370];
    Table* table;
    Map* getMap() const { return table ? (Map*)((char*)table + 0x78) : 0; }
};

namespace {

struct SubGraphVariableSymbolMap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int getExternal(int aiInternalID) const;

    char pad8[0x28];
    SymbolTableHolder* symbols;
    StringHolder* strings;
    char pad40[0x8];
    ProviderHolder* provider;
};

// src: PC_PDB_2019 0x1416f5010
int SubGraphVariableSymbolMap::getExternal(int aiInternalID) const {
    int index = provider->provider ? provider->provider->getIndex() : aiInternalID;

    unsigned int crc;
    const char* variableName;
    StringArrayHolder* names = strings->names;
    if (names) {
        NameArray* array = names->array;
        if (array && index < array->count)
            variableName = (const char*)((uintptr_t)array->data[index] & ~(uintptr_t)1);
        else
            variableName = DAT_142c4bb83;
    } else {
        variableName = DAT_142c4bb83;
    }

    BSFixedString variableNameString(variableName);

    int result = -1;
    if (symbols->table && (Map*)((char*)symbols->table + 0x78)) {
        {
            Map* map = symbols->getMap();
            BSCRC32::GenerateCRC(crc, (uint64_t)variableNameString.data, 0);
            Node* buckets = map->buckets;
            if (buckets) {
                size_t hash = (size_t)crc & (size_t)(map->bucketCount - 1);
                Node* node = buckets + hash;
                if (node && node->next) {
                    const char* key = variableNameString.data;
                    Node* it = node;
                    while (it->key != key) {
                        it = it->next;
                        if (!it)
                            break;
                        if (it != map->sentinel)
                            continue;
                        it = 0;
                        break;
                    }
                    union { Node* nodePtr; uintptr_t bits; } hit;
                    hit.nodePtr = it;
                    if (hit.bits)
                        result = hit.nodePtr->value;
                }
            }
        }
    }

    return result;
}

} // namespace
}   // namespace f4m_1416f5010

// @f4 0x1416f5110
// `anonymous namespace'::SubGraphVariableSymbolMap::getInternal   bsbehaviorgraphswapsingleton.cpp:853
namespace f4m_1416f5120 {
class BSFixedString
{
public:
    BSFixedString(const char* apText);
    ~BSFixedString();

    const char* m_pData;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}

struct VariableNameTable
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28;
    uintptr_t* m_pNames;
    int m_iCount;
};

struct BehaviorGraphData
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    VariableNameTable* m_pNameTable;
};

struct BehaviorGraphHolder
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0;
    BehaviorGraphData* m_pData;
};

extern "C" const char DAT_142c4bb83[];

struct BehaviorGraphRoot
{
    uint8_t m_kData[0x248];
    BehaviorGraphHolder* m_pHolder;

    const char* GetVariableName(int aiExternalID) const
    {
        if (m_pHolder && m_pHolder->m_pData && m_pHolder->m_pData->m_pNameTable)
        {
            VariableNameTable* pTable = m_pHolder->m_pData->m_pNameTable;
            if (aiExternalID >= 0 && aiExternalID < pTable->m_iCount)
                return reinterpret_cast<const char*>(pTable->m_pNames[aiExternalID] & ~static_cast<uintptr_t>(1));
        }
        return DAT_142c4bb83;
    }
};

struct VariableHashEntry
{
    const char* m_pKey;
    int m_iValue;
    int m_iPad;
    VariableHashEntry* m_pNext;
};

struct VariableHashTable
{
    uint64_t m_kField00;
    uint32_t m_kField08;
    uint32_t m_uiSize;
    uint64_t m_kField10;
    VariableHashEntry* m_pSentinel;
    uint64_t m_kField20;
    VariableHashEntry* m_pEntries;

    VariableHashEntry* Find(const BSFixedString& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.m_pData), 0);
        if (!m_pEntries)
            return 0;
        VariableHashEntry* pEntry = &m_pEntries[uiHash & (m_uiSize - 1)];
        if (!pEntry || !pEntry->m_pNext)
            return 0;
        VariableHashEntry* pFound = 0;
        do
        {
            if (pEntry->m_pKey == arKey.m_pData)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->m_pNext;
        } while (pEntry && pEntry != m_pSentinel);
        return pFound;
    }
};

class SymbolMapBase
{
public:
    virtual ~SymbolMapBase();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int getInternal(int aiExternalID) const;
};

struct BehaviorGraphProvider
{
    uint8_t m_kData[0x100];
    SymbolMapBase* m_pInnerMap;
};

namespace
{
    class SubGraphVariableSymbolMap : public SymbolMapBase
    {
    public:
        virtual int getInternal(int aiExternalID) const;

        uint64_t m_kField08;
        uint64_t m_kField10;
        uint64_t m_kField18;
        uint64_t m_kField20;
        uint64_t m_kField28;
        BehaviorGraphRoot* m_pRoot;
        uint64_t m_kField38;
        VariableHashTable* m_pTable;
        BehaviorGraphProvider* m_pProvider;
    };

    // src: PC_PDB_2019 0x1416f5120
    int SubGraphVariableSymbolMap::getInternal(int aiExternalID) const
    {
        BSFixedString variableName(m_pRoot->GetVariableName(aiExternalID));
        VariableHashEntry* pEntry = m_pTable->Find(variableName);
        if (pEntry)
        {
            int iSlot = pEntry->m_iValue;
            if (iSlot >= 0)
            {
                SymbolMapBase* pInnerMap = m_pProvider->m_pInnerMap;
                if (pInnerMap)
                    return pInnerMap->getInternal(iSlot);
            }
        }
        return -1;
    }
}
}   // namespace f4m_1416f5120

// @f4 0x1416f5310
// `anonymous namespace'::SubGraphCharacterPropertySymbolMap::getInternal   bsbehaviorgraphswapsingleton.cpp:901
namespace f4m_1416f5320 {
class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    const char* data;
};
namespace BSCRC32 { void GenerateCRC(unsigned int&, uint64_t, unsigned int); }
extern const char DAT_142c4bb83[];

struct hkbBehaviorGraphStringData {
    char pad00[0x40];
    hkArrayBase<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
    char pad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
};
struct hkbBehaviorGraph {
    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;
    char padD0[0x30];
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
};
struct BShkbAnimationGraph {
    char pad00[0x248];
    hkbBehaviorGraph* behaviorGraph;
    const char* characterPropertyName(int id) const {
        if (behaviorGraph && behaviorGraph->m_data && behaviorGraph->m_data->m_stringData) {
            const hkArrayBase<hkStringPtr>& names = behaviorGraph->m_data->m_stringData->m_characterPropertyNames;
            if (id >= 0 && id < names.getSize())
                return names[id].cString();
        }
        return DAT_142c4bb83;
    }
};

struct PropertyMap {
    struct Property { BSFixedString name; int id; };
    struct Entry { Property value; Entry* next; };
    char pad00[12];
    unsigned capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    const Entry* find(const BSFixedString& name) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(name.data), 0);
        const Entry* entry = entries ? &entries[(capacity - 1) & hash] : 0;
        if (!entry || !entry->next)
            return 0;
        do {
            if (entry->value.name.data == name.data)
                break;
            entry = entry->next;
            // Q14: A null link ends the loop; a non-null sentinel returns a miss directly.
            if (entry && entry == sentinel)
                return 0;
        } while (entry);
        return entry;
    }
};

namespace {
class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap {
    char pad10[0x20];
    BShkbAnimationGraph* animationGraph;
    char pad38[8];
    PropertyMap* properties;
    hkbBehaviorGraph* parentGraph;
public:
    virtual int getInternal(int aiExternalID) const;
};
}

// src: PC_PDB_2019 0x1416f5320
int SubGraphCharacterPropertySymbolMap::getInternal(int aiExternalID) const
{
    BSFixedString characterPropertyName(animationGraph->characterPropertyName(aiExternalID));
    const PropertyMap::Entry* entry = properties->find(characterPropertyName);
    if (entry && entry->value.id >= 0 && parentGraph->m_variableIdMap)
        return parentGraph->m_characterPropertyIdMap->getInternal(entry->value.id);
    return -1;
}
}   // namespace f4m_1416f5320

// @f4 0x1416f56e0
// `anonymous namespace'::RelinkGlobalTransitions   bsbehaviorgraphswapsingleton.cpp:1122
namespace f4m_1416f56f0 {
// src: PC_PDB_2019 0x1416f56f0

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class hkbStateMachine;

class hkbBehaviorGraph : public hkReferencedObject {
public:
    // The global transition data shared by a behavior graph's state machines.
    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<void*> m_transitions;
        hkArray<void*> m_wildcardTransitions;
        hkPointerMap<void*, int> m_stateMachineToIndexMap;
        hkPointerMap<void*, int> m_templateToIndexMap;
        hkPointerMap<void*, int> m_stateMachineTemplateToIndexMap;
    };

    void setGlobalTransitionData(GlobalTransitionData* apGlobalTransitionData);

    char cPad10[0xe8 - 0x10];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;   // 0xe8
};

typedef hkbBehaviorGraph::GlobalTransitionData GlobalTransitionData;
typedef hkPointerMap<void*, int> TemplateMap;

struct hkbCharacter {
    char cPad00[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;              // 0x80
};

// The state machine templates of a behavior project (only the parts used here).
struct StateMachineTemplates {
    char cPad00[0xc0];
    void* pTemplates;                                         // 0xc0
    char cPadC8[0xe0 - 0xc8];
    char kTemplateSet[8];                                     // 0xe0
};

namespace BShkbHkxDB {
    struct ProjectDBData {
        char cPad00[0x30];
        char kTemplateSet[0x170 - 0x30];                      // 0x30
        char kGlobalTransitionCache[8];                       // 0x170
    };
}

class BShkbAnimationGraph {
public:
    char cPad00[0x1c8];
    hkbCharacter CharacterInstance;                           // 0x1c8
    char cPad250[0x370 - 0x1c8 - sizeof(hkbCharacter)];
    BShkbHkxDB::ProjectDBData* pProjectDBData;                // 0x370
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

namespace {
    struct BehaviorGraphSwapData {
        uint64_t uiPad00;
        StateMachineTemplates* pTemplates;                    // 0x08
        char cPad10[0x48 - 0x10];
    };
}

// `anonymous namespace'::CopyCachedGlobalTransitionDataIntoCurrent
void CopyCachedGlobalTransitionDataIntoCurrent_f(void* apCache, GlobalTransitionData* apData, void* apUnknown1, void* apUnknown2, bool abUnknown);
// `anonymous namespace'::InitializeGlobalTransitionDataForSwapStates
void InitializeGlobalTransitionDataForSwapStates_f(GlobalTransitionData* apData, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                   hkbStateMachine* apStateMachineClone);
// `anonymous namespace'::AddStateMachineTemplateToMap
void AddStateMachineTemplateToMap_f(void* apTemplateSet, TemplateMap* apMap);

struct IDDQueueCollection {
    virtual bool QueueingEnabled();
};
extern IDDQueueCollection* DAT_145a73d10;   // IDDQueueCollection::pInstanceS

struct GlobalTransitionDataCleanupQueue;
void QueueWithOverflow_Push(void* apQueue, const hkRefPtr<GlobalTransitionData>& arItem);   // QueueWithOverflow::Push
void CleanupQueue_CleanupNow(GlobalTransitionDataCleanupQueue* apQueue, const hkRefPtr<GlobalTransitionData>& arItem);   // CleanupQueue::CleanupNow

// CleanupQueue<GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>
struct GlobalTransitionDataCleanupQueue {
    // Queues an item for cleanup, or cleans up at once when the queue collection is not queueing.
    void Add(const hkRefPtr<GlobalTransitionData>& arItem) {
        if (DAT_145a73d10->QueueingEnabled()) {
            MemoryContextScope kPushScope(0x73);
            QueueWithOverflow_Push(kQueue, arItem);
        } else {
            CleanupQueue_CleanupNow(this, arItem);
        }
    }

    char cPad00[0x80];
    char kQueue[8];                                           // 0x80: QueueWithOverflow<hkRefPtr<GlobalTransitionData>,64>
};
extern GlobalTransitionDataCleanupQueue* DAT_145b03598;     // CleanupQueue<...>::pinstanceS

void RelinkGlobalTransitions_f(const BShkbAnimationGraph& arAnimationGraphC,
                   const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                   hkRefPtr<hkbStateMachine>& aspStateMachineClone) {
    MemoryContextScope kScope(0x73);
    hkbBehaviorGraph* pBehaviorGraph = arAnimationGraphC.CharacterInstance.m_behaviorGraph;
    if (pBehaviorGraph) {
        hkRefPtr<GlobalTransitionData> spData;
        spData.setAndDontIncrementRefCount(new GlobalTransitionData());

        BShkbHkxDB::ProjectDBData* pDBData = arAnimationGraphC.pProjectDBData;
        void* pCache = pDBData ? pDBData->kGlobalTransitionCache : 0;
        if (pCache)
            CopyCachedGlobalTransitionDataIntoCurrent_f(pCache, spData, 0, 0, true);

        InitializeGlobalTransitionDataForSwapStates_f(spData, arStateA, aspStateMachineClone);

        pDBData = arAnimationGraphC.pProjectDBData;
        void* pTemplateSet = pDBData ? pDBData->kTemplateSet : 0;
        if (pTemplateSet)
            AddStateMachineTemplateToMap_f(pTemplateSet, &spData->m_stateMachineTemplateToIndexMap);

        for (uint32_t i = 0; i < arStateA.GetSize(); ++i) {
            StateMachineTemplates* pTemplates = arStateA[i].pTemplates;
            if (pTemplates && pTemplates->pTemplates)
                AddStateMachineTemplateToMap_f(pTemplates->kTemplateSet, &spData->m_stateMachineTemplateToIndexMap);
        }

        if (DAT_145a73d10) {
            hkRefPtr<GlobalTransitionData> spoldGloblaTransitionData(pBehaviorGraph->m_globalTransitionData.val());
            // the queue gets a plain copy of the pointer; the reference is held by spoldGloblaTransitionData
            GlobalTransitionData* pOld = spoldGloblaTransitionData;
            if (spoldGloblaTransitionData)
                DAT_145b03598->Add(reinterpret_cast<const hkRefPtr<GlobalTransitionData>&>(pOld));
        }

        pBehaviorGraph->setGlobalTransitionData(spData);
    }
}
}   // namespace f4m_1416f56f0

// @f4 0x1416f5dc0
// `anonymous namespace'::SetAnimationSkeletons   bsbehaviorgraphswapsingleton.cpp:1208
namespace f4m_1416f5dd0 {
// src: PC_PDB_2019 0x1416f5dd0

class BSFixedString
{
public:
    void const* pData;   // 0x0

    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const& arOther);
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual bool UnknownVirtual90() const;
    virtual const hkaSkeleton* getSkeleton() const;   // 98
    virtual void UnknownVirtualA0(hkaSkeleton* apSkeleton);
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    const char*            m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;              // 0x18
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;   // 0x10
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<void*>        m_retargetingSkeletonMappers;   // 0x10
    hkRefPtr<hkaSkeleton> m_animationSkeleton;            // 0x20
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char               m_pad10[0x68];
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
};

class BShkbAnimationGraph
{
public:
    unsigned char m_pad0[0x1c8];
    hkbCharacter  CharacterInstance;   // 0x1c8
};

struct BSTSmartPointerHavokRefCount
{
    static void Acquire(hkReferencedObject* apObject) { apObject->addReference(); }
    static void Release(hkReferencedObject* apObject) { apObject->removeReference(); }
};

template<class T, class RefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount::Release(pPtr);
    }
    BSTSmartPointer& operator=(BSTSmartPointer const& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                RefCount::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefCount::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

struct BindingEntry
{
    BSFixedString                             first;    // 0x00
    BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> second;   // 0x08
    BindingEntry*                             pNext;    // 0x10
};

class BindingMap
{
public:
    unsigned char m_pad[0xc];
    unsigned int  uiCapacity;   // 0x0c
    unsigned char m_pad2[0x18];
    BindingEntry* pEntries;     // 0x28
};

namespace
{
void SetAnimationSkeletons(BShkbAnimationGraph const& arAnimationGraph, BindingMap const& arAnimationBindingMap)
{
    BindingEntry* pEntry = 0;
    BindingEntry* pEnd = 0;
    if (arAnimationBindingMap.pEntries)
    {
        pEntry = arAnimationBindingMap.pEntries;
        pEnd = arAnimationBindingMap.pEntries + arAnimationBindingMap.uiCapacity;
        while (arAnimationBindingMap.pEntries && pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
    }

    while (pEntry != (arAnimationBindingMap.pEntries ? arAnimationBindingMap.pEntries + arAnimationBindingMap.uiCapacity : 0))
    {
        // the smart pointers are released before moving to the next entry
        {
            BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> spBinding;
            if (pEntry)
                spBinding = pEntry->second;
            hkbCharacterSetup* pSetup = arAnimationGraph.CharacterInstance.m_setup;
            hkRefPtr<hkaSkeleton> spSkeleton(pSetup ? pSetup->m_animationSkeleton : hkRefPtr<hkaSkeleton>());
            if (spBinding && spBinding->m_binding && spBinding->m_binding->m_animation
                && spBinding->m_binding->m_animation->UnknownVirtual90())
            {
                if (spSkeleton)
                {
                    const hkaSkeleton* pSkeleton = spBinding->m_binding->m_animation->getSkeleton();
                    if (pSkeleton)
                    {
                        hkRefPtr<const hkaSkeleton> spCurrent(pSkeleton);
                        if (spCurrent != spSkeleton)
                        {
                            BSFixedString bindingName;
                            if (pEntry)
                                bindingName = pEntry->first;
                        }
                    }
                    else
                    {
                        spBinding->m_binding->m_animation->UnknownVirtualA0(spSkeleton);
                    }
                }
            }
        }

        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}
}   // namespace f4m_1416f5dd0

// @f4 0x1416f62c0
// `anonymous namespace'::CopyCachedGlobalTransitionDataIntoCurrent   bsbehaviorgraphswapsingleton.cpp:1009
namespace f4m_1416f62d0 {
class hkbStateMachine;
class hkbBehaviorGraph {
public:
    struct StateMachineInfo {
        hkbStateMachine *m_stateMachineTemplate;
        hkbBehaviorGraph *m_behaviorTemplate;
        hkArray<short> *m_eventlessGlobalTransitions;
        hkPointerMap<int, short> *m_eventToGlobalTransitionMap;
        hkArray<int> *m_childStateMachineInfoIndices;
        int m_parentStateMachineInfoIndex, m_stateIndexInParent;
    };
    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;
        hkPointerMap<hkbStateMachine *, int> m_stateMachineTemplateToIndexMap;
        hkPointerMap<int, hkArray<int> *> m_eventToStateMachineInfoIndices;
        hkPointerMap<unsigned short, hkbStateMachine *> m_idToStateMachineTemplateMap;
    };
};
class BShkbGlobalTransitionData : public hkbBehaviorGraph::GlobalTransitionData {};
struct BSTSmartPointerHavokRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T *pPointer;
    T *operator->() const { return pPointer; }
    operator bool() const { return pPointer != 0; }
};
namespace {
class SubGraphEventSymbolMap : public hkReferencedObject {
public:
    virtual int getExternal(int aiInternalID) const;
};
}

// src: PC_PDB_2019 0x1416f62d0
int CopyCachedGlobalTransitionDataIntoCurrent(
    const BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> &aspCachedGlobalTransitionData,
    hkbBehaviorGraph::GlobalTransitionData &arNewGlobalTransitionData,
    hkbBehaviorGraph *apBehaviorTemplateForRoot, const SubGraphEventSymbolMap *apEventMappingC,
    bool abLinkGlobalTransitionsC)
{
    int offset = -1;
    if (aspCachedGlobalTransitionData) {
        offset = arNewGlobalTransitionData.m_stateMachineInfos.getSize();
        for (const auto &cached : aspCachedGlobalTransitionData->m_stateMachineInfos) {
            const int index = arNewGlobalTransitionData.m_stateMachineInfos.getSize();
            hkbBehaviorGraph::StateMachineInfo info;
            memset(&info, 0, sizeof(info));
            info.m_stateMachineTemplate = cached.m_stateMachineTemplate;
            info.m_behaviorTemplate = !cached.m_behaviorTemplate ? apBehaviorTemplateForRoot : cached.m_behaviorTemplate;
            info.m_parentStateMachineInfoIndex = cached.m_parentStateMachineInfoIndex != -1
                ? cached.m_parentStateMachineInfoIndex + offset : -1;
            info.m_stateIndexInParent = cached.m_stateIndexInParent;
            if (abLinkGlobalTransitionsC) {
                if (cached.m_eventlessGlobalTransitions) {
                    info.m_eventlessGlobalTransitions = new hkArray<short>;
                    arNewGlobalTransitionData.m_eventlessGlobalTransitionStateMachineIndices.pushBack(index);
                    info.m_eventlessGlobalTransitions->append(cached.m_eventlessGlobalTransitions->begin(),
                                                              cached.m_eventlessGlobalTransitions->getSize());
                }
                if (cached.m_eventToGlobalTransitionMap) {
                    info.m_eventToGlobalTransitionMap = new hkPointerMap<int,short>;
                    const hkPointerMap<int,short> &map = *cached.m_eventToGlobalTransitionMap;
                    for (auto it = map.getIterator(); map.isValid(it); it = map.getNext(it)) {
                        int event = map.getKey(it);
                        if (apEventMappingC)
                            event = apEventMappingC->getExternal(event);
                        info.m_eventToGlobalTransitionMap->insert(event, map.getValue(it));
                        hkArray<int> *indices = arNewGlobalTransitionData.m_eventToStateMachineInfoIndices.getWithDefault(event, 0);
                        if (!indices) {
                            indices = new hkArray<int>;
                            arNewGlobalTransitionData.m_eventToStateMachineInfoIndices.insert(event, indices);
                        }
                        indices->pushBack(index);
                    }
                }
            }
            if (cached.m_childStateMachineInfoIndices) {
                info.m_childStateMachineInfoIndices = new hkArray<int>;
                info.m_childStateMachineInfoIndices->reserveExactly(cached.m_childStateMachineInfoIndices->getSize());
                for (int child : *cached.m_childStateMachineInfoIndices) {
                    int adjusted = child != -1 ? child + offset : -1;
                    info.m_childStateMachineInfoIndices->pushBack(adjusted);
                }
            }
            arNewGlobalTransitionData.m_stateMachineInfos.pushBack(info);
            arNewGlobalTransitionData.m_stateMachineTemplateToIndexMap.insert(cached.m_stateMachineTemplate,index);
        }
    }
    return offset;
}
}   // namespace f4m_1416f62d0

// @f4 0x1416f7000
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::ConstructItems<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolM   bstarray.inl:1352
namespace f4m_1416f7010 {
class hkbBehaviorGraph;

class SymbolMapCollection {   // `anonymous namespace'::SymbolMapCollection
public:
    SymbolMapCollection(const SymbolMapCollection& arOther) { SymbolMapCollection_ctor(arOther); }
    void SymbolMapCollection_ctor(const SymbolMapCollection& arOther);   // SymbolMapCollection copy constructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};
typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> GraphSymbols;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetBuffer() { return (uiCapacity & kLocal) ? static_cast<void*>(&kData) : kData.pHeap; }
    uint32_t uiCapacity;   // 00
    uint32_t pad04;
    union {
        void* pHeap;
        char cLocal[N];
    } kData;               // 08
};

class GraphSymbolsArray : public BSTSmallArrayHeapAllocator<32> {
public:
    // BSTArray<GraphSymbols, BSTSmallArrayHeapAllocator<32>>::ConstructItems<const GraphSymbols&>
    void BSTArray_ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0);
};

void GraphSymbolsArray::BSTArray_ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0) {
    GraphSymbols* pItem = static_cast<GraphSymbols*>(GetBuffer()) + aiStartIndex;
    if (aiCount) {
        size_t uiRemaining = aiCount;
        do {
            new (pItem) GraphSymbols(aP0);
            ++pItem;
        } while (--uiRemaining);
    }
}
}   // namespace f4m_1416f7010

// @f4 0x1416f72e0
// BSAnimationGraphManager::ForEachAnimationGraph<<lambda_9f609f42a18d705985ccca5b40baa3d7> >   bsanimationgraphmanager.h:170
namespace f4m_1416f72f0 {
class BShkbAnimationGraph;

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: PC_PDB_2019 (BSTSmartPointer: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArray<T, 1>: the high bit of the capacity word says the item is stored inline)
template <class T>
class BSTSmallArray
{
public:
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const
    {
        const T* pData = (uiCapacityAndFlag & 0x80000000) ? reinterpret_cast<const T*>(&pHeapData) : pHeapData;
        return pData[auiIndex];
    }

    unsigned int uiCapacityAndFlag;    // 0x00
    T* pHeapData;                      // 0x08 (the inline item when local)
    unsigned int uiSize;               // 0x10
};

class BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
    void* BSTObjectArena_Reserve();   // Reserve: room for one more item, or null

    void push_back(const T& arValue)
    {
        void* pSlot = BSTObjectArena_Reserve();
        if (pSlot)
            new (pSlot) T(arValue);
    }
};

const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);   // a name of the graph
extern BSFixedString BShkbAnimationGraph_GraphTypeName;   // the name the lambda looks for

// src: PC_PDB_2019 (BSAnimationGraphManager, 224 bytes: its graphs at 0x40 and the update lock at 0xc8)
class BSAnimationGraphManager
{
public:
    template <class F>
    void ForEachAnimationGraph(const F& arFunctorC) const;

    char cData00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph> > spGraphA;   // 0x40
    char cData58[0xc8 - 0x58];
    mutable BSSpinLock slUpdateLock;                                  // 0xc8
};

// The lambda that collects the graphs whose name matches into an arena.
class lambda_9f609f42a18d705985ccca5b40baa3d7
{
public:
    void operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
    {
        if (BShkbAnimationGraph_GetGraphTypeImpl(arspGraph.get()) == BShkbAnimationGraph_GraphTypeName)
            rGraphs.push_back(arspGraph.get());
    }

    BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>& rGraphs;
};

// Calls the functor on each graph, with the update lock held.
// src: PC_PDB_2019 0x1416f72f0
template <class F>
void BSAnimationGraphManager::ForEachAnimationGraph(const F& arFunctorC) const
{
    ScopedMemoryContext kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < spGraphA.size(); ++i)
    {
        const BSTSmartPointer<BShkbAnimationGraph>& rspGraph = spGraphA[i];
        if (rspGraph)
            arFunctorC(rspGraph);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<lambda_9f609f42a18d705985ccca5b40baa3d7>(
    const lambda_9f609f42a18d705985ccca5b40baa3d7& arFunctorC) const;
}   // namespace f4m_1416f72f0

// @f4 0x1416f8970
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue<`anonymous namespace'::GlobalTransitionData   ideferreddeleter.h:524
namespace f4m_1416f8980 {
// src: PDB 1.10.155 0x1416f8980 (function name; the shared map does not name this address)
// src: PDB 1.10.155 (class, struct, member, method, parameter and local names, layouts and template arguments of the stand-in types)

// src: PDB 1.10.155 (the class and its nested class with its base)
class hkbBehaviorGraph
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    };
};

namespace BSTLocklessQueue
{
// src: PDB 1.10.155 (member, Add, Next); a private stand-in until include/ has it
template <class T, unsigned int Capacity, unsigned int Flags>
class PtrMultiProdCons
{
public:
    void Add(T* apItem);
    T* Next();

    T* QueueA[Capacity];
    uint8_t unknown400[0x200];
};

// src: PDB 1.10.155 (members, Consume, FreeObject); a private stand-in until include/ has it
template <class Queue, class T, unsigned int Capacity, unsigned int Flags>
class ObjQueueBase
{
public:
    T* Consume() { return Queued.Next(); }
    void FreeObject(T* apObject) { Free.Add(apObject); }

    T ObjectA[Capacity];
    Queue Queued;
    Queue Free;
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int Capacity, unsigned int Flags>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Capacity * 2, Flags>, T, Capacity, Flags>
{
};
}

// src: PDB 1.10.155 (Deallocate); a private stand-in until include/ has it
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (base, members, Page with its members, PageEnd, RemoveHeadPage, QEmpty, QFront, ClearFront and
// their parameters, the destructor); a private stand-in until include/ has it
template <class T, class Allocation, unsigned int PageCapacity>
class BSTObjectArena : protected Allocation
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    ~BSTObjectArena();

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (members, Pop and its parameter); a private stand-in until include/ has it
template <class T, int Capacity>
class QueueWithOverflow
{
public:
    bool Pop(T& arItem);

    BSTLocklessQueue::ObjMultiProdCons<T, Capacity, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// src: PDB 1.10.155 (the queue interface's virtual functions)
class IGCQueue
{
public:
    virtual ~IGCQueue() {}
    virtual bool PumpQueue() = 0;
    virtual const char* GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

class IDDQueueCollection;

// QinstancePtr's function-local static pinstanceS (src: PDB 1.10.155): the queue collection; the shared map does not
// name it
extern IDDQueueCollection* DAT_145a73d10;

// src: PDB 1.10.155 (QinstancePtr, QInstance, QInitialized)
template <class T>
struct BSTSingletonExplicit
{
    // The function-local static of QinstancePtr, read through its placeholder because the checker binds only
    // placeholders (the template has one instance here).
    static T*& QinstancePtr() { return DAT_145a73d10; }
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized() { return QinstancePtr() != 0; }
};

// src: PDB 1.10.155 (base, UnregisterQueue and its parameter); a private stand-in until include/ has it
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    void UnregisterQueue(IGCQueue& arQueue);
};

// src: PDB 1.10.155 (the traits, the static-buffer policy, the singleton base with its policy as its private base and
// QInstancePtr, the singleton and its destructor, which clears the instance pointer)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static T*& QInstancePtr();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    ~BSTSingletonSDM() { this->QInstancePtr() = 0; }
};


// The queue's Pop, a class template member defined beside the class as the original's header defines it. The game
// keeps it out of line (a call) but compiled its callers with this body in view.
template <class T, int Capacity>
bool QueueWithOverflow<T, Capacity>::Pop(T& arItem)
{
    bool bresult = false;
    T* pItem = ItemQueue.Consume();
    if (pItem)
    {
        arItem = *pItem;
        *pItem = T();
        ItemQueue.FreeObject(pItem);
        bresult = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> locker(OverflowLock);
        if (!OverflowA.QEmpty())
        {
            arItem = OverflowA.QFront();
            OverflowA.ClearFront(true);
            bresult = true;
        }
    }

    return bresult;
}

// src: PDB 1.10.155 (the do-nothing policies and CleanupItem with its parameter)
template <class QueuePolicy>
class DoNothingCleanupPolicy
{
public:
    bool CleanupItem(const typename QueuePolicy::ItemType& arItem) { return true; }
};

template <class QueuePolicy>
class DoNothingProcessPolicy
{
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy
{
};

namespace
{
// src: PDB 1.10.155 (the policy)
struct GlobalTransitionDataQueuePolicy
{
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
    enum { QueueSizeC = 64 };
};
}

// src: PDB 1.10.155 (bases, members, the virtual functions, CleanNextItem); a private stand-in until include/ has it.
// The item type and the queue's size are reached through the policy (the names ItemType and QueueSizeC are ours: the
// PDB lists only the policy's QName)
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
class CleanupQueue
    : public IGCQueue,
      public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>,
                             BSTSingletonSDMOpStaticBuffer>
{
public:
    typedef typename QueuePolicy::ItemType ItemType;

    virtual ~CleanupQueue();
    virtual bool PumpQueue();
    virtual const char* GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();

private:
    bool CleanNextItem();

public:
    uint8_t unknown009[0x77];
    QueueWithOverflow<typename QueuePolicy::ItemType, QueuePolicy::QueueSizeC> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// CleanNextItem, the class template's member: pops one item, hands it to the cleanup policy, and the local releases it
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy,
          template <class> class PostCleanupPolicy>
bool CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanNextItem()
{
    ItemType topItem;
    bool bresult = ItemQueue.Pop(topItem);
    if (bresult)
        ItemCleanupPolicy.CleanupItem(topItem);
    return bresult;
}

typedef CleanupQueue<GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>
    GlobalTransitionDataCleanupQueue;

// QInstancePtr's function-local static for this queue (src: PDB 1.10.155); the shared map does not name it
extern GlobalTransitionDataCleanupQueue* DAT_145b03598;

template <>
inline GlobalTransitionDataCleanupQueue*& BSTSingletonSDMBase<BSTSDMTraits<GlobalTransitionDataCleanupQueue, BSTSingletonSDMOpStaticBuffer<GlobalTransitionDataCleanupQueue> > >::QInstancePtr()
{
    return DAT_145b03598;
}

// Pops and releases every queued item, takes the queue out of the collection, then the members and bases go.
template <>
GlobalTransitionDataCleanupQueue::~CleanupQueue()
{
    while (CleanNextItem())
    {
    }

    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().UnregisterQueue(*this);
}
}   // namespace f4m_1416f8980

// @f4 0x1416f8a50
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>::~ObjQueueBase<BSTLockl
namespace f4m_1416f8a60 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_1416f8a60 {
    // Drops the reference.
    ~hkRefPtr_1416f8a60()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An object holding 64 reference-counted Havok objects.  src: reasoned
struct HavokReferenceTable_1416f8a60 {
    ~HavokReferenceTable_1416f8a60();

    hkRefPtr_1416f8a60 entries[64];
};

// src: reasoned (destructor: releases the entries, last first)
HavokReferenceTable_1416f8a60::~HavokReferenceTable_1416f8a60()
{
}
}   // namespace f4m_1416f8a60

// @f4 0x1416f8f50
// `anonymous namespace'::SymbolMapCollection::~SymbolMapCollection
namespace f4m_1416f8f60 {
// src: PC_PDB_2019 0x1416f8f60
// `anonymous namespace'::SymbolMapCollection::~SymbolMapCollection() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp):
// the implicit destructor; it releases the collection's three Havok references in reverse member order.

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SymbolMapCollection, reduced to its three Havok references)
    class SymbolMapCollection
    {
    public:
        ~SymbolMapCollection();

        hkRefPtr<hkReferencedObject> spFirst;    // 00
        hkRefPtr<hkReferencedObject> spSecond;   // 08
        hkRefPtr<hkReferencedObject> spThird;    // 10
    };

    SymbolMapCollection::~SymbolMapCollection()
    {
    }
}
}   // namespace f4m_1416f8f60

// @f4 0x1416fb9e0
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_1416fb9f0 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>: a queue of objects released a few at a time.  src: modding community (Buffout 4 PDB)
class GlobalTransitionDataCleanupQueue {
public:
    bool PumpQueue();

    // CleanupQueue::CleanNextItem  // src: modding community (Buffout 4 PDB)
    bool CleanupQueue_CleanNextItem();
};

// Releases the next queued item in memory context 115; returns whether there was one.  src: modding community
// (Buffout 4 PDB)
bool GlobalTransitionDataCleanupQueue::PumpQueue()
{
    MemoryContextScope context(115);
    return CleanupQueue_CleanNextItem() ? true : false;
}
}   // namespace f4m_1416fb9f0

// @f4 0x1416fba50
// QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>::Push   ideferreddeleter.h:275
namespace f4m_1416fba60 {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

struct ItemQueueData {
    char m_storage[3584];
};
struct ItemArena {
    char m_storage[8];
};

extern bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(ItemQueueData *self, const TransitionPtr &apObj);
extern void *BSTObjectArena_Reserve_2(ItemArena *self);

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    void Push(const TransitionPtr &aItem);
};

// src: PC_PDB_2019 0x1416fba60
void QueueWithOverflow::Push(const TransitionPtr &aItem) {
    if (!BSTLocklessQueue_ObjQueueBase_AllocAndProduce(&ItemQueue, aItem)) {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        TransitionPtr *slot = static_cast<TransitionPtr *>(BSTObjectArena_Reserve_2(&OverflowA));
        if (slot) {
            new (slot) TransitionPtr(aItem);
        }
    }
}
}   // namespace f4m_1416fba60
