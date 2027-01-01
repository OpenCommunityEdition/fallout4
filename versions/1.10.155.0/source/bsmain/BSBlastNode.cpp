#include "bsmain/bsblastnode.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

void BSBlastNode::CopyMembers(BSBlastNode *pDest, NiCloningProcess &arCloneData) {
    BSRangeNode::CopyMembers(pDest, arCloneData);
}
