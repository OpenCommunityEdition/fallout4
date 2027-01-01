#include "bsanimation/animationfilelookupsingleton.local.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

#ifdef BETAVERSION
extern BSFixedString ProjectFileInfoRootPathSC;
#endif

namespace {

BSFixedString ProjectFileInfoRootPathSC("Meshes/AnimTextData/AnimationFileData/");
BSTArray<BSFixedString, BSTArrayHeapAllocator> EmptyAS;

}  // namespace

namespace AnimationFileLookupSingleton {

#ifdef BETAVERSION

#endif

bool GetProjectRootBehavior(const BSFixedString &arProject, BSFixedString &arRootBehavior) {
    return AnimationFileLookupSingletonHelper::QInstance().GetProjectRootBehavior(arProject, arRootBehavior);
}

const BSTArray<BSFixedString, BSTArrayHeapAllocator> &GetBehaviorProjectFilenames(const BSFixedString &arProject) {
    return AnimationFileLookupSingletonHelper::QInstance().GetBehaviorProjectFilenames(arProject);
}

const BSTArray<BSFixedString, BSTArrayHeapAllocator> &GetSubgraphFilenames(const SubgraphIdentifier &arIdentifier) {
    return AnimationFileLookupSingletonHelper::QInstance().GetSubgraphFilenames(arIdentifier);
}

}  // namespace AnimationFileLookupSingleton
