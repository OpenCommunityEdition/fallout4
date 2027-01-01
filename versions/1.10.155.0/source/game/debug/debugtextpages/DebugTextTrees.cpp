#include "bscore/bsstring.h"
#include "bsdevices/xprefsettings.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/idebugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "game/debug/debugtextpages/debugtexttrees.h"
#include "game/debug/debugtextpages/debugtexttrees.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextTrees, "Trees")

DebugTextTrees::DebugTextTrees(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextTrees::RenderSelectedTreesReferenceInfo(IDebugText *apDebugText, DEBUGTEXT_LOCATION, DEBUGTEXT_JUSTIFY) {
    TESObjectREFRPtr pselectedref(hSelectedRefHandle);
    if (!pselectedref)
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "No Object Selected");
}
