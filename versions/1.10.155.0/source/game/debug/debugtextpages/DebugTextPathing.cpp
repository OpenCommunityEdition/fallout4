#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "game/debug/debugtextpages/debugtextpathing.h"
#include "game/debug/debugtextpages/debugtextpathing.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextPathing, "Pathing")

DebugTextPathing::DebugTextPathing(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextPathing::GetNumSubPages() {
    return 7;
}

namespace {

CollectPendingRequests::CollectPendingRequests(BSScrapArray<BSPathManager::PathBuiltDebugStruct> &arOutPathInfo, unsigned int *apuiCounts)
    : rOutPathInfo(arOutPathInfo), puiCounts(apuiCounts) {
    BSmemset(puiCounts, 0, sizeof(unsigned int) * 5);
}

int SortByRequesterID(const BSPathManager::PathBuiltDebugStruct &arStruct1, const BSPathManager::PathBuiltDebugStruct &arStruct2) {
    return arStruct1.spRequest->QActorAttributes().uiRequesterID - arStruct2.spRequest->QActorAttributes().uiRequesterID;
}

__int64 SortByCountThenByTime(const BSPathManager::PathBuiltDebugStruct &arStruct1, const BSPathManager::PathBuiltDebugStruct &arStruct2) {
    __int64 iret = arStruct2.iPathCount - arStruct1.iPathCount;
    if (iret == 0)
        iret = arStruct1.iLastTime - arStruct2.iLastTime;
    return iret;
}

}  // namespace
