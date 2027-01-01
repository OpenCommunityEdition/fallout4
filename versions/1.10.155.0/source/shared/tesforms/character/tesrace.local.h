#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"

class BGSKeyword;
struct BSTObjectArenaScrapAlloc;

namespace {

struct AgeTextureSetLoadStruct {
    AgeTextureSetLoadStruct();
    unsigned int uiAge;
    unsigned int uiTextureSetID;
    unsigned int uiSexIndex;
};

struct LoadedSubGraphData {
    LoadedSubGraphData();
    void Clear();
    BSScrapArray<BGSKeyword *> ActorKeywordA;
    BSScrapArray<BGSKeyword *> TargetKeywordsA;
    BSFixedString cGraphName;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPathsA;
};

}
