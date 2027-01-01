#include "bspathfinding/bspathmanager.h"
#include "shared/tesforms/character/tesquesttarget.h"

namespace { bool CheckForDeferredBuildResults(TESQuestTarget::REF_DATA *); }
namespace { void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA *, bool, bool); }

namespace {

void ProcessActiveTargetHelper(TESQuestTarget::REF_DATA *apRefData, bool aForceRebuild, bool aIgnorelocks, bool aStraightLinePath) {
    if (apRefData) {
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
