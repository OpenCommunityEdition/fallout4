#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsttuple.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bsscript/bsscriptarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/debug/debugtextpages/debugtextactor.h"
#include "game/debug/debugtextpages/debugtextactor.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextActor, "Actor")

DebugTextActor::DebugTextActor(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextActor::GetNumSubPages() {
    return 10;
}

namespace {

// First those with an animation, and then by name.
int SortAttackData(const BSTTuple<NiPointer<BGSAttackData>, unsigned int> &arAttackData1,
                   const BSTTuple<NiPointer<BGSAttackData>, unsigned int> &arAttackData2) {
    if (arAttackData1.Second != UINT_MAX && arAttackData2.Second == UINT_MAX)
        return -1;
    if (arAttackData1.Second == UINT_MAX && arAttackData2.Second != UINT_MAX)
        return 1;
    return BSstricmp(arAttackData1.First->QEvent(), arAttackData2.First->QEvent());
}

bool FindAttackAnimation(const InteractionUtils::InteractionCombatData &arAttackAnimation, const BSFixedString &arEvent) {
    return arAttackAnimation.EventName == arEvent;
}

GatherAttackDataFunctor::GatherAttackDataFunctor(const BSScrapArray<InteractionUtils::InteractionCombatData> &arAttackAnimationArray)
    : rAttackAnimationArray(arAttackAnimationArray) {
}

BSContainer::ForEachResult GatherAttackDataFunctor::operator()(const BSFixedString &, const NiPointer<BGSAttackData> &arspAttackData) {
    unsigned int uiattackIndex = Find(rAttackAnimationArray, arspAttackData->QEvent(), 0, FindAttackAnimation);
    Array.Add(arspAttackData, uiattackIndex);
    return BSContainer::Continue;
}

}  // namespace

void DebugTextActor::PrintCharacterProgressionPage(IDebugText *apDebugText) {
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Player Level Progression");
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Current Level: %u, Progress: %.2f/%.2f", pPlayer->GetLevel(), pPlayer->GetLevelProgress(),
                           pPlayer->GetLevelThreshold());
}

namespace {

ActorKeywordListTraversalFunctor::ActorKeywordListTraversalFunctor(Actor *apDebuggingActor, IDebugText *apDebugText)
    : pDebuggingActor(apDebuggingActor), pDebugText(apDebugText) {
}

IKeywordBaseListTraversalFunctor::IKeywordBaseListTraversalFunctor(const IKeywordFormBase &arKeywordFormBase, IDebugText &arDebugText)
    : rKeywordFormBase(arKeywordFormBase), rDebugText(arDebugText) {
}

}  // namespace

ShowEquippedItemsFunctor::ShowEquippedItemsFunctor(IDebugText *apDebugText, Actor *apActor) : pDebugText(apDebugText), pActor(apActor) {
}

void DebugTextActor::PrintWArrayPage(IDebugText *apDebugText, TESRace *apRace, NiAVObject *apObj) {
}

namespace {

LineColumnCounter::LineColumnCounter() : uiLineCount(0), uiColumnCount(0) {
}

DEBUGTEXT_LOCATION LineColumnCounter::GetLocation() {
    return uiColumnCount == 0 ? DTL_LEFT : uiColumnCount == 1 ? DTL_CENTER : DTL_RIGHT;
}

DEBUGTEXT_JUSTIFY LineColumnCounter::GetJustify() {
    return uiColumnCount == 0 ? DTJ_LEFT : uiColumnCount == 1 ? DTJ_CENTER : DTJ_RIGHT;
}

// A column has room for 37 lines.
void LineColumnCounter::Advance() {
    ++uiLineCount;
    if (uiLineCount > 37) {
        ++uiColumnCount;
        uiLineCount = 0;
    }
}

RenderPerkEntryArraysVisitor::RenderPerkEntryArraysVisitor(IDebugText *apDebugText, Actor *, LineColumnCounter *apCounter)
    : pDebugText(apDebugText), uiEntryPoint(158), pCounter(apCounter) {
}

RenderPerkVisitor::RenderPerkVisitor(IDebugText *apDebugText, Actor *apActor, LineColumnCounter *apCounter)
    : pDebugText(apDebugText), pActor(apActor), pCounter(apCounter) {
}

RenderPerkStackVisitor::RenderPerkStackVisitor(IDebugText *apDebugText, Actor *apActor, LineColumnCounter *apCounter)
    : pDebugText(apDebugText), pActor(apActor), pCounter(apCounter) {
}

}  // namespace
