#pragma once
#include "bscore/bscoretypes.h"

class BSFixedString;
class TESForm;
class TESImageSpaceModifier;

namespace {

struct ImageSpaceModifierFinder {
    ImageSpaceModifierFinder(const ImageSpaceModifierFinder &);
    ImageSpaceModifierFinder(const BSFixedString &);
    BSContainer::ForEachResult operator()(TESForm *);
    ImageSpaceModifierFinder &operator=(const ImageSpaceModifierFinder &);
    TESImageSpaceModifier *pReturnModifier;
    const BSFixedString &rISModifierToFind;
};

}
