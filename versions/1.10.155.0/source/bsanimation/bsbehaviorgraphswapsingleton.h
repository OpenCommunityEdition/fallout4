#pragma once
#include "bscore/bstsingleton.h"
#include "bsmain/iomanagerdef.h"
#include "havok/source/behavior/behavior/behaviorgraph/ibehaviorgraphsymbolswapsingleton.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/ibehaviorgraphswapsingleton.h"

class BSAnimationGraphManager;
class BSBehaviorGraphSwapGenerator;
class BSBehaviorGraphSwapSingleton;
class BSFixedString;
class BSSpinLock;
class BShkbAnimationGraph;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbContext;
class hkbSymbolIdMap;
struct BSTObjectArenaScrapAlloc;
struct SubgraphHandle;
struct SubgraphIdentifier;
template <class T, class U, int V> class BSTObjectArena;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton, public BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    enum SubGraphLoadedResponse {
        SGEC_NOTFOUND,
        SGEC_NOTLOADED,
        SGEC_LOADED,
    };
    BSBehaviorGraphSwapSingleton();
    virtual ~BSBehaviorGraphSwapSingleton();
    static void InitSDM();
    static void KillSDM();
    void UpdateForManager(const BSAnimationGraphManager & arManagerC);
    bool InitializeGraphSwapData(BShkbAnimationGraph & arAnimationGraph, BSSpinLock & arInstanceDataLock, const hkbContext & arContext);
    bool InitializeSubGraph(BShkbAnimationGraph & arAnimationGraphC, const BSFixedString & arGraphFilenameC, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAnimationPathAC, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arAddtionalFileToRequestAC, const IO_TASK_PRIORITY & arePriorityC, SubgraphHandle & arHandle);
    BSBehaviorGraphSwapSingleton::SubGraphLoadedResponse IsSubGraphLoaded(BShkbAnimationGraph & arAnimationGraphC, const SubgraphHandle & arHandleC, const IO_TASK_PRIORITY & arePriorityC) const;
    bool ReleaseSubGraph(BShkbAnimationGraph & arAnimationGraph, const SubgraphHandle & arHandle, SubgraphIdentifier & arIdentifier, const bool abShouldPerformRelinkC);
    void ReleaseAllSubGraphs(BShkbAnimationGraph & arAnimationGraph);
    hkbAnimationBindingWithTriggers * GetClipGeneratorBinding(BShkbAnimationGraph & arAnimationGraph, unsigned __int64 auiRootSubGraph, const char * apAnimationName);
    bool GetSubGraphID(BShkbAnimationGraph & arAnimationGraph, unsigned __int64 auiRootSubGraph, SubgraphIdentifier & arIdentifier);
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph & arAnimationGraph);
    int GetInternalEventID(const hkbBehaviorGraph & arRootBehavior, hkbBehaviorGraph & arLocalTemplate, int aExternalID);
private:
    virtual void OnActivateImpl(const hkbContext & arContext, BSBehaviorGraphSwapGenerator & arSwapGenerator);
    virtual void OnDeactivateImpl(const hkbContext & arContext, BSBehaviorGraphSwapGenerator & arSwapGenerator);
    virtual void OnCloneImpl(const hkbBehaviorGraph & arRootBehavior, const hkbBehaviorGraph & arSubBehaviorTemplate, hkbBehaviorGraph & arSubBehaviorClone);
    virtual void OnSubBehaviorActivateImpl(const hkbContext & arContext, hkbBehaviorGraph & arSubBehavior);
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext & arContext, hkbBehaviorGraph & arSubBehavior);
    virtual int GetExternalEventIDImpl(hkbBehaviorGraph & arRootBehavior, hkbBehaviorGraph & arLocalTemplate, int aiInternalID);
    hkbSymbolIdMap * GetEventSymbolMapHelper(const hkbBehaviorGraph & arRootBehavior, hkbBehaviorGraph & arLocalTemplate);
};
