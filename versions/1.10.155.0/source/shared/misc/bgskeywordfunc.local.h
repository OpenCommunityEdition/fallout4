#pragma once
#include "bscore/bsscraparray.h"

class BGSKeyword;
class BSFixedString;
class NiAVObject;

namespace BGSKeywordFunc {

struct KeywordFunctionParameters {
    KeywordFunctionParameters(NiAVObject * ap3D, const BGSKeyword & arKeyword);
    BSScrapArray<BSFixedString> KeywordElementsA;  // 0x0
    const BGSKeyword & rKeyword;  // 0x20
    NiAVObject * p3D;  // 0x28
};

}  // namespace BGSKeywordFunc
