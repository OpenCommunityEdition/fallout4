#include "bsmain/bsninode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "shared/nvflex/debrisnode.h"

namespace NVFlex {

void DebrisNode::CopyMembers(DebrisNode *dest, NiCloningProcess &cloneData) {
    BSNiNode::CopyMembers(dest, cloneData);
}

}  // namespace NVFlex
