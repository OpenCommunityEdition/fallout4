#include "bsaudio/bsaudiomanager.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextaudio.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextAudio, "Audio")

DebugTextAudio::DebugTextAudio(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

int DebugTextAudio::GetNumSubPages() {
    return 10;
}

void DebugTextAudio::RenderPage(IDebugText *apDebugText, int aiSubPage) {
    PrepareToRender(apDebugText, aiSubPage);
    apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Master Volume: %.2f", BSAudioManager::QInstance().GetMasterVolume());
}

void DebugTextAudio::ShowPriorityCounts(IDebugText *) {
}
