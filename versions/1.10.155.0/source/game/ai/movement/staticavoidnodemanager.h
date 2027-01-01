#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/istaticavoidnodemanager.h"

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
private:
    BSTHashMap<const BSNavmeshInfo *, StaticAvoidNodeArray *, BSTDefaultScatterTable> AvoidNodeMap;  // 0x18
    BSSpinLock Lock;  // 0x48
};
