#include "bsmain/iomanager.h"
#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextbackgroundload.h"
#include "shared/tesforms/world/tesobjectrefr.h"

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextBackgroundLoad, "BackgroundLoad")

DebugTextBackgroundLoad::DebugTextBackgroundLoad(TESObjectREFR *) {
}

int DebugTextBackgroundLoad::GetNumSubPages() {
    return 2;
}

void DebugTextBackgroundLoad::ShowPriorityCounts(IDebugText *apDebugText) {
    for (unsigned int i = 0; i < 6; ++i) {
        apDebugText->PrintLine(DTL_LEFT, DTJ_LEFT, "Priority %u - Textures: %3u Meshes: Sounds: %3u %3u Misc: %3u", i, pIOManager->GetBucketCount(i * 5),
                               pIOManager->GetBucketCount(i * 5 + 1), pIOManager->GetBucketCount(i * 5 + 2), pIOManager->GetBucketCount(i * 5 + 3));
    }
}
