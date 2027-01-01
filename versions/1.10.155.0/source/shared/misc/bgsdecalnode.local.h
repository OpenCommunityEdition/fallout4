#pragma once
#include "bscore/bscoretypes.h"

class BSTempEffect;
class NiAVObject;
template <class T> class NiPointer;

namespace `anonymous-namespace' {

struct RemoveDecalFunctor {
    RemoveDecalFunctor(BSTempEffect *);
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect> &, bool &) const;
    BSTempEffect * pEffect;  // 0x0
};

struct RemoveTempDecalFunctor {
    RemoveTempDecalFunctor(NiAVObject *);
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect> &, bool &) const;
    NiAVObject * pAVObj;  // 0x0
};

}  // namespace `anonymous-namespace'
