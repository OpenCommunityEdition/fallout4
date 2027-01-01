#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/ai/actor.h"
#include "game/ai/processlists.h"
#include "game/debug/debugtextpages/debugtextmagic.h"
#include "game/debug/debugtextpages/debugtextmagic.local.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextMagic, "Magic")

int DebugTextMagic::GetNumSubPages() {
    return 4;
}

DebugTextMagic::DebugTextMagic(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextMagic::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);
    switch (aiSubPage) {
    case 0:
        RenderMain(apDebugText);
        break;
    case 1:
        RenderInventory(apDebugText);
        break;
    case 2:
        RenderEffects(apDebugText);
        break;
    case 3:
        RenderPreloadedMagicItems(apDebugText);
        break;
    }
}

namespace {

MagicLineColumnCounter::MagicLineColumnCounter() : uiLineCount(0), uiColumnCount(0) {
}

DEBUGTEXT_LOCATION MagicLineColumnCounter::GetLocation() {
    return uiColumnCount == 0 ? DTL_LEFT : uiColumnCount == 1 ? DTL_CENTER : DTL_RIGHT;
}

DEBUGTEXT_JUSTIFY MagicLineColumnCounter::GetJustify() {
    return uiColumnCount == 0 ? DTJ_LEFT : uiColumnCount == 1 ? DTJ_CENTER : DTJ_RIGHT;
}

void MagicLineColumnCounter::Advance() {
    ++uiLineCount;
    if (uiLineCount > 37) {
        ++uiColumnCount;
        uiLineCount = 0;
    }
}

DebugEffectVisitor::DebugEffectVisitor(IDebugText *apDebugText, Actor *apForActor) : pDebugText(apDebugText), pForActor(apForActor), bFirst(true) {
}

}  // namespace

RenderInventorySpellVisitor::RenderInventorySpellVisitor(IDebugText *apDebugText) : pDebugText(apDebugText) {
}

BSContainer::ForEachResult RenderInventorySpellVisitor::operator()(SpellItem &arSpell) {
    pDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "%s (%s)", arSpell.GetFullName(), arSpell.GetFormEditorID());
    return BSContainer::Continue;
}

RenderEffectsVisitor::RenderEffectsVisitor(BSPointerHandle<TESObjectREFR> ahReference, IDebugText *apDebugText)
    : hReference(ahReference), pDebugText(apDebugText) {
}

namespace {

RenderPreloadedVisitor::RenderPreloadedVisitor(IDebugText *apDebugText, MagicLineColumnCounter *apCounter)
    : pDebugText(apDebugText), pCounter(apCounter) {
}

void RenderPreloadedVisitor::VisitModel(TESModel *apModel) {
    if (apModel) {
        pDebugText->PrintLine(pCounter->GetLocation(), pCounter->GetJustify(), "->Model %s", apModel->GetModel());
        pCounter->Advance();
    }
}

void RenderPreloadedVisitor::VisitWeapon(TESObjectWEAP *apWeapon) {
    if (apWeapon) {
        pDebugText->PrintLine(pCounter->GetLocation(), pCounter->GetJustify(), "->Weapon %s", apWeapon->GetFormEditorID());
        pCounter->Advance();
    }
}

RenderMagicItemVisitor::RenderMagicItemVisitor(IDebugText *apDebugText, MagicLineColumnCounter *apCounter)
    : pDebugText(apDebugText), pCounter(apCounter) {
}

}  // namespace
