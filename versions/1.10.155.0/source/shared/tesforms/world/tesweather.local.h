#pragma once
#include "bscore/bscoretypes.h"

class TESForm;
class TESObjectSTAT;

namespace SkyStaticFunctors {

struct InitSkyStaticFunctor {
    InitSkyStaticFunctor(TESForm * apOwner);
    BSContainer::ForEachResult operator()(TESObjectSTAT *& apSkyStatic);
    TESForm * pOwner;  // 0x0
};

}  // namespace SkyStaticFunctors
