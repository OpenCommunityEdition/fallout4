#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
namespace BSConnectPoint { class Parent; }

namespace BSConnectPoint {

class ConnectPointFinder {
public:
    ConnectPointFinder(NiNode *apRoot);
    NiNode *QRoot() const;
    bool QFound() const;
    bool Process();
private:
    void Reset();
    bool ProcessPointsRec(NiAVObject *apObject);
    void Finalize();
    NiPointer<NiNode> spRoot;
    BSTArray<BSConnectPoint::Parent> ParentA;
    BSTArray<BSFixedString> ChildA;
};

}  // namespace BSConnectPoint
