#pragma once
#include "bscore/bscoretypes.h"

class BSFixedString;
class TESForm;
class TESImageSpaceModifier;

namespace `anonymous-namespace' {

struct ImageSpaceModifierFinder {
    ImageSpaceModifierFinder(const `anonymous-namespace'::ImageSpaceModifierFinder &);
    ImageSpaceModifierFinder(const BSFixedString &);
    BSContainer::ForEachResult operator()(TESForm *);
    `anonymous-namespace'::ImageSpaceModifierFinder & operator=(const `anonymous-namespace'::ImageSpaceModifierFinder &);
    TESImageSpaceModifier * pReturnModifier;  // 0x0
    const BSFixedString & rISModifierToFind;  // 0x8
};

}  // namespace `anonymous-namespace'
