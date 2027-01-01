#pragma once
#include "bscore/bscoretypes.h"

class TESForm;
class TESObjectSTAT;

namespace SkyStaticFunctors {

struct InitSkyStaticFunctor {
    InitSkyStaticFunctor(TESForm *apOwner);
    BSContainer::ForEachResult operator()(TESObjectSTAT *&apSkyStatic);
    TESForm *pOwner;
};

}  // namespace SkyStaticFunctors
