#include "bsmain/bsdebrisnode.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

void BSDebrisNode::CopyMembers(BSDebrisNode *pDest, NiCloningProcess &arCloneData) {
    BSRangeNode::CopyMembers(pDest, arCloneData);
}
