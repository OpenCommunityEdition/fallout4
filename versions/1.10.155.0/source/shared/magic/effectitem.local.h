#pragma once
#include "bscore/bsstring.h"

class EffectItem;
template <class T, int U> class DynamicMemoryManagementPol;

struct EFFECT_ITEM_PRE_22 {
    EFFECT_ITEM_PRE_22();
    int iMagnitude;  // 0x0
    int iArea;  // 0x4
    int iDuration;  // 0x8
};

namespace `anonymous-namespace' {

class EffectItemReplaceTagsFunc {
public:
    EffectItemReplaceTagsFunc(EffectItem *, const char *, const char *, float, float);
    const char * operator()(const char *, const char *, const char *);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> cBuffer;  // 0x0
    EffectItem * pItem;  // 0x10
    const char * pBeginTagFormat;  // 0x18
    const char * pEndTagFormat;  // 0x20
    float CalcedMagnitude;  // 0x28
    float CalcedDuration;  // 0x2c
};

}  // namespace `anonymous-namespace'
