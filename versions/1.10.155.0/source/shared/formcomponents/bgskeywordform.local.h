#pragma once
#include "bscore/bscoretypes.h"

class BGSKeyword;

namespace {

struct FindKeywordFTor {
    FindKeywordFTor(const BGSKeyword *);
    BSContainer::ForEachResult operator()(const BGSKeyword *);
    const BGSKeyword *pKeyword;
    unsigned int uiIndex;
    unsigned int uiRunningIndex;
};

}
