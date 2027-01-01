#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/magictarget.h"
#include "shared/magic/magicitemfindkeywordfunctor.h"
#include "shared/magic/magicsystemdefs.h"

class ActiveEffect;
class BGSKeyword;
class BSTArrayHeapAllocator;
class EffectItem;
class KeywordDispelFunctor;
class MagicItem;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class KeywordDispelFunctor {
public:
    KeywordDispelFunctor(ActiveEffect & arThisEffect);
    BSContainer::ForEachResult operator()(BGSKeyword * arspActiveEffect);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspActiveEffect);
private:
    KeywordDispelFunctor & operator=(const KeywordDispelFunctor &);
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spThisEffect;  // 0x0
    BGSKeyword * pCurrentKeyword;  // 0x8
};

class IsSpellTargetFunctor {
public:
    IsSpellTargetFunctor(MagicItem * apSpell);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    bool QFound() const;
private:
    MagicItem * pCheckSpell;  // 0x0
    bool bFound;  // 0x8
};

class IsSpellTypeTargetFunctor {
public:
    IsSpellTypeTargetFunctor(MagicSystem::SpellType aeSpellType);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    bool QFound() const;
private:
    MagicSystem::SpellType eSpellType;  // 0x0
    bool bFound;  // 0x4
};

class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    FindEffectKeywordOnTargetFunctor(const BGSKeyword * apKeyword);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    MagicItem * QSpell() const;
private:
    MagicItem * pSpell;  // 0x20
};

namespace `anonymous-namespace' {

struct HasSameUsageEffect {
    HasSameUsageEffect(const EffectItem *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    const EffectItem * pUsage;  // 0x0
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spFoundEffect;  // 0x8
};

struct ResetElapsedTimeMatchingEffects {
private:
    ResetElapsedTimeMatchingEffects(const `anonymous-namespace'::ResetElapsedTimeMatchingEffects &);
public:
    ResetElapsedTimeMatchingEffects(const MagicTarget::AddTargetData &, float);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    `anonymous-namespace'::ResetElapsedTimeMatchingEffects & operator=(const `anonymous-namespace'::ResetElapsedTimeMatchingEffects &);
public:
    const MagicTarget::AddTargetData & rData;  // 0x0
    float fResistance;  // 0x8
    bool bResetOne;  // 0xc
};

}  // namespace `anonymous-namespace'

namespace StartSpellHelpers {

class EffectGatherFunctor {
public:
    EffectGatherFunctor();
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ResultsA;  // 0x0
};

class SpellEffectGatherFunctor : public StartSpellHelpers::EffectGatherFunctor {
public:
    SpellEffectGatherFunctor(MagicItem * apSpell);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
private:
    MagicItem * pSpell;  // 0x18
};

class DoneEffectGatherFunctor : public StartSpellHelpers::EffectGatherFunctor {
public:
    DoneEffectGatherFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
};

}  // namespace StartSpellHelpers

namespace `anonymous-namespace' {

class DispelEffectFunctor {
public:
    DispelEffectFunctor(bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    bool bDispelImmediately;  // 0x0
};

}  // namespace `anonymous-namespace'

class FindActiveEffectByIDFunctor {
public:
    FindActiveEffectByIDFunctor(unsigned short ausID);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    ActiveEffect * QFoundEffect() const;
private:
    unsigned short usID;  // 0x0
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spFoundEffect;  // 0x8
};

struct EffectsCausingDamageFunctor {
    EffectsCausingDamageFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    bool bFound;  // 0x0
};
