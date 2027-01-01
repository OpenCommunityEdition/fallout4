#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/dynamicidledatasingleton.local.h"

extern const char ClipGeneratorDataRelativePathSC[37];

bool operator==(const DynamicIdleDataSingletonHelper::FileInfo &apLhs, const DynamicIdleDataSingletonHelper::FileInfo &aRhs) {
    return apLhs.FilePath == aRhs.FilePath;
}

namespace DynamicIdleDataSingleton {

const char *QDynamicIdleDataRelativePath() {
    return ClipGeneratorDataRelativePathSC;
}

void AddFilesToLookup(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arFileA) {
    DynamicIdleDataSingletonHelper::QInstance().AddFilesToLookup(arFileA);
}

}  // namespace DynamicIdleDataSingleton
