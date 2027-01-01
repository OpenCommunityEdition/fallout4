#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/istaticavoidnodemanager.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#endif

class BSNavmeshInfo;
class BSPathingLocation;
class BSTArrayHeapAllocator;
class NiPoint3;
class StaticAvoidNodeManager;
struct CellAttachDetachEvent;
struct StaticAvoidNode;
struct StaticAvoidNodeArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

struct StaticAvoidNodeArray {
    StaticAvoidNodeArray(const BSNavmeshInfo & arNavmeshInfo) : rNavmeshInfo(arNavmeshInfo) {}
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodes;  // 0x0
    const BSNavmeshInfo & rNavmeshInfo;  // 0x18
};

class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent>, public BSTSingletonSDM<StaticAvoidNodeManager, BSTSingletonSDMOpStaticBuffer> {
public:
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent &, BSTEventSource<CellAttachDetachEvent> *);
    virtual void AddAvoidNode(BSPathingLocation & arLocation, float afRadius, unsigned int auiFlags);
    virtual bool RemoveAvoidNode(BSPathingLocation & arLocation, float afRadius, unsigned int auiFlags);
    virtual void GetAvoidNodesForNavmesh(const BSNavmeshInfo & arNavmeshInfo, BSScrapArray<StaticAvoidNode> & arOutStaticNodes);
    bool IsLocationInAvoidNode(const NiPoint3 & arLocation);
    void Clear();
#ifdef BETAVERSION
    void ToggleDebugGeometry(bool abDrawDebugGeometry);
    bool QDrawDebugGeometry() const { return spDebugGeometry != 0; }
#endif

    template <class Functor>
    BSContainer::ForEachResult ForEachAvoidNode(const Functor &arFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (AvoidNodeMap.QSize()) {
            BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> theLock(Lock);
            AvoidNodeMap.ForEach([&](const BSNavmeshInfo *, StaticAvoidNodeArray *apArray) -> BSContainer::ForEachResult {
                eresult = apArray->AvoidNodes.ForEach([&](StaticAvoidNode &arNode) -> BSContainer::ForEachResult { return arFunctor(arNode); });
                return eresult;
            });
        }

        return eresult;
    }

private:
    BSTHashMap<const BSNavmeshInfo *, StaticAvoidNodeArray *, BSTDefaultScatterTable> AvoidNodeMap;  // 0x18
    BSSpinLock Lock;  // 0x48
#ifdef BETAVERSION
    void CreateDebugGeometry();
    NiPointer<NiNode> spDebugGeometry;  // 0x58
#endif
};
