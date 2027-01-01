#include "bsmain/bsninodeutils.local.h"
#include "gamebryo/corelibs/nimain/ninode.h"

namespace BSNiNodeUtils {

ReparentSkinInstanceFunctor::ReparentSkinInstanceFunctor(NiNode *apNewParent) : pNewParent(apNewParent) {}

}  // namespace BSNiNodeUtils
