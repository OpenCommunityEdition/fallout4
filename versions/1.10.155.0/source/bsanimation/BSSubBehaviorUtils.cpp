#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"

namespace BSSubBehaviorUtils { bool CreateID(const char *apGraphFilename, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arAnimationPathA, SubgraphIdentifier &arIdentifier); }
const char *BSstristr(const char *, const char *);

namespace BSSubBehaviorUtils {

bool CreateID(const char *apProjectFilename, SubgraphIdentifier &arIdentifier) {
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationPathA;
    return CreateID(apProjectFilename, animationPathA, arIdentifier);
}

bool DoesBehaviorWrap(const char *apBehaviorNameC) {
    return BSstristr(apBehaviorNameC, "Wrapping") != 0;
}

}  // namespace BSSubBehaviorUtils
