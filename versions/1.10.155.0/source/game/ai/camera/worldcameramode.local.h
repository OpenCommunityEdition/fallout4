#pragma once
#include "bscore/bscoretypes.h"

class NiNode;
class TESObjectCELL;
class TESObjectREFR;

namespace {

class MoveMapRefFunctor {
public:
    MoveMapRefFunctor(NiNode *);
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
private:
    NiNode * pDest;  // 0x0
};

struct CullCellNodeFunctor {
    CullCellNodeFunctor(bool);
    BSContainer::ForEachResult operator()(TESObjectCELL &) const;
    CullCellNodeFunctor & operator=(const CullCellNodeFunctor &);
    bool bCull;  // 0x0
};

}  // namespace
