#pragma once
#include "bscore/bscoretypes.h"
#include "shared/magic/magicitemtraversalfunctor.h"

class EffectItem;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class GetMagicItemDescriptionFunctor : public MagicItemTraversalFunctor {
public:
    GetMagicItemDescriptionFunctor(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuffer, const char * apBeginTagFormat, const char * apEndTagFormat);
    virtual BSContainer::ForEachResult operator()(EffectItem * apItem);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> * pBuffer;  // 0x10
    const char * pBeginTagFormat;  // 0x18
    const char * pEndTagFormat;  // 0x20
    bool bHitDescription;  // 0x28
};
