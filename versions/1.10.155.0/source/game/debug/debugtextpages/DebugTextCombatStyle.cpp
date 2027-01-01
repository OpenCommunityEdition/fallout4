#include "bsmenu/idebugtext.h"
#include "game/ai/actor.h"
#include "game/debug/debugtextpages/debugtextcombatstyle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextCombatStyle, "CombatStyle")

DebugTextCombatStyle::DebugTextCombatStyle(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

void DebugTextCombatStyle::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);

    TESObjectREFRPtr pselectedref(hSelectedRefHandle);
    Actor *pactor = pselectedref ? pselectedref->IsActor() : nullptr;
    if (pactor) {
        if (pactor->QIsPlayer()) {
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "COMBAT STYLE: Current ref is the Player.");
        } else {
            TESCombatStyle *pcombatStyle = pactor->GetCombatStyle();
            pcombatStyle->DisplayDebugText(apDebugText);
        }
    } else {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "COMBAT STYLE: Current ref is not an actor.");
    }
}
