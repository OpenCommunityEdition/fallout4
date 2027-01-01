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
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class KeywordDispelFunctor {
public:
    KeywordDispelFunctor(ActiveEffect &arThisEffect);
    BSContainer::ForEachResult operator()(BGSKeyword *arspActiveEffect);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspActiveEffect);
private:
    KeywordDispelFunctor & operator=(const KeywordDispelFunctor &);
    BSTSmartPointer<ActiveEffect> spThisEffect;
    BGSKeyword *pCurrentKeyword;
};

class IsSpellTargetFunctor {
public:
    IsSpellTargetFunctor(MagicItem *apSpell);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
    bool QFound() const;
private:
    MagicItem *pCheckSpell;
    bool bFound;
};

class IsSpellTypeTargetFunctor {
public:
    IsSpellTypeTargetFunctor(MagicSystem::SpellType aeSpellType);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
    bool QFound() const;
private:
    MagicSystem::SpellType eSpellType;
    bool bFound;
};

class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    FindEffectKeywordOnTargetFunctor(const BGSKeyword *apKeyword);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
    MagicItem *QSpell() const;
private:
    MagicItem *pSpell;
};

namespace {

struct HasSameUsageEffect {
    HasSameUsageEffect(const EffectItem *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &);
    const EffectItem *pUsage;
    BSTSmartPointer<ActiveEffect> spFoundEffect;
};

struct ResetElapsedTimeMatchingEffects {
private:
    ResetElapsedTimeMatchingEffects(const ResetElapsedTimeMatchingEffects &);
public:
    ResetElapsedTimeMatchingEffects(const MagicTarget::AddTargetData &, float);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &);
private:
    ResetElapsedTimeMatchingEffects & operator=(const ResetElapsedTimeMatchingEffects &);
public:
    const MagicTarget::AddTargetData &rData;
    float fResistance;
    bool bResetOne;
};

}  // namespace

namespace StartSpellHelpers {

class EffectGatherFunctor {
public:
    EffectGatherFunctor();
    BSTArray<BSTSmartPointer<ActiveEffect> > ResultsA;
};

class SpellEffectGatherFunctor : public StartSpellHelpers::EffectGatherFunctor {
public:
    SpellEffectGatherFunctor(MagicItem *apSpell);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
private:
    MagicItem *pSpell;
};

class DoneEffectGatherFunctor : public StartSpellHelpers::EffectGatherFunctor {
public:
    DoneEffectGatherFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
};

}  // namespace StartSpellHelpers

namespace {

class DispelEffectFunctor {
public:
    DispelEffectFunctor(bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &);
private:
    bool bDispelImmediately;
};

}  // namespace

class FindActiveEffectByIDFunctor {
public:
    FindActiveEffectByIDFunctor(unsigned short ausID);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &arspEffect);
    ActiveEffect *QFoundEffect() const;
private:
    unsigned short usID;
    BSTSmartPointer<ActiveEffect> spFoundEffect;
};

struct EffectsCausingDamageFunctor {
    EffectsCausingDamageFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &);
    bool bFound;
};
