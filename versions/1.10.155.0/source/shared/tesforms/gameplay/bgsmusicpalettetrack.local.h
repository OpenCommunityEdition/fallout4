#pragma once
#include "bscore/bscoretypes.h"

class BSIMusicTrack;
class TESForm;

namespace `anonymous-namespace' {

struct InitTrackFunctor {
    InitTrackFunctor(TESForm *);
    BSContainer::ForEachResult operator()(BSIMusicTrack *&);
    TESForm * pOwner;  // 0x0
};

struct PauseFunctor {
    BSContainer::ForEachResult operator()(BSIMusicTrack *&);
};

struct PlayFunctor {
    BSContainer::ForEachResult operator()(BSIMusicTrack *&);
};

struct FinishFunctor {
    FinishFunctor(bool, float);
    BSContainer::ForEachResult operator()(BSIMusicTrack *&);
    bool bImmediate;  // 0x0
    float fFadeTime;  // 0x4
};

struct NullTrackTester {
    BSContainer::ForEachResult operator()(BSIMusicTrack *&, bool &) const;
};

}  // namespace `anonymous-namespace'
