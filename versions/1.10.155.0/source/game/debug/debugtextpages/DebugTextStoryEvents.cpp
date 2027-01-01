#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextstoryevents.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BSTimer appTimer;

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextStoryEvents, "StoryEvents")

DebugTextStoryEvents::DebugTextStoryEvents(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextStoryEvents::GetNumSubPages() {
    return 1;
}

void DebugTextStoryEvents::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);

    const BSTArray<BGSStoryEventDebugText> *pdebugTextArray = BGSStoryEventManager::QInstance().QDebugTextArray();
    unsigned __int64 uicurrentTime = appTimer.QTimeMS();
    for (const BGSStoryEventDebugText &rtext : *pdebugTextArray) {
        char pmemberString[1000] = {0};
        const BGSRegisteredStoryEvent *peventData = BGSStoryEventManager::QInstance().GetEventData(rtext.QEvent().QEventIndex());
        BGSStoryEventManager::QInstance().BuildDisplayStringForEvent(pmemberString, sizeof(pmemberString), rtext.QEvent());
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "%2.2fs ago: %s - %s", (uicurrentTime - rtext.QTimeStamp()) * 0.001f, peventData->QName(),
                               pmemberString);
    }
}
