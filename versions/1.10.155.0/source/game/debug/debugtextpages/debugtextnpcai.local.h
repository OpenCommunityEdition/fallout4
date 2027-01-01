#pragma once
#include "bscore/bscoretypes.h"
#include "game/ai/detection/actorknowledge.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/packagelist.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class BGSRefAlias;
class CombatGroup;
class IDebugText;
class TESPackage;

enum SUB_PAGES_NPC_AI {
    SUB_PAGE_NPC_AI_STANDARD,
    SUB_PAGE_NPC_AI_DETECTION,
    SUB_PAGE_NPC_AI_SANDBOX,
    SUB_PAGE_NPC_AI_FACTIONS,
    SUB_PAGES_NPC_AI_OPS_METER,
    SUB_PAGES_NPC_AI_PACKAGE,
    SUB_PAGES_CUSTOM_PACKAGE,
    SUB_PAGES_SCENE_INFORMATION,
    SUB_PAGES_KEYWORDS,
    SUB_PAGE_NPC_AI_ACTOR_KNOWLEDGE,
    SUB_PAGE_LINKED_REFS,
    SUB_PAGE_NPC_AI_COUNT,
};

namespace {

struct PrintDetectionInfo {
    PrintDetectionInfo(IDebugText *apDebugText, CombatGroup *apCombatGroup);
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge> &) const;
    IDebugText *pDebugText;
    CombatGroup *pCombatGroup;
};

struct PackageDebugTextVisitor : public PackageList::IPackageVisitor {
    PackageDebugTextVisitor(IDebugText *apDebugText);
    ~PackageDebugTextVisitor();
    virtual BSContainer::ForEachResult VisitPackage(TESPackage *apPack);
    IDebugText *pDebugText;
    bool bVisitedSome;
};

class AliasDebugTextFunc : public TESObjectREFRDef::IAliasFunctor {
    AliasDebugTextFunc();
public:
    AliasDebugTextFunc(IDebugText *apDebugText);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    IDebugText *pDebugText;
};

}  // namespace
