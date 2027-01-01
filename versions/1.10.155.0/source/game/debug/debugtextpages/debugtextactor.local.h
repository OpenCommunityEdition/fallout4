#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bsttuple.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "bsscript/bsscriptarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/tesforms/character/bgsperk.h"

class Actor;
class BGSInventoryItem;
class BSFixedString;
class ExtraDataList;
class IDebugText;
class IKeywordFormBase;
struct ReferenceCountedPerk;
class TESForm;

enum SUB_PAGES_ACTOR {
    SUB_PAGE_ACTOR_MAIN,
    SUB_PAGE_ACTOR_FORMULAS,
    SUB_PAGE_TRAITS_PERKS,
    SUB_PAGE_CACHED_VALUES,
    SUB_PAGE_GEOMETRY,
    SUB_PAGE_CHARACTER_PROGRESSION,
    SUB_PAGE_ATTACK_DATA,
    SUB_PAGE_DETECTION_STATS,
    SUB_PAGE_STANCE_DATA,
    SUB_PAGE_PARTS,
    SUB_PAGE_ACTOR_COUNT,
};

namespace {

struct GatherAttackDataFunctor {
    GatherAttackDataFunctor(const BSScrapArray<InteractionUtils::InteractionCombatData> &arAttackAnimationArray);
    BSContainer::ForEachResult operator()(const BSFixedString &, const NiPointer<BGSAttackData> &arspAttackData);
    const BSScrapArray<InteractionUtils::InteractionCombatData> &rAttackAnimationArray;
    BSScrapArray<BSTTuple<NiPointer<BGSAttackData>, unsigned int> > Array;
};

struct ActorKeywordListTraversalFunctor {
    ActorKeywordListTraversalFunctor(Actor *apDebuggingActor, IDebugText *apDebugText);
    BSContainer::ForEachResult operator()(TESForm *);
    Actor *pDebuggingActor;
    IDebugText *pDebugText;
};

struct IKeywordBaseListTraversalFunctor {
    IKeywordBaseListTraversalFunctor(const IKeywordBaseListTraversalFunctor &);
    IKeywordBaseListTraversalFunctor(const IKeywordFormBase &arKeywordFormBase, IDebugText &arDebugText);
    BSContainer::ForEachResult operator()(TESForm *apForm);
    IKeywordBaseListTraversalFunctor &operator=(const IKeywordBaseListTraversalFunctor &);
    const IKeywordFormBase &rKeywordFormBase;
    IDebugText &rDebugText;
};

}  // namespace

class ShowEquippedItemsFunctor {
public:
    ShowEquippedItemsFunctor(IDebugText *apDebugText, Actor *apActor);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arEquippedItem);
    BSContainer::ForEachResult operator()(const ExtraDataList &arExtra);
private:
    BSString outfitString;
    IDebugText *pDebugText;
    Actor *pActor;
};

namespace {

class LineColumnCounter {
public:
    LineColumnCounter();
    DEBUGTEXT_LOCATION GetLocation();
    DEBUGTEXT_JUSTIFY GetJustify();
    void Advance();
private:
    unsigned int uiLineCount;
    unsigned int uiColumnCount;
};

class RenderPerkEntryArraysVisitor : public PerkEntryVisitor {
public:
    RenderPerkEntryArraysVisitor(IDebugText *apDebugText, Actor *, LineColumnCounter *apCounter);
    void SetEntryPoint(unsigned char);
    virtual BSContainer::ForEachResult operator()(BGSPerkEntry *);
private:
    IDebugText *pDebugText;
    unsigned char uiEntryPoint;
    LineColumnCounter *pCounter;
};

class RenderPerkVisitor : public PerkRankVisitor {
public:
    RenderPerkVisitor(IDebugText *apDebugText, Actor *apActor, LineColumnCounter *apCounter);
    virtual BSContainer::ForEachResult operator()(PerkRankData *);
private:
    IDebugText *pDebugText;
    Actor *pActor;
    LineColumnCounter *pCounter;
};

class RenderPerkStackVisitor {
public:
    RenderPerkStackVisitor(IDebugText *apDebugText, Actor *apActor, LineColumnCounter *apCounter);
    BSContainer::ForEachResult operator()(ReferenceCountedPerk &);
private:
    IDebugText *pDebugText;
    Actor *pActor;
    LineColumnCounter *pCounter;
};

}  // namespace
