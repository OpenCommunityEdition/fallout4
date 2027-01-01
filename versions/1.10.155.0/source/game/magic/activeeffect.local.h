#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "game/magic/activeeffect.h"

class ActiveEffect;
class MagicItem;
class ReferenceEffect;
class SpellItem;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

class CollectUsedUniqueIDsFunctor {
    CollectUsedUniqueIDsFunctor(const `anonymous-namespace'::CollectUsedUniqueIDsFunctor &);
public:
    CollectUsedUniqueIDsFunctor();
    unsigned short GetUnusedID();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    `anonymous-namespace'::CollectUsedUniqueIDsFunctor & operator=(const `anonymous-namespace'::CollectUsedUniqueIDsFunctor &);
    BSScrapArray<unsigned short> kUsedIDs;  // 0x0
};

struct FindAppropriateDisplaceEffect {
    FindAppropriateDisplaceEffect(const MagicItem *, const SpellItem *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    const MagicItem * pDisplacementSpell;  // 0x0
    const SpellItem * pSpell;  // 0x8
    bool bFound;  // 0x10
};

class StopHitEffectsVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual BSContainer::ForEachResult operator()(ReferenceEffect &);
};

}  // namespace `anonymous-namespace'

class ActiveEffectReplaceTagsFunc {
public:
    ActiveEffectReplaceTagsFunc(ActiveEffect * apEffect, const char * apBeginTagFormat, const char * apEndTagFormat);
    const char * operator()(const char *, const char *, const char *);
protected:
    BSStringT<char, -1, DynamicMemoryManagementPol> cBuffer;  // 0x0
    ActiveEffect * pEffect;  // 0x10
    const char * pBeginTagFormat;  // 0x18
    const char * pEndTagFormat;  // 0x20
};
