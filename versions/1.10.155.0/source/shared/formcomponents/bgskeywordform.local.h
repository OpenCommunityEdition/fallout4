#pragma once
#include "bscore/bscoretypes.h"

class BGSKeyword;

namespace `anonymous-namespace' {

struct FindKeywordFTor {
    FindKeywordFTor(const BGSKeyword *);
    BSContainer::ForEachResult operator()(const BGSKeyword *);
    const BGSKeyword * pKeyword;  // 0x0
    unsigned int uiIndex;  // 0x8
    unsigned int uiRunningIndex;  // 0xc
};

}  // namespace `anonymous-namespace'
