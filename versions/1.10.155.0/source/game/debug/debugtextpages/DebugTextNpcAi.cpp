#include "bscore/bscoretypes.h"
#include "bsmenu/idebugtext.h"
#include "game/ai/combat/combatgroup.h"
#include "game/debug/debugtextpages/debugtextnpcai.h"
#include "game/debug/debugtextpages/debugtextnpcai.local.h"
#include "shared/ai/package.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextNpcAi, "NpcAi")

DebugTextNpcAi::DebugTextNpcAi(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextNpcAi::GetNumSubPages() {
    return 11;
}

namespace {

PrintDetectionInfo::PrintDetectionInfo(IDebugText *apDebugText, CombatGroup *apCombatGroup) : pDebugText(apDebugText), pCombatGroup(apCombatGroup) {
}

PackageDebugTextVisitor::PackageDebugTextVisitor(IDebugText *apDebugText) : pDebugText(apDebugText), bVisitedSome(false) {
    pDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Base Packages List: ");
}

PackageDebugTextVisitor::~PackageDebugTextVisitor() {
    if (!bVisitedSome)
        pDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "No Base Packages ");
}

BSContainer::ForEachResult PackageDebugTextVisitor::VisitPackage(TESPackage *apPack) {
    if (apPack) {
        bVisitedSome = true;
        pDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, " %s ", apPack->GetFormEditorID());
    }
    return BSContainer::Continue;
}

AliasDebugTextFunc::AliasDebugTextFunc(IDebugText *apDebugText) : pDebugText(apDebugText) {
}

const char *SitSleepStates[] = {
    "Not using",         "Want to sit in",             "Waiting for sit anim for", "Sitting in",           "Want to stand up from",
    "Want to sleep in",  "Waiting for sleep anim for", "Sleeping in",              "Want to wake up from",
};

const char *GetSitSleepString(const SIT_SLEEP_STATE aeSitSleepStateC) {
    return SitSleepStates[aeSitSleepStateC];
}

}  // namespace
