#include "bsanimation/bsanimationsystemutils.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceid.h"

extern BSResource::ID DirectoryFileSC;

namespace {

SettingT<INISettingCollection> AnimationArchiveNameS("sAnimationArchiveName:Archive", "Fallout4 - Animations.ba2");
SettingT<INISettingCollection> DLCArchiveNameSuffixS("sDLCArchiveNameSuffix:Archive", "Main.ba2");

void AnimationFileListener::RetrieveAnimationOffsetSubgraphsWithFiles(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc,
                                                                      32> &arAnimationOffsetSubgraphsWithFileA) {
    AnimationOffsetSubgraphsWithFileA.CopyTo(arAnimationOffsetSubgraphsWithFileA);
}

void AnimationFileListener::RetrieveSpeedInfoSubgraphsWithFiles(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc,
                                                                32> &arSpeedInfoSubgraphsWithFileA) {
    SpeedInfoSubgraphsWithFileA.CopyTo(arSpeedInfoSubgraphsWithFileA);
}

void AnimationFileListener::RetrieveStanceInfoSubgraphsWithFiles(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc,
                                                                 32> &arStanceSubgraphsWithFileA) {
    StanceSubgraphsWithFileA.CopyTo(arStanceSubgraphsWithFileA);
}

}  // namespace

namespace AnimationSystemUtils {

const BSResource::ID &GetDirectoryFileID() {
    return DirectoryFileSC;
}

}  // namespace AnimationSystemUtils
