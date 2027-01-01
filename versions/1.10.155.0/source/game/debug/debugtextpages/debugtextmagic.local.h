#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtextdefs.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class BSTempEffect;
class IDebugText;
class SpellItem;
class TESForm;
class TESModel;
class TESObjectWEAP;

enum SUB_PAGES_MAGIC {
    SUB_PAGE_MAGIC_MAIN,
    SUB_PAGE_MAGIC_INVENTORY,
    SUB_PAGE_MAGIC_EFFECTS,
    SUB_PAGE_MAGIC_PRELOADED,
    SUB_PAGE_MAGIC_COUNT,
};

namespace {

class MagicLineColumnCounter {
public:
    MagicLineColumnCounter();
    DEBUGTEXT_LOCATION GetLocation();
    DEBUGTEXT_JUSTIFY GetJustify();
    void Advance();
private:
    unsigned int uiLineCount;
    unsigned int uiColumnCount;
};

struct DebugEffectVisitor {
    DebugEffectVisitor(IDebugText *apDebugText, Actor *apForActor);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect> &);
    IDebugText *pDebugText;
    Actor *pForActor;
    bool bFirst;
};

}  // namespace

class RenderInventorySpellVisitor : public Actor::ForEachSpellVisitor {
public:
    RenderInventorySpellVisitor(IDebugText *apDebugText);
    virtual BSContainer::ForEachResult operator()(SpellItem &arSpell);
private:
    IDebugText *pDebugText;
};

class RenderEffectsVisitor {
public:
    RenderEffectsVisitor(BSPointerHandle<TESObjectREFR>, IDebugText *);
    BSContainer::ForEachResult operator()(BSTempEffect *);
private:
    BSPointerHandle<TESObjectREFR> hReference;
    IDebugText *pDebugText;
};

namespace {

class RenderPreloadedVisitor : public MagicItem::PreloadableVisitor {
public:
    RenderPreloadedVisitor(IDebugText *apDebugText, MagicLineColumnCounter *apCounter);
    virtual void VisitModel(TESModel *apModel);
    virtual void VisitWeapon(TESObjectWEAP *apWeapon);
private:
    IDebugText *pDebugText;
    MagicLineColumnCounter *pCounter;
};

class RenderMagicItemVisitor {
public:
    RenderMagicItemVisitor(IDebugText *apDebugText, MagicLineColumnCounter *apCounter);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    IDebugText *pDebugText;
    MagicLineColumnCounter *pCounter;
};

}  // namespace
