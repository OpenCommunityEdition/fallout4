#include "bscore/bsassert.h"
#include "bspathfinding/bspathmanager.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/tesforms/character/tesquesttarget.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\TESQuestTarget.cpp"
namespace { bool CheckForDeferredBuildResults(TESQuestTarget::REF_DATA *); }
namespace { void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA *, bool, bool); }
namespace  {
void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA *apRefData, bool abIgnoreLocks, bool abUseStraightLinePath);
}

TESQuestTarget::TESQuestTarget() {
    cFlags = 0;
    pKeyword = 0;
}

void QUEST_TARGET_FILEDATA::LoadFrom(const BSStreamer::ScrapStreamer &arStreamer) {
    arStreamer >> uiTargetAlias;
    arStreamer >> cFlags;
    unsigned char cpad[3];
    arStreamer >> cpad[0] >> cpad[1] >> cpad[2];
    if (arStreamer.IsVersionGE(82))
        arStreamer >> uiKeywordID;
}

namespace {

void ProcessActiveTargetHelper(TESQuestTarget::REF_DATA *apRefData, bool aForceRebuild, bool aIgnorelocks, bool aStraightLinePath) {
    if (!apRefData) {
        BSASSERT(277, false, "Null ref data.");
    } else {
        CheckForDeferredBuildResults(apRefData);
        if (!aForceRebuild) {
            if (apRefData->ForceRebuildQueued != aForceRebuild && !apRefData->spPathMessageQueue) {
                apRefData->ForceRebuildQueued = false;
                DeferredBuildPathToTarget(apRefData, aIgnorelocks, aStraightLinePath);
            }
        } else if (!apRefData->spPathMessageQueue) {
            apRefData->ForceRebuildQueued = false;
            DeferredBuildPathToTarget(apRefData, aIgnorelocks, aStraightLinePath);
        }
    }
}

}  // namespace

void TESQuestTarget::UpdateTargetRef(TESObjectREFR *apUpdateRef) {
    if (apUpdateRef) {
        BSPointerHandle<TESObjectREFR> hupdate = apUpdateRef->GetHandle();
        TargetA.ForEach([&](REF_DATA *apData) -> BSContainer::ForEachResult {
            if (apData->hReference == hupdate) {
                DeferredBuildPathToTarget(apData, GetIgnoreLocks(), QStraightLinePath());
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }
}
