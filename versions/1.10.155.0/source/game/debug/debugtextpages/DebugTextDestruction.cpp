#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextdestruction.h"
#include "game/debug/debugtextpages/debugtextdestruction.local.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextDestruction, "Destruction")

DebugTextDestruction::DebugTextDestruction(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextDestruction::GetNumSubPages() {
    return SUB_PAGE_DESTRUCTION_COUNT;
}

void DebugTextDestruction::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);
    apDebugText->Reset();

    TESObjectREFRPtr pselectedref(hSelectedRefHandle);
    BGSDestructibleObjectForm *pdestruct = nullptr;
    const ExtraObjectBreakable *pextraBreakable = nullptr;
    if (!pselectedref) {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "No reference selected.");
    } else {
        pextraBreakable = static_cast<const ExtraObjectBreakable *>(pselectedref->GetExtraData(EXTRA_OBJECT_BREAKABLE));
        pdestruct = BGSDestructibleObjectForm::GetDestructionForm(pselectedref->GetObjectReference());
        if (!pdestruct && !pextraBreakable)
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "The selected reference is not destructible");
        else if (pdestruct && !pextraBreakable && !pdestruct->GetData())
            apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "The selected reference does not have any destruction data");
    }

    const bool bdestructibleObject = pdestruct && pdestruct->GetData();
    if ((pextraBreakable || bdestructibleObject) && pselectedref) {
        switch (aiSubPage) {
        case SUB_PAGE_DESTRUCTION_MAIN:
            if (bdestructibleObject)
                pdestruct->DisplayDebugText(apDebugText, pselectedref);
            break;
        case SUB_PAGE_DESTRUCTION_NODES:
            if (bdestructibleObject)
                pdestruct->DisplayNodeDebugText(apDebugText, pselectedref);
            break;
        case SUB_PAGE_DESTRUCTION_BREAKABLE:
            if (pextraBreakable)
                pextraBreakable->DisplayDebugText(*apDebugText, *pselectedref);
            break;
        }
    }
}
