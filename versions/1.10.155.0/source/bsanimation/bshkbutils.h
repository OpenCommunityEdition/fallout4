#pragma once
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "gamebryo/gamebryoenums.h"

class NiAVObject;
class hkbBehaviorGraph;
class hkbGenerator;
class hkbNode;
class hkbStateMachine;
struct BSBoneLODSetting;
struct BSTObjectArenaScrapAlloc;
namespace BShkbUtils { class GraphTraverser; }

namespace BShkbUtils {

struct StateMachineActivated {
    StateMachineActivated(hkbStateMachine *, hkbBehaviorGraph *, hkbGenerator *, int, int);
    StateMachineActivated() : pStateMachine(0), pLocalRoot(0), pGeneratorActivated(0), iStateIDActivated(-1), iNestedStateIDActivated(-1) {}
    hkbStateMachine * pStateMachine;  // 0x0
    hkbBehaviorGraph * pLocalRoot;  // 0x8
    hkbGenerator * pGeneratorActivated;  // 0x10
    int iStateIDActivated;  // 0x18
    int iNestedStateIDActivated;  // 0x1c
};

class RemoveControllersFunctor {
public:
    RemoveControllersFunctor() {}
    BSVisit::BSVisitControl operator()(NiAVObject * pkNode);
};

class GraphTraverser {
    GraphTraverser(const BShkbUtils::GraphTraverser &);
public:
    GraphTraverser(int aFlags, hkbNode * apFirst);
    bool PushNode(hkbNode * apNode);
    hkbNode * Next();
private:
    BShkbUtils::GraphTraverser & operator=(const BShkbUtils::GraphTraverser &);
    BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32> VisitQueue;  // 0x0
    BSTScrapSet<hkbNode *> SeenNodes;  // 0x40
    int Flags;  // 0x60
};

}  // namespace BShkbUtils

struct BSBoneLODSetting {

    BSBoneLODSetting(float afDistanceSquared, unsigned short ausBoneCount, bool abFootIKEnabled)
        : fDistanceSquared(afDistanceSquared), usBoneCount(ausBoneCount), bFootIKEnabled(abFootIKEnabled) {}

    bool operator<(const BSBoneLODSetting &) const;
    bool operator>(const BSBoneLODSetting & arOther) const { return arOther.fDistanceSquared < fDistanceSquared; }
    float fDistanceSquared;  // 0x0
    unsigned short usBoneCount;  // 0x4
    bool bFootIKEnabled;  // 0x6
};
