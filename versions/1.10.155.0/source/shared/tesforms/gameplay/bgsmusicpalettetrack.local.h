#pragma once
#include "bscore/bscoretypes.h"

class BSIMusicTrack;
class TESForm;

namespace {

struct InitTrackFunctor {
    InitTrackFunctor(TESForm *);
    BSContainer::ForEachResult operator()(BSIMusicTrack *&);
    TESForm *pOwner;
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
    bool bImmediate;
    float fFadeTime;
};

struct NullTrackTester {
    BSContainer::ForEachResult operator()(BSIMusicTrack *&, bool &) const;
};

}
