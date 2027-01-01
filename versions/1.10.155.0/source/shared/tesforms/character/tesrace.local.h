#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"

class BGSKeyword;
struct BSTObjectArenaScrapAlloc;

namespace `anonymous-namespace' {

struct AgeTextureSetLoadStruct {
    AgeTextureSetLoadStruct();
    unsigned int uiAge;  // 0x0
    unsigned int uiTextureSetID;  // 0x4
    unsigned int uiSexIndex;  // 0x8
};

struct LoadedSubGraphData {
    LoadedSubGraphData();
    void Clear();
    BSScrapArray<BGSKeyword *> ActorKeywordA;  // 0x0
    BSScrapArray<BGSKeyword *> TargetKeywordsA;  // 0x20
    BSFixedString cGraphName;  // 0x40
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPathsA;  // 0x48
};

}  // namespace `anonymous-namespace'
