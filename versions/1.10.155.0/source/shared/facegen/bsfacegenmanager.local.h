#pragma once
#include "bscore/bscoretypes.h"

class BGSHeadPart;
class BSFaceGenNiNode;
class BSFixedString;
class TESNPC;

namespace `anonymous-namespace' {

struct ApplyCharGenMorphFunctor {
    ApplyCharGenMorphFunctor(BSFaceGenNiNode *, const TESNPC *, const BSFixedString &, float);
    BSContainer::ForEachResult operator()(BGSHeadPart *) const;
private:
    `anonymous-namespace'::ApplyCharGenMorphFunctor & operator=(const `anonymous-namespace'::ApplyCharGenMorphFunctor &);
    BSFaceGenNiNode * pHeadNode;  // 0x0
    const TESNPC * pNPC;  // 0x8
    const BSFixedString & sMorphName;  // 0x10
    float fModifierValue;  // 0x18
};

}  // namespace `anonymous-namespace'
